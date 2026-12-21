#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_COMBO_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_COMBO_H
#include "game_actor_motion_arena_boss.h"
static inline int gh_r203_shield_combo_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                  size_t seq, uint32_t start, unsigned blend,
                                                  uint16_t flags)
{
  if (!b || !gh_actor_motion_r203_em1c_binding(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f5] != 0x16 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x1140, 0x117c};
  for (unsigned i = 0; i < 2; i++) {
    const unsigned r = rows[i];
    uint32_t m, s, t;
    memcpy(&m, b->resource + r, 4);
    memcpy(&s, b->resource + r + 4, 4);
    memcpy(&t, b->resource + r + 8, 4);
    if (motion == m && (seq == s || seq == t))
      return 1;
  }
  return 0;
}
static inline int gh_r203_shield_combo_pair(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !m->original_call.complete ||
      !m->original_call.release_previous || m->original_call.start_frame_bits ||
      !gh_actor_motion_r203_em1c_binding(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  static const unsigned rows[] = {0x1140, 0x117c};
  for (unsigned i = 0; i < 2; i++) {
    const unsigned r = rows[i];
    uint32_t a, b, c;
    memcpy(&a, m->b.resource + r, 4);
    memcpy(&b, m->b.resource + r + 4, 4);
    memcpy(&c, m->b.resource + r + 8, 4);
    if (m->motion.offset == a && (m->sequence_offset == b || m->sequence_offset == c))
      return (int)r;
  }
  return 0;
}
#endif
