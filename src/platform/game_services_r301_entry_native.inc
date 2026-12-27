#include "game_services_r301_camera_native.inc"
#include "game_services_r301_treasure_native.inc"
static float room_r301_float(uint32_t bits)
{
  float f;
  memcpy(&f, &bits, 4);
  return f;
}
static int room_r301_area(gh_game_services *s, unsigned id, int enable, int *inside, uint32_t *pc)
{
  gh_at_native_unit unit;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) || (unit.bytes && unit.size < 0x54)) {
    *pc = 0x2c3118;
    return 1;
  }
  if (inside)
    *inside = unit.bytes && (u32(unit.bytes + 0x50) & 0x80000000u);
  if (enable >= 0 && unit.bytes) {
    int applied;
    if (gh_scene_at_set_enabled(&s->scene_at, unit, enable, &applied)) {
      *pc = enable ? 0x2c0e20 : 0x2c0e60;
      return 1;
    }
  }
  return 0;
}
static void room_r301_counter(void *context, int32_t argument)
{
  gh_game_services *s = context;
  if (argument || !s->r301_cannon.constructed) {
    s->r301_task_frontier = 0x720;
    return;
  }
  room_count_defeated_opponents(s, &s->r301_cannon.total, &s->r301_task_frontier);
}
static int room_r301_constructor_2538(gh_game_services *s, uint32_t *pc)
{
  if (!s->r301_cannon_work.pointer) {
    *pc = 0x2538;
    return 1;
  }
  /* Five cR301CannonBall refs, four search slots, two timers and flags.
  * 4148 -> 2A9DC0/2A9DF8 + six 2D5D60 CustomIDWork constructors.
  * None allocates an ID run, loads an IDD or consumes MT at construction. */
  memset(&s->r301_cannon, 0, sizeof(s->r301_cannon));
  gh_id_base_clear_002a9df8(&s->r301_cannon.id);
  memset(&s->r301_game, 0, sizeof(s->r301_game));
  s->r301_game.sound_ball_index = UINT_MAX;
  for (unsigned i = 0; i < 5; i++)
    s->r301_cannon.round_ball[i] = UINT_MAX;
  s->r301_cannon.constructed = 1;
  s->r301_cannon.area_cursor = 1;
  return 0;
}
static int room_r301_initialize_26a8(gh_game_services *s, uint32_t *pc)
{
  static const char *names[] = {"ca_up", "ca_down", "ca_right", "ca_left"};
  if (!s->r301_cannon.constructed) {
    *pc = 0x26a8;
    return 1;
  }
  while (s->r301_cannon.init_cursor < 4) {
    unsigned i = s->r301_cannon.init_cursor;
    uint64_t key = 0;
    for (unsigned n = 0; n < 8 && names[i][n]; n++)
      key |= (uint64_t)(uint8_t)names[i][n] << (8 * n);
    if (gh_scene_search_scroll_002c5420(&s->pools, &s->meshes, key, &s->r301_cannon.scroll[i])) {
      *pc = 0x2db1d0;
      return 1;
    }
    ++s->r301_cannon.init_cursor;
  }
  if (s->r301_cannon.init_cursor == 4) {
    gh_r100_om_view mast = {0};
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, "mast", &mast, pc))
      return 1;
    if (mast.identity) {
      const gh_om_object *o = room_registered_om(s, &mast);
      if (!o || o->source.type != 0x416) {
        *pc = 0x14fd98;
        return 1;
      }
      s->r301_cannon.mast = o->handle;
    }
    s->r301_cannon.mode = s->r301_cannon.timer = s->r301_cannon.flags = 0;
    ++s->r301_cannon.init_cursor;
  }
  if (s->r301_cannon.init_cursor == 5) {
    uint32_t changed;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 1, pc) ||
        gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 2, 0, pc))
      return 1;
    if (gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 1, 1,
                                                       &changed) ||
        gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 2, 1,
                                                       &changed)) {
      *pc = 0x133330;
      return 1;
    }
    static const uint32_t y[] = {0x3e23d70b, 0x3e3851ec, 0x3e2aaaab, 0x3e2aaaab};
    static const uint32_t z[] = {0x3e888889, 0x3e8da741, 0x3e8da741, 0x3e8da741};
    for (unsigned i = 0; i < 4; i++) {
      s->r301_cannon.vector[i][0] = 0;
      s->r301_cannon.vector[i][1] = room_r301_float(y[i]);
      s->r301_cannon.vector[i][2] = room_r301_float(z[i]);
      s->r301_cannon.vector[i][3] = 1;
    }
    s->r301_cannon.flags &= ~0x40u;
    s->r301_cannon.angular_speed = room_r301_float(0xbb6bedfb);
    ++s->r301_cannon.init_cursor;
  }
  return 0;
}
/* REL1820/1AC8. The real four placed OL00A Door2s are independent of mast. */
static void room_r301_delayed_door_sound(void *, int32_t);
static int room_r301_doors(gh_game_services *s, unsigned pair, int open, int animated, uint32_t *pc)
{
  static const char *names[2][2] = {{"doorA", "doorB"}, {"doorC", "doorD"}};
  gh_om_object *o[2] = {0};
  if (pair > 1) {
    *pc = 0x1820;
    return 1;
  }
  for (unsigned i = 0; i < 2; i++)
    if (room_r206_find(s, names[pair][i], 0x40a, o + i, pc))
      return 1;
  if (!o[0] || !o[1])
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    gh_scene_placement_status status = animated ? (open ? gh_om_door2_set_open_001bdbf8(o[i], pc)
                                                        : gh_om_door2_set_close_001bdc20(o[i], pc))
                                                : (open ? gh_om_door2_set_open_fix_001bdc48(o[i], pc)
                                                        : gh_om_door2_set_close_fix_001bdce8(o[i], pc));
    if (status)
      return 1;
  }
  if (animated) {
    gh_actor_model *m = NULL;
    uint32_t handle = 0;
    if (gh_om_factory_model_at(&s->om_factory, o[0]->handle, &m) || !m) {
      *pc = 0x14fd98;
      return 1;
    }
    const gh_motion_sound_request q = {
        .model = m, .actor = &o[0]->view, .bank = 2, .program = open ? 0x84 : 0x82};
    if (gh_actor_attached_sound_motion(&s->enemy_sound, &q, &handle, pc))
      return 1;
    /* The original close schedules a delayed third cue (1A08/1CB0).
   * Do not silently acknowledge that still-unrestored callee. */
    if (!open && room_r206_schedule(s, room_r301_delayed_door_sound, (int32_t)pair, pc))
      return 1;
  }
  return 0;
}
static void room_r301_story(void *, int32_t);
static int room_r301_spawn(gh_game_services *s, uint8_t stamp, unsigned item, uint32_t *pc)
{
  gh_enemy_ems_set_call call = {0};
  gh_game_title_player *actor = NULL;
  if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamp, &actor, pc))
    return 1;
  if (actor) {
    if (actor->view.size < 0x564) {
      *pc = 0x2953e8;
      return 1;
    }
    w32(actor->view.bytes + 0x560, item);
  }
  if (gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamp, pc))
    return 1;
  ++s->r301_cannon.total;
  return 0;
}
#include "game_services_r301_exit_native.inc"
#include "game_services_r301_battle_tasks_native.inc"
static void room_r301_story(void *context, int32_t entry)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r301_task_frontier;
  if (!s->r301_cannon.constructed) {
    *pc = (uint32_t)entry;
    return;
  }
  if (entry == 0xdb0 || entry == 0xc70 || entry == 0x1018) {
    room_r301_battle_story(s, entry);
    return;
  }
  if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
    return;
  if (entry == 0x11c8 || entry == 0x1e90 || entry == 0x10d0) {
    room_r301_exit_story(s, entry);
    return;
  }
  if (entry == 0x7d0) {
    if (u32(s->room_state.active + 4) & 0x04000000u)
      return;
    for (;;) {
      int inside;
      if (room_r301_area(s, 5, -1, &inside, pc))
        return;
      if (inside)
        break;
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    }
    if (room_wait_event_start_interval(s, 3, pc) || room_play_event_wait(s, 0x3b, pc))
      return;
    w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x04000000u);
    if (room_r100_checkpoint(s, pc) || room_r206_schedule(s, room_r301_story, 0x908, pc))
      return;
    return;
  }
  if (entry == 0x908) {
    s->b.sound_control->bgm_state_13c = 1;
    for (uint8_t stamp = 0; stamp < 5; stamp++)
      if (room_r301_spawn(s, stamp, stamp ? 0x3c1 : 0x3d0, pc))
        return;
    if (room_r301_doors(s, 0, 0, 0, pc))
      return;
    for (;;) {
      unsigned dead_count = 0;
      for (uint8_t stamp = 0; stamp < 5; stamp++) {
        int dead;
        if (room_enemy_stamp_dead(s, stamp, &dead, pc))
          return;
        if (dead != 1)
          break;
        ++dead_count;
      }
      if (dead_count == 5)
        break;
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 30) != GH_THREAD_OK)
      return;
    if (room_wait_event_start_interval(s, 3, pc) || room_play_event_wait(s, 0x3c, pc))
      return;
    s->b.sound_control->bgm_state_13c = 0;
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 3, 1, pc) ||
        room_r206_schedule(s, room_r301_story, 0x1e90, pc) || room_r301_doors(s, 1, 1, 1, pc))
      return;
    w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x80000000u);
    const uint32_t pos[] = {0x40666666, 0x413ab852, 0x42c8999a}, rot[] = {0, 0xc046d3f2, 0};
    if (room_checkpoint_pose(s, pos, rot, pc))
      return;
    /* B C28 calls DB0 directly in this same native task. */
    room_r301_battle_story(s, 0xdb0);
    return;
  }
  /* Preserve the actual unimplemented task entry, never discard the task
  * or manufacture its room flags/defeats. */
  *pc = (uint32_t)entry;
}
static int room_r301_branch_init(gh_game_services *s, uint32_t *pc)
{
  const uint32_t f = u32(s->room_state.active + 4);
  const unsigned branch = !(f & 0x04000000u)   ? 0u
                          : !(f & 0x80000000u) ? 1u
                          : !(f & 0x10000000u) ? 2u
                          : !(f & 0x08000000u) ? 3u
                                               : 4u;
  const int progressed = branch >= 2, combat = branch >= 3, won = branch == 4, last = branch >= 3;
  if (!s->r301_cannon.branch_cursor) {
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 3, progressed, pc))
      return 1;
    if (last) {
      uint32_t changed;
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 0, pc) ||
          gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 2, 1, pc))
        return 1;
      if (gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 1, 0,
                                                         &changed) ||
          gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 2, 1,
                                                         &changed)) {
        *pc = 0x133330;
        return 1;
      }
    }
    if (room_r301_doors(s, 0, !(f & 0x04000000u), 0, pc) ||
        room_r301_doors(s, 1, progressed && !combat, 0, pc))
      return 1;
    s->r301_cannon.branch_cursor = 1;
  }
  if (s->r301_cannon.branch_cursor == 1) {
    int32_t task = !(f & 0x04000000u) ? 0x7d0
                   : !progressed      ? 0x908
                   : !combat          ? 0xdb0
                   : !won             ? 0xc70
                                      : 0x11c8;
    if (room_r206_schedule(s, room_r301_story, task, pc))
      return 1;
    s->r301_cannon.branch_cursor = 2;
  }
  if (s->r301_cannon.branch_cursor == 2) {
    if (room_r301_area(s, 4, !last, NULL, pc))
      return 1;
    if (progressed && !combat && room_r206_schedule(s, room_r301_story, 0x1e90, pc))
      return 1;
    s->r301_cannon.branch_cursor = 3;
  }
  if (s->r301_cannon.branch_cursor == 3 && last) {
    /* REL1F58 only marks real placed OL416s; it does not fake broken masts. */
    for (size_t i = 0; i < s->om_factory.count; i++) {
      gh_om_object *o = &s->om_factory.objects[i];
      if (o->registered && o->source.type == 0x416) {
        if (!o->view.bytes || o->view.size < 0x2f5) {
          *pc = 0x1f58;
          return 1;
        }
        o->view.bytes[0x2f4] = 2;
      }
    }
  }
  s->r301_cannon.branch_cursor = 4;
  return 0;
}
static gh_scene_status room_r301_init(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x301 || s->module.init_offset != 0x1a0 ||
      s->module.vector_constructors != 2 || !s->b.work || s->b.work->room != 0x301 || !s->b.assets ||
      !s->room_state.active || s->room_state.size < 0x1614)
    return GH_SCENE_ARGUMENT;
  *pc = 0;
  if (!s->r301_init_stage) {
    gh_object_status status = gh_game_objects_load_wait_001fe8a0(
        &s->r301_ball_load, s->objects, 0x3b2, &s->object_resources, 1, &s->r301_ball_resource, pc);
    if (status)
      return status == GH_OBJECT_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_CALLEE;
    if (!s->r301_ball_resource.bytes || s->r301_ball_resource.kind != 0x3b2 ||
        !s->r301_ball_resource.file_extent_known ||
        s->r301_ball_resource.file_extent > s->r301_ball_resource.size) {
      *pc = 0x1fe8a0;
      return GH_SCENE_UNSUPPORTED;
    }
    s->r301_init_stage = 1;
  }
  if (s->r301_init_stage == 1) {
    if (gh_heap_allocate(s->b.assets->heap, 0x470, 16, &s->r301_cannon_work) != GH_MEM_OK) {
      *pc = 0x30f550;
      return GH_SCENE_CALLEE;
    }
    s->r301_init_stage = 2;
  }
  if (s->r301_init_stage == 2) {
    if (room_r301_constructor_2538(s, pc))
      return GH_SCENE_CALLEE;
    s->r301_init_stage = 3;
  }
  if (s->r301_init_stage == 3) {
    gh_at_native_unit jump;
    int applied;
    if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &jump) || !jump.bytes ||
        gh_scene_at_set_enabled(&s->scene_at, jump, 0, &applied) || !applied) {
      *pc = 0x2c2ae0;
      return GH_SCENE_CALLEE;
    }
    s->r301_init_stage = 4;
  }
  if (s->r301_init_stage == 4) {
    if (room_stage2_schedule(s, room_r301_counter, pc))
      return GH_SCENE_CALLEE;
    s->r301_init_stage = 5;
  }
  if (s->r301_init_stage == 5) {
    if (room_r301_initialize_26a8(s, pc))
      return GH_SCENE_CALLEE;
    s->r301_init_stage = 6;
  }
  if (s->r301_init_stage == 6) {
    if (room_r301_branch_init(s, pc))
      return GH_SCENE_CALLEE;
    s->r301_init_stage = 7;
  }
  if (s->r301_init_stage == 7) {
    if (room_r301_treasure_1418(s, pc))
      return GH_SCENE_CALLEE;
    s->r301_init_stage = 8;
  }
  if (s->r301_init_stage == 8) {
    gh_om_object *lever = NULL;
    if (room_r206_find(s, "lever1", 0x34f, &lever, pc))
      return GH_SCENE_CALLEE;
    if (lever) {
      if (gh_om34f_set_angles_001a4fe0(lever, room_r301_float(0x3e32b8c2), room_r301_float(0xbfc90fdb), pc))
        return GH_SCENE_CALLEE;
      const uint32_t flags = u32(s->room_state.active + 4);
      if (flags & 0x10000000u) {
        if (gh_om34f_set_lock_001a4f28(lever, 0, pc) || gh_om34f_open_fix_001a4e00(lever, pc) ||
            gh_om34f_set_lock_001a4f28(lever, 1, pc))
          return GH_SCENE_CALLEE;
      } else {
        if (gh_om34f_set_lock_001a4f28(lever, 0, pc) || gh_om34f_close_fix_001a4e88(lever, pc))
          return GH_SCENE_CALLEE;
        if (flags & 0x20000000u) {
          if (room_r301_doors(s, 1, 0, 0, pc) || room_r301_area(s, 7, 0, NULL, pc))
            return GH_SCENE_CALLEE;
        }
      }
    }
    s->r301_init_stage = 9;
  }
  if (s->r301_init_stage == 9) {
    static const room_area_callback rows[] = {{9, 0x1fa8, 0}, {10, 0x1fa8, 0}};
    gh_scene_status status = bind_room_area_callbacks(s, rows, 2, &s->r301_cannon.area_cursor, pc);
    if (status)
      return status;
    s->r301_init_stage = 10;
  }
  if (s->r301_init_stage == 10) {
    gh_id_error status =
        gh_game_cockpit_load_middle_boss_0013f330(s->cockpit, s->b.id, s->b.assets->dvd, s->b.assets->heap);
    if (status) {
      *pc = gh_game_cockpit_frontier(s->cockpit);
      if (!*pc)
        *pc = 0x13f330;
      return GH_SCENE_CALLEE;
    }
    s->r301_init_stage = 11;
  }
  if (s->r301_init_stage == 11) {
    uint8_t *work = (uint8_t *)s->b.work;
    w32(work + 0x5ec, u32(work + 0x5ec) & 0x7fffffffu);
    s->r301_init_stage = 12;
  }
  return GH_SCENE_OK;
}
#include "game_services_r301_cannon_start_native.inc"
#include "game_services_r301_ball_sound_native.inc"
#include "game_services_r301_ball_native.inc"
#include "game_services_r301_game_native.inc"
static gh_scene_status room_r301_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !pc || !s->module.bound || s->module.room != 0x301 || s->module.move_offset != 0x640 ||
      !s->b.work || s->b.work->room != 0x301 || s->r301_init_stage != 12 || !s->r301_cannon.constructed)
    return GH_SCENE_ARGUMENT;
  *pc = s->r301_task_frontier;
  if (*pc)
    return GH_SCENE_UNSUPPORTED;
  if (!(u32(s->room_state.active + 4) & 0x40000000u)) {
    gh_om_object *lever = NULL;
    if (room_r206_find(s, "lever1", 0x34f, &lever, pc))
      return GH_SCENE_CALLEE;
    if (lever) {
      int open;
      if (gh_om34f_is_open_001a4f10(lever, &open, pc))
        return GH_SCENE_CALLEE;
      if (open) {
        w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x20000000u);
        if (room_r100_checkpoint(s, pc))
          return GH_SCENE_CALLEE;
        w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x40000000u);
        if (!s->r301_cannon.mode)
          s->r301_cannon.mode = 1;
        if (gh_om34f_set_lock_001a4f28(lever, 1, pc))
          return GH_SCENE_CALLEE;
      }
    }
  }
  /* 2A70 dispatches the mode, then runs the ID while bit 6 is set. */
  switch (s->r301_cannon.mode) {
  case 0:
    break;
  case 1:
    if (room_r301_start_2ae8(s, pc))
      return GH_SCENE_CALLEE;
    break;
  case 2:
    if (room_r301_game_2ec0(s, pc))
      return GH_SCENE_CALLEE;
    break;
  case 3:
    if (room_r301_game_32d8(s, pc))
      return GH_SCENE_CALLEE;
    break;
  case 4:
    if (room_r301_game_3480(s, pc))
      return GH_SCENE_CALLEE;
    break;
  default:
    *pc = 0x2a70;
    return GH_SCENE_UNSUPPORTED;
  }
  if ((s->r301_cannon.flags & 0x40u) &&
      (room_r301_cannon_id_43a8(s, pc) || room_r301_cannon_id_4408(s, pc)))
    return GH_SCENE_CALLEE;
  return GH_SCENE_OK;
}
