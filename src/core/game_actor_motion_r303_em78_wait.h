#ifndef GH_GAME_ACTOR_MOTION_R303_EM78_WAIT_H
#define GH_GAME_ACTOR_MOTION_R303_EM78_WAIT_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include <string.h>
int gh_enemy_r303_em78_wait_model(const gh_actor_model *);
static inline int gh_r303_em78_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r303_em78_wait_model(b->model) || start || blend != 10)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known || flags != 2u * p[0x17c3] ||
      p[0x2f4] || p[0x2f7])
    return 0;
  /*4352E0[278-202] ->213208 selects the same own1FB8 pair
   * as the authored idle turn, with the original zero start/blend10. */
  if (p[0x2f5] == 5 && p[0x2f6] <= 1) {
    uint32_t a, c;
    memcpy(&a, b->resource + 0x1fb8, 4);
    memcpy(&c, b->resource + 0x1fbc, 4);
    return mot == a && seq == c;
  }
  /* 434C70/434E70/435070: EM78 shares EM79's idle and turn rows. */
  if (!p[0x2f5] && p[0x2f6] <= 3) {
    uint32_t a, c;
    const unsigned row = p[0x2f6] < 2 ? 0x1fb0 : 0x1fb8;
    memcpy(&a, b->resource + row, 4);
    memcpy(&c, b->resource + row + 4, 4);
    return mot == a && seq == c;
  }
  if ((p[0x2f5] != 0x6b && p[0x2f5] != 0x6c) || p[0x2f6] > 1)
    return 0;
  for (size_t row = 0x2084; row <= 0x209c; row += 8) {
    uint32_t a, c;
    memcpy(&a, b->resource + row, 4);
    memcpy(&c, b->resource + row + 4, 4);
    if (mot == a && seq == c)
      return 1;
  }
  return 0;
}
#endif
