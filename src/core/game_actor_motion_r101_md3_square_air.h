#ifndef GH_R101_MD3_SQUARE_AIR_H
#define GH_R101_MD3_SQUARE_AIR_H
#include "game_actor_motion_r101_md3_square_death.h"
#include "game_actor_motion_r101_em0f_getup.h"
/* Give07 caught in authored D08 SEQ20:20B960->4314D8->20B9F0.
 * 4408C0/440CE0 preserve native20F's EB4/EBC rows, not MD0 A68/A70. */
static inline int gh_r101_md3_square_air_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r101_em0f_getup_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  /* The airborne branch marks bit 10000 before the first 157C18 sample. */
  return !gh_r101_md3_dead_h(p + 0x54a) && gh_r101_md3_dead_w(p + 0x17b4) == 3 &&
         gh_r101_md3_dead_w(p + 0x17ac) > 0 && gh_r101_md3_dead_w(p + 0x17ac) <= 3 &&
         gh_r101_md3_dead_w(p + 0x17ac) <= gh_r101_md3_dead_h(p + 0x548) &&
         !gh_r101_md3_dead_w(p + 0x6ec) && (gh_r101_md3_dead_w(p + 0x16d0) & ~0x10700u) == 0x24200002u &&
         (gh_r101_md3_dead_w(p + 0x16d4) & ~0x01000403u) == 0x08000000u;
}
static inline unsigned gh_r101_md3_square_air_row(const gh_actor_motion *m)
{
  if (!m || !gh_r101_md3_square_air_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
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
static inline int gh_r101_md3_square_air_predecessor(const gh_actor_motion *m)
{
  if (!m || !gh_r101_md3_square_air_resource(&m->b) || m->motion.frames != 40 || m->blend_frames != 3 ||
      (m->flags & ~2u) != 0x40 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0x42, 1, 0) ||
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
static inline int gh_r101_md3_square_air_parameters(const gh_actor_motion_bindings *b, uint32_t motion,
                                                    uint32_t sequence, uint32_t start, unsigned blend,
                                                    unsigned flags, unsigned sample)
{
  if (start || blend != 3 || !gh_r101_md3_square_air_resource(b))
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
