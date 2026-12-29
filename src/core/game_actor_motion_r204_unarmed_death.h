#ifndef GH_R204_UNARMED_DEATH_H
#define GH_R204_UNARMED_DEATH_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include <string.h>
static inline uint32_t gh_r204_ud_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r204_ud_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Retain the registered MD0/MD4 owner after 26B228 ends its attachment. */
static inline int gh_r204_unarmed_death_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x204 || m != &e->initialize.model.model ||
      m->native_identity != m || m->work != b->work || e->b.work != b->work || !m->root.bytes ||
      m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) ||
      !((e->request.entry_number == 5 && e->request.dependency_kind == 0x20a &&
         e->request.dependency_flags == 1) ||
        (e->request.entry_number == 6 && e->request.dependency_kind == 0x200 &&
         !e->request.dependency_flags) ||
        (e->request.entry_number == 7 && e->request.dependency_kind == 0x20c &&
         !e->request.dependency_flags)) ||
      e->request.appearance || e->resource.kind != 0x205 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5064320u || e->resource.file_extent > e->resource.size ||
      !gh_enemy_entry_model_has_registered_resource(m) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *actor = gh_enemy_actor_from_entry(e);
  if (!actor)
    return 0;
  unsigned occurrence;
  gh_bundle_entry md;
  if (actor->stage != 13 || m->motion_owner != &actor->motion.motion ||
      gh_enemy_model_occurrence_002ddea0(0x205, e->request.dependency_kind, &occurrence) ||
      occurrence != e->initialize.model.occurrence ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", occurrence, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size || actor->timers.held ||
      actor->timers.loose || actor->timers.room_weapon_handle || actor->timers.room_weapon_factory ||
      actor->timers.room_weapon_stage || actor->timers.room_weapon_drop_stage)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r204_ud_half(p + 0x2fe) == 0x205 && gh_r204_ud_word(p + 0x564) == e->request.dependency_kind &&
         gh_r204_ud_half(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_ud_word(p + 0x1644)) &&
         gh_r204_ud_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r204_ud_word(p + 0x164c) == e->request.dependency_flags && !gh_r204_ud_word(p + 0x6e4) &&
         !gh_r204_ud_word(p + 0x6e8) && !gh_r204_ud_word(p + 0x6ec) && !gh_r204_ud_word(p + 0x6f0) &&
         !gh_r204_ud_half(p + 0x54a) && gh_r204_ud_word(p + 0x17ac) > 0 &&
         gh_r204_ud_word(p + 0x17ac) <= 3 && gh_r204_ud_word(p + 0x17b4) == 3 && p[0x17c3] <= 1 &&
         p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7];
}
static inline unsigned gh_r204_unarmed_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r204_unarmed_death_resource(&m->b))
    return 0;
  const unsigned md0 = gh_r204_ud_word(m->b.model->root.bytes + 0x564) == 0x200;
  const unsigned rows[2] = {md0 ? 0x338u : 0xaccu, md0 ? 0x340u : 0xad4u},
                 frames[2] = {md0 ? 41u : 56u, md0 ? 39u : 61u};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_r204_ud_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r204_ud_word(m->b.resource + rows[i] + 4) && m->motion.frames == frames[i])
      return rows[i];
  return 0;
}
static inline int gh_r204_unarmed_death_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, uint32_t blend,
                                                   uint16_t flags)
{
  if (!gh_r204_unarmed_death_resource(b) || start || blend != 5 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const unsigned md0 = gh_r204_ud_word(b->model->root.bytes + 0x564) == 0x200;
  const unsigned rows[2] = {md0 ? 0x338u : 0xaccu, md0 ? 0x340u : 0xad4u};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r204_ud_word(b->resource + rows[i]) && seq == gh_r204_ud_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
static inline int gh_r204_unarmed_death_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && gh_r204_unarmed_death_row(m) &&
         gh_r204_unarmed_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                          m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
