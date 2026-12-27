#ifndef GH_GAME_ACTOR_MOTION_R200_EM28_DEATH_H
#define GH_GAME_ACTOR_MOTION_R200_EM28_DEATH_H
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_r205_carrier_amplified.h"
/* REL0830 and REL0F00 retain EM01 for all three exchanged carriers.
 * 443AC0 selects 25E8A0 for 227/228/229, retaining EM01's 338/340 pairs. */
static inline int gh_r200_em28_death_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r205_carrier_resource(b)||gh_r301_guard_death_resource(b))return 1;
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const unsigned stamp = e->request.entry_number;
  const int armed = stamp == 0x11 && e->request.dependency_kind == 0x202 && e->request.flags == 0x10;
  const int reinforcement = stamp == 0x15 && e->request.dependency_kind == 0x200 &&
                            e->request.flags == 0x40000000u;
  if (!armed && !reinforcement && !(stamp == 0x0b && e->request.dependency_kind == 0x201 && e->request.flags == 0x40000000u))
    return 0;
  return p && b->model->root.size >= 0x1944 && b->model == &e->initialize.model.model &&
         b->model->native_identity == b->model && b->work == e->b.work && e->request.object_kind == 0x201 &&
         e->request.dependency_flags == 1 && !e->request.appearance &&
         gh_r200_sq_half(p + 0x2fe) == 0x201 && gh_r200_sq_word(p + 0x564) == (0x27u + e->request.dependency_kind) &&
         gh_r200_sq_half(p + 0x640) == stamp && gh_r200_sq_word(p + 0x1644) == e->request.flags &&
         gh_r200_sq_word(p + 0x1648) == e->request.dependency_kind && gh_r200_sq_word(p + 0x164c) == 1 &&
         !p[0x1650] && p[0x1651] == stamp && e->resource.file_extent_known &&
         e->resource.file_extent == 5101120u && e->resource.file_extent <= e->resource.size &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         !gh_r200_sq_word(p + 0x6ec) && !gh_r200_sq_word(p + 0x6f0);
}
static inline int gh_r200_em28_death_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r200_em28_death_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned before = gh_r200_sq_word(p + 0x17ac);
  if(gh_r205_carrier_amplified_receipt(b))return !gh_r200_sq_half(p+0x54a)&&before<=6&&
    (gh_r200_sq_half(p+0x2f4)==2||gh_r200_sq_half(p+0x2f4)==0x202)&&!p[0x2f7];
  return !gh_r200_sq_half(p + 0x54a) && before && before <= 3 && before <= gh_r200_sq_half(p + 0x548) &&
         gh_r200_sq_word(p + 0x17b4) == 3 && p[0x17c3] <= 1 &&
         (gh_r200_sq_half(p + 0x2f4) == 2 || gh_r200_sq_half(p + 0x2f4) == 0x202) && !p[0x2f7];
}
static inline unsigned gh_r200_em28_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r200_em28_death_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  for (unsigned row = 0x338; row <= 0x340; row += 8)
    if (m->motion.offset == gh_r200_sq_word(m->b.resource + row) &&
        m->sequence_offset == gh_r200_sq_word(m->b.resource + row + 4))
      return row;
  return 0;
}
static inline int gh_r200_em28_death_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                size_t seq, uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r200_em28_death_paid(b) || gh_r200_sq_half(b->model->root.bytes + 0x2f4) != 2 || start ||
      blend != 5 || flags != 2u * b->model->root.bytes[0x17c3] || b->model->root.bytes[0x2f6] > 1)
    return 0;
  return (motion == gh_r200_sq_word(b->resource + 0x338) && seq == gh_r200_sq_word(b->resource + 0x33c)) ||
         (motion == gh_r200_sq_word(b->resource + 0x340) && seq == gh_r200_sq_word(b->resource + 0x344));
}
static inline int gh_r200_em28_death_bound(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && gh_r200_em28_death_row(m) &&
         gh_r200_em28_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
