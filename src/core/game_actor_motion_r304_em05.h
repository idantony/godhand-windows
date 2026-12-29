#ifndef GH_R304_EM05_H
#define GH_R304_EM05_H
#include "game_actor_motion_r202_entry.h"
#include "game_enemy_actor.h"
#include "game_enemy_row2.h"
/* Same authored EM0B MD1 as R300's205, never the MD4 default. */
static inline int gh_r304_em05_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x304 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x304) || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x205 || e->request.dependency_flags || e->request.appearance ||
      e->request.flags || e->initialize.model.occurrence != 1 || m->part_count != 30 ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5366464u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *actor = gh_enemy_actor_from_entry(e);
  if (!actor)
    return 0;
  if (actor->stage != 13 || m->motion_owner != &actor->motion.motion)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r202_entry_word(p + 0x564) == 0x205 && gh_r202_entry_word(p + 0x1648) == 0x205 &&
         !gh_r202_entry_word(p + 0x1644) && !gh_r202_entry_word(p + 0x164c) && !p[0x1650] && !p[0x17c3] &&
         (gh_r202_entry_word(p + 0x640) & 65535u) == e->request.entry_number &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x20b;
}
static inline int gh_r304_em05_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r304_em05_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r202_entry_word(p + 0x2f4) & 65535u, phase = p[0x2f6];
  unsigned a = 0, brow = 0;
  if ((!mode || mode == 0x300) && phase <= 3 && !p[0x2f7] && blend == 10) {
    a = 0x1560;
    brow = 0x1568;
  } else if ((mode == 0x6b00 || mode == 0x6c00) && phase <= 1 && !p[0x2f7] && blend == 10)
    a = 0x17f8;
  else if (mode == 0x800 && phase <= 1 && p[0x2f7] <= 1 && blend == 5) {
    a = 0x1594;
    brow = 0x159c;
  } else if ((mode == 0x500 || mode == 0x600 || mode == 0x700) && phase <= 1 &&
             p[0x2f7] <= (mode == 0x700) && blend == 10)
    a = mode == 0x500 ? 0x1568 : mode == 0x600 ? 0x1578 : 0x1570;
  return a &&
         ((mot == gh_r202_entry_word(b->resource + a) && seq == gh_r202_entry_word(b->resource + a + 4)) ||
          (brow && mot == gh_r202_entry_word(b->resource + brow) &&
           seq == gh_r202_entry_word(b->resource + brow + 4)));
}
#endif
