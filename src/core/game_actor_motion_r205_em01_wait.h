#ifndef GH_GAME_ACTOR_MOTION_R205_EM01_WAIT_H
#define GH_GAME_ACTOR_MOTION_R205_EM01_WAIT_H
#include "game_actor_motion_r205_em1a.h"
static inline __attribute__((unused)) int gh_r205_em01_wait_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x205 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || m->pools != e->b.pools ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || !m->parts_ready ||
      m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205) || e->request.object_kind != 0x201 ||
      e->request.dependency_kind != 0x201 || e->request.dependency_flags || e->request.appearance != 4 ||
      e->initialize.model.occurrence != 1 || e->resource.kind != 0x201 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5101120u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned stamp = e->request.entry_number;
  return (stamp == 5 || stamp == 11) && e->request.flags == (stamp == 5 ? 0u : 0x40000000u) &&
         e->object.view.original_vtable214 == 0x4479c8 && gh_r200_1a_word(p + 0x214) == 0x4479c8 &&
         gh_r200_1a_half(p + 0x2fe) == 0x201 && gh_r200_1a_word(p + 0x564) == 0x201 &&
         gh_r200_1a_half(p + 0x640) == stamp && p[0x1651] == stamp && p[0x1650] == 4 && p[0x17c3] <= 1 &&
         gh_r200_1a_word(p + 0x1644) == e->request.flags && gh_r200_1a_word(p + 0x1648) == 0x201 &&
         !gh_r200_1a_word(p + 0x164c) && !gh_r200_1a_word(p + 0x6ec) && !gh_r200_1a_word(p + 0x6f0);
}
static inline __attribute__((unused)) unsigned gh_r205_em01_wait_row(const gh_actor_motion *m)
{
  if (!m || (!gh_r205_em1a_resource(&m->b) && !gh_r205_em01_wait_resource(&m->b)) ||
      m->b.model->motion_owner != m || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned state = gh_r200_1a_half(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7])
    return 0;
  if (gh_r205_em1a_resource(&m->b)) {
    const unsigned row = gh_r205_em1a_motion_row(m);
    return row == 0x13e8 || row == 0x13f0 ? row : 0;
  }
  static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  static const uint8_t frames[] = {26, 41, 51, 36, 91, 73};
  for (unsigned i = 0; i < 6; i++)
    if ((state == 0x6c00 || rows[i] != 0x3e4) && m->motion.frames == frames[i] &&
        m->motion.offset == gh_r200_1a_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r200_1a_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline __attribute__((unused)) int gh_r205_em01_wait_parameters(const gh_actor_motion_bindings *b,
                                                                       size_t mot, size_t seq,
                                                                       uint32_t start, unsigned blend,
                                                                       uint16_t flags)
{
  if (!gh_r205_em01_wait_resource(b) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r200_1a_half(p + 0x2f4);
  if ((mode != 0x6b00 && mode != 0x6c00) || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  for (unsigned i = 0; i < 6; i++)
    if ((mode == 0x6c00 || rows[i] != 0x3e4) && gh_r205_em1a_pair(b, mot, seq, rows[i]))
      return 1;
  return 0;
}
#endif
