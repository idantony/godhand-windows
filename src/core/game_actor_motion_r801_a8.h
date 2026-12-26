#ifndef GH_GAME_ACTOR_MOTION_R801_A8_H
#define GH_GAME_ACTOR_MOTION_R801_A8_H
#include "game_actor_motion_r801_wait.h"
#include <math.h>
/* Original24AC24/24AC2C, immutable EM6A own C1 (170 samples). */
static inline int gh_r801_a8_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                        uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r801_wait_binding(b) || b->resource_bytes < 0x3da4 || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r801_wait_word(p + 0x2f4) == 0xa800u && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] &&
         motion == gh_r801_wait_word(b->resource + 0x3d9c) &&
         sequence == gh_r801_wait_word(b->resource + 0x3da0);
}
static inline unsigned gh_r801_a8_row(const gh_actor_motion *m)
{
  if (!m || !gh_r801_wait_binding(&m->b) || m->b.resource_bytes < 0x3da4 || !m->bound || !m->complete ||
      !m->sequence_valid || m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 10 ||
      m->motion.frames != 170 || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  return m->motion.offset == gh_r801_wait_word(m->b.resource + 0x3d9c) &&
                 m->sequence_offset == gh_r801_wait_word(m->b.resource + 0x3da0)
             ? 0x3d9cu
             : 0u;
}
#endif
