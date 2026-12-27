#ifndef GH_GAME_ACTOR_MOTION_R301_CANNON_TURN_H
#define GH_GAME_ACTOR_MOTION_R301_CANNON_TURN_H
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_call.h"
/*435940[229-200]->214388 positive684;435B40->214534 negative67C.
 *2146C4: start0,blend5,exact mirror0,raw t1=0 ->release1. */
static inline unsigned gh_r301_cannon_turn_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r301_cannon_attack_resource(b))
    return 0;
  const unsigned rows[] = {0x67c, 0x684};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r202_entry_word(b->resource + rows[i]) &&
        seq == gh_r202_entry_word(b->resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r301_cannon_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 5 || flags || !gh_r301_cannon_turn_pair(b, mot, seq))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1;
}
static inline unsigned gh_r301_cannon_turn_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_cannon_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  return gh_r301_cannon_turn_pair(&m->b, m->motion.offset, m->sequence_offset);
}
#endif
