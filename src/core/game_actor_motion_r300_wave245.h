#ifndef GH_GAME_ACTOR_MOTION_R300_WAVE245_H
#define GH_GAME_ACTOR_MOTION_R300_WAVE245_H
#include "game_actor_motion_r300_at2.h"
/* The actual REL0EC8 stamp1 retains physical EM0B's MD2 resource.
 * Logical245 dispatches437150 to21CD78, not the default MD0 selector. */
static inline int gh_r300_245_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x300 || b->work != e->b.work || m->work != e->b.work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !m->parts_ready || m->part_count != 31 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.object_kind != 0x20b ||
      e->request.entry_number != 1 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5366464u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  unsigned selection = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &selection, &dep);
  return a->stage == 13 && m->motion_owner == &a->motion.motion && gh_r202_entry_word(p + 0x564) == dep &&
         dep == 0x245u && (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x20b &&
         (gh_r202_entry_word(p + 0x640) & 0xffffu) == e->request.entry_number && !p[0x1650] && !p[0x17c3] &&
         gh_r202_entry_word(p + 0x1644) == e->request.flags &&
         gh_r202_entry_word(p + 0x164c) == e->request.dependency_flags && !a->timers.held &&
         !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
         !a->timers.room_weapon_stage && !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0);
}
static inline int gh_r300_245_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r300_245_resource(b))
    return 0;
  static const uint16_t rows[] = {0x93c, 0x8d8, 0x918, 0x8cc, 0x924, 0x930, 0x8f0, 0x8e4};
  for (unsigned i = 0; i < 8; i++)
    if (mot == gh_r202_entry_word(b->resource + rows[i]) &&
        (seq == gh_r202_entry_word(b->resource + rows[i] + 4) ||
         seq == gh_r202_entry_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r300_245_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r300_245_attack_pair(b, mot, seq) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7];
}
static inline int gh_r300_245_attack_bound(const gh_actor_motion *m)
{
  return m && gh_r300_245_attack_pair(&m->b, m->motion.offset, m->sequence_offset) &&
         !m->start_frame_bits && m->blend_frames == 10 && !m->flags &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
