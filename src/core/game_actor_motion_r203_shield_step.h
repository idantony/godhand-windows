#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_STEP_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_STEP_H
#include "game_actor_motion_r203_shield15.h"
/* 435D60[21C-202] ->2148F4. The genuine left366 does not replace
 * the empty right-hand6EC slot; direction XOR17C3 selects10E4/10EC. */
static inline unsigned gh_r203_shield_step_pair(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || (!gh_actor_motion_r203_em1c_binding(&m->b)&&!gh_r803_shield_binding(&m->b)) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x10e4; row <= 0x10ec; row += 8) {
    uint32_t a, b;
    memcpy(&a, m->b.resource + row, 4);
    memcpy(&b, m->b.resource + row + 4, 4);
    if (m->motion.offset == a && m->sequence_offset == b)
      return row;
  }
  return 0;
}
static inline int gh_r203_shield_step_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                 size_t seq, uint32_t start, unsigned blend, uint16_t flags)
{
  if (!b || (!gh_actor_motion_r203_em1c_binding(b)&&!gh_r803_shield_binding(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f4] || p[0x2f5] != 9 || p[0x2f6] > 1 || p[0x2f7] > 2 || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  for (unsigned side = 0; side < 2; side++) {
    if (p[0x2f7] < 2 && side != (unsigned)(p[0x2f7] ^ p[0x17c3]))
      continue;
    uint32_t a, c;
    memcpy(&a, b->resource + 0x10e4 + 8 * side, 4);
    memcpy(&c, b->resource + 0x10e8 + 8 * side, 4);
    if (motion == a && seq == c)
      return 1;
  }
  return 0;
}
#endif
