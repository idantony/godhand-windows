#ifndef GH_R700_EM0F64_H
#define GH_R700_EM0F64_H
#include "game_actor_motion_r701_em26.h"
static inline int gh_r700_em0f64_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  if (!e || !work || !e->published || e->b.work != work || !m->motion_owner ||
      m->motion_owner->b.model != m)
    return 0;
  if (gh_r700_wave_walk_binding(&m->motion_owner->b))
    return gh_r702_word(m->root.bytes + 0x564) == 0x20f;
  /* R101's appearance6 MD3 is the original239FB4(arg9) lender too.
   * Its live registration/MD/resource remains authoritative for both
   * 23A010's1054 and PL1209A0's1064/106C, including SEQ/FX lifetime. */
  const gh_actor_motion_bindings *b = &m->motion_owner->b;
  if (work->room != 0x101 || m->work != work || e->request.object_kind != 0x202 ||
      e->request.dependency_kind != 0x20f || e->request.appearance != 6 || e->request.flags ||
      e->request.dependency_flags || !gh_enemy202_is_r101_em0f_stamp(e->request.entry_number) ||
      !gh_enemy202_is_room_supported_profile(&e->request, 0x101) || e->initialize.model.occurrence != 3 ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size != e->object.view.size || e->resource.kind != 0x202 || !e->resource.file_extent_known ||
      e->resource.file_extent < 0x1074 || e->resource.file_extent > e->resource.size || b->work != work ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x202 && gh_r702_word(p + 0x564) == 0x20f &&
         gh_r702_word(p + 0x1648) == 0x20f && !gh_r702_word(p + 0x164c) && !gh_r702_word(p + 0x1644) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == 6 &&
         p[0x1651] == e->request.entry_number;
}
/* 239EF4 calls 276468 for the last approach. Only the subsequent
 * 23A094 paired hold passes zero flags unconditionally. */
static inline int gh_r700_em0f64_approach(const gh_enemy_entry *e, const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0f64_lender(e, m->b.work) || !gh_actor_motion_matches_enemy_call(e, m, 2, m->b.work->room == 0x101 ? 1 : 0, 0))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  return p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] && m->blend_frames == 3 &&
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x104c) && m->motion.frames == 36;
}
static inline int gh_r700_em0f64_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  return b && b->model && gh_r700_em0f64_lender(b->model->enemy_entry, b->work) && !start && !blend &&
         !flags && (gh_r702_word(b->model->root.bytes + 0x2f4) & 65535u) == 0x6400 &&
         b->model->root.bytes[0x2f6] <= 1 && !b->model->root.bytes[0x2f7] &&
         mot == gh_r702_word(b->resource + 0x1054) && seq == gh_r702_word(b->resource + 0x1058);
}
/*23A300 selector21: the same acquired MD3 lends Gene its live/dead pair. */
static inline int gh_r700_em0f64_player_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!b || !b->model || b->model->enemy_entry || b->model->native_identity != b->model ||
      !b->model->root.bytes || b->model->root.size < GH_TITLE_PLAYER_BYTES ||
      gh_r702_word(b->model->root.bytes + 0x214) != 0x41d220 ||
      (gh_r702_word(b->model->root.bytes + 0x2f4) & 65535u) != 0x1a01 || b->model->root.bytes[0x2f6] > 1 ||
      b->model->root.bytes[0x2f7] || start || blend || flags || !b->borrowed_resource_owner ||
      !b->borrowed_resource_entry || !b->borrowed_resource_pools || !b->borrowed_resource_handle)
    return 0;
  const gh_enemy_entry *e = b->borrowed_resource_entry;
  void *registered = NULL;
  if (!gh_r700_em0f64_lender(e, b->work) || b->model->work != b->work ||
      b->borrowed_resource_owner != &e->initialize.model.model || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.size || e->b.pools != b->borrowed_resource_pools ||
      e->handle != b->borrowed_resource_handle ||
      gh_room_object_lookup(e->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &registered) ||
      registered != &e->object)
    return 0;
  const unsigned row = (int16_t)(gh_r702_word(b->model->root.bytes + 0x548) >> 16) > 0 ? 0x1064 : 0x106c;
  return mot == gh_r702_word(b->resource + row) && seq == gh_r702_word(b->resource + row + 4);
}
static inline int gh_r700_em0f64_player_bound(const gh_actor_motion *m)
{
  if (!m || !m->b.model || m->b.model->motion_owner != m || !m->bound || !m->complete ||
      !m->sequence_valid ||
      !gh_r700_em0f64_player_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                        m->blend_frames, m->flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return c->complete && c->release_previous && c->model == m->b.model && c->work == m->b.work &&
         c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && !c->blend_frames && !c->flags;
}
#endif
