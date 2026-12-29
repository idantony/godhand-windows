#ifndef GH_R201_THROW7C_H
#define GH_R201_THROW7C_H
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include "game_actor_sequence.h"
#include <math.h>
#include <string.h>
static inline uint32_t gh_r201_7c_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r201_7c_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
static inline int gh_r201_em08_7c_dagger_source(const gh_enemy_entry *e, unsigned part)
{
  if (!e || (part != 10 && part != 16) || !e->b.work || e->b.work->room != 0x201 ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) || e->request.object_kind != 0x208 ||
      e->request.dependency_kind != 0x205 || e->request.appearance != 14)
    return 0;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = e->object.view.bytes, *r = e->resource.bytes;
  unsigned occurrence;
  gh_bundle_entry md;
  if (!m || m != &a->motion.motion || a->stage != 13 || model->native_identity != model ||
      model->enemy_entry != e || model->root.bytes != p || !p || model->root.size < 0x1978 ||
      m->b.model != model || m->b.work != e->b.work ||
      !gh_enemy_entry_model_has_registered_resource(model) || e->resource.kind != 0x208 ||
      !e->resource.file_extent_known || e->resource.file_extent != 4093120u ||
      e->resource.file_extent > e->resource.size ||
      gh_enemy_model_occurrence_002ddea0(0x208, 0x205, &occurrence) ||
      e->initialize.model.occurrence != occurrence ||
      gh_enemy_bundle_find(r, e->resource.file_extent, "MD", occurrence, &md) ||
      md.bytes != model->script.bytes || md.size != model->script.size || m->b.resource != r ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage)
    return 0;
  if (gh_r201_7c_half(p + 0x2fe) != 0x208 || gh_r201_7c_word(p + 0x564) != 0x205 ||
      gh_r201_7c_half(p + 0x640) != e->request.entry_number || p[0x1650] != 14 ||
      p[0x1651] != e->request.entry_number ||
      !gh_enemy_placement_flags_match(e->request.flags, gh_r201_7c_word(p + 0x1644)) ||
      gh_r201_7c_word(p + 0x1648) != 0x205 || gh_r201_7c_word(p + 0x164c) != e->request.dependency_flags ||
      gh_r201_7c_word(p + 0x6ec) || gh_r201_7c_word(p + 0x6f0) || !gh_r201_7c_half(p + 0x54a) ||
      p[0x17c3] > 1 || gh_r201_7c_word(p + 0x2f4) != 0x00037c00u || !m->bound || !m->complete ||
      !m->sequence_valid || m->motion.frames != 41 || m->motion.offset != gh_r201_7c_word(r + 0x1678) ||
      m->sequence_offset != gh_r201_7c_word(r + 0x167c) || m->start_frame_bits || m->blend_frames ||
      m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->sequence_stage || m->sequence_pending || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0)
    return 0;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 32 || memcmp(r + se, "SEQ", 4) || r[se + 27] != 1)
    return 0;
  const unsigned off = gh_r201_7c_half(r + se + 16), count = gh_r201_7c_half(r + se + 18);
  static const uint8_t intervals[16] = {14, 0, 15, 0, 2, 0, 0, 0, 24, 0, 25, 0, 1, 0, 0, 0};
  if (count != 2 || off < 32 || off > n - se || n - se - off < 16 || memcmp(r + se + off, intervals, 16))
    return 0;
  const unsigned flags =
      gh_actor_sequence_interval_mask(r + se + off, count, m->sequence_time, m->sequence_window);
  return (flags & (part == 10 ? 1u : 2u)) && ((gh_r201_7c_half(p + 0x3ac) & ~8u) == (flags & ~8u));
}
int gh_enemy_r201_7c_dagger_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif
