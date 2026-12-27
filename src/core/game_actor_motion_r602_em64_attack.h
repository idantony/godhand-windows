#ifndef GH_GAME_ACTOR_MOTION_R602_EM64_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R602_EM64_ATTACK_H
#include "game_actor_motion_late_take.h"
static inline int gh_r602_em64_attack_resource(const gh_actor_motion_bindings *b)
{
  const gh_late_boss *p = b ? gh_late_take_profile(b->model) : NULL;
  const gh_enemy_entry *e = p ? b->model->enemy_entry : NULL;
  return p && p->dependency == 0x264 && b->model->work->room == 0x602 && e &&
         e->resource.file_extent == 1579712 && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known;
}
static inline unsigned gh_r602_em64_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  const unsigned rows[] = {0x328c, 0x32b8};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_late_take_word(r + rows[i]) &&
        (m->sequence_offset == gh_late_take_word(r + rows[i] + 4) ||
         m->sequence_offset == gh_late_take_word(r + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline int gh_r602_em64_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r602_em64_attack_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if (p[0x2f4] || p[0x2f5] != 0x15 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned rows[] = {0x328c, 0x32b8};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_late_take_word(r + rows[i]) &&
        (seq == gh_late_take_word(r + rows[i] + 4) || seq == gh_late_take_word(r + rows[i] + 8)))
      return 1;
  return 0;
}
/*435940[264-200]/435B40[264-200] ->21447C/214628. */
static inline unsigned gh_r602_em64_turn_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || m->flags || m->blend_frames != 5 ||
      m->motion.frames != 36 || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {0x327c, 0x3284};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_late_take_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_late_take_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r602_em64_turn_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r602_em64_attack_resource(b) || start || blend != 5 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_late_take_word(p + 0x2f4) & 65535u) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3])
    return 0;
  return (mo == gh_late_take_word(b->resource + 0x327c) && se == gh_late_take_word(b->resource + 0x3280)) ||
         (mo == gh_late_take_word(b->resource + 0x3284) && se == gh_late_take_word(b->resource + 0x3288));
}
static inline const uint8_t *gh_r602_em64_turn_effect_record(const gh_actor_motion *m)
{
  const unsigned row = gh_r602_em64_turn_row(m);
  if (!row)
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80u) ||
      (gh_late_take_word(p + 0x3ae) & 65535u) != 1 || gh_late_take_word(p + 0x3b0) != 0x1bcu ||
      gh_late_take_word(p + 0x3b4) != UINT32_MAX || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      at > n || n - at < 32)
    return NULL;
  const uint8_t *seq = r + at;
  uint16_t off, count;
  memcpy(&off, seq + 0x14, 2);
  memcpy(&count, seq + 0x16, 2);
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || count != 2 || off < 32 || off > n - at ||
      n - at - off < 24)
    return NULL;
  const unsigned frames[2] = {row == 0x327c ? 13u : 14u, row == 0x327c ? 27u : 25u};
  const uint8_t *found = NULL;
  for (unsigned i = 0; i < 2; i++) {
    const uint8_t expected[12] = {
        255, 255, 255, 255, (uint8_t)frames[i], 0, 0, 0xbc, 1, (uint8_t)(i ? 35 : 25), 1, 0};
    const uint8_t *fx = seq + off + 12 * i;
    if (memcmp(fx, expected, 12))
      return NULL;
    if (gh_late_take_word(p + 0x3b8) == (0x100u + (i ? 35u : 25u)) && m->sequence_time >= frames[i] &&
        m->sequence_time < frames[i] + m->sequence_window)
      found = fx;
  }
  return found;
}
/*4398E0[264-209] ->231D44: original four rear-attack pairs. */
static inline unsigned gh_r602_em64_reverse_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || m->flags || m->blend_frames != 3 ||
      m->motion.frames != 61 || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {0x32c4, 0x32d0, 0x32e8, 0x32f4};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_late_take_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_late_take_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_late_take_word(m->b.resource + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline int gh_r602_em64_reverse_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r602_em64_attack_resource(b) || start || blend != 3 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_late_take_word(p + 0x2f4) & 65535u) != 0x4400 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3])
    return 0;
  const unsigned rows[] = {0x32c4, 0x32d0, 0x32e8, 0x32f4};
  for (unsigned i = 0; i < 4; i++)
    if (mo == gh_late_take_word(b->resource + rows[i]) &&
        (se == gh_late_take_word(b->resource + rows[i] + 4) ||
         se == gh_late_take_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline const uint8_t *gh_r602_em64_reverse_effect_record(const gh_actor_motion *m)
{
  const unsigned row = gh_r602_em64_reverse_row(m);
  if (!row)
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80u) ||
      (gh_late_take_word(p + 0x3ae) & 65535u) != 1 || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      at > n || n - at < 32)
    return NULL;
  const unsigned hot = at == gh_late_take_word(r + row + 8),
                 count = row == 0x32c4 || row == 0x32d0 ? 2u : 1u;
  const unsigned first = row == 0x32c4 ? 12u : row == 0x32d0 ? 14u : row == 0x32e8 ? 18u : 20u;
  const uint8_t *seq = r + at;
  uint16_t off, actual;
  memcpy(&off, seq + 0x14, 2);
  memcpy(&actual, seq + 0x16, 2);
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || actual != count || off < 32 || off > n - at ||
      n - at - off < 12 * count)
    return NULL;
  const uint8_t *found = NULL;
  for (unsigned i = 0; i < count; i++) {
    uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0xbc, (uint8_t)(first + hot), 255, 7, 0};
    if (i) {
      memset(expected, 255, 4);
      expected[4] = 24;
      expected[8] = (uint8_t)(row == 0x32c4 ? 0x22 : 0x23);
      expected[10] = 5;
    }
    const uint8_t *fx = seq + off + 12 * i;
    if (memcmp(fx, expected, 12))
      return NULL;
    const unsigned frame = i ? 24u : 0u;
    if (gh_late_take_word(p + 0x3b0) == (0xbcu | ((unsigned)fx[8] << 8)) &&
        gh_late_take_word(p + 0x3b4) == gh_late_take_word(fx) &&
        gh_late_take_word(p + 0x3b8) == (0xffu | ((unsigned)fx[10] << 8)) && m->sequence_time >= frame &&
        m->sequence_time < frame + m->sequence_window)
      found = fx;
  }
  return found;
}
#endif
