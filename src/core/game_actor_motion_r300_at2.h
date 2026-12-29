#ifndef GH_GAME_ACTOR_MOTION_R300_AT2_H
#define GH_GAME_ACTOR_MOTION_R300_AT2_H
#include "game_actor_motion_r202_entry.h"
#include "game_enemy_actor.h"
#include "game_enemy_row2.h"
/* REL0D88's placed pair and EC8's unarmed MD0 guards use the same walk.
 * Pure own-resource proof survives the choice which changes packed state. */
static inline int gh_r300_at2_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x300 || b->work != e->b.work || m->work != e->b.work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !m->parts_ready || m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.object_kind != 0x20b ||
      (e->request.entry_number != 12 && e->request.entry_number != 18 && e->request.entry_number != 5 &&
       e->request.entry_number != 6 && e->request.entry_number != 9) ||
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
         dep == (e->request.entry_number == 12 ? 0x22fu : 0x200u) &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x20b &&
         (gh_r202_entry_word(p + 0x640) & 0xffffu) == e->request.entry_number && !p[0x1650] && !p[0x17c3] &&
         gh_r202_entry_word(p + 0x1644) == e->request.flags &&
         gh_r202_entry_word(p + 0x164c) == e->request.dependency_flags && !a->timers.held &&
         !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
         !a->timers.room_weapon_stage && !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0);
}
static inline unsigned gh_r300_at2_walk_row(const gh_actor_motion_bindings *b, unsigned mode)
{
  if (!gh_r300_at2_resource(b) || (mode != 0x500 && mode != 0x600))
    return 0;
  const int exchanged = gh_r202_entry_word(b->model->root.bytes + 0x564) == 0x22f;
  return (exchanged ? 0x10b0u : 0xb0u) + (mode == 0x600 ? 16u : 0u);
}
static inline int gh_r300_at2_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r300_at2_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned row = gh_r300_at2_walk_row(b, (gh_r202_entry_word(p + 0x2f4) & 0xffffu));
  return row && p[0x2f6] <= 1 && !p[0x2f7] && mot == gh_r202_entry_word(b->resource + row) &&
         seq == gh_r202_entry_word(b->resource + row + 4);
}
/* 21A654's seven native200 attacks retain their selected normal/Heat
 * sequence. The resource owner is independent of the mutable next AI. */
static inline int gh_r300_at2_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r300_at2_resource(b) || gh_r202_entry_word(b->model->root.bytes + 0x564) != 0x200)
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
  for (unsigned i = 0; i < 7; i++)
    if (mot == gh_r202_entry_word(b->resource + rows[i]) &&
        (seq == gh_r202_entry_word(b->resource + rows[i] + 4) ||
         seq == gh_r202_entry_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r300_at2_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r300_at2_attack_pair(b, mot, seq) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7];
}
static inline int gh_r300_at2_attack_bound(const gh_actor_motion *m)
{
  return m && gh_r300_at2_attack_pair(&m->b, m->motion.offset, m->sequence_offset) &&
         !m->start_frame_bits && m->blend_frames == 10 && !m->flags &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
