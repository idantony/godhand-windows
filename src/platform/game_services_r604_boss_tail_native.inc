/* R604 RELA60..AF4. The embedded area borrows A0 work; AT quit must not free it. */
static int room_stamp_pose(gh_game_services *, uint8_t, float[3], float *, uint32_t *);
static gh_at_native_unit room_r604_message_unit(gh_game_services *s, const void *argument)
{
  gh_at_native_unit none = {0};
  size_t bytes = 0;
  if (!s || !s->b.work || s->b.work->room != 0x604 || !s->module.bound || s->module.room != 0x604 ||
      s->r604_stage != 18 || !s->b.assets || !s->b.assets->heap || !s->r604_work.pointer ||
      gh_heap_allocation_bytes(s->b.assets->heap, s->r604_work, &bytes) || bytes != 0xa0 ||
      argument != (uint8_t *)s->r604_work.pointer + 4)
    return none;
  gh_at_native_unit u = {0};
  size_t visited = 0, limit = gh_scene_at_native_unit_count(&s->scene_at);
  if (gh_scene_at_first_unit_002c30c0(&s->scene_at, &u))
    return none;
  while (u.bytes) {
    if (++visited > limit)
      return none;
    if (u.bytes != argument) {
      if (gh_scene_at_next_unit_002c30c8(&s->scene_at, u, &u))
        return none;
      continue;
    }
    const uint8_t *p = u.bytes;
    unsigned message = p[0x5e] | (unsigned)p[0x5f] << 8;
    if (u.size == 0x9c && (p[0x34] & 1) && p[0x35] == 4 && p[0x39] == 1 && p[0x3a] == 2 && p[0x3b] == 8 &&
        !u32(p + 0x3c) && !u32(p + 0x48) && !u32(p + 0x68) && (message == 0x1000 || message == 0x1001))
      return u;
    return none;
  }
  return none;
}
static int room_r604_boss_tail(gh_game_services *s, int used, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 0x604 || s->module.room != 0x604 || !s->module.bound ||
      s->r604_stage != 18 || !s->r604_work.pointer || (used != 0 && used != 1)) {
    if (pc)
      *pc = 0xa60;
    return 1;
  }
  if (!s->b.sound_control) {
    *pc = 0x2d0ab8;
    return 1;
  }
  float position[3];
  if (room_stamp_pose(s, 0, position, NULL, pc))
    return 1;
  gh_at_native_unit out = {0};
  if (gh_scene_at_add_r604_message_002c2f90(&s->scene_at, s->r604_work, position, used, &out)) {
    *pc = 0x2c2f90;
    return 1;
  }
  room_bind_messages(s, &s->r604_frontier, room_r604_message_unit, NULL, 0, 0);
  s->b.sound_control->bgm_state_13c = 0;
  *pc = 0;
  return 0;
}
