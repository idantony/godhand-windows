#ifndef GH_GAME_ACTOR_MOTION_R801_A45_H
#define GH_GAME_ACTOR_MOTION_R801_A45_H
#include "game_actor_motion_r801_wait.h"
#include "game_actor_sequence.h"
#include <math.h>
static inline int gh_r801_a45_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                         uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r801_wait_binding(b) || b->resource_bytes < 0x3d8c || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned row;
  if (p[0x2f4] || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  if (p[0x2f5] == 0xa4 && !p[0x2f6])
    row = 0x3d70;
  else if (p[0x2f5] == 0xa5 && (p[0x2f6] == 0 || p[0x2f6] == 2))
    row = p[0x2f6] ? 0x3d84 : 0x3d7c;
  else
    return 0;
  return motion == gh_r801_wait_word(b->resource + row) && seq == gh_r801_wait_word(b->resource + row + 4);
}
/* Independent of mutable AI/HP: an issued C1 remains the source of its
 * already queued sound, effect, root sampling and paid Take continuation. */
static inline unsigned gh_r801_a45_row(const gh_actor_motion *m)
{
  if (!m || !gh_r801_wait_binding(&m->b) || m->b.resource_bytes < 0x3d8c || !m->bound || !m->complete ||
      !m->sequence_valid || m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 10 ||
      m->b.model->root.bytes[0x17c3] > 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  static const unsigned rows[] = {0x3d70, 0x3d7c, 0x3d84}, frames[] = {49, 52, 60};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_r801_wait_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r801_wait_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r801_a4_source(const gh_enemy_entry *e)
{
  const gh_actor_motion *m = e ? e->initialize.model.model.motion_owner : NULL;
  if (gh_r801_a45_row(m) != 0x3d70 || gh_r801_wait_word(e->object.view.bytes + 0x2f4) != 0x1a400u ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0)
    return 0;
  const uint8_t *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32 || memcmp(r + at, "SEQ", 4) || r[at + 0x1b] != 1)
    return 0;
  const size_t off = r[at + 0x10] | (size_t)r[at + 0x11] << 8;
  const unsigned count = r[at + 0x12] | (unsigned)r[at + 0x13] << 8;
  static const uint8_t literal[8] = {41, 0, 43, 0, 1, 0, 0, 0};
  if (count != 1 || off < 32 || off > n - at || n - at - off < 8 || memcmp(r + at + off, literal, 8))
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(r + at + off, count, m->sequence_time, m->sequence_window);
  return mask == 1 && (gh_r801_wait_word(e->object.view.bytes + 0x3ac) & 65535u) == mask;
}
#endif
