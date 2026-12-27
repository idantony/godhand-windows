#ifndef GH_GAME_ACTOR_MOTION_R603_PAIR_GETUP_H
#define GH_GAME_ACTOR_MOTION_R603_PAIR_GETUP_H
#include "game_actor_motion_r603_pair3d.h"
static inline int gh_r603_pair_getup_resource(const gh_actor_motion_bindings *b)
{
  return gh_r603_pair3d_resource(b);
}
static inline unsigned gh_r603_pair_getup_row(const gh_actor_motion *m)
{
  if (!m || !gh_r603_pair_getup_resource(&m->b) || m->flags > 2 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned rows[] = {0xf34, 0xf3c, 0xf54, 0xf5c}, frames[] = {46, 33, 35, 33};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r607_light_word(r + rows[i]) &&
        m->sequence_offset == gh_r607_light_word(r + rows[i] + 4) && m->motion.frames == frames[i] &&
        m->blend_frames == (i < 2 ? 10u : 3u))
      return rows[i];
  return 0;
}
static inline int gh_r603_pair_getup_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r603_pair_getup_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r607_light_word(p + 0x2f4) & 65535u;
  if ((mode != 0xd01 && mode != 0x1401) || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = mode == 0xd01 ? (gh_r607_light_word(p + 0x3ac) & 0x200u ? 0xf34 : 0xf3c)
                                     : (gh_r607_light_word(p + 0x3ac) & 0x200u ? 0xf54 : 0xf5c);
  return blend == (mode == 0xd01 ? 10u : 3u) && mot == gh_r607_light_word(b->resource + row) &&
         seq == gh_r607_light_word(b->resource + row + 4);
}
#endif
