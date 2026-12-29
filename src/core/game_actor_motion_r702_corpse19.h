#ifndef GH_GAME_ACTOR_MOTION_R702_CORPSE19_H
#define GH_GAME_ACTOR_MOTION_R702_CORPSE19_H
#include "game_enemy_damage.h"
#include "game_actor_motion_r702_native.h"
static inline int gh_r702_corpse19_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                              size_t sequence, uint32_t start, unsigned blend,
                                              uint16_t flags)
{
  if (!gh_r702_em24_binding(b) || !b->model->enemy_entry || start || blend != 3 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 0xffffu;
  return a->motion.motion.b.model == b->model && b->model->motion_owner == &a->motion.motion &&
         gh_enemy_r702_corpse19_retained(a, a->late19.source) && a->r702_corpse19.stage == 2 &&
         b->resource == a->entry.resource.bytes && b->resource_bytes == a->entry.resource.file_extent &&
         p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && !p[0x2f7] &&
         ((state == 0x1301 && p[0x2f6] <= 1) || state == 0x202 || state == 0x302) &&
         (gh_r702_pair(b, motion, sequence, 0x1798) || gh_r702_pair(b, motion, sequence, 0x17a0));
}
static inline int gh_r702_corpse19_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r702_corpse19_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                     m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
