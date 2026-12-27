#ifndef GH_R300_MD4_SQUARE_DEATH_H
#define GH_R300_MD4_SQUARE_DEATH_H
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_enemy_placement_flags.h"
/* Authored204/1 selects EM0B MD4 and exchanges only live564 to22B.
 * REL2736F8 may already have consumed10000000; preserve the request. */
static inline int gh_r300_md4_square_death_resource(const gh_actor_motion_bindings *b)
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
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  gh_bundle_entry md;
  if (a->stage != 13 || m->motion_owner != &a->motion.motion || e->initialize.model.occurrence != 4 ||
      m->part_count != 30 ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 4, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned before = gh_r300_d2_word(p + 0x17ac), power = gh_r300_d2_word(p + 0x17b4);
  const unsigned slots[] = {0x6e4, 0x6e8, 0x6ec, 0x6f0, 0x700, 0x704, 0x708, 0x70c, 0x730, 0x738};
  for (unsigned n = 0; n < sizeof(slots) / sizeof(*slots); n++)
    if (gh_r300_d2_word(p + slots[n]))
      return 0;
  return gh_r300_d2_half(p + 0x2fe) == 0x20b && !gh_r300_d2_half(p + 0x640) &&
         gh_r300_d2_word(p + 0x564) == 0x22b && gh_r300_d2_word(p + 0x1648) == 0x204 &&
         gh_r300_d2_word(p + 0x164c) == 1 &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r300_d2_word(p + 0x1644)) && !p[0x1650] &&
         !p[0x1651] && !gh_r300_d2_half(p + 0x54a) && (power == 3 || power == 4 || power == 6) &&
         before > 0 && before <= power && before <= gh_r300_d2_half(p + 0x548) && p[0x17c3] <= 1 &&
         p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7];
}
static inline unsigned gh_r300_md4_square_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r300_md4_square_death_resource(&m->b))
    return 0;
  const unsigned rows[2] = {0x338, 0x340}, frames[2] = {41, 39};
  for (unsigned n = 0; n < 2; n++)
    if (m->motion.offset == gh_r300_d2_word(m->b.resource + rows[n]) &&
        m->sequence_offset == gh_r300_d2_word(m->b.resource + rows[n] + 4) && m->motion.frames == frames[n])
      return rows[n];
  return 0;
}
static inline int gh_r300_md4_square_death_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                      size_t seq, uint32_t start, uint32_t blend,
                                                      uint16_t flags)
{
  if (!gh_r300_md4_square_death_resource(b) || start || blend != 5 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  return (mot == gh_r300_d2_word(b->resource + 0x338) && seq == gh_r300_d2_word(b->resource + 0x33c)) ||
         (mot == gh_r300_d2_word(b->resource + 0x340) && seq == gh_r300_d2_word(b->resource + 0x344));
}
static inline int gh_r300_md4_square_death_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && gh_r300_md4_square_death_row(m) &&
         gh_r300_md4_square_death_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                             m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
