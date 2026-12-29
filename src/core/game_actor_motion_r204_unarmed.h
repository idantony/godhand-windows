#ifndef GH_GAME_ACTOR_MOTION_R204_UNARMED_H
#define GH_GAME_ACTOR_MOTION_R204_UNARMED_H
#include "game_actor_motion.h"
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include "game_actor_motion_r201_wave456.h"
#include "game_actor_motion_r300_at2.h"
#include <string.h>
static inline uint32_t gh_r204_md0_word(const uint8_t *p)
{
  uint32_t x;
  memcpy(&x, p, 4);
  return x;
}
static inline unsigned gh_r204_md0_half(const uint8_t *p)
{
  uint16_t x;
  memcpy(&x, p, 2);
  return x;
}
/* Logical200 retains EM05's real MD0. A factory container alone is not
 *the original+6EC attachment; use the registered typed weapon getter. */
static inline int gh_r204_unarmed_md0_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_bundle_entry md;
  if (!e || m != &e->initialize.model.model || m->native_identity != m || !b->work ||
      b->work->room != 0x204 || m->work != b->work || e->b.work != b->work ||
      e->request.object_kind != 0x205 || e->request.dependency_kind != 0x200 ||
      e->request.dependency_flags || e->request.appearance ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) || e->initialize.model.occurrence ||
      e->resource.kind != 0x205 || !e->resource.file_extent_known || e->resource.file_extent != 5064320u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 0, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = m->root.bytes;
  return a->stage == 13 && m->motion_owner == &a->motion.motion && b->model->pools == e->b.pools &&
         gh_r204_md0_half(p + 0x2fe) == 0x205 && gh_r204_md0_word(p + 0x564) == 0x200 &&
         gh_r204_md0_half(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_md0_word(p + 0x1644)) &&
         gh_r204_md0_word(p + 0x1648) == 0x200 && !gh_r204_md0_word(p + 0x164c) && p[0x17c3] <= 1 &&
         !gh_r204_md0_word(p + 0x6e4) && !gh_r204_md0_word(p + 0x6e8) && !gh_r204_md0_word(p + 0x6ec) &&
         !gh_r204_md0_word(p + 0x6f0) && !gh_enemy_timers_held_weapon(&a->timers) && !a->timers.loose &&
         !a->timers.room_weapon_handle && !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage;
}
static inline int gh_r204_unarmed_md0_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c};
  for (unsigned i = 0; i < 7; i++)
    if (mot == gh_r204_md0_word(b->resource + rows[i]) &&
        (seq == gh_r204_md0_word(b->resource + rows[i] + 4) ||
         seq == gh_r204_md0_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r204_unarmed_md0_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                        size_t seq, uint32_t start, uint32_t blend,
                                                        uint16_t flags)
{
  if (!gh_r204_unarmed_md0_resource(b) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r204_md0_half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] &&
         gh_r204_unarmed_md0_attack_pair(b, mot, seq);
}
/* An issued Take may be consumed after21FC4C changed the AI state. */
static inline int gh_r204_unarmed_md0_attack_bound(const gh_actor_motion *m)
{
  return m && gh_r204_unarmed_md0_resource(&m->b) && !m->start_frame_bits && m->blend_frames == 10 &&
         m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         gh_r204_unarmed_md0_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
}
/* The unarmed bridge guard and the R204 fighter issue the same MD0
 * attack family from different DATs. Validate the original owner before
 * comparing rows in that actor's resource. The sequence can outlive 15. */
/* Original MD0 EST source, retained after its issued C1 advances. */
static inline int gh_r300_md0_effect_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || (b->work->room != 0x300 && b->work->room != 0x304) || !b->model->enemy_entry)
    return 0;
  const gh_actor_model *m = b->model;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  return m == &e->initialize.model.model && m->native_identity == m && m->work == b->work &&
         e->b.work == b->work && gh_enemy_stage3_is_cem00_entry(&e->request, b->work->room) &&
         e->request.object_kind == 0x20b && e->request.dependency_kind == 0x200 &&
         !e->request.dependency_flags && !e->initialize.model.occurrence && m->part_count == 30 &&
         p == e->object.view.bytes && m->root.size >= 0x1978 && gh_r204_md0_word(p + 0x564) == 0x200 &&
         gh_r204_md0_word(p + 0x1648) == 0x200 && !gh_r204_md0_word(p + 0x164c) &&
         p[0x1650] == e->request.appearance && p[0x1651] == e->request.entry_number &&
         gh_r204_md0_half(p + 0x640) == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_md0_word(p + 0x1644)) &&
         e->resource.kind == 0x20b && e->resource.file_extent == 5366464u &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         (gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m));
}

static inline int gh_stage2_md0_attack_bound(const gh_actor_motion *m)
{
  if (gh_r300_at2_attack_bound(m)) return 1;
  if (gh_r204_unarmed_md0_attack_bound(m))
    return 1;
  if (!m || (!gh_r201_wave456_resource(&m->b)&&!gh_r300_md0_effect_resource(&m->b)) ||
      m->b.model->enemy_entry->request.dependency_kind != 0x200)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return !gh_r204_md0_word(p + 0x6ec) && !gh_r204_md0_word(p + 0x6f0) && !m->start_frame_bits &&
         m->blend_frames == 10 && p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         gh_r204_unarmed_md0_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
}
#endif
