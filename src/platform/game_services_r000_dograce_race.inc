/* Original1EA830 state1; motion comes only from real OM371 C1/root sampling. */
static int room_r000_dog_scroll_refresh(gh_game_services *, uint8_t *, uint32_t *);
static int room_r000_race_scroll(gh_game_services *s, uint8_t *bytes, gh_title_player_view *out,
                                 uint32_t *pc)
{
  const gh_room_vector *v;
  if (!bytes) {
    memset(out, 0, sizeof(*out));
    return 0;
  }
  if (gh_room_registry_view(&s->pools, 0x754c38, &v)) {
    *pc = 0x2c5420;
    return 1;
  }
  for (uint32_t i = 0; i < v->count; i++) {
    uint32_t handle = u32((uint8_t *)v->allocation.pointer + i * 4);
    void *found = NULL;
    if (gh_room_object_lookup(&s->pools, handle, GH_ROOM_OBJECT_SCROLL_MESH, &s->meshes, &found)) {
      *pc = 0x2c5420;
      return 1;
    }
    gh_scene_mesh_object *m = found;
    if (!m || !m->constructor_complete) {
      *pc = 0x2c5420;
      return 1;
    }
    if (m->allocation.pointer == bytes) {
      const gh_scene_mesh_object *same = NULL;
      if (gh_scene_meshes_registered_root(&s->meshes, handle, &same, out) || same != m) {
        *pc = 0x149eb8;
        return 1;
      }
      return 0;
    }
  }
  *pc = 0x2c5420;
  return 1;
}
static int room_r000_race_owners(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  if (!s->b.work || s->b.work->room || !s->module.bound || s->module.room || !r->scheduled ||
      !r->camera_bound || s->r000_init_stage != 15 || s->r000_hall.bytes != s->r000_work.pointer ||
      r->panel != 3 || !s->b.init || s->b.init->active_camera != &s->fixed_camera.identity ||
      u32((uint8_t *)s->r000_work.pointer + 4) != 1) {
    *pc = 0x1ea830;
    return 1;
  }
  for (unsigned i = 0; i < 5; i++) {
    gh_om_object *o = r->dogs[i];
    if (!o || !o->initialization || u32((uint8_t *)s->r000_work.pointer + 0x5c + i * 64) != o->handle ||
        gh_om371_registered_owner(&o->initialization->model, NULL) != o) {
      *pc = 0x1ea910;
      return 1;
    }
  }
  return 0;
}
static int room_r000_dograce_sound_authorize(const void *owner, int16_t program, const float position[4])
{
  gh_game_services *s = (gh_game_services *)owner;
  uint32_t pc = 0;
  if (!s || !position || room_r000_race_owners(s, &pc))
    return 0;
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (!r->sound_active || r->sound_program != program || memcmp(position, r->sound_position, 16))
    return 0;
  unsigned sub = u32(p + 8), state = u32(p + 0x1840 + 0x348), timer = u32(p + 0x1840 + 0x34c);
  if (program == 0)
    return r->sound_site == 0x1ec25c && r->sound_lane < 5;
  if (program == 1)
    return r->sound_site == 0x1eaa2c && sub == 0;
  if (program == 2)
    return r->sound_site == 0x1eab24 && sub == 2 && !(u32(p + 0x1840) & 1u);
  if (program == 3)
    return r->sound_site == 0x1ec880 && sub == 3 && !(u32(p + 0x54) & 0x800u);
  if (program == 0xb0)
    return r->sound_site == 0x1eda2c && (u32(p + 0x1840) & 1u) && state >= 1 && state <= 3 && timer == 15;
  return program == 0xb1 && r->sound_site == 0x1edbd4 && (u32(p + 0x1840) & 1u) && state == 4 &&
         timer == 20;
}
static int room_r000_race_sound(gh_game_services *s, int16_t program, uint32_t site, const float point[4],
                                uint32_t *handle, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  if (!r->sound_active) {
    r->sound_program = program;
    r->sound_site = site;
    memcpy(r->sound_position, point, 16);
    r->sound_active = 1;
  }
  if (r->sound_program != program || r->sound_site != site || memcmp(point, r->sound_position, 16)) {
    *pc = site;
    return 1;
  }
  if (actor_sound_prepare(s, &s->enemy_sound, pc) || !s->enemy_sound.bound) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  if (gh_actor_attached_sound_dograce_positioned(&s->enemy_sound, s, room_r000_dograce_sound_authorize,
                                                 program, r->sound_position, handle, pc)) {
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  r->sound_active = 0;
  return 0;
}
static void room_r000_race_eye(gh_game_services *s, float point[4])
{
  memcpy(point, s->fixed_camera.camera.fields + 0x210, 12);
  point[3] = 1;
}
static void room_r000_race_rate(gh_om_object *o, float rate)
{
  uint16_t flags;
  memcpy(&flags, o->view.bytes + 0x434, 2);
  if (flags & 4u)
    rate = -rate;
  memcpy(o->view.bytes + 0x444, &rate, 4);
}
static int room_r000_race_motion(gh_game_services *s, unsigned i, gh_actor_motion_call *call,
                                 uint32_t method, uint32_t *pc)
{
  gh_om_object *o = s->r000_race.dogs[i];
  if (actor_sound_prepare(s, &s->om_sound, pc) || !s->om_sound.bound) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  const gh_actor_motion_bindings b = {.model = &o->initialization->model,
                                      .work = s->b.work,
                                      .resource = o->resource.bytes,
                                      .resource_bytes = o->resource.file_extent,
                                      .effect = om_motion_effect,
                                      .context = s,
                                      .ik_globals = s->b.motion_ik_globals,
                                      .sound = gh_actor_attached_sound_motion,
                                      .sound_context = &s->om_sound,
                                      .sequence_random = s->b.frame_random};
  return gh_om371_set_motion(o, call, &b, method, pc) != GH_ACTOR_MOTION_OK;
}
static int room_r000_race_countdown(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = (uint8_t *)s->r000_work.pointer + 0x1840;
  gh_custom_id_work *c = r->custom + 45;
  unsigned state = u32(p + 0x348), timer = u32(p + 0x34c);
  if (!(u32(p) & 1u))
    return 0;
  if (state >= 6) {
    *pc = 0x1ed848;
    return 1;
  }
  float eye[4];
  room_r000_race_eye(s, eye);
  uint32_t handle = 0;
  if (state == 0 || ((state == 1 || state == 2) && !timer)) {
    unsigned index = state;
    if (index)
      gh_custom_id_display_002d6490(c + index - 1, 0);
    if (!gh_custom_id_color_lerp_002d68d8(c + index, 0x00808080, 0x80808080, 20) ||
        !gh_custom_id_scale_lerp_002d6968(c + index, 6, 1.5f, 10)) {
      *pc = 0x2d68d8;
      return 1;
    }
    gh_custom_id_display_002d6490(c + index, 1);
    w32(p + 0x348, state + 1);
    w32(p + 0x34c, 30);
    return 0;
  }
  if (state == 3 && !timer) {
    gh_custom_id_display_002d6490(c + 2, 0);
    gh_custom_id_display_002d6490(c + 3, 1);
    w32(p + 0x348, 4);
    w32(p + 0x34c, 30);
    return 0;
  }
  if (state == 4 && !timer) {
    if (!gh_custom_id_color_lerp_002d68d8(c + 3, 0x80808080, 0x00808080, 10)) {
      *pc = 0x2d68d8;
      return 1;
    }
    w32(p + 0x348, 5);
    w32(p + 0x34c, 10);
    return 0;
  }
  if (state == 5 && !timer) {
    for (unsigned i = 0; i < 4; i++)
      gh_custom_id_display_002d6490(c + i, 0);
    w32(p + 0x348, 0);
    w32(p, u32(p) & ~1u);
    return 0;
  }
  if (state >= 1 && state <= 3 && timer == 15) {
    if (room_r000_race_sound(s, 0xb0, 0x1eda2c, eye, &handle, pc))
      return 1;
  }
  if (state == 4 && timer == 20) {
    if (room_r000_race_sound(s, 0xb1, 0x1edbd4, eye, &handle, pc))
      return 1;
  }
  w32(p + 0x34c, timer - 1);
  return 0;
}
static int room_r000_race_marker(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  unsigned selected = u32((uint8_t *)s->r000_work.pointer + 0x1b4);
  if (selected >= 5 || !s->b.display || !s->b.display->initialized) {
    *pc = 0x1edd90;
    return 1;
  }
  float point[4];
  memcpy(point, r->dogs[selected]->view.alias_f0, 12);
  point[3] = 1;
  point[1] = gh_casino_add(point[1], selected == 0 ? .6f : selected == 1 ? .5f : .4f);
  point[2] = gh_casino_add(point[2], .2f);
  float goal = gh_dograce_float(r->result_rules.goal);
  if (!(gh_casino_add(goal, -10) < point[2]))
    return 0;
  float clip[4];
  const uint8_t *m = s->fixed_camera.camera.fields;
  for (unsigned j = 0; j < 4; j++) {
    volatile float a = gh_dograce_float(m + j * 4) * point[0];
    for (unsigned k = 1; k < 4; k++) {
      volatile float term = gh_dograce_float(m + (k * 4 + j) * 4) * point[k];
      a = a + term;
    }
    clip[j] = a;
  }
  if (!isfinite(clip[3]) || clip[3] == 0) {
    *pc = 0x138470;
    return 1;
  }
  volatile float x = clip[0] / clip[3], y = clip[1] / clip[3];
  x = x + (s->b.display->screen_width / 2 - 2048);
  y = y + (s->b.display->screen_lines / 2 - 2048);
  if (!isfinite(x) || !isfinite(y) || x <= -0x1p31f || x >= 0x1p31f || y <= -0x1p31f || y >= 0x1p31f) {
    *pc = 0x138470;
    return 1;
  }
  gh_id_entry *e = r->custom[51 - 1].entry;
  if (!e) {
    *pc = 0x2d6680;
    return 1;
  }
  e->pos_x = (float)(int32_t)x;
  e->pos_y = (float)(int32_t)y;
  gh_custom_id_display_002d6490(r->custom + 50, 1);
  return 0;
}
static int room_r000_race_ui(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  gh_id_base *b = &s->r000_hall.id[1];
  if (!r->ui_phase) {
    if (room_r000_race_countdown(s, pc))
      return 1;
    r->ui_phase = 1;
  }
  if (r->ui_phase == 1) {
    while (r->move_cursor < 6) {
      if (!gh_custom_id_move_002d5de0(r->custom + 45 + r->move_cursor, pc))
        return 1;
      ++r->move_cursor;
    }
    gh_id_frontier f = {0};
    if (gh_id_jobs_move_reference_rotation(b, NULL, NULL, &f)) {
      *pc = f.address ? f.address : 0x2aaa40;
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
static int room_r000_race_doors(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  while (r->door_cursor < 5) {
    unsigned i = r->door_cursor;
    uint32_t flags = u32(p + 0x54);
    uint8_t *a = s->r000_scroll[5 + i * 2], *b = s->r000_scroll[6 + i * 2];
    if (!a || !b) {
      if (r->door_phase) {
        *pc = 0x1ec088;
        return 1;
      }
      ++r->door_cursor;
      continue;
    }
    if (!r->door_phase && !(flags & (1u << (i + 6)))) {
      ++r->door_cursor;
      continue;
    }
    if (!r->door_phase) {
      float left = gh_dograce_float(a + 0x104), right = gh_dograce_float(b + 0x104),
            step = gh_dograce_float(&(uint32_t){0x3ea0d97c}),
            limit = gh_dograce_float(&(uint32_t){0x3fc90fdb});
      int closing = (flags & (1u << (i + 1))) != 0, done = 0;
      left = gh_casino_add(left, closing ? -step : step);
      right = gh_casino_add(right, closing ? step : -step);
      if (closing) {
        if (left <= 0) {
          left = 0;
          ++done;
        }
        if (right >= 0) {
          right = 0;
          ++done;
        }
      } else {
        if (left >= limit) {
          left = limit;
          ++done;
        }
        if (right <= -limit) {
          right = -limit;
          ++done;
        }
      }
      memcpy(a + 0x104, &left, 4);
      memcpy(b + 0x104, &right, 4);
      r->door_finish = (uint8_t)(done == 2 ? (closing ? 2 : 1) : 0);
      r->door_phase = 3;
    }
    if (r->door_phase == 3) {
      if (room_r000_dog_scroll_refresh(s, a, pc) || room_r000_dog_scroll_refresh(s, b, pc))
        return 1;
      if (r->door_finish) {
        flags = u32(p + 0x54);
        flags = r->door_finish == 2 ? flags & ~(1u << (i + 1)) : flags | (1u << (i + 1));
        flags &= ~(1u << (i + 6));
        w32(p + 0x54, flags);
      }
      r->door_phase = r->door_finish == 1 ? 1 : 2;
    }
    if (r->door_phase == 1) {
      float point[4];
      memcpy(point, a + 0x100, 12);
      point[3] = 1;
      uint32_t handle;
      r->sound_lane = (uint8_t)i;
      if (room_r000_race_sound(s, 0, 0x1ec25c, point, &handle, pc))
        return 1;
      r->door_phase = 2;
    }
    r->door_phase = 0;
    ++r->door_cursor;
  }
  r->door_cursor = 0;
  return 0;
}
static int room_r000_race_finish(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  float z[5];
  uint32_t flags[5];
  uint8_t *p = s->r000_work.pointer;
  for (unsigned i = 0; i < 5; i++) {
    z[i] = gh_dograce_float(r->dogs[i]->view.alias_f0 + 8);
    flags[i] = u32(p + 0x5c + i * 64 + 0x30);
  }
  if (gh_dograce_finish_order_001ec540(&r->result_rules, z, flags, r->arrivals)) {
    *pc = 0x1ec540;
    return 1;
  }
  for (unsigned i = 0; i < 5; i++)
    w32(p + 0x5c + i * 64 + 0x30, flags[i]);
  return 0;
}
static int room_r000_race_run(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  /* Three separate original passes, never interleave per-lane decisions. */
  while (r->race_cursor < 5) {
    unsigned i = r->race_cursor;
    uint8_t *d = p + 0x5c + i * 64;
    float z = gh_dograce_float(r->dogs[i]->view.alias_f0 + 8);
    if (gh_dograce_float(d + 0x1c) != 0 && !(u32(d + 0x30) & 8u) && z < gh_dograce_float(d + 0x1c)) {
      if (room_r000_race_motion(s, i, r->race_stumble + i, 0x1b2050, pc))
        return 1;
      w32(d + 0x30, u32(d + 0x30) | 8u);
    }
    ++r->race_cursor;
  }
  while (r->race_cursor < 10) {
    unsigned i = r->race_cursor - 5;
    uint8_t *d = p + 0x5c + i * 64;
    float z = gh_dograce_float(r->dogs[i]->view.alias_f0 + 8);
    if (!(u32(d + 0x30) & 4u) && z <= gh_casino_add(gh_dograce_float(d + 0x14), -30)) {
      room_r000_race_rate(r->dogs[i], gh_dograce_float(d + 0x18));
      w32(d + 0x30, u32(d + 0x30) | 4u);
    }
    ++r->race_cursor;
  }
  while (r->race_cursor < 15) {
    unsigned i = r->race_cursor - 10;
    uint8_t *d = p + 0x5c + i * 64;
    if (!(u32(d + 0x30) & 2u)) {
      if (u32(d + 0xc))
        w32(d + 0xc, u32(d + 0xc) - 1);
      else {
        if (room_r000_race_motion(s, i, r->race_run + i, 0x1b1f58, pc))
          return 1;
        w32(d + 0x30, u32(d + 0x30) | 2u);
        room_r000_race_rate(r->dogs[i], gh_dograce_float(d + 0x10));
      }
    }
    ++r->race_cursor;
  }
  float z[5];
  for (unsigned i = 0; i < 5; i++)
    z[i] = gh_dograce_float(r->dogs[i]->view.alias_f0 + 8);
  if (gh_dograce_live_order_001ec388(z, r->live_order)) {
    *pc = 0x1ec388;
    return 1;
  }
  /*1EB7B8 follows leading root Z using original fixed camera and offsets. */
  if (r->race_cursor == 15) {
    float target = gh_dograce_float(s->fixed_camera.camera.fields + 0x208),
          eye = gh_dograce_float(s->fixed_camera.camera.fields + 0x218), leader = z[r->live_order[0]];
    if (target > -35) {
      if (leader < target) {
        target = gh_casino_add(target, gh_casino_mul(gh_casino_add(leader, -target), .1f));
        float delta = gh_casino_add(gh_dograce_float(&(uint32_t){0xc0bd70a4}),
                                    -gh_dograce_float(&(uint32_t){0xc11b851f}));
        eye = gh_casino_add(target, -delta);
      }
    } else {
      float goal = gh_casino_add(leader, -1.5f);
      if (goal < target)
        target = gh_casino_add(target, gh_casino_mul(gh_casino_add(goal, -target), .1f));
      eye = gh_casino_add(eye, gh_casino_mul(gh_casino_add(target, -eye), .001f));
      if (target < eye)
        eye = target;
    }
    memcpy(s->fixed_camera.camera.fields + 0x208, &target, 4);
    memcpy(s->fixed_camera.camera.fields + 0x218, &eye, 4);
    r->race_cursor = 16;
  }
  if (!(u32(p + 0x54) & 0x800u) && (u32(p + 0x5c + r->live_order[0] * 64 + 0x30) & 4u)) {
    float point[4];
    room_r000_race_eye(s, point);
    uint32_t handle;
    if (room_r000_race_sound(s, 3, 0x1ec880, point, &handle, pc))
      return 1;
    w32(p + 0x2a08, handle);
    w32(p + 0x54, u32(p + 0x54) | 0x800u);
  }
  float goal = gh_dograce_float(r->result_rules.goal);
  for (unsigned i = 0; i < 5; i++)
    if (z[i] <= goal) {
      gh_custom_id_work *c = r->custom + 49;
      if (!gh_custom_id_color_loop_002d6910(c, 0x80808080, 0x80d0d0d0, 6) ||
          !gh_custom_id_lerp_x_002d6768(c, -400, 0, 12)) {
        *pc = 0x1edc28;
        return 1;
      }
      gh_custom_id_display_002d6490(c, 1);
      w32(p + 0x10, 30);
      w32(p + 8, 4);
      break;
    }
  r->race_cursor = 0;
  return 0;
}
static int room_r000_dograce_race(gh_game_services *s, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  if (room_r000_race_owners(s, pc))
    return 1;
  if (!r->race_stage_ready) {
    static const uint32_t sites[6] = {0x1ea830, 0x1eba20, 0x1ed848, 0x1eb718, 0x42bce0, 0x42bda0};
    static const size_t sizes[6] = {0x800, 0x530, 0x3e0, 0x2e0, 28, 24};
    static const uint64_t hashes[6] = {UINT64_C(0xbc9376b57d161c85), UINT64_C(0x1578d96d1eb2e039),
                                       UINT64_C(0x8da3fe59c55138ad), UINT64_C(0x61339e7d7bc9859e),
                                       UINT64_C(0x755d4c25ef399b1d), UINT64_C(0x715022ab60e657ee)};
    for (unsigned i = 0; i < 6; i++) {
      const uint8_t *code = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, sites[i], sizes[i]);
      if (!code || gh_dograce_hash(code, sizes[i]) != hashes[i]) {
        *pc = sites[i];
        return 1;
      }
    }
    if (gh_dograce_result_rules_from_elf(&r->result_rules, s->b.boot_elf, s->b.boot_elf_bytes)) {
      *pc = 0x1ec540;
      return 1;
    }
    memset(r->arrivals, 0xff, 5);
    r->race_stage_ready = 1;
  }
  if (!r->race_frame_phase) {
    unsigned sub = u32(p + 8);
    float point[4];
    uint32_t handle;
    if (sub == 0) {
      if (!r->race_phase) {
        uint8_t *w = (uint8_t *)s->b.work;
        w32(w + 0x5e0, u32(w + 0x5e0) & ~0x3c000000u);
        r->race_phase = 1;
      }
      if (r->race_phase == 1) {
        for (unsigned i = 0; i < 5; i++) {
          gh_om_object *o = r->dogs[i];
          gh_title_player_view v;
          if (room_r000_race_scroll(s, s->r000_scroll[i], &v, pc))
            return 1;
          if (v.bytes)
            memcpy(o->view.alias_f0, v.alias_f0, 12);
          const uint32_t rotation[3] = {0, 0x40490fdb, 0};
          memcpy(o->view.bytes + 0x100, rotation, 12);
          w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
          w32(o->view.bytes + 0x600, u32(o->view.bytes + 0x600) & ~0x80u);
          room_r000_race_rate(o, 1);
        }
        const uint32_t eye_bits[3] = {0xc1ceb852, 0x3fcb851f, 0xc11b851f},
                       target_bits[3] = {0xc204851f, 0x3e6147ae, 0xc0bd70a4};
        float eye[3], target[3];
        memcpy(eye, eye_bits, 12);
        memcpy(target, target_bits, 12);
        if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, pc))
          return 1;
        r->race_phase = 2;
      }
      if (r->race_phase == 2) {
        room_r000_race_eye(s, point);
        if (room_r000_race_sound(s, 1, 0x1eaa2c, point, &handle, pc))
          return 1;
        w32(p + 0x2a00, handle);
        r->race_phase = 3;
      }
      if (r->race_phase == 3) {
        uint8_t *w = (uint8_t *)s->b.work;
        gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                       u32(w + 0x564), u32(w + 0x5e0)};
        if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000, 0, 15)) {
          *pc = 0x307208;
          return 1;
        }
        w32(p + 8, 1);
        r->race_phase = 0;
      }
    } else if (sub == 1) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        if (!s->b.bgm_requests || gh_bgm_event_start_002d1610(s->b.bgm_requests, 0x23, 0, 0)) {
          *pc = s->b.bgm_requests ? gh_bgm_requests_frontier(s->b.bgm_requests) : 0x2d1610;
          return 1;
        }
        w32(p + 0x1840, u32(p + 0x1840) | 1u);
        w32(p + 0x1840 + 0x348, 0);
        w32(p + 8, 2);
      }
    } else if (sub == 2) {
      if (!(u32(p + 0x1840) & 1u)) {
        if (!r->race_phase) {
          uint32_t flags = u32(p + 0x54);
          for (unsigned i = 0; i < 5; i++) {
            flags &= ~(1u << (i + 1));
            flags |= 1u << (i + 6);
          }
          w32(p + 0x54, flags);
          r->race_phase = 1;
        }
        room_r000_race_eye(s, point);
        if (room_r000_race_sound(s, 2, 0x1eab24, point, &handle, pc))
          return 1;
        w32(p + 0x2a04, handle);
        w32(p + 8, 3);
        r->race_phase = 0;
      }
    } else if (sub == 3) {
      if (room_r000_race_run(s, pc))
        return 1;
    } else if (sub == 4 || sub == 5) {
      if (u32(p + 0x10))
        w32(p + 0x10, u32(p + 0x10) - 1);
      else if (sub == 4) {
        w32(p + 0x10, 60);
        w32(p + 8, 5);
      } else {
        int all = 1;
        float goal = gh_dograce_float(r->result_rules.goal);
        for (unsigned i = 0; i < 5; i++)
          if (gh_dograce_float(r->dogs[i]->view.alias_f0 + 8) > goal)
            all = 0;
        if (all) {
          if (!r->race_phase) {
            if (room_r000_dograce_control_fade(s, pc))
              return 1;
            r->race_phase = 1;
          }
          while (r->race_phase <= 3) {
            unsigned i = r->race_phase - 1;
            if (!s->b.voices || gh_se_voice_stop_actor_002cbba0(s->b.voices, u32(p + 0x2a00 + i * 4))) {
              *pc = 0x2cbba0;
              return 1;
            }
            ++r->race_phase;
          }
          w32(p + 8, 6);
          r->race_phase = 0;
        }
      }
    } else if (sub == 6) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        w32(p + 8, 0);
        w32(p + 4, 2);
        w32(p + 0xc, 0);
      }
    } else {
      *pc = 0x1ea830;
      return 1;
    }
    r->race_frame_phase = 1;
  }
  if (r->race_frame_phase == 1) {
    if (room_r000_race_marker(s, pc) || room_r000_race_finish(s, pc))
      return 1;
    r->race_frame_phase = 2;
  }
  if (r->race_frame_phase == 2) {
    if (room_r000_race_ui(s, pc))
      return 1;
    r->race_frame_phase = 3;
  }
  if (room_r000_race_doors(s, pc))
    return 1;
  r->race_frame_phase = 0;
  *pc = 0;
  return 0;
}
