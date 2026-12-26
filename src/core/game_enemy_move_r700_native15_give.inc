/*21EBFC's seven original15 choices, shared by both Give descriptors.
 * The emitted CD group does not certify an unrelated attack profile. */
static int r700_native15_give(const gh_enemy202_move *s, const uint8_t *p, unsigned params)
{
  if (!s || s->substate67_stage != 166 || !r700_native15_owner(s, p, 1) ||
      (params != 0x1870 && params != 0x1884))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r700_native_own_call_row(m);
  static const struct {
    uint16_t row;
    uint8_t profile, power, effect, intervals;
    uint32_t flags;
    uint16_t cue;
  } authored[] = {{0x22bc, 0x27, 30, 0x38, 4, 0, 0xf5},    {0x22c8, 0x26, 30, 0x38, 4, 0, 0xf5},
                  {0x22d4, 0x28, 50, 0x38, 4, 0, 0xf5},    {0x2310, 0x2a, 30, 0x39, 1, 0, 0xf5},
                  {0x2318, 0, 50, 0x3e, 4, UINT32_MAX, 0}, {0x22ec, 10, 50, 0x3e, 1, UINT32_MAX, 0},
                  {0x2324, 10, 30, 0x3e, 1, UINT32_MAX, 0}};
  for (unsigned i = 0; i < sizeof(authored) / sizeof(*authored); i++) {
    if (row != authored[i].row)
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
