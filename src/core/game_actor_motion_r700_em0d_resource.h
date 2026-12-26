#ifndef GH_R700_EM0D_RESOURCE_H
#define GH_R700_EM0D_RESOURCE_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r700_em0d_resource_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* Actual physical EM76, original logical EM0D/MD1 deployment. */
static inline int gh_r700_em0d25_resource(const gh_actor_motion_bindings *b, int retiring)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x700 || m->work != b->work || e->b.work != b->work ||
      e->request.object_kind != 0x276 || e->request.dependency_kind != 0x20d ||
      e->request.appearance != 7 || (e->request.entry_number != 1 && e->request.entry_number != 2) ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x700) || m != &e->initialize.model.model ||
      m->part_count != 32 || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !(gh_enemy_entry_model_has_registered_resource(m) ||
        (retiring && gh_enemy_entry_model_has_marked_resource(m))) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5777856u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r700_em0d_resource_word(p + 0x2fc) >> 16) == 0x276 &&
         gh_r700_em0d_resource_word(p + 0x564) == 0x20d &&
         gh_r700_em0d_resource_word(p + 0x1648) == 0x20d && !gh_r700_em0d_resource_word(p + 0x164c) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == 7 &&
         p[0x1651] == e->request.entry_number;
}
static inline int gh_r700_em0d25_owner(const gh_actor_motion_bindings *b)
{
  return gh_r700_em0d25_resource(b, 0);
}
#endif
