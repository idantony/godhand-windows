#ifndef GH_R200_EM1A_COUNTER_H
#define GH_R200_EM1A_COUNTER_H
#include "game_actor_motion_r200_em1a_square.h"
/* Original20D324 restores the prior HP, then274238(arg1) enters6900.
 * The existing registered EM1A and paid3 ledger remain its authority. */
static inline int gh_r200_em1a_counter_refund(const gh_actor_motion_bindings *b)
{
  if (!gh_r200_em1a_square_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r200_sq_half(p + 0x54a);
  return gh_r200_sq_half(p + 0x2f4) == 0x6900 && p[0x2f6] <= 3 && p[0x2f7] == 1 && hp >= 3 && hp < 0x8000 &&
         gh_r200_sq_word(p + 0x17ac) == hp && hp <= gh_r200_sq_half(p + 0x548) &&
         gh_r200_sq_word(p + 0x17b4) == 3 && p[0x17b9] == 1 && !p[0x17ba] && p[0x17bb] == 1 && !p[0x17bc] &&
         p[0x17bd] == 1 && p[0x17c3] <= 1;
}
static inline int gh_r200_em1a_counter_pair(const gh_actor_motion *m, unsigned row, unsigned blend,
                                            unsigned candidates)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->start_frame_bits || m->blend_frames != blend || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->motion.offset != gh_r200_sq_word(m->b.resource + row))
    return 0;
  int matched = 0;
  for (unsigned i = 0; i < candidates; i++)
    if (m->sequence_offset == gh_r200_sq_word(m->b.resource + row + 4 + 4 * i))
      matched = 1;
  if (!matched)
    return 0;
  uint16_t count, flags;
  const uint8_t *table = gh_twin_sample_intervals(m, m->b.model->root.bytes, 1, &count, &flags);
  return table &&
         gh_actor_sequence_interval_mask(table, count, m->sequence_time, m->sequence_window) == flags;
}
static inline unsigned gh_r200_em1a_counter_clip(const gh_actor_motion *m)
{
  /* The issued guard remains the same C1 while20A524 overwrites17AC
  * and28FB88 debits a new hit. Refund/birth callers check their ledger
  * separately; the immutable clip must not disappear at that midpoint. */
  if (!m || !gh_r200_em1a_square_resource(&m->b))
    return 0;
  if (m->motion.frames == 42 && gh_r200_em1a_counter_pair(m, 0x13b8, 3, 1))
    return 0x13b8;
  if (m->motion.frames == 11 && gh_r200_em1a_counter_pair(m, 0x13c0, 10, 1))
    return 0x13c0;
  return 0;
}
static inline int gh_r200_em1a_counter_source(const gh_actor_motion *m)
{
  if (!m || !gh_r200_em1a_counter_refund(&m->b) || m->b.model->root.bytes[0x2f6])
    return 0;
  static const unsigned rows[][3] = {{0x10a8, 0, 1},  {0x13e8, 10, 1}, {0x13f0, 10, 1}, {0x10cc, 5, 1},
                                     {0x10d4, 5, 1},  {0x1134, 10, 2}, {0x114c, 10, 2}, {0x1158, 10, 2},
                                     {0x1164, 10, 2}, {0x1238, 2, 1},  {0x1240, 2, 1},  {0x1248, 2, 1},
                                     {0x1250, 2, 1},  {0x1460, 10, 2}, {0x1494, 10, 2}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (gh_r200_em1a_counter_pair(m, rows[i][0], rows[i][1], rows[i][2]))
      return 1;
  return gh_r200_em1a_counter_clip(m) != 0;
}
static inline int gh_r200_em1a_counter_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r200_em1a_counter_refund(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const unsigned phase = b->model->root.bytes[0x2f6], row = phase < 2 ? 0x13b8u : 0x13c0u;
  return blend == (phase < 2 ? 3u : 10u) && mo == gh_r200_sq_word(b->resource + row) &&
         se == gh_r200_sq_word(b->resource + row + 4);
}
static inline int gh_r200_em1a_counter_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r200_em1a_counter_refund(&m->b))
    return 0;
  const unsigned phase = m->b.model->root.bytes[0x2f6], row = gh_r200_em1a_counter_clip(m);
  return row && (phase < 2 ? row == 0x13b8 : phase == 2 ? (row == 0x13b8 || row == 0x13c0) : row == 0x13c0);
}
#endif
