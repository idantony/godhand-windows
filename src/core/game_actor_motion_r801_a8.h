#ifndef GH_GAME_ACTOR_MOTION_R801_A8_H
#define GH_GAME_ACTOR_MOTION_R801_A8_H
#include "game_actor_motion_r801_wait.h"
#include <math.h>
#include "game_actor_sequence.h"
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
/* Exact original1/2 intervals are the only selector1 emission windows.
 * The factory may not borrow A6/A9 source credentials or a new C1. */
static inline int gh_r801_a8_side_source(const gh_enemy_entry *e, unsigned side)
{
  const gh_actor_motion *m = e ? e->initialize.model.model.motion_owner : NULL;
  if (side > 1 || !gh_r801_a8_row(m) || gh_r801_wait_word(e->object.view.bytes + 0x2f4) != 0x1a800u ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0)
    return 0;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32)
    return 0;
  const uint8_t *s = m->b.resource + at;
  const unsigned off = s[0x10] | (unsigned)s[0x11] << 8, count = s[0x12] | (unsigned)s[0x13] << 8;
  static const uint8_t intervals[24] = {68, 0, 74, 0, 1,  0, 0,  0, 74, 0, 80, 0,
                                        2,  0, 0,  0, 30, 0, 60, 0, 16, 0, 0,  0};
  if (memcmp(s, "SEQ", 4) || s[0x1b] != 1 || off < 32 || off > n - at || count != 3 ||
      n - at - off < sizeof(intervals) || memcmp(s + off, intervals, sizeof(intervals)))
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(s + off, count, m->sequence_time, m->sequence_window);
  return (mask & (1u << side)) && (gh_r801_wait_word(e->object.view.bytes + 0x3ac) & 0xffffu) == mask;
}
static inline int gh_r801_a8_source(const gh_enemy_entry *e)
{
  return gh_r801_a8_side_source(e, 0) || gh_r801_a8_side_source(e, 1);
}
#endif
