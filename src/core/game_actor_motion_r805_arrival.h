#ifndef GH_GAME_ACTOR_MOTION_R805_ARRIVAL_H
#define GH_GAME_ACTOR_MOTION_R805_ARRIVAL_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>

/* 247218 selects the moving pair by runtime dependency after the
 * initial shared pose at 20417C. All three use the same EM4F file. */
static inline unsigned gh_r805_arrival_row(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x805 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || !gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) ||
      e->request.appearance != 34 || e->request.object_kind != 0x24f ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1978 || !e->resource.file_extent_known || e->resource.file_extent < 0x1f80 ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry)
    return 0;
  uint32_t dep;
  memcpy(&dep, m->root.bytes + 0x564, sizeof(dep));
  if (dep != e->request.dependency_kind)
    return 0;
  return dep == 0x24f ? 0x1f70 : dep == 0x20c ? 0x1f78 : 0;
}
static inline int gh_r805_arrival_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                             size_t candidate, uint32_t start, uint32_t blend,
                                             uint16_t flags)
{
  if (start || blend != 10)
    return 0;
  const unsigned row = gh_r805_arrival_row(b);
  if (!row)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f4] || p[0x2f5] != 0x94 || p[0x2f6] || p[0x2f7] || flags != (p[0x17c3] ? 2u : 0u))
    return 0;
  uint32_t pair[2];
  memcpy(pair, b->resource + row, sizeof(pair));
  return motion == pair[0] && candidate == pair[1];
}
#endif
