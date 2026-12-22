#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD15_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD15_H
#include "game_actor_motion_r203_shield_combo.h"
static inline unsigned gh_r203_shield15_pair(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || (!gh_actor_motion_r203_em1c_binding(&m->b)&&!gh_r803_shield_binding(&m->b)) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x114c, 0x1158, 0x1164};
  for (unsigned i = 0; i < 3; i++) {
    const uint8_t *r = m->b.resource + rows[i];
    uint32_t a, b, c;
    memcpy(&a, r, 4);
    memcpy(&b, r + 4, 4);
    memcpy(&c, r + 8, 4);
    if (m->motion.offset == a && (m->sequence_offset == b || m->sequence_offset == c))
      return rows[i];
  }
  return 0;
}
static inline int gh_r203_shield15_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!b || (!gh_actor_motion_r203_em1c_binding(b)&&!gh_r803_shield_binding(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f5] != 0x15 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x114c, 0x1158, 0x1164};
  for (unsigned i = 0; i < 3; i++) {
    const uint8_t *r = b->resource + rows[i];
    uint32_t a, c, d;
    memcpy(&a, r, 4);
    memcpy(&c, r + 4, 4);
    memcpy(&d, r + 8, 4);
    if (motion == a && (seq == c || seq == d))
      return 1;
  }
  return 0;
}
#endif
