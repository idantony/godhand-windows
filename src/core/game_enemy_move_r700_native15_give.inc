/*21EBFC15 and2302E8/23035017 share260B30, but author different
 *Give descriptors even when they use the same MOT/SEQ directory row.
 *Keep the actual completed own C1 (normal or Heat) and sampled hit bits;
 *never replace its original +8 SEQ with the current rank's +4 choice. */
static int r700_native_attack_give(const gh_enemy202_move *s, const uint8_t *p, unsigned params, int paired)
{
  if (!s || (params != 0x1870 && params != 0x1884) ||
      (paired ? s->substate67_stage != 207 || !r700_native17_owner(s, p)
              : s->substate67_stage != 166 || !r700_native15_owner(s, p, 1)))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r700_native_own_call_row(m);
  static const struct {
    uint16_t row;
    uint8_t paired,profile,power,effect,intervals;
    uint32_t flags;
    uint16_t cue;
  } authored[] = {{0x22bc, 0, 0x27, 30, 0x38, 4, 0, 0xf5},     {0x22c8, 0, 0x26, 30, 0x38, 4, 0, 0xf5},
                  {0x22d4, 0, 0x28, 50, 0x38, 4, 0, 0xf5},     {0x2310, 0, 0x2a, 30, 0x39, 1, 0, 0xf5},
                  {0x2318, 0, 0, 50, 0x3e, 4, UINT32_MAX, 0},  {0x22ec, 0, 10, 50, 0x3e, 1, UINT32_MAX, 0},
                  {0x2324, 0, 10, 30, 0x3e, 1, UINT32_MAX, 0}, {0x22ec, 1, 3, 40, 0x3e, 1, UINT32_MAX, 0},
                  {0x2324, 1, 10, 60, 0x3e, 1, UINT32_MAX, 0}};
  for (unsigned i = 0; i < sizeof(authored) / sizeof(*authored); i++) {
    if (row != authored[i].row || paired != authored[i].paired)
      continue;
    if (word(p + params) != authored[i].profile || word(p + params + 4) != authored[i].power ||
        word(p + params + 8) != authored[i].effect || word(p + params + 12) != authored[i].flags ||
        half(p + params + 16) != authored[i].cue || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
        m->sequence_time >= m->motion.frames)
      return 0;
    uint16_t count, observed;
    const uint8_t *gates = gh_twin_sample_intervals(m, p, 1, &count, &observed);
    if (!gates || count != authored[i].intervals || !(observed & 3u) ||
        params != ((observed & 2u) ? 0x1884u : 0x1870u))
      return 0;
    return gh_actor_sequence_interval_mask(gates, count, m->sequence_time, m->sequence_window) == observed;
  }
  return 0;
}
static int r700_native16_give(const gh_enemy202_move *s, const uint8_t *p, unsigned at)
{
  if (s->substate67_stage != 205 || !r700_native16_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned hit = half(p + 0x3ac) & 3u;
  if (!hit || at != ((hit & 2u) ? 0x1884u : 0x1870u))
    return 0;
  if (!word(p + 0x5f8))
    return hit == 1 && completed_interval_sample(m, p, 1) && word(p + at) == 10 && word(p + at + 4) == 50 &&
           word(p + at + 8) == 0x3e && word(p + at + 12) == UINT32_MAX && !half(p + at + 16);
  return completed_interval_sample(m, p, 6) &&
         word(p + at) == (hit == 3   ? 0x28u
                          : hit == 2 ? 0x26u
                                     : 0x27u) &&
         word(p + at + 4) == (hit == 3 ? 50u : 30u) && word(p + at + 8) == 0x38 && !word(p + at + 12) &&
         half(p + at + 16) == 0xf5;
}
static int r700_native15_give(const gh_enemy202_move *s, const uint8_t *p, unsigned params)
{
  return r700_native_attack_give(s, p, params, 0);
}
static int r700_native17_give(const gh_enemy202_move *s, const uint8_t *p, unsigned params)
{
  return r700_native_attack_give(s, p, params, 1);
}
