#ifndef GH_GAME_ACTOR_MOTION_R704_HOLD5E_H
#define GH_GAME_ACTOR_MOTION_R704_HOLD5E_H
#include "game_enemy_r704.h"
static inline uint32_t gh_r704_hold_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r704_hold_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !gh_enemy_r704_model(b->model) || b->work != b->model->work || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         b->model->part_count == 42 && b->model->native_identity == b->model &&
         b->model->root.size >= 0x1978;
}
static inline int gh_r704_hold_death_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r704_hold_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_object_source_witness *r = &e->r704_hold_escape_death.resource, *now = &e->resource.source;
  const unsigned mode = p[0x2f4] + 256u * p[0x2f5];
  return e->r704_hold_escape_death.valid && r->owner && r->owner == now->owner &&
         r->owner_identity == now->owner_identity && r->generation == now->generation &&
         r->kind == now->kind && r->bytes == now->bytes && r->size == now->size &&
         !gh_game_objects_validate_source(r->owner, r, e->resource.bytes, e->resource.file_extent) &&
         e->r704_hold_escape_death.motion == gh_r704_hold_word(b->resource + 0x39e4) &&
         e->r704_hold_escape_death.sequence == gh_r704_hold_word(b->resource + 0x39e8) &&
         (mode == 2 || mode == 0x202) && !p[0x2f7] && !p[0x17c3] && !p[0x54a] && !p[0x54b];
}
static inline int gh_r704_hold_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r704_hold_binding(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = p[0x2f4] + 256u * p[0x2f5];
  if (mode == 0x5e00 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3] && !blend) {
    unsigned row = p[0x2f6] < 2 ? 0x39dc : 0x39e4;
    return mot == gh_r704_hold_word(b->resource + row) && seq == gh_r704_hold_word(b->resource + row + 4);
  }
  return gh_r704_hold_death_binding(b) && mode == 2 && p[0x2f6] <= 1 && blend == 5 &&
         mot == gh_r704_hold_word(b->resource + 0x3988) && seq == gh_r704_hold_word(b->resource + 0x398c);
}
static inline int gh_r704_hold_bound(const gh_actor_motion *m, unsigned row)
{
  return m && gh_r704_hold_binding(&m->b) && m->bound && m->complete && m->sequence_valid &&
         m->b.model->motion_owner == m && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && !m->start_frame_bits && !m->flags &&
         m->blend_frames == (row == 0x3988 ? 5u : 0u) &&
         m->motion.offset == gh_r704_hold_word(m->b.resource + row) &&
         m->sequence_offset == gh_r704_hold_word(m->b.resource + row + 4) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0);
}
#endif
