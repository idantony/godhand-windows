#ifndef GH_GAME_ENEMY_R402_SHORT_GRAB_H
#define GH_GAME_ENEMY_R402_SHORT_GRAB_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r802_take19.h"
#include <string.h>
static inline uint32_t gh_r402_short_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* R402 EMS0, EM0A ownMD0. Original234DE0/2358A8 consume the common
 *50C catch,518 hold,520 receiver and538 escape rows in this exact DAT. */
static inline int gh_r802_short_lender(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_bundle_entry md;
  return e && m->motion_owner && m->motion_owner->b.model == m &&
         gh_r802_take19_binding(&m->motion_owner->b) && e->request.dependency_kind == 0x23a &&
         !e->initialize.model.occurrence && m->part_count == 30 &&
         !gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 0, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
/* The two certified MD0 lenders share the original 50C/518/520/538 family. */
static inline int gh_r402_short_lender(const gh_actor_model *m)
{
  if(gh_r802_short_lender(m))return 1;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_bundle_entry md;
  if (!e || !m->work || m->work->room != 0x402 || e->b.work != m->work || m != &e->initialize.model.model ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x402) || e->request.object_kind != 0x20a ||
      e->request.dependency_kind != 0x240 || e->request.entry_number || e->request.appearance ||
      e->request.flags || e->request.dependency_flags || e->initialize.model.occurrence ||
      m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x16d8 ||
      gh_r402_short_word(m->root.bytes + 0x564) != 0x240 || e->resource.kind != 0x20a ||
      !e->resource.bytes || !e->resource.file_extent_known || e->resource.file_extent != 4351616u ||
      e->resource.file_extent > e->resource.size)
    return 0;
  return !gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 0, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
#endif
