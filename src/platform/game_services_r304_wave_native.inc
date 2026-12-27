/* Original R304 REL0C20..102C. Stack-local transactions persist across
 * coroutine Sleep, so SetEm/soft/camera retries never replay earlier calls. */
static int room_r304_wave_spawn(gh_game_services *s, uint8_t stamp, uint32_t *pc)
{
  gh_enemy_ems_set_call call = {0};
  gh_game_title_player *actor = NULL;
  if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamp, &actor, pc)) {
    if (!*pc)
      *pc = 0x2952d0;
    return 1;
  }
  /* D68/D8C/E90/F54/F80/FAC/FD8 increment after each returned SetEm,
  * including a saved already-dead row whose native return is NULL. */
  w32((uint8_t *)s->r304_work.pointer + 4, u32((uint8_t *)s->r304_work.pointer + 4) + 1u);
  return 0;
}
static int room_r304_wave_enemy_sound(gh_game_services *s, uint8_t stamp, int16_t program, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
    *pc = 0x290868;
    return 1;
  }
  if (!actor)
    return room_r100_program_se(s, program, pc) != 0;
  uint32_t handle = 0;
  gh_enemy_ems_live live;
  if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
      gh_enemy_ems_live_at(s->enemies, handle, &live) || live.actor != actor || !live.model) {
    *pc = 0x290868;
    return 1;
  }
  const gh_motion_sound_request sound = {
      .model = live.model, .actor = &actor->view, .bank = 2, .program = program};
  if (gh_actor_attached_sound_motion(&s->enemy_sound, &sound, &handle, pc)) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  return 0;
}
/* REL11A0(1,1)/1380(1,1): animated open, unlike the immediate OpenFix
 * used by the earlier encounter setup. Acquire both leaves before mutation. */
static int room_r304_wave_doors(gh_game_services *s, int second_pair, uint32_t *pc)
{
  gh_r100_om_view doors[2] = {{0}};
  const char *names[2] = {second_pair ? "door01" : "door03", second_pair ? "door04" : "door02"};
  for (unsigned i = 0; i < 2; i++)
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, names[i], doors + i, pc))
      return 1;
  if (!doors[0].identity || !doors[1].identity)
    return 0;
  for (unsigned i = 0; i < 2; i++)
    if (room_r100_door(s, doors[i].identity, 0, 0, 0, pc) ||
        room_r100_door(s, doors[i].identity, 2, i ? 0 : 1, 0, pc) ||
        room_r100_door(s, doors[i].identity, 0, 1, 0, pc))
      return 1;
  const gh_r100_om_view *source = doors + (second_pair ? 1 : 0);
  gh_om_object *door = room_registered_om(s, source);
  gh_actor_model *model = room_r102_om_model(s, source);
  uint32_t handle = 0;
  if (!door || !model) {
    *pc = 0x14fd98;
    return 1;
  }
  const gh_motion_sound_request sound = {.model = model, .actor = &door->view, .bank = 2, .program = 0x0d};
  if (gh_actor_attached_sound_motion(&s->enemy_sound, &sound, &handle, pc)) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  return 0;
}
static int room_r304_wave_route(gh_game_services *s, uint8_t stamp, const float position[4], uint32_t *pc)
{
  /* setGoto(pos,4,0,60.0f), SetKeepPos, setSuspend(false). */
  return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, position, 4, 0,
                                                    0x42700000u, pc) ||
         gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, stamp, position, pc) ||
         gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamp, 0, pc);
}
static int room_r304_wave_camera(gh_game_services *s, const char *name, uint32_t *pc)
{
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, name, pc))
    return 1;
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return 1;
    if (ended)
      return 0;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      *pc = 0x2c3a80;
      return 1;
    }
  }
}
static void room_r304_wave(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r304_task_frontier;
  if (argument || !s->r304_work.pointer) {
    *pc = 0xc20;
    return;
  }
  /* C20 reads Sys+5EC; CB8 writes the distinct RoomSave flags. */
  if (!(u32((const uint8_t *)s->b.work + 0x5ec) & 0x40000000u)) {
    while ((int32_t)u32(s->room_state.active + 0x1610) < 8)
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x40000000u);
    float center[4];
    uint32_t position[3], rotation[] = {0, 0xbfbde44e, 0};
    if (room_r304_area(s, 9, 1, NULL) || room_r304_center(s, 9, center) || room_r304_area(s, 9, 0, NULL))
      return;
    memcpy(position, center, 12);
    if (room_checkpoint_pose(s, position, rotation, pc))
      return;
  }
  if (gh_task_threads_sleep(s->scenario_threads, 5) != GH_THREAD_OK)
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r304_wave_spawn(s, 19, pc) ||
      room_r304_wave_spawn(s, 23, pc) || room_r304_wave_doors(s, 0, pc))
    return;
  float target[4];
  if (room_r304_center(s, 3, target) ||
      gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, 19, target, 4, 0, 0x42700000u,
                                                 pc) ||
      gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, 23, target, 4, 0, 0x42700000u,
                                                 pc) ||
      gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, 19, target, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 19, 0, pc) ||
      gh_enemy_ems_set_stamp_keep_00296070(s->enemies, s->b.init, 23, target, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 23, 0, pc) ||
      room_r304_wave_enemy_sound(s, 19, 0x32, pc) || room_r304_wave_camera(s, "A00", pc))
    return;
  if (room_r304_wave_spawn(s, 0, pc) || room_r304_wave_doors(s, 1, pc) || room_r304_center(s, 4, target) ||
      room_r304_wave_route(s, 0, target, pc) || room_r304_wave_enemy_sound(s, 0, 0x34, pc) ||
      room_r304_wave_camera(s, "A01", pc))
    return;
  static const uint8_t stamps[] = {3, 1, 2, 6};
  for (unsigned i = 0; i < 4; i++)
    if (room_r304_wave_spawn(s, stamps[i], pc) ||
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamps[i], pc))
      return;
  if (room_r100_end_soft(s, pc))
    return;
  *pc = 0;
}
