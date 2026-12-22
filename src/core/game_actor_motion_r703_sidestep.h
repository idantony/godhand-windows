#ifndef GH_ACTOR_MOTION_R703_SIDESTEP_H
#define GH_ACTOR_MOTION_R703_SIDESTEP_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r703_step_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r703_sidestep_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && b->work && b->work == e->b.work && b->work == m->work && b->work->room == 0x703 &&
         gh_enemy_entry_is_em1f_combatant(e) && e->request.object_kind == 0x21f &&
         e->request.dependency_kind == 0x21f && m == &e->initialize.model.model &&
         m->native_identity == m && gh_enemy_entry_model_has_registered_resource(m) &&
         !e->initialize.model.occurrence && m->part_count == 29 && m->root.bytes == e->object.view.bytes &&
         m->root.size >= 0x1944 && e->resource.kind == 0x21f && e->resource.file_extent_known &&
         e->resource.file_extent == 1312256u && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known && e->b.init &&
         ((e->b.init->enemy_em1f_primary == &e->object && m->root.bytes[0x615]==1) ||
          (gh_enemy_entry_model_is_em1f_clone(m) && gh_enemy_em1f_clone_parent(e))) && (gh_r703_step_word(m->root.bytes + 0x2fc) >> 16) == 0x21f &&
         e->object.view.original_vtable214 == 0x4479c8u &&
         gh_r703_step_word(m->root.bytes + 0x214) == 0x4479c8u &&
         gh_r703_step_word(m->root.bytes + 0x564) == 0x21f;
}
static inline int gh_r703_sidestep_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r703_sidestep_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r703_step_word(p + 0x2f4) & 65535u) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 || p[0x17c3])
    return 0;
  const unsigned first = p[0x2f7] == 1 ? 0x343c : 0x3444;
  if (mot == gh_r703_step_word(b->resource + first) && seq == gh_r703_step_word(b->resource + first + 4))
    return 1;
  return p[0x2f7] == 2 && mot == gh_r703_step_word(b->resource + 0x343c) &&
         seq == gh_r703_step_word(b->resource + 0x3440);
}
/* Original214298 uses these two own EM1F turn rows for both primary
 * and children. Authentication above resolves the current resource and
 * typed parent generation; no new idle or foreign MOT is admitted. */
static inline int gh_r703_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r703_sidestep_resource(b) || start || blend != 5)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r703_step_word(p + 0x2f4) & 0xffffu) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  return (mot == gh_r703_step_word(b->resource + 0x344c) &&
          seq == gh_r703_step_word(b->resource + 0x3450)) ||
         (mot == gh_r703_step_word(b->resource + 0x3454) && seq == gh_r703_step_word(b->resource + 0x3458));
}
#endif
