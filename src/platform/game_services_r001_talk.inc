static uint16_t room_r001_dealer_hint(const gh_game_services *);
/* R001 REL10D8/13B8 own ten9C talk records in the628 allocation.
 * Reuse original2C2330/2368 only for an actually linked native record. */
static gh_at_native_unit room_r001_talk_unit(gh_game_services *s, const void *identity)
{
  if (!s || !s->b.work || s->b.work->room != 1 || !s->module.bound || s->module.room != 1 ||
      s->module.init_offset != 0x1a0 || s->module.move_offset != 0x740 || s->r001_init_stage != 18 ||
      !s->b.assets || !s->b.assets->heap || !s->r001_work.pointer || s->r001_task_frontier || !identity ||
      !s->b.save.bytes || s->b.save.size < 0x134)
    return (gh_at_native_unit){0};
  size_t bytes = 0;
  if (gh_heap_allocation_bytes(s->b.assets->heap, s->r001_work, &bytes) || bytes != 0x628)
    return (gh_at_native_unit){0};
  for (unsigned i = 0; i < 10; ++i) {
    const uint8_t *p = (const uint8_t *)s->r001_work.pointer + 0x10 + i * 0x9c;
    if (p != identity)
      continue;
    const unsigned group = (i == 2 || i == 3 || i == 4 || i == 8) ? 5u : 1u;
    const unsigned cleared = (s->b.save.bytes[0x10] | s->b.save.bytes[0x11]) != 0;
    const unsigned message = i == 0   ? room_r001_dealer_hint(s)
                             : i == 9 ? 0x1002u
                                      : 0x100bu + (i - 1) * 2u + cleared;
    if (p[0x34] != 3 || p[0x35] != 4 || p[0x36] != 0xff || p[0x37] != 0xff || p[0x38] != 1 ||
        p[0x39] != group || p[0x3a] != 14 || p[0x3b] != 8 || u32(p + 0x3c) || u32(p + 0x40) ||
        u32(p + 0x48) || u32(p + 0x5c) != (message << 16) || u32(p + 0x68))
      return (gh_at_native_unit){0};
    gh_at_native_unit unit;
    if (gh_scene_at_first_unit_002c30c0(&s->scene_at, &unit))
      return (gh_at_native_unit){0};
    for (size_t n = 0; n < gh_scene_at_native_unit_count(&s->scene_at) && unit.bytes; ++n) {
      if (unit.bytes == p)
        return unit.size == 0x9c ? unit : (gh_at_native_unit){0};
      if (gh_scene_at_next_unit_002c30c8(&s->scene_at, unit, &unit))
        break;
    }
    break;
  }
  return (gh_at_native_unit){0};
}
