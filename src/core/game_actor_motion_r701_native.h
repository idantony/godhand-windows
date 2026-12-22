#ifndef GH_GAME_ACTOR_MOTION_R701_NATIVE_H
#define GH_GAME_ACTOR_MOTION_R701_NATIVE_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_home_rows.h"
#include <string.h>
static inline uint32_t gh_r701_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline int gh_r701_em1d_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || m->work != b->work || b->work->room != 0x701 ||
      e->request.object_kind != 0x21d || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      e->object.view.size < 0x1978 || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || e->resource.file_extent != 5155392u ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t runtime = e->request.dependency_kind;
  unsigned txe = 0, occ = 0;
  gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &txe, &runtime);
  if ((runtime != 0x216 && runtime != 0x22a && runtime != 0x224 && runtime != 0x225 && runtime != 0x24d) ||
      gh_enemy_model_occurrence_002ddea0(0x21d, e->request.dependency_kind, &occ) ||
      e->initialize.model.occurrence != occ)
    return 0;
  return gh_r701_word(p + 0x564) == runtime && (gh_r701_word(p + 0x2fc) >> 16) == 0x21d &&
         gh_r701_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r701_word(p + 0x164c) == e->request.dependency_flags &&
         gh_r701_word(p + 0x1644) == e->request.flags && p[0x640] == e->request.entry_number && !p[0x641] &&
         p[0x1650] == e->request.appearance && p[0x1651] == e->request.entry_number;
}
#endif
