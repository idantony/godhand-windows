#ifndef GH_GAME_ACTOR_MOTION_R200_EM1A_PAIR_H
#define GH_GAME_ACTOR_MOTION_R200_EM1A_PAIR_H
#include "game_actor_motion_r200_em1a_combat.h"
/* Shared original native21A lender; PL00 borrows its actual registered
 * EM01 resource, not a second manufactured player resource. */
static inline __attribute__((unused)) int gh_r200_em1a_pair_lender(const gh_actor_model *m)
{
  return m && m->motion_owner && m->motion_owner->b.model == m &&
         (gh_r200_em1a_group_resource(&m->motion_owner->b)||gh_r205_em1a_resource(&m->motion_owner->b));
}
/*237F98 passes start0/blend0/flags0/rawt1=0, even for a mirrored lender. */
static inline __attribute__((unused)) int gh_r200_em1a_hold58_parameters(const gh_actor_motion_bindings *b,
                                                                         size_t mo, size_t seq,
                                                                         uint32_t start, unsigned blend,
                                                                         uint16_t flags)
{
  if (!b || !gh_r200_em1a_pair_lender(b->model) || b->model->motion_owner->b.resource != b->resource ||
      start || blend || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r200_1a_half(p + 0x2f4) == 0x5800 && p[0x2f6] <= 1 && !p[0x2f7] &&
         mo == gh_r200_1a_word(b->resource + 0x146c) && seq == gh_r200_1a_word(b->resource + 0x1470);
}
static inline __attribute__((unused)) int
gh_r200_em1a_player15_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t seq, uint32_t start,
                                 unsigned blend, uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = b ? b->borrowed_resource_entry : NULL;
  void *registered = NULL;
  if (!m || m->enemy_entry || m->native_identity != m || m->work != b->work || !m->root.bytes ||
      m->root.size < GH_TITLE_PLAYER_BYTES || m->root.original_vtable214 != 0x41d220 ||
      gh_r200_1a_word(m->root.bytes + 0x214) != 0x41d220 ||
      gh_r200_1a_half(m->root.bytes + 0x2fe) != 0x100 || !e ||
      b->borrowed_resource_owner != &e->initialize.model.model || !b->borrowed_resource_pools ||
      !b->borrowed_resource_handle || e->handle != b->borrowed_resource_handle || e->b.work != b->work ||
      e->b.pools != b->borrowed_resource_pools || !gh_r200_em1a_pair_lender(b->borrowed_resource_owner) ||
      gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle, GH_ROOM_OBJECT_ENEMY,
                            e, &registered) ||
      registered != &e->object || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.size || start || blend || flags)
    return 0;
  const uint8_t *p = m->root.bytes;
  if (gh_r200_1a_half(p + 0x2f4) != 0x1501 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned row = p[0x2f6] < 2 ? 0x1474 : 0x147c;
  return mo == gh_r200_1a_word(b->resource + row) && seq == gh_r200_1a_word(b->resource + row + 4);
}
static inline __attribute__((unused)) int gh_r200_em1a_player15_bound(const gh_actor_motion *m)
{
  if (!m ||
      !gh_r200_em1a_player15_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                        m->blend_frames, m->flags) ||
      !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  return m->original_call.complete && m->original_call.release_previous &&
         m->original_call.model == m->b.model && m->original_call.work == m->b.work &&
         m->original_call.resource == m->b.resource &&
         m->original_call.resource_bytes == m->b.resource_bytes && !m->original_call.start_frame_bits &&
         !m->original_call.blend_frames && !m->original_call.flags &&
         m->original_call.motion_offset == m->motion.offset &&
         m->original_call.candidate_offset == m->sequence_offset;
}
#endif
