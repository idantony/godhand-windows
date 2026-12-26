#ifndef GH_GAME_ACTOR_MOTION_R303_EM78_APPROACH_H
#define GH_GAME_ACTOR_MOTION_R303_EM78_APPROACH_H
#include "game_actor_motion_r303_em78_wait.h"
#include <string.h>
static inline __attribute__((unused)) int
gh_r303_em78_approach_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq, uint32_t start,
                                 uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r303_em78_wait_model(b->model) || start || blend != 10)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known || p[0x2f4] || p[0x2f5] != 6 ||
      p[0x2f6] > 1 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  uint32_t a, c;
  memcpy(&a, b->resource + 0x1fc8, 4);
  memcpy(&c, b->resource + 0x1fcc, 4);
  return mot == a && seq == c;
}
#endif
