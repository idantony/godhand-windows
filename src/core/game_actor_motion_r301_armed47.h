#ifndef GH_GAME_ACTOR_MOTION_R301_ARMED47_H
#define GH_GAME_ACTOR_MOTION_R301_ARMED47_H
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_call.h"
/*2337CC recognizes the real OM368 before the random363/default branch.
 *Its own498/49C (Heat4A0),71frames,blend3/release1 and no MT. */
static inline int gh_r301_armed47_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_armed_resource(b) || start || blend != 3 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0x4700 && p[0x2f6] <= 1 && !p[0x2f7] &&
         mot == gh_r202_entry_word(b->resource + 0x498) &&
         (seq == gh_r202_entry_word(b->resource + 0x49c) || seq == gh_r202_entry_word(b->resource + 0x4a0));
}
static inline int gh_r301_armed47_bound(const gh_actor_motion *m)
{
  return m && gh_r301_cannon_armed_resource(&m->b) && m->bound && m->complete && m->sequence_valid &&
         m->motion.frames == 71 && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && !m->start_frame_bits && m->blend_frames == 3 &&
         !m->flags && gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0) &&
         m->motion.offset == gh_r202_entry_word(m->b.resource + 0x498) &&
         (m->sequence_offset == gh_r202_entry_word(m->b.resource + 0x49c) ||
          m->sequence_offset == gh_r202_entry_word(m->b.resource + 0x4a0));
}
#endif
