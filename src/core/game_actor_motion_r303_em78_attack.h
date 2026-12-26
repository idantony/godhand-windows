#ifndef GH_GAME_ACTOR_MOTION_R303_EM78_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R303_EM78_ATTACK_H
#include "game_actor_motion_r303_em78_wait.h"
static inline int gh_r303_em78_attack_pair(const gh_actor_motion *m)
{
  if (!m || !gh_enemy_r303_em78_wait_model(m->b.model) || !m->b.model->enemy_entry ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0) || m->blend_frames != 10)
    return 0;
  const unsigned rows[] = {0x93c, 0x8cc, 0xcc8, 0x908, 0x930, 0x8e4, 0x200c};
  for (unsigned i = 0; i < 7; i++) {
    uint32_t a, b, c;
    memcpy(&a, m->b.resource + rows[i], 4);
    memcpy(&b, m->b.resource + rows[i] + 4, 4);
    memcpy(&c, m->b.resource + rows[i] + 8, 4);
    if (m->motion.offset == a && (m->sequence_offset == b || m->sequence_offset == c))
      return 1;
  }
  return 0;
}
static inline int gh_r303_em78_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r303_em78_wait_model(b->model) || start || blend != 10 || flags)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known || p[0x17c3] || p[0x2f4] ||
      p[0x2f5] != 0x15 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned rows[] = {0x93c, 0x8cc, 0xcc8, 0x908, 0x930, 0x8e4, 0x200c};
  for (unsigned i = 0; i < 7; i++) {
    uint32_t a, c, d;
    memcpy(&a, b->resource + rows[i], 4);
    memcpy(&c, b->resource + rows[i] + 4, 4);
    memcpy(&d, b->resource + rows[i] + 8, 4);
    if (mot == a && (seq == c || seq == d))
      return 1;
  }
  return 0;
}
#endif
