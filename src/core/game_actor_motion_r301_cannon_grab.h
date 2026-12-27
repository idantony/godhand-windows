#ifndef GH_GAME_ACTOR_MOTION_R301_CANNON_GRAB_H
#define GH_GAME_ACTOR_MOTION_R301_CANNON_GRAB_H
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_call.h"
/*439DC0[229-202]->234E24: own7CC,normal7D0/Heat5 7D4.
 *Reach remains original270DB0: cannon10B9F0 refreshes PL54C=5,
 *so270DD8 rejects capture before the geometric/solid tests. */
static inline int gh_r301_cannon_grab_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_cannon_attack_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return !gh_r202_entry_word(p + 0x6e4) && !gh_r202_entry_word(p + 0x6e8);
}
static inline int gh_r301_cannon_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_grab_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] &&
         mot == gh_r202_entry_word(b->resource + 0x7cc) &&
         (seq == gh_r202_entry_word(b->resource + 0x7d0) || seq == gh_r202_entry_word(b->resource + 0x7d4));
}
static inline int gh_r301_cannon_grab_bound(const gh_actor_motion *m)
{
  return m && gh_r301_cannon_grab_resource(&m->b) && m->bound && m->complete && m->sequence_valid &&
         m->motion.frames == 61 && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && !m->start_frame_bits && m->blend_frames == 10 &&
         !m->flags && gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0) &&
         m->motion.offset == gh_r202_entry_word(m->b.resource + 0x7cc) &&
         (m->sequence_offset == gh_r202_entry_word(m->b.resource + 0x7d0) ||
          m->sequence_offset == gh_r202_entry_word(m->b.resource + 0x7d4));
}
#endif
