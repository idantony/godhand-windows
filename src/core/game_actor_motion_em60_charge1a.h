#ifndef GH_GAME_ACTOR_MOTION_EM60_CHARGE1A_H
#define GH_GAME_ACTOR_MOTION_EM60_CHARGE1A_H
#include "game_actor_motion_em60_ranged23.h"
/*224220/224434/224904 use EM60's own three pairs, all t1=0.*/
static inline int gh_em60_charge1a_resource(const gh_actor_motion_bindings *b)
{
  return gh_em60_ranged23_resource(b);
}
static inline int gh_em60_charge1a_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em60_charge1a_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x3104; row <= 0x3114; row += 8)
    if (blend == (row == 0x3104 ? 10u : 3u) && mot == gh_late_take_word(b->resource + row) &&
        seq == gh_late_take_word(b->resource + row + 4))
      return 1;
  return 0;
}
static inline unsigned gh_em60_charge1a_row(const gh_actor_motion *m)
{
  if (!m || !m->b.model || m->b.model->motion_owner != m ||
      !gh_em60_charge1a_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 0, 0))
    return 0;
  for (unsigned row = 0x3104; row <= 0x3114; row += 8)
    if (m->motion.offset == gh_late_take_word(m->b.resource + row) &&
        m->motion.frames == (row == 0x3104   ? 43u
                             : row == 0x310c ? 17u
                                             : 33u))
      return row;
  return 0;
}
static inline int gh_em60_charge1a_bound(const gh_actor_motion *m)
{
  return gh_em60_charge1a_row(m) != 0;
}
#endif
