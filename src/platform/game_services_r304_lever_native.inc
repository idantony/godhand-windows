/* REL10B8 is a separate native task: it waits for the player to cross
 * authored AT10, then creates/activates precisely guards4 and5. The defeat
 * counter increments even when original SetEm returns NULL for a saved kill. */
static void room_r304_lever_guards_10b8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r304_task_frontier;
  if (argument || !s->r304_work.pointer || !s->b.work || s->b.work->room != 0x304) {
    *pc = 0x10b8;
    return;
  }
  for (;;) {
    int inside;
    if (room_r304_area(s, 10, -1, &inside))
      return;
    if (inside)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  for (unsigned stamp = 4; stamp <= 5; stamp++) {
    gh_enemy_ems_set_call call = {0};
    gh_game_title_player *actor = NULL;
    if (gh_enemy_ems_set_002952d0(s->enemies, &call, (uint8_t)stamp, &actor, pc)) {
      if (!*pc)
        *pc = 0x2952d0;
      return;
    }
    if (actor) {
      if (!actor->view.bytes || actor->view.original_vtable214 != 0x4479c8 || actor->view.size < 0x16d4) {
        *pc = 0x272570;
        return;
      }
      gh_enemy_start_action_00272570(actor->view.bytes);
    }
    uint8_t *counter = (uint8_t *)s->r304_work.pointer + 4;
    w32(counter, u32(counter) + 1u);
  }
}

static void room_r304_lever(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r304_task_frontier;
  gh_om_object *lever = NULL, *door = NULL;
  if (argument || !s->r304_work.pointer) {
    *pc = 0x1560;
    return;
  }
  if (room_r206_find(s, "lever1", 0x34f, &lever, pc) || room_r206_find(s, "door00", 0x35a, &door, pc))
    return;
  if (!lever || !door)
    return;
  if (u32((uint8_t *)s->b.work + 0x5ec) & 0x20000000u) {
    /* REL1664: the AT5 route already opened this passage. Do not run its
   * camera or create guards again; reproduce only the original fixups. */
    if (gh_om34f_set_lock_001a4f28(lever, 0, pc) || gh_om34f_open_fix_001a4e00(lever, pc) ||
        gh_om34f_set_lock_001a4f28(lever, 1, pc))
      return;
    gh_om35a_state *state = (gh_om35a_state *)door->initialization;
    if (gh_om35a_set_fix(state, 1)) {
      *pc = 0x1ad918;
      return;
    }
    if (gh_om35a_set_face_001adae8(state, 1)) {
      *pc = 0x1adae8;
      return;
    }
    return;
  }
  /* 1A4FE0 sets both stop angles, then the current first-part angle. */
  uint8_t *p = lever->view.bytes;
  w32(p + 0x794, 0);
  w32(p + 0x798, 0xbf860a92);
  if (p[0x2b4]) {
    const gh_actor_part *part;
    if (gh_actor_model_part_at(&lever->initialization->model, 0, &part)) {
      *pc = 0x1a4fe0;
      return;
    }
    w32(part->bytes + 0x100, u32(p + (p[0x761] == 1 ? 0x794 : 0x798)));
    w32(part->bytes + 0x104, 0);
    w32(part->bytes + 0x108, 0);
  }
  if (gh_om34f_close_fix_001a4e88(lever, pc) || room_r304_face_close(door, pc))
    return;
  const uint32_t handle = lever->handle, door_handle = door->handle;
  for (;;) {
    int open;
    if (room_r206_resolve(s, handle, 0x34f, &lever, pc) || gh_om34f_is_open_001a4f10(lever, &open, pc))
      return;
    if (open)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (gh_om34f_set_lock_001a4f28(lever, 1, pc))
    return;
  /* REL170C..1768: setFaceOpen is deliberately after the thirty-frame
  * A02 lead-in, without setOpenFix and without an invented SeCall. */
  gh_soft_event_start start = {0};
  gh_room_camera_start camera = {0};
  gh_soft_event_end finish = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r100_set_camera(s, &camera, "A02", pc))
    return;
  if (gh_task_threads_sleep(s->scenario_threads, 30) != GH_THREAD_OK)
    return;
  if (room_r206_resolve(s, door_handle, 0x35a, &door, pc))
    return;
  if (!door) {
    *pc = 0x1adae8;
    return;
  }
  if (gh_om35a_set_face_001adae8((gh_om35a_state *)door->initialization, 1)) {
    *pc = 0x1adae8;
    return;
  }
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return;
    if (ended)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (room_r100_end_live_soft(s, &finish, pc) || room_r206_schedule(s, room_r304_lever_guards_10b8, 0, pc))
    return;
}
