/* R201 REL1248/1940/1DE0. Coroutine locals retain original loop counters;
 * RoomSave free words and the real manager remain the only progress owners. */
static int room_r201_sleep(gh_game_services *s, uint32_t *pc)
{
  if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
    *pc = 0x2d5aa0;
    return 1;
  }
  return 0;
}
static int room_r201_center(gh_game_services *s, uint8_t id, float out[3], uint32_t *pc)
{
  gh_at_native_unit unit;
  if (gh_scene_at_find_id_002c3118(&s->scene_at, id, &unit) || gh_scene_at_center_002c0e78(unit, out)) {
    *pc = 0x2c0e78;
    return 1;
  }
  return 0;
}
static int room_r201_dead(gh_game_services *s, uint8_t stamp, int *dead, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
    *pc = 0x295978;
    return 1;
  }
  *dead = 1;
  if (actor && gh_r100_enemy_dead_0028fb38(&s->room_state, actor, dead)) {
    *pc = 0x28fb38;
    return 1;
  }
  return 0;
}
static int room_r201_set(gh_game_services *s, uint8_t stamp, uint32_t *pc)
{
  gh_enemy_ems_set_call call = {0};
  gh_game_title_player *actor = NULL;
  return gh_enemy_ems_set_002952d0(s->enemies, &call, stamp, &actor, pc) != GH_PLACE_OK;
}
static int room_r201_goto(gh_game_services *s, uint8_t stamp, const float pos[3], unsigned mode,
                          uint32_t *pc)
{
  return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, pos, mode, 0, 0x497423fe,
                                                    pc) != GH_ACTOR_MOTION_OK;
}
static int room_r201_wait_camera(gh_game_services *s, uint32_t *pc)
{
  for (;;) {
    int ended = 0;
    if (room_r100_camera_ended(s, &ended, pc))
      return 1;
    if (ended)
      return 0;
    if (room_r201_sleep(s, pc))
      return 1;
  }
}
static int room_r201_wake_arms(gh_game_services *s, uint32_t *pc)
{
  for (unsigned i = 0; i < 2; i++) {
    gh_om_object *arm = NULL;
    if (room_r201_object(s, 4 + 4 * i, 0x359, &arm, pc))
      return 1;
    if (arm && (u32(arm->view.bytes + 0x2f4) & 0xffffu) == 0x400u) {
      arm->view.bytes[0x2f4] = arm->view.bytes[0x2f7] = 0;
      arm->view.bytes[0x2f5] = 4;
      arm->view.bytes[0x2f6] = 2;
    }
  }
  return 0;
}
static int room_r201_machine_hidden(gh_game_services *s, int hidden, uint32_t *pc)
{
  for (unsigned i = 0; i < 3; i++) {
    gh_om_object *o = NULL;
    if (room_r201_object(s, i ? 4 * i : 12, i ? 0x359 : 0x35c, &o, pc))
      return 1;
    if (!o) {
      *pc = 0x1940;
      return 1;
    }
    const uint32_t old = u32(o->view.bytes + 0x5b8);
    w32(o->view.bytes + 0x5b8, hidden ? old | 0x40u : old & ~0x40u);
  }
  return 0;
}
static int room_r201_checkpoint_battle(gh_game_services *s, uint32_t *pc)
{
  const uint32_t position[] = {0x3f266666, 0, 0x42ac0000}, rotation[] = {0, 0x4046d3f2, 0};
  return room_checkpoint_pose(s, position, rotation, pc);
}
static void room_r201_intro_00001940(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r201_task_frontier;
  float center[3];
  if (argument || s->b.work->room != 0x201 || !s->r201_work.pointer || !s->room_state.active ||
      s->room_state.size < 8) {
    *pc = 0x1940;
    return;
  }
  if (room_r201_center(s, 4, center, pc))
    return;
  if (u32(s->room_state.active + 4) & 0x10000000u) {
    if (room_r201_wake_arms(s, pc) || gh_game_cockpit_show_middle_boss(s->cockpit)) {
      if (!*pc)
        *pc = 0x13f558;
      return;
    }
    if (gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, 6, center, pc) ||
        room_r201_goto(s, 6, center, 6, pc))
      return;
    w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x10000000u);
    (void)room_r201_checkpoint_battle(s, pc);
    return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_r201_machine_hidden(s, 1, pc))
    return;
  gh_soft_event_start first = {0};
  gh_room_camera_start camera1 = {0};
  if (room_r100_start_soft(s, &first, 0, pc))
    return;
  if (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 4, 0, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 5, 0, pc) ||
      room_r201_wake_arms(s, pc) || room_r100_program_se(s, 0x97, pc) ||
      room_r100_set_camera(s, &camera1, "A01", pc) || room_r201_wait_camera(s, pc))
    return;
  gh_soft_event_end end1 = {0};
  if (room_r100_end_live_soft(s, &end1, pc))
    return;
  gh_soft_event_start second = {0};
  gh_room_camera_start camera2 = {0};
  if (room_r100_start_soft(s, &second, 0, pc) || room_r100_set_camera(s, &camera2, "A02", pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 6, 0, pc) ||
      gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, 6, center, pc) ||
      room_r201_goto(s, 6, center, 6, pc) || room_r201_wait_camera(s, pc))
    return;
  gh_soft_event_end end2 = {0};
  if (room_r100_end_live_soft(s, &end2, pc))
    return;
  if (room_r201_machine_hidden(s, 0, pc) ||
      gh_enemy_ems_set_stamp_alpha_00296230(s->enemies, s->b.init, 6, 1, pc))
    return;
  if (!s->title_player.view.alias_f0) {
    *pc = 0x2db6b0;
    return;
  }
  float player[3];
  memcpy(player, s->title_player.view.alias_f0, 12);
  if (room_r201_goto(s, 4, player, 2, pc))
    return;
  memcpy(player, s->title_player.view.alias_f0, 12);
  if (room_r201_goto(s, 5, player, 2, pc))
    return;
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x10000000u);
  if (gh_game_cockpit_show_middle_boss(s->cockpit)) {
    *pc = 0x13f558;
    return;
  }
  (void)room_r201_checkpoint_battle(s, pc);
}
static void room_r201_pair_00001de0(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r201_task_frontier;
  float center[3];
  if (argument || s->b.work->room != 0x201 || !s->r201_work.pointer || !s->room_state.active ||
      s->room_state.size < 0x161c) {
    *pc = 0x1de0;
    return;
  }
  if (room_r201_center(s, 11, center, pc))
    return;
  if (u32(s->room_state.active + 4) & 0x01000000u)
    return;
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  const uint32_t first = u32(s->room_state.active + 0x1614);
  if (first > 4 || (first & 1u)) {
    *pc = 0x1f44;
    return;
  }
  gh_soft_event_start start = {0};
  gh_room_camera_start camera = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r100_set_camera(s, &camera, "A02", pc))
    return;
  for (unsigned i = 0; i < 2; i++) {
    const uint8_t stamp = (uint8_t)(0xc + first + i);
    if (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamp, 0, pc) ||
        room_r201_set(s, stamp, pc) ||
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamp, pc) ||
        room_r201_goto(s, stamp, center, 0, pc))
      return;
  }
  w32(s->room_state.active + 0x1614, first + 2);
  if (room_r201_wait_camera(s, pc))
    return;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  /* Native20B8 has no sleep: a failed post-camera CkGoto would spin forever.
  * Keep that exact frontier rather than inventing an extra simulation tick. */
  int a = 0, b = 0;
  if (gh_enemy_ems_check_stamp_goto_00296018(s->b.init, (uint8_t)(0xc + first), &a) ||
      gh_enemy_ems_check_stamp_goto_00296018(s->b.init, (uint8_t)(0xd + first), &b)) {
    *pc = 0x296018;
    return;
  }
  if (!a && !b) {
    *pc = 0x20b8;
    return;
  }
  if (!s->title_player.view.alias_f0) {
    *pc = 0x2db6b0;
    return;
  }
  float pos[3];
  memcpy(pos, s->title_player.view.alias_f0, 12);
  if (room_r201_goto(s, (uint8_t)(0xc + first), pos, 2, pc))
    return;
  memcpy(pos, s->title_player.view.alias_f0, 12);
  (void)room_r201_goto(s, (uint8_t)(0xd + first), pos, 2, pc);
}
static int room_r201_live_00002620(gh_game_services *s, unsigned *count, uint32_t *pc)
{
  *count = 0;
  for (uint8_t stamp = 4; stamp <= 5; stamp++) {
    int dead;
    if (room_r201_dead(s, stamp, &dead, pc))
      return 1;
    if (!dead)
      ++*count;
  }
  if (*count)
    return 0;
  const uint32_t admitted = u32(s->room_state.active + 0x1614);
  if (admitted > 6) {
    *pc = 0x2708;
    return 1;
  }
  for (uint32_t i = 0; i < admitted; i++) {
    int dead;
    if (room_r201_dead(s, (uint8_t)(0xc + i), &dead, pc))
      return 1;
    if (!dead)
      ++*count;
  }
  return 0;
}
static void room_r201_wave_00001248(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r201_task_frontier;
  if (argument || s->b.work->room != 0x201 || !s->r201_work.pointer || !s->room_state.active ||
      s->room_state.size < 0x161c) {
    *pc = 0x1248;
    return;
  }
  if (room_set_area_enabled(s, 5, 0, pc))
    return;
  const uint32_t flags = u32(s->room_state.active + 4);
  unsigned stage = (flags & 0x04000000u) ? 3 : (flags & 0x10000000u) ? 2 : 0;
  uint32_t solo_timer = 0, pair_timer = 0;
  while (u32(s->r201_work.pointer) == 1 && !(u32(s->room_state.active + 4) & 0x08000000u)) {
    if (!stage) {
      const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
      int32_t slot;
      if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r201_intro_00001940, s, 0, &slot,
                                    pc))
        return;
      stage = 1;
    } else if (stage == 1) {
      if (u32(s->room_state.active + 4) & 0x10000000u)
        stage = 2;
    } else if (stage == 2) {
      int a, b;
      if (room_r201_dead(s, 4, &a, pc) || room_r201_dead(s, 5, &b, pc))
        return;
      if (a || b) {
        w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x04000000u);
        stage = 3;
        solo_timer = 0xa8c;
      }
    } else {
      uint8_t *free = s->room_state.active + 0x1610;
      const uint32_t index = u32(free);
      if (index < 3) {
        const uint32_t bit = UINT32_C(0x80000000) >> index;
        if (!(u32(free + 8) & bit)) {
          const uint32_t before = solo_timer++;
          if (before >= 0x1c3) {
            solo_timer = 0;
            w32(free + 8, u32(free + 8) | bit);
            const uint8_t stamp = (uint8_t)(7 + index);
            if (room_r201_set(s, stamp, pc))
              return;
            if (!s->title_player.view.alias_f0) {
              *pc = 0x2db6b0;
              return;
            }
            float pos[3];
            memcpy(pos, s->title_player.view.alias_f0, 12);
            if (room_r201_goto(s, stamp, pos, 2, pc))
              return;
          }
        } else {
          int dead;
          if (room_r201_dead(s, (uint8_t)(7 + index), &dead, pc))
            return;
          if (dead)
            w32(free, index + 1);
        }
      }
      if (u32(free + 4) < 6) {
        unsigned active;
        if (room_r201_live_00002620(s, &active, pc))
          return;
        if (active < 2) {
          const uint32_t before = pair_timer++;
          if (before >= 0x1c3) {
            pair_timer = 0;
            const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar),
                                                  &s->scenario};
            int32_t slot;
            if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r201_pair_00001de0, s, 0,
                                          &slot, pc))
              return;
          }
        }
      }
    }
    if (room_r201_sleep(s, pc))
      return;
  }
  (void)room_set_area_enabled(s, 11, 0, pc);
}
