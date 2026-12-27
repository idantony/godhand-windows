/* R0001EB718 and Main1EA1A8 state0 through its real neutral betting
 * frame. Input handlers remain explicit; no wager or selection is invented. */
#include "game_services_r000_dograce_bet_control.inc"
static int room_r000_dograce_race(gh_game_services *,uint32_t *);
static int room_r000_dograce_result(gh_game_services *,uint32_t *);
static int room_r000_dograce_camera_ui(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (!s->b.init || r->panel != 3 || !s->r000_hall.id[0].initialized) {
    *pc = 0x1eb718;
    return 1;
  }
  const uint8_t *code = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x1ec928, 0x134);
  const uint8_t *index = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x42bd70, 40);
  if (!code || !index || gh_dograce_hash(code, 0x134) != UINT64_C(0xcf87fafa020ba75e) ||
      gh_dograce_hash(index, 40) != UINT64_C(0xbf1b7ffcc3bfc238)) {
    *pc = 0x1ec928;
    return 1;
  }
  if (!r->camera_bound) {
    /* Original568200 ->camera+210 eye;568210 ->camera+200 target. */
    const float eye[3] = {0, 0, 3}, target[3] = {0, 0, 0};
    if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, pc)) {
      if (!*pc)
        *pc = 0x138eb8;
      return 1;
    }
    r->camera_bound = 1;
  }
  w32(p + 0x210 + 0x162c, u32(p + 0x1bc));
  gh_custom_id_integer_002d6548(r->custom + 32, 0);
  gh_custom_id_integer_002d6548(r->custom + 37,
                                (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
  /* Original1ED178(mode0) hides all except8, then reveals the choice page. */
  for (unsigned i = 0; i < 45; i++)
    if (i != 8)
      gh_custom_id_display_002d6490(r->custom + i, 0);
  for (unsigned i = 0; i < 29; i++)
    if (i != 8)
      gh_custom_id_display_002d6490(r->custom + i, 1);
  const unsigned visible[9] = {36, 37, 29, 43, 38, 39, 40, 41, 42};
  for (unsigned i = 0; i < 9; i++)
    gh_custom_id_display_002d6490(r->custom + visible[i], 1);
  if (!gh_custom_id_sine_x_002d67b0(r->custom + 36, 3, 16)) {
    *pc = 0x2d67b0;
    return 1;
  }
  gh_custom_id_offset_reset_002d6870(r->custom + 34);
  gh_custom_id_offset_reset_002d6870(r->custom + 35);
  for (unsigned i = 0; i < 5; i++) {
    uint8_t *d = p + 0x5c + i * 64;
    uint16_t name = (uint16_t)u32(d + 8);
    r->entries[9 + i]->message = r->entries[38 + i]->message = name;
    int32_t odds = (int32_t)u32(d + 0x2c);
    if (odds >= 1000)
      odds = 999;
    unsigned a = u32(index + i * 8), b = u32(index + i * 8 + 4);
    if (a >= 45 || b >= 45) {
      *pc = 0x1ed050;
      return 1;
    }
    gh_custom_id_integer_002d6548(r->custom + a, (uint32_t)(odds / 10));
    gh_custom_id_integer_002d6548(r->custom + b, (uint32_t)(odds % 10));
  }
  *pc = 0;
  return 0;
}
static int room_r000_dograce_ui_frame(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  gh_id_base *b = &s->r000_hall.id[0];
  if (!r->ui_phase) {
    while (r->move_cursor < 45) {
      if (!gh_custom_id_move_002d5de0(r->custom + r->move_cursor, pc))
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
  r->move_cursor = 0;
  r->ui_phase = 0;
  *pc = 0;
  return 0;
}
static int room_r000_dograce_bet_first(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (u32(p+4)==3)return room_r000_dograce_close(s,pc);
  if(u32(p+4)==1)return room_r000_dograce_race(s,pc);
  if(u32(p+4)==2)return room_r000_dograce_result(s,pc);
  if (!r->camera_bound || s->b.init->active_camera != &s->fixed_camera.identity || u32(p + 4)) {
    *pc = u32(p + 4) == 1 ? 0x1ea830 : u32(p + 4) == 2 ? 0x1eb030 : u32(p + 4) == 3 ? 0x1eb648 : 0x1ea1a8;
    return 1;
  }
  if (!r->main_phase) {
    unsigned sub = u32(p + 8);
    if (!sub) {
      w32(p + 0x1b4, 0);
      while (r->wait_cursor < 5) {
        unsigned i = r->wait_cursor;
        gh_om_object *o = r->dogs[i];
        /* Main0 dereferences every original Dog entry after nullable setters. */
        if (!o || !o->initialization || u32(p + 0x5c + i * 64) != o->handle ||
            gh_om371_registered_owner(&o->initialization->model, NULL) != o) {
          *pc = 0x1ea334;
          return 1;
        }
        const uint32_t position[3] = {0x3ee66666, 0xbe570a3d, 0x3f733333}, rotation[3] = {0, 0xbe567770, 0};
        memcpy(o->view.alias_f0, position, 12);
        memcpy(o->view.bytes + 0x100, rotation, 12);
        const gh_actor_motion_bindings b = {.model = &o->initialization->model,
                                            .work = s->b.work,
                                            .resource = o->resource.bytes,
                                            .resource_bytes = o->resource.file_extent,
                                            .ik_globals = s->b.motion_ik_globals,
                                            .effect = om_motion_effect,
                                            .context = s};
        if (gh_om371_wait_001b1f00(o, r->wait + i, &b, pc))
          return 1;
        uint32_t flags = u32(o->view.bytes + 0x250);
        w32(o->view.bytes + 0x250, i ? flags | 2u : flags & ~2u);
        w32(o->view.bytes + 0x600, u32(o->view.bytes + 0x600) | 0x84u);
        ++r->wait_cursor;
      }
      uint8_t *w = (uint8_t *)s->b.work;
      gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                     u32(w + 0x5e0)};
      if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000, 0, 15)) {
        *pc = 0x307208;
        return 1;
      }
      w32(p + 8, 1);
    } else if (sub == 1) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u)
        w32(p + 8, 2);
    } else if (sub == 2 || sub == 4) {
      if (room_r000_dograce_bet_control(s, sub, pc))
        return 1;
    } else if (sub == 3 || sub == 5) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        w32(p + 8, 0);
        w32(p + 4, sub == 3 ? 3 : 1);
        w32(p + 0xc, 0);
      }
    } else {
      *pc = 0x1ea1f8;
      return 1;
    }
    r->main_phase = 1;
  }
  if (room_r000_dograce_ui_frame(s, pc))
    return 1;
  /*1EC088 is a no-op while all five door-animation bits are genuinely clear. */
  if (u32(p + 0x54) & 0x7c0u) {
    *pc = 0x1ec088;
    return 1;
  }
  r->main_phase = 0;
  *pc = 0;
  return 0;
}
