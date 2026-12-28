#ifndef GH_GAME_ACTOR_MOTION_R603_CHASE_H
#define GH_GAME_ACTOR_MOTION_R603_CHASE_H
#include "game_actor_motion_r603_pair_getup.h"
#include "game_actor_motion_r301_em71_pair.h"
/* 214138 uses the live mirror on the original D08/D0C chase.
 * The unarmed guard can still be mirrored after the escape. */
static inline int gh_r301_em71_mirrored_chase(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, unsigned flags)
{
  if (flags != 2 || start || blend != 10 || !gh_r301_em71_escape_paid(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] == 1 && (gh_r607_light_word(p + 0x2f4) & 0xffffu) == 0x700 && p[0x2f6] <= 1 &&
         p[0x2f7] <= 1 && mot == gh_r607_light_word(b->resource + 0xd08) &&
         seq == gh_r607_light_word(b->resource + 0xd0c);
}
/*The registered EM70 family retains its own original D08 chase C1. */
static inline unsigned gh_r603_chase_row(const gh_actor_motion *m)
{
  if (!m || !gh_r603_pair_getup_resource(&m->b) || m->blend_frames != 10 ||
      (m->flags && !gh_r301_em71_mirrored_chase(&m->b, m->motion.offset, m->sequence_offset,
                                                m->start_frame_bits, m->blend_frames, m->flags)) ||
      m->motion.frames != 40 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  return m->motion.offset == gh_r607_light_word(m->b.resource + 0xd08) &&
                 m->sequence_offset == gh_r607_light_word(m->b.resource + 0xd0c)
             ? 0xd08
             : 0;
}
#endif
