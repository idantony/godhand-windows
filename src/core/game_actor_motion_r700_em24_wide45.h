#ifndef GH_GAME_ACTOR_MOTION_R700_EM24_WIDE45_H
#define GH_GAME_ACTOR_MOTION_R700_EM24_WIDE45_H
#include "game_actor_motion_r702_native.h"
/*439AF0[224-202] ->232790;232FA0 binds the fixed15DC/15E0.
 *Typed release_previous is1 for original t1=0.15E4 is not a hot SEQ. */
static inline int gh_r700_em24_wide45_clip(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !m->b.model->enemy_entry || !gh_r700_em24_recovery_binding(&m->b))
    return 0;
  const gh_enemy_entry *e = m->b.model->enemy_entry;
  const uint8_t *p = m->b.model->root.bytes;
  return p[0x17c3] <= 1 && m->blend_frames == 10 && !m->start_frame_bits && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) && m->b.resource_bytes >= 0x15e4 &&
         m->motion.offset == gh_r702_word(m->b.resource + 0x15dc) &&
         m->sequence_offset == gh_r702_word(m->b.resource + 0x15e0);
}
#endif
