#ifndef GH_GAME_ACTOR_MOTION_R702_EM25_H
#define GH_GAME_ACTOR_MOTION_R702_EM25_H
#include "game_actor_motion_r702_native.h"
static inline int gh_r702_em25_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x225 && e->initialize.model.occurrence == 1 &&
         b->model->part_count == 30 && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
static inline int gh_r702_em25_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r702_em25_binding(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const unsigned rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r702_em25_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r702_em25_binding(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if((gh_r702_word(p+0x2f4)&0xffffu)==0x4b00&&p[0x2f6]<=1&&p[0x2f7]==1&&!flags)
    return motion==gh_r702_word(b->resource+0x1494)&&
      (sequence==gh_r702_word(b->resource+0x1498)||sequence==gh_r702_word(b->resource+0x149c));
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
  for (unsigned i = 0; i < 4; i++)
    if (motion == gh_r702_word(b->resource + rows[i]) &&
        (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
         sequence == gh_r702_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
