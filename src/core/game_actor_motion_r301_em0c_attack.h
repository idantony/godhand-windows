#ifndef GH_R301_EM0C_ATTACK_H
#define GH_R301_EM0C_ATTACK_H
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_actor_motion_r301_em0c_grab.h"
static inline unsigned gh_r301_em0c_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 10 ||
      m->b.model->root.bytes[0x17c3] > 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned row = 0x1ef0; row <= 0x1f00; row += 0x10)
    if (m->motion.offset == gh_r702_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + row + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + row + 8)) &&
        m->motion.frames == (row == 0x1ef0 ? 59u : 76u))
      return row;
  return 0;
}
static inline int gh_r301_em0c_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_jump_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 65535u) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0x1ef0; row <= 0x1f00; row += 0x10)
    if (mot == gh_r702_word(b->resource + row) &&
        (seq == gh_r702_word(b->resource + row + 4) || seq == gh_r702_word(b->resource + row + 8)))
      return 1;
  return 0;
}
#endif
