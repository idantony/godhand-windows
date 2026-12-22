#ifndef GH_GAME_ACTOR_MOTION_EM1F_CLONE_H
#define GH_GAME_ACTOR_MOTION_EM1F_CLONE_H
#include "game_enemy_em1f_clone.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_em1f_clone_motion_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/*203FB0..2040DC: real clone appearance only. The primary3538/353C
 * split action keeps its separate, existing certificate. */
static inline int gh_em1f_clone_initial_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                   size_t sequence, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  if (!m || !gh_enemy_entry_model_is_em1f_clone(m) || !b->work || b->work != m->work ||
      !gh_enemy_em1f_clone_parent(m->enemy_entry) || b->resource != m->enemy_entry->resource.bytes ||
      b->resource_bytes != m->enemy_entry->resource.file_extent || b->resource_bytes < 0x3544 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || start != 0x42200000u || blend || flags || !m->root.bytes ||
      m->root.size < 0x1978)
    return 0;
  const uint8_t *p = m->root.bytes;
  const gh_enemy_request *r = &m->enemy_entry->request;
  return gh_enemy_em1f_clone_request(r, b->work->room) &&
         gh_em1f_clone_motion_word(p + 0x2f4) == (0x00028b00u | ((uint32_t)(r->appearance - 18u) << 24)) &&
         (gh_em1f_clone_motion_word(p + 0x16d4) & 0x100002u) == 0x100002u &&
         (gh_em1f_clone_motion_word(p + 0x4a8) & 0x80000000u) && p[0x548] == 50 && !p[0x549] &&
         p[0x54a] == 50 && !p[0x54b] && motion == gh_em1f_clone_motion_word(b->resource + 0x3538) &&
         sequence == gh_em1f_clone_motion_word(b->resource + 0x3540);
}
#endif
