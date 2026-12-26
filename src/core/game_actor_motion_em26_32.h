#ifndef GH_GAME_ACTOR_MOTION_EM26_32_H
#define GH_GAME_ACTOR_MOTION_EM26_32_H
#include "game_actor_motion_r701_em26.h"
/* 438840 /22A3F8 uses the same three EM26 C1 rows in EM1D and
 * EM76 MD2. Each resource retains its original registration and epoch. */
static inline int gh_em26_32_resource(const gh_actor_motion_bindings *b)
{
  if (!b || (!gh_r701_em26_resource(b) && !gh_r700_em26_attack_resource(b)))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return b->model->enemy_entry->request.dependency_kind == 0x226 && p[0x17c3] <= 1 &&
         !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) &&
         !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
static inline unsigned gh_em26_32_row(const gh_actor_motion *m)
{
  if (!m || !gh_em26_32_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const unsigned rows[] = {0xe0c, 0xe14, 0xe1c};
  for (unsigned i = 0; i < 3; i++)
    if (m->blend_frames == (i ? 0u : 10u) &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      return rows[i];
  return 0;
}
static inline int gh_em26_32_bound(const gh_actor_motion *m)
{
  return gh_em26_32_row(m) != 0;
}
static inline int gh_em26_32_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                        uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em26_32_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 65535u) != 0x3200 || p[0x2f6] > 5 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = p[0x2f6] < 2 ? 0xe0c : p[0x2f6] < 4 ? 0xe14 : 0xe1c;
  return blend == (row == 0xe0c ? 10u : 0u) && gh_r702_pair(b, mot, seq, row);
}
#endif
