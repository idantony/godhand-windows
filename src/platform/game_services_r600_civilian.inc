/*Original R600 REL2340/2418, called only after entry assigned block0/4.
 * Native index0/1 is the typed representation of the original block pointer.*/
static gh_scene_at_status room_r600_civilian_root(void *context, uint32_t handle, float matrix[16])
{
  gh_game_services *s = context;
  gh_enemy_ems_live live = {0};
  if (!s || !s->b.work || s->b.work->room != 0x600 || !s->r600_work.pointer || !handle ||
      !gh_enemy_ems_ema8_retirement_owner(s->enemies, handle) ||
      gh_enemy_ems_live_at(s->enemies, handle, &live) || !live.actor || !live.model ||
      live.model->native_identity != live.model || live.model->work != s->b.work ||
      !live.actor->view.bytes || live.actor->view.size < 0x642 ||
      live.model->root.bytes != live.actor->view.bytes)
    return GH_AT_UNSUPPORTED;
  const uint8_t *p = live.actor->view.bytes;
  const unsigned stamp = p[0x640] | (unsigned)p[0x641] << 8;
  if ((stamp != 15 && stamp != 16) || u32(p + 0x564) != 0x2a2 + stamp - 15 ||
      (p[0x2fe] | (unsigned)p[0x2ff] << 8) != 0x2a8)
    return GH_AT_UNSUPPORTED;
  memcpy(matrix, p + 0x80, 64);
  return GH_AT_OK;
}
static gh_at_native_unit room_r600_civilian_unit(gh_game_services *s, const void *identity)
{
  if (!s || !s->b.work || s->b.work->room != 0x600 || !s->module.bound || s->module.room != 0x600 ||
      !s->r600_work.pointer)
    return (gh_at_native_unit){0};
  for (unsigned i = 0; i < 2; ++i) {
    const uint8_t *block = (const uint8_t *)s->r600_work.pointer + i * 0xa4, *p = block + 8;
    const unsigned message = block[4] | (unsigned)block[5] << 8;
    if (p != identity)
      continue;
    if (u32(block) != 15 + i || u32(block + 4) != message ||
        (!i ? message != 0x1004 : (message != 0x1004 && message != 0x1005)) || !(p[0x34] & 1) ||
        p[0x35] != 4 || p[0x39] != 1 || p[0x3a] != 14 || p[0x3b] != 8 || u32(p + 0x3c) || u32(p + 0x68) ||
        (p[0x5e] | (unsigned)p[0x5f] << 8) != message)
      return (gh_at_native_unit){0};
    gh_at_native_unit u = {0};
    size_t visited = 0, limit = gh_scene_at_native_unit_count(&s->scene_at);
    if (gh_scene_at_first_unit_002c30c0(&s->scene_at, &u))
      return (gh_at_native_unit){0};
    while (u.bytes) {
      if (++visited > limit)
        return (gh_at_native_unit){0};
      if (u.bytes == p) {
        float matrix[16];
        return u.size == 0x9c && (!u32(p + 0x48) || !room_r600_civilian_root(s, u32(p + 0x48), matrix))
                   ? u
                   : (gh_at_native_unit){0};
      }
      if (gh_scene_at_next_unit_002c30c8(&s->scene_at, u, &u))
        return (gh_at_native_unit){0};
    }
  }
  return (gh_at_native_unit){0};
}
static void room_r600_civilian_task_2418(void *context, int32_t index)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r600_frontier;
  if (index < 0 || index > 1 || !s->r600_work.pointer) {
    *pc = 0x2418;
    return;
  }
  uint8_t *block = (uint8_t *)s->r600_work.pointer + (unsigned)index * 0xa4;
  const gh_at_native_unit unit = room_r600_civilian_unit(s, block + 8);
  if (!unit.bytes) {
    *pc = 0x2418;
    return;
  }
  for (;;) {
    gh_game_title_player *actor = NULL;
    int16_t hp = 0;
    if (gh_enemy_manager_get_00290868(s->b.init, block[0], &actor)) {
      *pc = 0x295978;
      return;
    }
    if (actor) {
      if (!actor->view.bytes || actor->view.size < 0x54c) {
        *pc = 0x295978;
        return;
      }
      memcpy(&hp, actor->view.bytes + 0x54a, 2);
    }
    if (hp <= 0)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  int changed;
  if (gh_scene_at_set_enabled(&s->scene_at, unit, 0, &changed))
    *pc = 0x2c0e60;
}
static int room_r600_civilian_start(gh_game_services *s, uint8_t *block, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  if (!s->b.work || s->b.work->room != 0x600 || !s->r600_work.pointer) {
    *pc = 0x2340;
    return 1;
  }
  const uint8_t *base = s->r600_work.pointer;
  unsigned index;
  if (block == base)
    index = 0;
  else if (block == base + 0xa4)
    index = 1;
  else {
    *pc = 0x2340;
    return 1;
  }
  if (u32(block) != 15 + index) {
    *pc = 0x2340;
    return 1;
  }
  gh_game_title_player *actor = NULL;
  uint32_t handle = 0;
  if (gh_enemy_manager_get_00290868(s->b.init, block[0], &actor)) {
    *pc = 0x290868;
    return 1;
  }
  if (actor) {
    if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
        !gh_enemy_ems_ema8_retirement_owner(s->enemies, handle)) {
      *pc = 0x290868;
      return 1;
    }
  }
  gh_at_native_unit unit = {0};
  if (gh_scene_at_add_r600_civilian_002c2f90(&s->scene_at, s->r600_work, index, actor ? &actor->view : NULL,
                                             handle, s, room_r600_civilian_root, &unit)) {
    *pc = s->scene_at.frontier ? s->scene_at.frontier : 0x2c2f90;
    return 1;
  }
  room_bind_messages(s, &s->r600_frontier, room_r600_civilian_unit, NULL, 0, 0);
  const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r600_civilian_task_2418, s,
                                (int32_t)index, &slot, pc)) {
    if (!*pc)
      *pc = 0x2c3890;
    return 1;
  }
  *pc = 0;
  return 0;
}
