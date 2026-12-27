/* Original R301 return route. This task consumes real death, pickup,
 * collision and camera results. It never clears actor614 or enables JMP early. */
static int room_r301_camera_wait(gh_game_services *s, uint32_t *pc)
{
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return 1;
    if (ended)
      return 0;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return 1;
  }
}
static int room_r301_set_only(gh_game_services *s, uint8_t stamp, gh_game_title_player **actor,
                              uint32_t *pc)
{
  gh_enemy_ems_set_call call = {0};
  if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamp, actor, pc)) {
    if (!*pc)
      *pc = 0x2952d0;
    return 1;
  }
  return 0;
}
static int room_r301_retirement_pending(gh_game_services *s, int *pending, uint32_t *pc)
{
  const gh_game_init_state *m = s->b.init;
  *pending = 0;
  if (!m->enemy_top)
    return 0;
  unsigned slot = 0;
  while (slot < 64 && m->enemy_top != m->enemies + 20u * slot)
    ++slot;
  uint64_t seen = 0;
  while (slot != UINT8_MAX) {
    if (slot >= 64 || (seen & (UINT64_C(1) << slot))) {
      *pc = 0x1364;
      return 1;
    }
    seen |= UINT64_C(1) << slot;
    const gh_game_title_player *a = m->enemy_actors[slot];
    slot = m->enemy_next[slot];
    if (!a)
      continue;
    if (!a->view.bytes || a->view.size <= 0x614) {
      *pc = 0x1380;
      return 1;
    }
    if (a->view.bytes[0x614])
      *pending = 1;
  }
  return 0;
}
static void room_r301_delayed_door_sound(void *context, int32_t pair)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r301_task_frontier;
  if ((unsigned)pair > 1) {
    *pc = 0x1a08;
    return;
  }
  if (gh_task_threads_sleep(s->scenario_threads, 20) != GH_THREAD_OK)
    return;
  gh_om_object *door = NULL;
  if (room_r206_find(s, pair ? "doorC" : "doorA", 0x40a, &door, pc))
    return;
  if (!door)
    return;
  gh_actor_model *model = NULL;
  uint32_t handle = 0;
  if (gh_om_factory_model_at(&s->om_factory, door->handle, &model) || !model) {
    *pc = 0x14fd98;
    return;
  }
  const gh_motion_sound_request sound = {.model = model, .actor = &door->view, .bank = 2, .program = 0x83};
  if (gh_actor_attached_sound_motion(&s->enemy_sound, &sound, &handle, pc) && !*pc)
    *pc = 0x2cba48;
}
static void room_r301_exit_story(gh_game_services *s, int32_t entry)
{
  uint32_t *pc = &s->r301_task_frontier;
  if (entry == 0x1e90) {
    for (;;) {
      int inside;
      if (room_r301_area(s, 7, -1, &inside, pc))
        return;
      if (inside)
        break;
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
    }
  } else if (entry == 0x10d0) {
    if (!s->b.save.bytes || s->b.save.size < 0x70) {
      *pc = 0x1faa00;
      return;
    }
    while (!u32(s->b.save.bytes + 0x6c))
      if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
        return;
  }
  if (entry == 0x1e90 || entry == 0x10d0) {
    gh_soft_event_start soft = {0};
    gh_room_camera_start camera = {0};
    if (room_r100_start_soft(s, &soft, 0, pc) || room_r100_set_camera(s, &camera, "A02", pc))
      return;
    if (gh_task_threads_sleep(s->scenario_threads, 10) != GH_THREAD_OK)
      return;
    if (room_r301_doors(s, 1, entry == 0x10d0, 1, pc) || room_r301_camera_wait(s, pc) ||
        room_r100_end_soft(s, pc))
      return;
    if (entry == 0x10d0) {
      w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x08000000u);
      (void)room_r206_schedule(s, room_r301_story, 0x11c8, pc);
    }
    return;
  }
  if (entry != 0x11c8) {
    *pc = (uint32_t)entry;
    return;
  }
  for (;;) {
    if (u32(s->room_state.active + 4) & 0x08000000u) {
      int inside;
      if (room_r301_area(s, 6, -1, &inside, pc))
        return;
      if (inside)
        break;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  gh_soft_event_start soft = {0};
  gh_room_camera_start camera = {0};
  if (room_r100_start_soft(s, &soft, 0, pc))
    return;
  for (uint8_t stamp = 5; stamp <= 6; stamp++) {
    gh_game_title_player *actor = NULL;
    if (room_r301_set_only(s, stamp, &actor, pc) ||
        gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamp, pc) ||
        room_stamp_muteki(s, stamp, 0x42340000u, pc))
      return;
    ++s->r301_cannon.total;
  }
  if (room_r100_set_camera(s, &camera, "A03", pc) || room_r301_camera_wait(s, pc) ||
      room_r100_end_soft(s, pc) || room_r301_doors(s, 1, 0, 1, pc))
    return;
  for (;;) {
    int first, second;
    if (room_enemy_stamp_dead(s, 5, &first, pc))
      return;
    if (first == 1) {
      if (room_enemy_stamp_dead(s, 6, &second, pc))
        return;
      if (second == 1)
        break;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (gh_task_threads_sleep(s->scenario_threads, 15) != GH_THREAD_OK)
    return;
  for (;;) {
    int pending;
    if (room_r301_retirement_pending(s, &pending, pc))
      return;
    if (!pending)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (gh_task_threads_sleep(s->scenario_threads, 15) != GH_THREAD_OK)
    return;
  if (room_r301_doors(s, 0, 1, 1, pc))
    return;
  gh_at_native_unit jump;
  int applied;
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &jump) || !jump.bytes ||
      gh_scene_at_set_enabled(&s->scene_at, jump, 1, &applied) || !applied) {
    *pc = 0x2c0e20;
    return;
  }
  *pc = 0;
}
