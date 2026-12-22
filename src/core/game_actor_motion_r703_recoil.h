#ifndef GH_GAME_ACTOR_MOTION_R703_RECOIL_H
#define GH_GAME_ACTOR_MOTION_R703_RECOIL_H
#include "game_actor_motion.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_em1f_recoil_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline int gh_em1f_recoil_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x703 || m->work != b->work || e->b.work != b->work ||
      e->request.object_kind != 0x21f || e->request.dependency_kind != 0x21f ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->initialize.model.occurrence ||
      !m->root.bytes || m->root.size < 0x1944 || m->root.bytes != e->object.view.bytes ||
      m->part_count != 29 || b->resource != e->resource.bytes || b->resource_bytes != 1312256u ||
      e->resource.file_extent != 1312256u || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || !e->b.init ||
      e->b.init->enemy_em1f_primary != &e->object)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned power = gh_em1f_recoil_word(p + 0x17b4), before = gh_em1f_recoil_word(p + 0x17ac);
  return gh_em1f_recoil_word(p + 0x564) == 0x21f && p[0x615] == 1 && p[0x2f4] == 1 && p[0x2f5] == 3 &&
         p[0x2f6] <= 3 && !p[0x2f7] && !p[0x54a] && !p[0x54b] && p[0x17c3] <= 1 &&
         (power == 10 || power == 20) && before > 0 && before <= power &&
         gh_em1f_recoil_word(p + 0x17a4) >= power && gh_em1f_recoil_word(p + 0x17a8) >= power &&
         !gh_em1f_recoil_word(p + 0x6ec) && !gh_em1f_recoil_word(p + 0x6f0) &&
         !gh_em1f_recoil_word(p + 0x700) && !gh_em1f_recoil_word(p + 0x704);
}
/* Published effects may outlive0301 and its motion. Keep the original
 * primary factory/resource identity without re-reading its damage ledger. */
static inline int gh_em1f_recoil_effect_resource(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && e->b.work && e->b.work->room == 0x703 && m->work == e->b.work &&
         e->request.object_kind == 0x21f && e->request.dependency_kind == 0x21f &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) && m == &e->initialize.model.model &&
         gh_enemy_entry_model_has_registered_resource(m) && !e->initialize.model.occurrence &&
         m->root.bytes && m->root.size >= 0x1944 && m->root.bytes == e->object.view.bytes &&
         m->part_count == 29 && e->resource.file_extent == 1312256u && e->b.init &&
         e->b.init->enemy_em1f_primary == &e->object && m->root.bytes[0x615] == 1 &&
         gh_em1f_recoil_word(m->root.bytes + 0x564) == 0x21f;
}
static inline int gh_em1f_recoil_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_em1f_recoil_binding(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned row = p[0x2f6] >= 2 ? 0x16c0 : 0x16b0;
  if (blend != (p[0x2f6] >= 2 ? 5u : 2u) || flags != 2u * p[0x17c3])
    return 0;
  for (unsigned end = row + 8; row <= end; row += 8)
    if (mot == gh_em1f_recoil_word(b->resource + row) && seq == gh_em1f_recoil_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
