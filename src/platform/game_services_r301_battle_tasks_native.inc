/* Original R301 cannon/story handshake, separate from the cannon Move FSM.
 * Native fields flags/mode are the exact counterparts of +9C/+94. */
static gh_door_status room_release_enemies_002908c0(gh_game_services *, int, uint32_t *);
static int room_r301_mark_stamp_dead_2befe8(gh_game_services *s, unsigned stamp, uint32_t *pc)
{
  if (!s->room_state.active || s->room_state.size < 12) {
    *pc = 0x2bef08;
    return 1;
  }
  const unsigned count = s->room_state.active[8];
  if (count > 64 || 12u + 24u * count > s->room_state.size) {
    *pc = 0x2bef08;
    return 1;
  }
  for (unsigned i = 0; i < count; i++) {
    uint8_t *row = s->room_state.active + 12u + 24u * i;
    if (row[0x13] == stamp) {
      row[0x14] = 1;
      break;
    }
  }
  return 0;
}
static void room_r301_battle_story(gh_game_services *s, int32_t entry)
{
  uint32_t *pc = &s->r301_task_frontier;
  if (entry == 0x1018) {
    while (!(s->r301_cannon.flags & 0x10u))
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    gh_soft_event_start soft = {0};
    gh_room_camera_start camera = {0};
    if (room_r100_start_soft(s, &soft, 0, pc) || room_r100_set_camera(s, &camera, "A01", pc))
      return;
    if (gh_task_threads_sleep(s->scenario_threads, 135) != GH_THREAD_OK)
      return;
    s->r301_cannon.flags |= 0x20u;
    (void)(room_r301_camera_wait(s, pc) || room_r100_end_soft(s, pc));
    return;
  }
  if (entry == 0xc70) {
    if (!(u32(s->room_state.active + 4) & 0x10000000u))
      while (!(s->r301_cannon.flags & 1u))
        if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
          return;
    if (room_r206_schedule(s, room_r301_story, 0x10d0, pc))
      return;
    gh_game_title_player *actor = NULL;
    if (room_r301_set_only(s, 8, &actor, pc) ||
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, 8, pc))
      return;
    ++s->r301_cannon.total;
    if (gh_enemy_ems_set_stamp_keep_length_002960d0(s->enemies, s->b.init, 8, 25.0f, pc))
      return;
    if (gh_enemy_manager_get_00290868(s->b.init, 8, &actor)) {
      *pc = 0x290868;
      return;
    }
    if (actor && gh_collision_solid_set_priority_00135210(&s->collision_solids, &actor->view, 4, pc))
      return;
    for (;;) {
      int dead;
      if (room_enemy_stamp_dead(s, 8, &dead, pc))
        return;
      if (dead == 1)
        break;
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    }
    (void)gh_task_threads_sleep(s->scenario_threads, 30);
    return;
  }
  if (entry != 0xdb0) {
    *pc = (uint32_t)entry;
    return;
  }
  while (!(s->r301_cannon.flags & 2u))
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  const gh_title_player_view *player = &s->title_player.view;
  if (!player->bytes || player->size < 0x6a4) {
    *pc = 0x12ac60;
    return;
  }
  /* Positive equipped/throw owners retain their real original discard leaf. */
  if (u32(player->bytes + 0x698)) {
    *pc = 0x12ac60;
    return;
  }
  if (u32(player->bytes + 0x6a0)) {
    *pc = 0x12b9f0;
    return;
  }
  gh_game_title_player *actor = NULL;
  if (room_r301_set_only(s, 9, &actor, pc))
    return;
  ++s->r301_cannon.total;
  gh_soft_event_start soft = {0};
  gh_room_camera_start camera = {0};
  if (room_r100_start_soft(s, &soft, 0, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 9, 0, pc) ||
      room_r100_set_camera(s, &camera, "A00", pc))
    return;
  if (gh_task_threads_sleep(s->scenario_threads, 25) != GH_THREAD_OK)
    return;
  if (gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, 9, pc))
    return;
  if (gh_task_threads_sleep(s->scenario_threads, 55) != GH_THREAD_OK)
    return;
  s->r301_cannon.flags |= 4u;
  if (room_r301_camera_wait(s, pc) || room_r100_end_soft(s, pc) ||
      room_r206_schedule(s, room_r301_story, 0x1018, pc))
    return;
  while (!(s->r301_cannon.flags & 1u)) {
    if ((s->r301_cannon.flags & 8u) &&
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, 9, pc))
      return;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x10000000u);
  /* REL F50 explicitly marks stamp9, then ReleaseEmAll; this authored
  * story transition is not a synthetic attack or an inferred death. */
  if (room_r301_mark_stamp_dead_2befe8(s, 9, pc) || room_release_enemies_002908c0(s, 1, pc))
    return;
  const uint32_t pos[] = {0xc0d66666, 0x40a00000, 0x4200cccd}, rot[] = {0, 0x40490fdb, 0};
  if (room_checkpoint_pose(s, pos, rot, pc) || room_r206_schedule(s, room_r301_story, 0xc70, pc))
    return;
}
