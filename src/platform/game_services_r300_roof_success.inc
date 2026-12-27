/* R300 REL12DC..1518. The seven real defeats precede this task.
 * Keep the checkpoint before SetEm and the authored per-spawn manager count. */
static int room_r300_roof_open_doors(gh_game_services *s, uint32_t *pc)
{
  gh_r100_om_view doors[2] = {{0}};
  for (unsigned i = 0; i < 2; i++)
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, i ? "door01" : "door00", doors + i, pc))
      return 1;
  if (!doors[0].identity || !doors[1].identity)
    return 0;
  for (unsigned i = 0; i < 2; i++)
    if (room_r100_door(s, doors[i].identity, 0, 0, 0, pc) ||
        room_r100_door(s, doors[i].identity, 2, !i, 0, pc) ||
        room_r100_door(s, doors[i].identity, 0, 1, 0, pc))
      return 1;
  if (!s->b.voices || !s->b.sound_scene || !s->b.sound_scene->ready) {
    *pc = 0x2cb968;
    return 1;
  }
  static const uint32_t point[4] = {0x42146666u, 0x3f800000u, 0x42c3999au, 0x3f800000u};
  float position[4];
  memcpy(position, point, sizeof(position));
  uint32_t handle = 0;
  const gh_voice_status result = gh_se_voice_request_r300_door_002cb968(
      s->b.voices, position, &s->b.sound_scene->ts_environment, &handle);
  if (result) {
    *pc = gh_se_voice_frontier(s->b.voices);
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  return 0;
}
static int room_r300_roof_goto(gh_game_services *s, uint8_t stamp, const float position[4], uint32_t *pc)
{
  return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, position, 0, 0,
                                                    0x497423feu, pc) ||
         gh_enemy_ems_set_stamp_keep_length_002960d0(s->enemies, s->b.init, stamp, 200.0f, pc) ||
         gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, stamp, position, pc) ||
         gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamp, 0, pc);
}
static void room_r300_roof_success(gh_game_services *s, uint32_t *pc)
{
  const uint32_t position[3] = {0x41f66666u, 0, 0x42d0999au}, rotation[3] = {0, 0x40148ffbu, 0};
  if (room_checkpoint_pose(s, position, rotation, pc))
    return;
  static const uint8_t stamps[4] = {0x15, 0x16, 8, 9};
  for (unsigned i = 0; i < 4; i++) {
    gh_enemy_ems_set_call call = {0};
    gh_game_title_player *actor = NULL;
    if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamps[i], &actor, pc))
      return;
    if (i >= 2 && gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamps[i], pc))
      return;
    uint8_t *count = (uint8_t *)s->r300_work.pointer + 0x114;
    w32(count, u32(count) + 1u);
  }
  if (room_r300_roof_open_doors(s, pc))
    return;
  if (gh_task_threads_sleep(s->scenario_threads, 5) != GH_THREAD_OK)
    return;
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 1, 1, pc))
    return;
  gh_soft_event_start start = {0};
  gh_room_camera_start camera = {0};
  if (room_r100_start_soft(s, &start, 0, pc))
    return;
  gh_at_native_unit area = {0};
  float center[4];
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 7, &area) || gh_scene_at_center_002c0e78(area, center)) {
    *pc = 0x2c2a48;
    return;
  }
  center[3] = 1.0f;
  for (uint8_t stamp = 0x15; stamp <= 0x16; stamp++)
    if (room_r300_roof_goto(s, stamp, center, pc))
      return;
  if (room_r100_set_camera(s, &camera, "A00", pc))
    return;
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return;
    if (ended)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  for (uint8_t stamp = 0x15; stamp <= 0x16; stamp++)
    if (gh_enemy_ems_set_stamp_keep_length_002960d0(s->enemies, s->b.init, stamp, 30.0f, pc))
      return;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x02000000u);
  *pc = 0;
}
