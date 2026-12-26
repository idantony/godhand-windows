#ifndef GH_GAME_ENEMY_R204_3B7_MOVEMENT_H
#define GH_GAME_ENEMY_R204_3B7_MOVEMENT_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include <string.h>
int gh_enemy_r204_3b7_movement_model(const gh_actor_model *);
int gh_enemy_r204_3b7_approach_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
static inline int gh_r204_3b7_approach_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_movement_model(b->model) || start || blend != 10 || flags)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!b->resource || b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent)
    return 0;
  uint32_t action, a, c;
  memcpy(&action, p + 0x2f4, 4);
  memcpy(&a, b->resource + 0x4f4, 4);
  memcpy(&c, b->resource + 0x4f8, 4);
  return b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         (action & 65535u) == 0x600 && p[0x2f6] <= 1 && !p[0x2f7] && mot == a && seq == c;
}
/*2405DC's dependency200 underflow uses the original104/10C pairs.
 * A held3B7 changes neither table; both calls are start0/blend3/release1.*/
static inline int gh_r204_3b7_jump75_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_movement_model(b->model) || start || blend != 3 || flags)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!b->resource || b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  uint32_t state, a, c;
  memcpy(&state, p + 0x2f4, 4);
  const unsigned row = p[0x2f6] >= 2 ? 0x10c : 0x104;
  memcpy(&a, b->resource + row, 4);
  memcpy(&c, b->resource + row + 4, 4);
  return (state & 65535u) == 0x7500 && p[0x2f6] <= 3 && !p[0x2f7] && mot == a && seq == c;
}
#endif
