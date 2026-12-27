#ifndef GH_GAME_ENEMY_R402_SHORT_GRAB_H
#define GH_GAME_ENEMY_R402_SHORT_GRAB_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r802_take19.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r201_grab.h"
#include "game_actor_motion_r408_bridge_home.h"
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
/* R408 REL388 releases actual leader1 into TXE240 combat. Original
 *439DC0/439FE0 select234DE0/2358A8, exactly the same MD0 borrow.
 *Keep this pure registered source independent of the mutable catch phase. */
static inline int gh_r408_bridge_short_lender(const gh_actor_model *m)
{
  if (!m || !m->motion_owner || m->motion_owner->b.model != m ||
      !gh_r408_bridge_em0a_resource(&m->motion_owner->b))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  gh_bundle_entry md;
  return !gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 0, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
/* The two certified MD0 lenders share the original 50C/518/520/538 family. */
static inline int gh_r402_short_lender(const gh_actor_model *m)
{
  if(gh_r408_bridge_short_lender(m))return 1;
  if(m&&m->motion_owner&&m->motion_owner->b.model==m&&gh_r201_wave_grab_resource(&m->motion_owner->b)==1u)return 1;
  if(gh_r802_short_lender(m))return 1;
  /*439DC0[228-202]=234DE0, matching201's original MD0 underflow. */
  if (m && m->enemy_entry && m->motion_owner && m->motion_owner->b.model == m &&
      gh_r600_reinforcement_resource(&m->motion_owner->b) &&
      gh_r600_md0_dependency(gh_r402_short_word(m->root.bytes + 0x564)) && !m->root.bytes[0x17c3])
    return 1;
  /* R600 REL13C8 runtime201 underflows234DA8 to the same MD0
   * 50C/518/520/538 family. Validate its actual acquired lender. */
  if (m && m->enemy_entry && m->motion_owner && m->motion_owner->b.model == m && m->work &&
      m->work->room == 0x600) {
    const gh_enemy_entry *r = m->enemy_entry;
    gh_bundle_entry native_md;
    const uint8_t *p = m->root.bytes;
    if (r->b.work == m->work && m == &r->initialize.model.model && m->native_identity == m &&
        r->request.object_kind == 0x20d && r->request.dependency_kind == 0x201 &&
        !r->request.dependency_flags && r->request.entry_number >= 0x14 &&
        r->request.entry_number <= 0x19 && !r->request.appearance && r->request.flags == 0x44020000u &&
        gh_enemy_stage6_is_cem00_entry(&r->request, 0x600) && !r->initialize.model.occurrence &&
        m->part_count == 30 && p && m->root.size >= 0x1978 && p == r->object.view.bytes &&
        gh_r402_short_word(p + 0x564) == 0x201 && (gh_r402_short_word(p + 0x2fc) >> 16) == 0x20d &&
        p[0x640] == r->request.entry_number && !p[0x641] && !p[0x1650] &&
        p[0x1651] == r->request.entry_number && !p[0x17c3] &&
        gh_r402_short_word(p + 0x1644) == r->request.flags && gh_r402_short_word(p + 0x1648) == 0x201 &&
        !gh_r402_short_word(p + 0x164c) && gh_enemy_entry_model_has_registered_resource(m) &&
        r->resource.kind == 0x20d && r->resource.file_extent_known && r->resource.file_extent == 5121344u &&
        r->resource.file_extent <= r->resource.size &&
        !gh_enemy_bundle_find(r->resource.bytes, r->resource.file_extent, "MD", 0, &native_md) &&
        native_md.bytes == m->script.bytes && native_md.size == m->script.size)
      return 1;
  }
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
