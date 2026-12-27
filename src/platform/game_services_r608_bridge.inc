/* R608 REL1A0/280/288. The named-object early returns are original.
 * Active bridge/Float choreography stays at its first unrecovered call. */
static void room_r608_task(void *, int32_t);
static int room_r608_bridge(gh_game_services *s, uint32_t *pc)
{
  gh_om_object *lever = NULL, *bridge = NULL, *chair = NULL;
  if (room_r206_find(s, "Lever", 0x34f, &lever, pc))
    return 1;
  w32(s->r608_work.pointer, lever ? lever->handle : 0);
  if (!lever)
    return 0;
  if (!s->r608_bridge_cursor) {
    float angle;
    uint32_t bits = 0xbf9c61aa;
    memcpy(&angle, &bits, 4);
    if (gh_om34f_set_angles_001a4fe0(lever, angle, 0, pc) || gh_om34f_set_event_mode_001a4f20(lever, 0, pc))
      return 1;
    w32(s->r608_work.pointer, lever->handle);
    s->r608_bridge_cursor = 1;
  }
  if (room_r206_find(s, "bridge", 0x422, &bridge, pc))
    return 1;
  w32((uint8_t *)s->r608_work.pointer + 4, bridge ? bridge->handle : 0);
  if (!bridge)
    return 0;
  if (room_r206_find(s, "isu001", 0x304, &chair, pc))
    return 1;
  if (!chair)
    return 0;
  w32(chair->view.bytes + 0x5b8, u32(chair->view.bytes + 0x5b8) | 2);
  const int open = (u32(s->room_state.active + 4) & 0x40000000u) != 0;
  if (s->r608_bridge_cursor == 1) {
    if (open) {
      if (gh_om34f_set_lock_001a4f28(lever, 1, pc) || gh_om34f_open_fix_001a4e00(lever, pc))
        return 1;
    } else if (gh_om34f_close_fix_001a4e88(lever, pc))
      return 1;
    s->r608_bridge_cursor = 2;
  }
  if (s->r608_bridge_cursor == 2) {
    if (gh_ol22_set_fix(bridge, open, pc))
      return 1;
    s->r608_bridge_cursor = 3;
  }
  static const char *names[] = {"STOP_001", "Bridge_W", "Bridge_F"};
  while (s->r608_bridge_cursor < 6) {
    const unsigned i = s->r608_bridge_cursor - 3;
    uint32_t changed;
    if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, names[i],
                                                 i ? open : !open, &changed)) {
      *pc = 0x1332d0;
      return 1;
    }
    s->r608_bridge_cursor++;
  }
  if (s->r608_bridge_cursor == 6) {
    if (!open) {
      if (room_schedule_minus_one(s, room_r608_task, pc))
        return 1;
      s->r608_bridge_pending = 1;
    } else {
      gh_game_title_player *actor = NULL;
      uint32_t handle = 0;
      if (gh_enemy_manager_get_00290868(s->b.init, 0, &actor) || !actor ||
          gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
          !gh_enemy_ems_cem00_take_model(s->enemies, &actor->view)) {
        *pc = 0x2761b0;
        return 1;
      }
      w32(actor->view.bytes + 0x2f4, 0x00046800);
    }
    s->r608_bridge_cursor = 7;
  }
  if (s->r608_bridge_cursor == 7 && open) {
    if (room_script_release_stamp(s, 1, pc))
      return 1;
    s->r608_bridge_cursor = 8;
  }
  return 0;
}
static void room_r608_checkpoint(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r608_frontier;
  if (arg != -1 || !s->r608_work.pointer) {
    *pc = 0x440;
    return;
  }
  static const uint32_t bits[] = {0x80000000u, 0x40000000u};
  static const uint8_t areas[] = {11, 14};
  for (unsigned i = 0; i < 2; i++)
    if (!(u32(s->room_state.active + 4) & bits[i])) {
      if (room_script_wait_area(s, areas[i], pc))
        return;
      w32(s->room_state.active + 4, u32(s->room_state.active + 4) | bits[i]);
      if (room_r100_checkpoint(s, pc))
        return;
    }
  (void)room_set_area_enabled(s, 14, 0, pc);
}
static int room_r802_active(gh_game_services *, uint8_t, int *, uint32_t *);
/* R608 REL 0290. Until the checkpoint at AT14, the bridge group
 * cannot be targeted. Once 2..4 fall, order 5 to its own position. */
static void room_r608_enemies(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r608_frontier;
  if (arg != -1 || !s->r608_work.pointer) {
    *pc = 0x290;
    return;
  }
  for (;;) {
    uint8_t alive = 0;
    for (uint8_t stamp = 2; stamp <= 5; stamp++) {
      int dead;
      if (room_enemy_stamp_dead(s, stamp, &dead, pc))
        return;
      if (!dead)
        alive |= (uint8_t)(1u << stamp);
    }
    if (!alive)
      return;
    const int hold = !(u32(s->room_state.active + 4) & 0x40000000u);
    for (uint8_t stamp = 2; stamp <= 5; stamp++) {
      if (hold && room_stamp_muteki(s, stamp, 0x40000000u, pc))
        return;
      if (gh_enemy_ems_set_stamp_lock_off_00295c10(s->b.init, stamp, hold, pc)) {
        if (!*pc)
          *pc = 0x295c10;
        return;
      }
    }
    int active;
    if (room_r802_active(s, 5, &active, pc))
      return;
    if (!active && alive == (1u << 5) && room_r500_goto_self(s, 5, pc))
      return;
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
/* Shared original12BF50 eligibility, also used by R600's action task. */
static int room_player_attack_action_enabled(gh_game_services *s, int *out, uint32_t *pc)
{
  const gh_title_player_view *v = &s->title_player.view;
  if (!v->bytes || v->size < 0x15f8 || u32(v->bytes + 0x214) != v->original_vtable214 || !s->b.init) {
    *pc = 0x12bf50;
    return 1;
  }
  int16_t hp;
  memcpy(&hp, v->bytes + 0x54a, 2);
  *out = !u32(v->bytes + 0x6a0) && hp > 0 && !(u32(v->bytes + 0x15f4) & 0x400000u) &&
         !s->b.init->enemies[0x53c] && (v->bytes[0x15f5] & 1);
  return 0;
}
static float room_r608_float_number(const uint8_t *p)
{
  float f;
  memcpy(&f, p, 4);
  return f;
}
static int room_r608_float_prepare_body(gh_game_services *s, uint32_t *pc)
{
  static const char *names[] = {"Float01", "Float02", "Float03"};
  uint8_t *work = s->r608_work.pointer;
  while (s->r608_float_cursor < 3) {
    const unsigned i = s->r608_float_cursor;
    gh_om_object *o = NULL;
    if (room_r206_find(s, names[i], 0x421, &o, pc))
      return 1;
    if (s->r608_float_phase && (!o || o->handle != u32(work + 8 + 4 * i))) {
      *pc = 0x14fd98;
      return 1;
    }
    w32(work + 8 + 4 * i, o ? o->handle : 0);
    if (!o) {
      s->r608_float_cursor++;
      s->r608_float_phase = 0;
      continue;
    }
    if (!o->initialization || gh_ol21_registered_owner(&o->initialization->model, NULL) != o) {
      *pc = 0x14fd98;
      return 1;
    }
    if (!s->r608_float_phase) {
      gh_at_native_unit area, a, b;
      if (gh_scene_at_find_id_002c3118(&s->scene_at, 8 + i, &area) || !area.bytes || area.size != 0x9c ||
          u32(area.bytes + 0x48) || gh_scene_at_find_id_002c3118(&s->scene_at, 2 + 2 * i, &a) || !a.bytes ||
          gh_scene_at_find_id_002c3118(&s->scene_at, 3 + 2 * i, &b) || !b.bytes) {
        *pc = 0x2c3118;
        return 1;
      }
      /* Original one shared four-vertex offset table, overwritten for each OM. */
      for (unsigned j = 0; j < 4; j++)
        for (unsigned k = 0; k < 2; k++) {
          volatile float offset = room_r608_float_number(area.bytes + 0x14 + 8 * j + 4 * k) -
                                  room_r608_float_number(o->view.alias_f0 + 8 * k);
          memcpy(work + 0x14 + 8 * j + 4 * k, (const void *)&offset, 4);
        }
      memset(s->r608_float_start, 0, 12);
      memset(s->r608_float_end, 0, 12);
      if (gh_scene_at_center_002c0e78(a, s->r608_float_start) ||
          gh_scene_at_center_002c0e78(b, s->r608_float_end)) {
        *pc = 0x2c0e78;
        return 1;
      }
      s->r608_float_phase = 1;
    }
    if (s->r608_float_phase == 1) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&s->b.init->random, &draw)) {
        *pc = 0x31d020;
        return 1;
      }
      const uint32_t bits = gh_frame_jitter_bits_0031d020_word(draw);
      float jitter;
      memcpy(&jitter, &bits, 4);
      volatile float value = jitter * 30.0f;
      value = value + 240.0f;
      s->r608_float_duration = value;
      s->r608_float_phase = 2;
    }
    if (gh_ol21_init_move_0017db60(o, s->r608_float_start, s->r608_float_end, s->r608_float_duration,
                                   s->b.frame_random, pc))
      return 1;
    s->r608_float_cursor++;
    s->r608_float_phase = 0;
  }
  return 0;
}
static int room_r608_float_prepare(gh_game_services *s, uint32_t *pc)
{
  fenv_t env;
  if (feholdexcept(&env)) {
    *pc = 0xc94;
    return 1;
  }
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&env);
    *pc = 0xc94;
    return 1;
  }
  const int result = room_r608_float_prepare_body(s, pc);
  if (fesetenv(&env)) {
    *pc = 0xc94;
    return 1;
  }
  return result;
}
static int room_r608_float_follow(gh_game_services *s, uint32_t *pc)
{
  static const char *names[] = {"Float01", "Float02", "Float03"};
  const uint8_t *work = s->r608_work.pointer;
  fenv_t env;
  if (feholdexcept(&env)) {
    *pc = 0xe48;
    return 1;
  }
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&env);
    *pc = 0xe48;
    return 1;
  }
  int result = 0;
  for (unsigned i = 0; i < 3; i++)
    if (u32(work + 8 + 4 * i)) {
      gh_om_object *o = NULL;
      gh_at_native_unit area;
      if (room_r206_find(s, names[i], 0x421, &o, pc) || !o || o->handle != u32(work + 8 + 4 * i) ||
          !o->initialization || gh_ol21_registered_owner(&o->initialization->model, NULL) != o) {
        *pc = 0x14fd98;
        result = 1;
        break;
      }
      if (gh_scene_at_find_id_002c3118(&s->scene_at, 8 + i, &area) || !area.bytes || area.size != 0x9c ||
          u32(area.bytes + 0x48)) {
        *pc = 0x2c3118;
        result = 1;
        break;
      }
      for (unsigned j = 0; j < 4; j++)
        for (unsigned k = 0; k < 2; k++) {
          volatile float value = room_r608_float_number(o->view.alias_f0 + 8 * k) +
                                 room_r608_float_number(work + 0x14 + 8 * j + 4 * k);
          memcpy(area.bytes + 0x14 + 8 * j + 4 * k, (const void *)&value, 4);
        }
    }
  if (fesetenv(&env)) {
    *pc = 0xe48;
    return 1;
  }
  return result;
}
static void room_r608_float_areas(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r608_frontier;
  if (arg != -1 || !s->r608_work.pointer) {
    *pc = 0xe48;
    return;
  }
  for (;;) {
    uint32_t follow_pc = 0;
    if (room_r608_float_follow(s, &follow_pc)) {
      *pc = follow_pc;
      return;
    }
    int enable;
    if (room_player_attack_action_enabled(s, &enable, pc))
      return;
    for (unsigned id = 8; id < 14; id++)
      if (room_set_area_enabled(s, (uint8_t)id, enable, pc))
        return;
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
/* REL1270 runs only on first entry. It observes cOm5a::isOpen
 * (1ADA78) every frame and looks the door up again before setting bit1. */
static void room_r608_wait_door(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r608_frontier;
  if (arg != -1 || !s->r608_work.pointer) {
    *pc = 0x1270;
    return;
  }
  for (;;) {
    gh_om_object *door = NULL;
    if (room_r206_find(s, "door", 0x35a, &door, pc))
      return;
    const gh_om35a_state *state = door ? (const gh_om35a_state *)door->initialization : NULL;
    if (!state || state->stage != 5 || state->common.object != door || !door->view.bytes ||
        door->view.size <= 0x60d) {
      *pc = 0x1ada78;
      return;
    }
    if (door->view.bytes[0x60d])
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_om_object *door = NULL;
  if (room_r206_find(s, "door", 0x35a, &door, pc))
    return;
  if (!door || !door->view.bytes || door->view.size < 0x254) {
    *pc = 0x13c8;
    return;
  }
  w32(door->view.bytes + 0x250, u32(door->view.bytes + 0x250) | 2u);
}
static int room_stamp_pose(gh_game_services *, uint8_t, float[3], float *, uint32_t *);
/* The soft-event endpoints use opposite stamp orders, and both put
 * their two enemies back in motion before the camera starts. */
static int room_r608_begin_camera(gh_game_services *s, int second, gh_room_camera_start *camera,
                                  uint32_t *pc)
{
  gh_soft_event_start start = {0};
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_r100_start_soft(s, &start, 0, pc))
    return 1;
  for (uint8_t i = 0; i < 2; i++)
    if (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, i ^ second, 0, pc))
      return 1;
  return room_r100_program_se(s, second ? 0x34 : 0x32, pc) ||
         room_r100_set_camera(s, camera, second ? "A00" : "A01", pc);
}
static void room_r608_bridge_sequence(gh_game_services *s)
{
  uint32_t *pc = &s->r608_frontier;
  gh_room_camera_start first = {0}, second = {0};
  gh_soft_event_end end = {0};
  if (room_script_wait_area(s, 15, pc) || room_r608_begin_camera(s, 0, &first, pc) ||
      room_script_wait_camera(s, pc) || room_r100_end_live_soft(s, &end, pc))
    return;
  for (;;) {
    /* 2C2F20 tests the enemy's live position, independent of the
    * player's area flags. Region 1 is not attached to an actor. */
    float point[3];
    int inside = 0;
    gh_at_native_unit u;
    if (room_stamp_pose(s, 1, point, NULL, pc))
      return;
    if (gh_scene_at_find_id_002c3118(&s->scene_at, 1, &u)) {
      *pc = 0x2c3118;
      return;
    }
    if (u.bytes) {
      if (u.size < 0x4c || u32(u.bytes + 0x48)) {
        *pc = 0x2c1d68;
        return;
      }
      if (gh_scene_at_region_contains_001f83e8(u.bytes + 4, point, &inside)) {
        *pc = 0x1f83e8;
        return;
      }
    }
    if (inside)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_script_sleep(s, 30, pc) || room_r608_begin_camera(s, 1, &second, pc))
    return;
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 1, &actor) || !actor) {
    *pc = 0x290868;
    return;
  }
  /* REL9C4 calls the specialized cEm30::setEvent on stamp 1. */
  *pc = 0x9c4;
}
static void room_r608_task(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (arg == -1 && s->r608_bridge_pending) {
    room_r608_bridge_sequence(s);
    return;
  }
  s->r608_frontier = arg == 0x1408 ? 0x142c : arg == 0x1450 ? 0x1474 : (uint32_t)arg;
}
gh_scene_at_status gh_game_services_r608_area_dispatch(void *context, uint32_t entry,
                                                       gh_at_native_unit area, uint8_t trigger,
                                                       int *returned, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !returned)
    return GH_AT_ARGUMENT;
  *pc = 0x2c2138;
  if (entry != 0x2c2138 || !s->b.work || s->b.work->room != 0x608 || s->r608_stage != 12 ||
      !s->r608_work.pointer || !area.bytes || !(trigger & 1))
    return GH_AT_UNSUPPORTED;
  for (unsigned id = 8; id <= 17; id++) {
    if (id == 14 || id == 15)
      continue;
    gh_at_native_unit u;
    if (gh_scene_at_find_id_002c3118(&s->scene_at, id, &u))
      return GH_AT_UNSUPPORTED;
    if (!u.bytes || u.bytes != area.bytes)
      continue;
    const uint32_t rel = id < 14 ? 0xfb0 : id == 16 ? 0x1408 : 0x1450;
    const uint8_t *p = u.bytes;
    if (u.handle != area.handle || u.size != area.size || u.size != 0x9c || !(p[0x34] & 1) || p[0x35] ||
        p[0x36] != id || p[0x37] || p[0x39] != 4 || p[0x3b] != 8 || u32(p + 0x3c) != rel || p[0x44] != 0xff)
      return GH_AT_UNSUPPORTED;
    const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
    int32_t slot;
    if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r608_task, s, (int32_t)rel, &slot,
                                  pc))
      return GH_AT_UNSUPPORTED;
    if (slot >= 0)
      w32(scene.bytes + 0x58 + (size_t)slot * 8, trigger);
    *returned = 1;
    *pc = 0;
    return GH_AT_OK;
  }
  return GH_AT_UNSUPPORTED;
}
static gh_scene_status room_r608_exit(void *context, uint32_t *pc)
{
  const gh_game_services *s = context;
  if (!s || !pc || s->module.room != 0x608 || s->module.end_offset != 0x288)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  return GH_SCENE_OK;
}
static gh_scene_status room_r608_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->b.work || s->b.work->room != 0x608 || !s->module.bound || s->module.room != 0x608 ||
      s->module.init_offset != 0x1a0 || !s->b.assets || !s->b.assets->heap || !s->b.init ||
      !s->room_state.active || s->room_state.size < 8)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r608_work.pointer) {
    if (gh_heap_allocate(s->b.assets->heap, 0x34, 16, &s->r608_work)) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    s->r608_stage = 1;
  }
  if (s->r608_stage == 1) {
    gh_object_view view = {0};
    gh_object_status e = gh_game_objects_load_wait_001fe8a0(&s->r608_load, s->objects, 0x3af,
                                                            &s->object_resources, 1, &view, pc);
    if (e)
      return GH_SCENE_CALLEE;
    s->r608_stage = 2;
  }
  if (s->r608_stage == 2) {
    if (room_schedule_minus_one(s, room_r608_checkpoint, pc))
      return GH_SCENE_CALLEE;
    s->r608_stage = 3;
  }
  if (s->r608_stage == 3) {
    if (room_r608_bridge(s, pc)) {
      s->frontier_module_code = *pc < 0x100000 ? 60 : 0;
      return GH_SCENE_UNSUPPORTED;
    }
    s->r608_stage = 4;
  }
  if (s->r608_stage == 4) {
    if (u32(s->room_state.active + 4) & 0x80000000u) {
      gh_om_object *door = NULL;
      if (room_r206_find(s, "door", 0x35a, &door, pc))
        return GH_SCENE_CALLEE;
      if (door) {
        if (gh_om35a_set_fix((gh_om35a_state *)door->initialization, 1)) {
          *pc = 0x1ad918;
          return GH_SCENE_CALLEE;
        }
        w32(door->view.bytes + 0x250, u32(door->view.bytes + 0x250) | 2);
      }
    } else if (room_schedule_minus_one(s, room_r608_wait_door, pc))
      return GH_SCENE_CALLEE;
    s->r608_stage = 5;
  }
  if (s->r608_stage == 5) {
    if (room_r608_float_prepare(s, pc)) {
      s->frontier_module_code = *pc < 0x100000 ? 60 : 0;
      return GH_SCENE_CALLEE;
    }
    s->r608_stage = 6;
  }
  while (s->r608_stage < 12) {
    const unsigned phase = s->r608_stage;
    if (phase == 6) {
      static const room_area_callback rows[] = {{8, 0xfb0, 0},  {9, 0xfb0, 1},  {10, 0xfb0, 2},
                                                {11, 0xfb0, 3}, {12, 0xfb0, 4}, {13, 0xfb0, 5}};
      uint8_t cursor = (uint8_t)(s->r608_area_cursor + 1);
      gh_scene_status e = bind_room_area_callbacks(s, rows, 6, &cursor, pc);
      s->r608_area_cursor = (uint8_t)(cursor - 1);
      if (e)
        return e;
    } else if (phase == 7) {
      if (room_schedule_minus_one(s, room_r608_float_areas, pc))
        return GH_SCENE_CALLEE;
    } else if (phase == 8) {
      if (room_schedule_minus_one(s, room_r608_enemies, pc))
        return GH_SCENE_CALLEE;
    } else if (phase == 9 || phase == 10) {
      const room_area_callback row = {phase == 9 ? 16 : 17, phase == 9 ? 0x1408 : 0x1450, 0};
      uint8_t cursor = 1;
      gh_scene_status e = bind_room_area_callbacks(s, &row, 1, &cursor, pc);
      if (e)
        return e;
    } else {
      s->scenario_exit = (gh_scene_hook){GH_SCENE_HOOK_NATIVE, room_r608_exit, s};
      w32(s->scenario_scalar + 0xec, 0x288);
      w32(s->scenario_scalar + 0xf0, 0);
    }
    s->r608_stage++;
  }
  return GH_SCENE_OK;
}
static gh_scene_status room_r608_move(void *context, uint32_t *pc)
{
  const gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x608 || s->module.move_offset != 0x280 ||
      s->r608_stage != 12 || !s->r608_work.pointer)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  return GH_SCENE_OK;
}
