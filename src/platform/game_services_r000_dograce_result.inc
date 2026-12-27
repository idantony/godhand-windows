/* Original1EB030 result controller. No replay option exists here: both
 * confirm/cancel dismiss after settlement into the original state3 exit.
 * Another game starts only through the restored real R000 AT0 callback. */
static int room_r000_dograce_result_owner(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (!p || !s->b.work || s->b.work->room || !r->scheduled || !r->camera_bound || !r->race_stage_ready ||
      u32(p + 4) != 2 || u32(p + 0x1b4) >= 5 || r->panel != 3 || !s->b.init ||
      s->b.init->active_camera != &s->fixed_camera.identity || !s->r000_hall.id[2].initialized ||
      s->r000_hall.id[2].resource_number != 0x14 || s->r000_hall.id[2].id != 1 ||
      s->r000_hall.id[2].entry_count != 29 || !s->b.save.bytes || s->b.save.size < 0x68 ||
      !gh_dograce_arrivals_valid(r->arrivals)) {
    *pc = 0x1eb030;
    return 1;
  }
  for (unsigned i = 0; i < 5; i++) {
    gh_om_object *o = r->dogs[i];
    if (!o || !o->initialization || gh_om371_registered_owner(&o->initialization->model, NULL) != o ||
        r->arrivals[i] == 0xff || ((uint8_t *)p + 0x5c + i * 64)[4] != i ||
        !(u32(p + 0x5c + r->arrivals[i] * 64 + 0x30) & 1u)) {
      *pc = 0x1eb218;
      return 1;
    }
  }
  return 0;
}
static int room_r000_dograce_result_sound_authorize(const void *owner, int16_t program,
                                                    const float position[4])
{
  gh_game_services *s = (gh_game_services *)owner;
  uint32_t pc = 0;
  if (!s || !position || room_r000_dograce_result_owner(s, &pc))
    return 0;
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  unsigned selected = u32(p + 0x1b4);
  int won = selected < 5 && r->arrivals[0] == selected;
  return r->sound_active && r->sound_program == program && !memcmp(position, r->sound_position, 16) &&
         u32(p + 8) == 1 &&
         ((won && program == 0x35 && r->sound_site == 0x1eb438) ||
          (!won && program == 0x38 && r->sound_site == 0x1eb478));
}
static int room_r000_dograce_result_sound(gh_game_services *s, int16_t program, uint32_t site, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  float point[4];
  room_r000_race_eye(s, point);
  if (!r->sound_active) {
    r->sound_program = program;
    r->sound_site = site;
    memcpy(r->sound_position, point, 16);
    r->sound_active = 1;
  }
  if (!room_r000_dograce_result_sound_authorize(s, program, r->sound_position)) {
    *pc = site;
    return 1;
  }
  if (actor_sound_prepare(s, &s->enemy_sound, pc) || !s->enemy_sound.bound) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  uint32_t handle = 0;
  if (gh_actor_attached_sound_dograce_result_positioned(&s->enemy_sound, s,
                                                        room_r000_dograce_result_sound_authorize, program,
                                                        r->sound_position, &handle, pc)) {
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  /* The sound provider performs CORE35's one original MT choice atomically.
  * This controller neither draws a second choice nor owns the finite tail. */
  r->sound_active = 0;
  return 0;
}
static int room_r000_dograce_result_setup(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  unsigned selected = u32(p + 0x1b4);
  const uint8_t *positions = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x42bdc0, 20),
                *cursor = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x42bdd8, 20);
  if (selected >= 5 || !positions || !cursor ||
      gh_dograce_hash(positions, 20) != UINT64_C(0xebcbf8fc5096d78c) ||
      gh_dograce_hash(cursor, 20) != UINT64_C(0xcfdc3cf48d43b689)) {
    *pc = 0x1ee5f0;
    return 1;
  }
  if (!r->result_phase) {
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5e0, u32(w + 0x5e0) | 0xde200000u);
    const float eye[3] = {0, 0, 3}, target[3] = {0, 0, 0};
    if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, pc))
      return 1;
    for (unsigned i = 0; i < 5; i++) {
      gh_om_object *o = r->dogs[i];
      uint32_t f = u32(o->view.bytes + 0x250);
      w32(o->view.bytes + 0x250, i == selected ? f & ~2u : f | 2u);
    }
    gh_om_object *o = r->dogs[selected];
    const uint32_t point[3] = {0x3ee66666, 0xbe570a3d, 0x3f733333}, rotation[3] = {0, 0xbe567770, 0};
    memcpy(o->view.alias_f0, point, 12);
    memcpy(o->view.bytes + 0x100, rotation, 12);
    w32(o->view.bytes + 0x600, u32(o->view.bytes + 0x600) | 0x84u);
    r->result_phase = 1;
  }
  if (r->result_phase == 1) {
    if (room_r000_race_motion(s, selected, &r->result_motion,
                              r->arrivals[0] == selected ? 0x1b20a8 : 0x1b20e0, pc))
      return 1;
    uint32_t odds[5];
    for (unsigned i = 0; i < 5; i++)
      odds[i] = u32(p + 0x5c + i * 64 + 0x2c);
    int32_t award = 0;
    if (gh_dograce_payout_001eb25c(selected, r->arrivals, odds, (int32_t)u32(p + 0x1b8), &award)) {
      *pc = 0x1eb25c;
      return 1;
    }
    w32(p + 0x1c0, (uint32_t)award);
    gh_custom_id_integer_002d6548(r->custom + 51 + 18, (uint32_t)award);
    gh_custom_id_integer_002d6548(r->custom + 51 + 20,
                                  (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    gh_custom_id_work *c = r->custom + 51;
    for (unsigned i = 1; i < 29; i++)
      gh_custom_id_display_002d6490(c + i, 1);
    int won = r->arrivals[0] == selected;
    gh_custom_id_display_002d6490(c + 21, won);
    gh_custom_id_display_002d6490(c + 22, !won);
    if (!gh_custom_id_color_loop_002d6910(c + (won ? 21 : 22), 0x80808080, 0x80d0d0d0, 6)) {
      *pc = 0x2d6910;
      return 1;
    }
    for (unsigned rank = 0; rank < 5; rank++) {
      unsigned lane = r->arrivals[rank];
      uint16_t name = (uint16_t)u32(p + 0x5c + lane * 64 + 8);
      c[12 + rank].entry->message = c[23 + rank].entry->message = name;
      c[6 + lane].entry->pos_y = (float)(int32_t)u32(positions + rank * 4);
      if (lane == selected)
        c[28].entry->pos_y = (float)(int32_t)u32(cursor + rank * 4);
    }
    if (!gh_custom_id_sine_x_002d67b0(c + 28, 3, 16)) {
      *pc = 0x2d67b0;
      return 1;
    }
    r->result_phase = 2;
  }
  if (r->result_phase == 2) {
    uint8_t *w = (uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                   u32(w + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000, 0, 15)) {
      *pc = 0x307208;
      return 1;
    }
    w32(p + 8, 1);
    r->result_phase = 0;
  }
  return 0;
}
static int room_r000_dograce_result_ui(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  gh_id_base *b = &s->r000_hall.id[2];
  if (!r->ui_phase) {
    while (r->move_cursor < 29) {
      if (!gh_custom_id_move_002d5de0(r->custom + 51 + r->move_cursor, pc))
        return 1;
      ++r->move_cursor;
    }
    gh_id_frontier f = {0};
    if (gh_id_jobs_move_reference_rotation(b, NULL, NULL, &f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    r->ui_phase = 1;
  }
  if (r->ui_phase == 1) {
    if (!s->b.r007_background ||
        !s->b.r007_background(s->b.r007_background_context, b, &r->pair.texture_data, pc)) {
      if (!*pc)
        *pc = 0x15bcf0;
      return 1;
    }
    r->ui_phase = 2;
  }
  if (r->ui_phase == 2) {
    b->room_messages =
        (gh_id_view){s->scene_ui.room_data.bytes, s->scene_ui.room_data.size, s->scene_ui.room_data.offset};
    gh_id_frontier f = {0};
    if (gh_id_jobs_collect_visible(b, r->draws, 45, &r->draw_count, &f)) {
      *pc = f.address ? f.address : 0x2aac28;
      return 1;
    }
    r->draw_cursor = 0;
    r->ui_phase = 3;
  }
  while (r->draw_cursor < r->draw_count) {
    const gh_id_draw_job *j = r->draws + r->draw_cursor;
    const gh_r020_move_callbacks *c = &s->b.title_callbacks;
    if (!c->draw_entry || c->draw_entry(c->context, b, j, pc)) {
      if (!*pc)
        *pc = j->consumer_address;
      return 1;
    }
    ++r->draw_cursor;
  }
  r->ui_phase = 0;
  r->move_cursor = 0;
  return 0;
}
static int room_r000_dograce_result(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (room_r000_dograce_result_owner(s, pc))
    return 1;
  if (!r->result_ready) {
    const uint8_t *code = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x1eb030, 0x618);
    if (!code || gh_dograce_hash(code, 0x618) != UINT64_C(0xe77fb8eadc55351f)) {
      *pc = 0x1eb030;
      return 1;
    }
    r->result_ready = 1;
  }
  if (!r->result_frame_phase) {
    unsigned sub = u32(p + 8), selected = u32(p + 0x1b4);
    uint64_t press;
    memcpy(&press, (uint8_t *)s->b.work + 0x1a0, 8);
    if (sub == 0) {
      if (room_r000_dograce_result_setup(s, pc))
        return 1;
    } else if (sub == 1) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        int won = r->arrivals[0] == selected;
        if (!r->result_phase) {
          if (!s->b.bgm_requests ||
              gh_bgm_event_start_002d1610(s->b.bgm_requests, won ? 0x25 : 0x24, 0, 0)) {
            *pc = s->b.bgm_requests ? gh_bgm_requests_frontier(s->b.bgm_requests) : 0x2d1610;
            return 1;
          }
          r->result_phase = 1;
        }
        if (room_r000_dograce_result_sound(s, won ? 0x35 : 0x38, won ? 0x1eb438 : 0x1eb478, pc))
          return 1;
        w32(p + 0x10, 60);
        w32(p + 8, 2);
        r->result_phase = 0;
      }
    } else if (sub == 2) {
      if (u32(p + 0x10))
        w32(p + 0x10, u32(p + 0x10) - 1);
      else {
        w32(p + 0x58, u32(p + 0x1c0) / 10);
        w32(p + 8, 3);
      }
    } else if (sub == 3) {
      uint32_t remaining = u32(p + 0x1c0), count = u32(p + 0x58);
      if (count > 3980 || remaining != count * 10) {
        *pc = 0x1eb4e0;
        return 1;
      }
      if ((press & UINT64_C(0x30000000)) || !count) {
        if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, count * 10, 0)) {
          *pc = 0x1fa750;
          return 1;
        }
        /* Original1FA820 clears queued HUD-gain count after the bulk award. */
        w32(s->b.save.bytes + 0x24, 0);
        w32(p + 0x1c0, 0);
        w32(p + 8, 4);
      } else {
        if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 10, 0)) {
          *pc = 0x1fa750;
          return 1;
        }
        w32(p + 0x1c0, remaining - 10);
        w32(p + 0x58, count - 1);
      }
      gh_custom_id_integer_002d6548(r->custom + 51 + 18, u32(p + 0x1c0));
      gh_custom_id_integer_002d6548(r->custom + 51 + 20,
                                    (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    } else if (sub == 4) {
      if (press & UINT64_C(0x30000000)) {
        if (room_r000_dograce_control_fade(s, pc))
          return 1;
        w32(p + 8, 5);
      }
    } else if (sub == 5) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        w32(p + 8, 0);
        w32(p + 4, 3);
        w32(p + 0xc, 0);
      }
    } else {
      *pc = 0x1eb030;
      return 1;
    }
    r->result_frame_phase = 1;
  }
  if (room_r000_dograce_result_ui(s, pc) || room_r000_race_doors(s, pc))
    return 1;
  r->result_frame_phase = 0;
  *pc = 0;
  return 0;
}
