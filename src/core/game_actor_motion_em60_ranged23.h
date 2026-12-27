#ifndef GH_GAME_ACTOR_MOTION_EM60_RANGED23_H
#define GH_GAME_ACTOR_MOTION_EM60_RANGED23_H
#include "game_actor_motion_em08_em60_melee.h"
static inline int gh_em60_ranged23_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_late_boss *profile = m ? gh_late_take_profile(m) : NULL;
  return e && profile && profile->dependency == 0x260 && profile->room == 0x504 && b->work == e->b.work &&
         m == &e->initialize.model.model && m->native_identity == m &&
         m->root.bytes == e->object.view.bytes && gh_enemy_entry_model_has_registered_resource(m) &&
         b->resource == e->resource.bytes && e->resource.file_extent_known &&
         e->resource.file_extent == 3340928u && b->resource_bytes == e->resource.file_extent &&
         e->resource.file_extent <= e->resource.size && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known;
}
static inline int gh_em60_ranged23_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em60_ranged23_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && mot == gh_late_take_word(b->resource + 0x30c4) &&
         seq == gh_late_take_word(b->resource + 0x30c8);
}
static inline unsigned gh_em60_ranged23_row(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->motion.frames == 84 &&
                 gh_em60_ranged23_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                             m->start_frame_bits, m->blend_frames, m->flags) &&
                 gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 0, 0)
             ? 0x30c4
             : 0;
}
static inline int gh_em60_ranged23_bound(const gh_actor_motion *m)
{
  return gh_em60_ranged23_row(m) != 0;
}
#endif
