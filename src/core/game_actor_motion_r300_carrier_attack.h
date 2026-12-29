#ifndef GH_R300_CARRIER_ATTACK_H
#define GH_R300_CARRIER_ATTACK_H
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_enemy_placement_flags.h"
/* Authored204/1 selects EM0B MD4 and exchanges only live564 to22B.
 * REL2736F8 may already have consumed10000000; preserve the request. */
static inline int gh_r300_carrier_attack_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x300 || m != &e->initialize.model.model ||
      m->native_identity != m || m->work != b->work || e->b.work != b->work || m->pools != e->b.pools ||
      !m->root.bytes || m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      e->request.object_kind != 0x20b || e->request.dependency_kind != 0x204 ||
      e->request.dependency_flags != 1 || e->request.appearance || e->request.entry_number ||
      e->request.flags != 0x10000000u || !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) ||
      e->resource.kind != 0x20b || !e->resource.file_extent_known || e->resource.file_extent != 5366464u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  gh_bundle_entry md;
  if (a->stage != 13 || m->motion_owner != &a->motion.motion || e->initialize.model.occurrence != 4 ||
      m->part_count != 30 ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 4, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned slots[] = {0x6e4, 0x6e8, 0x6ec, 0x6f0, 0x700, 0x704, 0x708, 0x70c, 0x730, 0x738};
  for (unsigned n = 0; n < sizeof(slots) / sizeof(*slots); n++)
    if (gh_r300_d2_word(p + slots[n]))
      return 0;
  return gh_r300_d2_half(p + 0x2fe) == 0x20b && !gh_r300_d2_half(p + 0x640) &&
         gh_r300_d2_word(p + 0x564) == 0x22b && gh_r300_d2_word(p + 0x1648) == 0x204 &&
         gh_r300_d2_word(p + 0x164c) == 1 &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r300_d2_word(p + 0x1644)) && !p[0x1650] &&
         !p[0x1651] && p[0x17c3] <= 1;
}
/* 437150[22B-202] and 437350[22B-202] select21A654/21AC0C.
 * Preserve all seven normal/Heat pairs, including their mirrored C1. */
static inline unsigned gh_r300_carrier_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r300_carrier_attack_resource(&m->b))
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
  static const unsigned frames[] = {31, 43, 45, 31, 34, 51, 70};
  for (unsigned i = 0; i < 7; i++)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_r300_d2_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r300_d2_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r300_d2_word(m->b.resource + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline int gh_r300_carrier_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, unsigned blend,
                                                    uint16_t flags)
{
  if (!gh_r300_carrier_attack_resource(b) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r300_d2_half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] || !gh_r300_d2_half(p + 0x54a))
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
  for (unsigned i = 0; i < 7; i++)
    if (mot == gh_r300_d2_word(b->resource + rows[i]) &&
        (seq == gh_r300_d2_word(b->resource + rows[i] + 4) ||
         seq == gh_r300_d2_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r300_carrier_attack_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && gh_r300_carrier_attack_row(m) &&
         !m->start_frame_bits && m->blend_frames == 10 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
