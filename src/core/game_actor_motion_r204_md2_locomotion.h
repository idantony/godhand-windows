#ifndef GH_R204_MD2_LOCOMOTION_H
#define GH_R204_MD2_LOCOMOTION_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include <string.h>
static inline uint32_t gh_r204_md2_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r204_md2_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Retain the registered MD0/MD4 owner after 26B228 ends its attachment. */
static inline int gh_r204_md2_locomotion_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x204 || m != &e->initialize.model.model ||
      m->native_identity != m || m->work != b->work || e->b.work != b->work || !m->root.bytes ||
      m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) ||
      !(e->request.entry_number == 5 && e->request.dependency_kind == 0x20a &&
        e->request.dependency_flags == 1) ||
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
  return gh_r204_md2_half(p + 0x2fe) == 0x205 &&
         gh_r204_md2_word(p + 0x564) == e->request.dependency_kind &&
         gh_r204_md2_half(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_md2_word(p + 0x1644)) &&
         gh_r204_md2_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r204_md2_word(p + 0x164c) == e->request.dependency_flags && !gh_r204_md2_word(p + 0x6e4) &&
         !gh_r204_md2_word(p + 0x6e8) && !gh_r204_md2_word(p + 0x6ec) && !gh_r204_md2_word(p + 0x6f0) &&
         p[0x17c3] <= 1;
}
/*The original dependency20A locomotion and wait leaves use these
 *same own C1 rows; each call retains its native blend and release. */
static inline int gh_r204_md2_locomotion_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, unsigned blend,
                                                    uint16_t flags)
{
  if (!gh_r204_md2_locomotion_resource(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r204_md2_half(p + 0x2f4);
  if (p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  unsigned lo = 0, hi = 0;
  switch (state) {
  case 0:
    if (p[0x2f7])
      return 0;
    lo = 0x828;
    hi = 0x830;
    break;
  case 0x500:
    if (p[0x2f7])
      return 0;
    lo = hi = 0x830;
    break;
  case 0x600:
    if (p[0x2f7])
      return 0;
    lo = hi = 0x840;
    break;
  case 0x700:
    if (p[0x2f7])
      return 0;
    lo = hi = 0x838;
    break;
  case 0x800:
    lo = 0x85c;
    hi = 0x864;
    break;
  case 0x900:
    lo = 0x84c;
    hi = 0x854;
    break;
  case 0x6b00:
    if (p[0x2f7])
      return 0;
    lo = 0xb84;
    hi = 0xbc4;
    break;
  case 0x6c00:
    if (p[0x2f7])
      return 0;
    lo = 0xb84;
    hi = 0xbac;
    break;
  default:
    return 0;
  }
  if (blend != (state == 0x800 ? 5u : 10u))
    return 0;
  for (unsigned row = lo; row <= hi; row += 8)
    if (mot == gh_r204_md2_word(b->resource + row) && seq == gh_r204_md2_word(b->resource + row + 4))
      return 1;
  return 0;
}
static inline int gh_r204_md2_locomotion_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r204_md2_locomotion_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                           m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
