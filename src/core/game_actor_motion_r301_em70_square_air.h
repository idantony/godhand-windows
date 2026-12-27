#ifndef GH_R301_EM70_SQUARE_AIR_H
#define GH_R301_EM70_SQUARE_AIR_H
#include "game_actor_motion_r101_md3_square_death.h"
/* Original 440700/4408C0/440CE0: paid D08 SEQ20 -> EB4/EBC. */
static inline int gh_r301_em70_square_air_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || e->b.work != b->work || b->work->room != 0x301 || e->request.entry_number > 4 ||
      e->request.object_kind != 0x270 || e->request.flags || e->request.appearance ||
      !gh_enemy_entry_model_has_registered_resource(m) || m != &e->initialize.model.model ||
      !e->resource.file_extent_known || e->resource.file_extent != 5085312u || e->resource.kind != 0x270 ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_handle ||
      b->borrowed_resource_pools || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 37)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned dep = gh_r101_md3_dead_w(p + 0x564), hp = gh_r101_md3_dead_w(p + 0x17ac);
  const unsigned power = gh_r101_md3_dead_w(p + 0x17b4);
  return gh_enemy_mixed_matches_runtime(&e->request, b->work->room, dep) && dep >= 0x270 && dep <= 0x274 &&
         e->initialize.model.occurrence == (dep == 0x274) &&
         gh_r101_md3_dead_h(p + 0x640) == e->request.entry_number &&
         gh_r101_md3_dead_w(p + 0x1648) == e->request.dependency_kind &&
         gh_r101_md3_dead_w(p + 0x164c) == e->request.dependency_flags && !gh_r101_md3_dead_w(p + 0x1644) &&
         gh_r101_md3_dead_h(p + 0x2fe) == 0x270 && gh_r101_md3_dead_h(p + 0x2f4) == 0x801 &&
         p[0x2f6] <= 3 && p[0x2f7] == 1 && p[0x17c3] <= 1 && !gh_r101_md3_dead_h(p + 0x54a) && hp &&
         hp <= power && hp <= gh_r101_md3_dead_h(p + 0x548) && (power == 3 || power == 4 || power == 6) &&
         !gh_r101_md3_dead_w(p + 0x6ec) && !gh_r101_md3_dead_w(p + 0x6f0) &&
         !gh_r101_md3_dead_w(p + 0x700) && !gh_r101_md3_dead_w(p + 0x704);
}
static inline unsigned gh_r301_em70_square_air_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em70_square_air_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 3 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[2] = {0xeb4, 0xebc}, frames[2] = {31, 19};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_r101_md3_dead_w(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r101_md3_dead_w(m->b.resource + rows[i] + 4) &&
        m->motion.frames == frames[i])
      return rows[i];
  return 0;
}
static inline int gh_r301_em70_square_air_predecessor(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em70_square_air_resource(&m->b) || m->motion.frames != 40 || !m->bound ||
      !m->complete || !m->sequence_valid || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->b.model->motion_owner != m ||
      !((m->blend_frames == 10 && !m->flags && !m->start_frame_bits &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0)) ||
        (m->blend_frames == 3 && m->flags == 0x40 &&
         (m->start_frame_bits == 0 || m->start_frame_bits == 0x40c00000u) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0x40, 1, m->start_frame_bits))) ||
      m->motion.offset != gh_r101_md3_dead_w(m->b.resource + 0xd08) ||
      m->sequence_offset != gh_r101_md3_dead_w(m->b.resource + 0xd0c) || !isfinite(m->sequence_time) ||
      m->sequence_time < 0 || m->sequence_time >= 40)
    return 0;
  uint16_t count, flags;
  const uint8_t *p = m->b.model->root.bytes;
  const uint8_t *intervals = gh_twin_sample_intervals(m, p, 1, &count, &flags);
  return intervals && count == 2 && flags == 0x20 && isfinite(m->sequence_window) &&
         m->sequence_window >= 0 &&
         gh_actor_sequence_interval_mask(intervals, count, m->sequence_time, m->sequence_window) == flags;
}
static inline int gh_r301_em70_square_air_parameters(const gh_actor_motion_bindings *b, uint32_t motion,
                                                     uint32_t sequence, uint32_t start, unsigned blend,
                                                     unsigned flags, unsigned sample)
{
  if (start || blend != 3 || !gh_r301_em70_square_air_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r101_md3_dead_w(p + 0x2f4) & 0xff00ffffu) != 0x01000801u || p[0x2f6] > 3 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = p[0x2f6] == sample + 2 ? 0xebc : 0xeb4;
  return (p[0x2f6] == sample || p[0x2f6] == sample + 2 || (sample && p[0x2f6] == 2)) &&
         motion == gh_r101_md3_dead_w(b->resource + row) &&
         sequence == gh_r101_md3_dead_w(b->resource + row + 4);
}
#endif
