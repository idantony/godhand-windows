/* Original20CE78/20CEE8 refunds Give12 and selects0A00 while
 * the registered attack C1 is still bound. This is not a front-hurt pose.
 * All nine original MD0 attack rows use the same counter branch. */
static int r102_refunded_attack_evade_predecessor(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!m || !s->enemy || s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      s->runtime.entry->b.work->room != 0x102 || word(p + 0x564) != 0x200 ||
      !registered_unarmed_em00_choice_owner(s, p) || !gh_actor_motion_registered_md0_wave_counter(&m->b) ||
      heat_category(s) < 2 || word(p + 0x16d0) != 0x04200002u || word(p + 0x16d4) != 0x08000000u ||
      half(p + 0x2f4) != 0xa00 || p[0x2f6] || p[0x2f7] || p[0x17c3] > 1 || word(p + 0x17b4) != 12 ||
      !half(p + 0x54a) || word(p + 0x17ac) != half(p + 0x54a) || word(p + 0x17ac) > half(p + 0x548) ||
      word(p + 0x17c4) != UINT32_MAX || half(p + 0x17c8) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || p[0x436] ||
      !isfinite(m->sequence_time) || m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      !isfinite(m->step_dt) || m->step_dt <= 0 || number(word(p + 0x430)) != m->sequence_time + m->step_dt)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t frames, count;
    uint64_t hash;
  } calls[] = {{0x12c, 31, 5, UINT64_C(0x5b0c9225fe18c413)}, {0x144, 43, 5, UINT64_C(0x9c694456ebea39d4)},
               {0x150, 45, 5, UINT64_C(0x78ddae80c9fc6fbb)}, {0x18c, 31, 4, UINT64_C(0xe377e2461d549d85)},
               {0x19c, 34, 5, UINT64_C(0xcb72d126a5264285)}, {0x1ac, 51, 4, UINT64_C(0x83aa06c2ad35e7ad)},
               {0x21c, 70, 5, UINT64_C(0x2c8508a0a9da21d2)}, {0x22c, 76, 5, UINT64_C(0xb831a4cdd6796e42)},
               {0x1fc, 68, 4, UINT64_C(0x0bc117fa8d912dc5)}};
  for (unsigned i = 0; i < sizeof(calls) / sizeof(*calls); i++) {
    const uint8_t *r = m->b.resource;
    const unsigned row = calls[i].row;
    if (m->motion.offset != word(r + row) ||
        (m->sequence_offset != word(r + row + 4) && m->sequence_offset != word(r + row + 8)))
      continue;
    uint16_t count, observed;
    const uint8_t *a = gh_twin_sample_intervals(m, p, 1, &count, &observed);
    if (!a || count != calls[i].count || m->motion.frames != calls[i].frames || !(observed & 0x800u) ||
        (observed & ~0x840u) ||
        gh_actor_sequence_interval_mask(a, count, m->sequence_time, m->sequence_window) != observed)
      return 0;
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    for (unsigned j = 0; j < (unsigned)count * 8; j++)
      hash = (hash ^ a[j]) * UINT64_C(0x100000001b3);
    return hash == calls[i].hash;
  }
  return 0;
}
