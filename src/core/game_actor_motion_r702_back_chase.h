#ifndef GH_GAME_ACTOR_MOTION_R702_BACK_CHASE_H
#define GH_GAME_ACTOR_MOTION_R702_BACK_CHASE_H
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r702_em25.h"
#include <math.h>
/*213EA8 uses one authored chase track for forward/back pursuit. Variant1
 * changes translation while retaining the MOT/SEQ and sampled call
 * independently of the new action written by Take19 or Take2E. */
static inline int gh_r702_back_chase_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !m->b.model || !m->b.model->enemy_entry)
    return 0;
  const int md2 = gh_r702_md2_binding(&m->b), em24 = gh_r702_em24_binding(&m->b),
            em25 = gh_r702_em25_binding(&m->b);
  if (!md2 && !em24 && !em25)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (!m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 10 ||
      p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->step_stage ||
      m->sequence_stage || m->sequence_pending || !m->motion.frames || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= m->motion.frames ||
      memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  if (incoming &&
      (incoming != p || (gh_r702_word(p + 0x2f4) & 65535u) != 0x700 || p[0x2f6] != 1 || p[0x2f7] > 1))
    return 0;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, md2 ? 0x838 : em24 ? 0x1570 : 0x3c98);
}
#endif
