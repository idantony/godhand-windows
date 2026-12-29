#ifndef GH_GAME_ACTOR_MOTION_R300_STREET_WALK_H
#define GH_GAME_ACTOR_MOTION_R300_STREET_WALK_H
#include "game_actor_motion_r300_at2.h"
/* Original4352E0/435500 select by the live post-TXE dependency.
 * The typed registered EM0B source, own MD and original placement remain
 * authoritative; the current AI is checked only at the new C1 call. */
static inline int gh_r300_street_walk_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x300 || b->work != e->b.work || m->work != e->b.work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !m->parts_ready || !m->part_count || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.object_kind != 0x20b ||
      (e->request.entry_number > 9 && e->request.entry_number != 12 && e->request.entry_number != 13 &&
       e->request.entry_number != 18) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5366464u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  unsigned selection = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &selection, &dep);
  return a->stage == 13 && m->motion_owner == &a->motion.motion && gh_r202_entry_word(p + 0x564) == dep &&
         (dep == 0x200 || dep == 0x205 || dep == 0x21e || dep == 0x22f || dep == 0x245) &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x20b &&
         (gh_r202_entry_word(p + 0x640) & 0xffffu) == e->request.entry_number &&
         p[0x1650] == e->request.appearance && p[0x1650] == (e->request.entry_number == 13) && !p[0x17c3] &&
         gh_r202_entry_word(p + 0x1644) == e->request.flags &&
         gh_r202_entry_word(p + 0x164c) == e->request.dependency_flags && !a->timers.held &&
         !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
         !a->timers.room_weapon_stage && !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0);
}
static inline unsigned gh_r300_street_walk_row(const gh_actor_motion_bindings *b, unsigned mode)
{
  if (!gh_r300_street_walk_resource(b) || (mode != 0x500 && mode != 0x600))
    return 0;
  unsigned row;
  switch (gh_r202_entry_word(b->model->root.bytes + 0x564)) {
  case 0x200:
    row = 0xb0;
    break;
  case 0x205:
    row = 0x1568;
    break;
  case 0x21e:
  case 0x22f:
    row = 0x10b0;
    break;
  case 0x245:
    row = 0x830;
    break;
  default:
    return 0;
  }
  return row + (mode == 0x600 ? 16u : 0u);
}
static inline int gh_r300_street_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r300_street_walk_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned row = gh_r300_street_walk_row(b, gh_r202_entry_word(p + 0x2f4) & 0xffffu);
  return row && p[0x2f6] <= 1 && !p[0x2f7] && mot == gh_r202_entry_word(b->resource + row) &&
         seq == gh_r202_entry_word(b->resource + row + 4);
}
#endif
