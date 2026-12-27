#ifndef GH_GAME_ACTOR_MOTION_R201_WAVE456_H
#define GH_GAME_ACTOR_MOTION_R201_WAVE456_H
#include "game_actor_motion_r202_entry.h"
/* REL0A88 issues6,4,5 from the real EM08 table. Stable own-resource
 * identity only; each caller still proves its action, C1 and equipment. */
static inline int gh_r201_wave456_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x201 || m != &e->initialize.model.model ||
      b->work != e->b.work || m->work != e->b.work || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1898 || !m->parts_ready || !m->part_count ||
      !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) || e->request.object_kind != 0x208 ||
      e->request.entry_number < 4 || e->request.entry_number > 6 || e->request.appearance ||
      e->request.dependency_flags||e->resource.kind!=0x208||
      !e->resource.file_extent_known || e->resource.file_extent != 4093120u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  static const uint16_t deps[3] = {0x202, 0x200, 0x206};
  static const uint8_t md[3] = {1, 0, 4};
  const unsigned i = e->request.entry_number - 4;
  const uint8_t *p = e->object.view.bytes;
  /* On re-registration the two guards carry the saved placement bit.
  * The hidden operator does not set it on entry. */
  const uint32_t flags = e->request.flags;
  return (!flags || (i < 2 && flags == 0x40000000u)) && e->request.dependency_kind == deps[i] &&
         e->initialize.model.occurrence == md[i] && (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x208 &&
         gh_r202_entry_word(p + 0x214) == e->object.view.original_vtable214 &&
         e->object.view.original_vtable214 == 0x4479c8 && gh_r202_entry_word(p + 0x564) == deps[i] &&
         gh_r202_entry_word(p + 0x1644) == flags && gh_r202_entry_word(p + 0x1648) == deps[i] &&
         !gh_r202_entry_word(p + 0x164c) && !p[0x1650] && p[0x1651] == e->request.entry_number &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number;
}
static inline int gh_r201_operator206_resource(const gh_actor_motion_bindings *b)
{
  return gh_r201_wave456_resource(b) && b->model->enemy_entry->request.entry_number == 6 &&
         b->model->enemy_entry->request.dependency_kind == 0x206 &&
         b->model->enemy_entry->initialize.model.occurrence == 4 && b->model->part_count == 32;
}
/* REL1248 activates one of the five EM08/MD3 units through SetEm. */
static inline int gh_r201_solo_owner(const gh_actor_motion_bindings *b, int retained)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x201 || b->work != e->b.work || m->work != e->b.work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1898 ||
      !m->parts_ready || m->part_count != 29 || (!gh_enemy_entry_model_has_registered_resource(m) &&
      !(retained && !e->published && gh_enemy_entry_model_has_marked_resource(m))) ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) || e->request.entry_number < 7 ||
      e->request.entry_number > 11 || e->request.dependency_kind != 0x20f ||
      e->initialize.model.occurrence != 3 || !e->resource.file_extent_known || e->resource.kind != 0x208 ||
      e->resource.file_extent != 4093120u || e->resource.size < e->resource.file_extent ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  return (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x208 && gh_r202_entry_word(p + 0x564) == 0x20f &&
         gh_r202_entry_word(p + 0x1644) == e->request.flags && gh_r202_entry_word(p + 0x1648) == 0x20f &&
         !gh_r202_entry_word(p + 0x164c) && !p[0x1650] && p[0x1651] == e->request.entry_number &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number;
}
static inline int gh_r201_solo_resource(const gh_actor_motion_bindings *b)
{
  return gh_r201_solo_owner(b, 0);
}
#endif
