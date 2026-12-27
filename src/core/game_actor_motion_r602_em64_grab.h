#ifndef GH_GAME_ACTOR_MOTION_R602_EM64_GRAB_H
#define GH_GAME_ACTOR_MOTION_R602_EM64_GRAB_H
#include "game_actor_motion_r602_em64_wait.h"
static inline int gh_r602_em64_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  return gh_r602_em64_attack_resource(b) && !start && blend == 10 && !flags &&
         mot == gh_late_take_word(b->resource + 0x33c0) &&
         (seq == gh_late_take_word(b->resource + 0x33c4) || seq == gh_late_take_word(b->resource + 0x33c8));
}
static inline unsigned gh_r602_em64_grab_row(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->bound && m->complete && m->sequence_valid &&
                 m->motion.frames == 66 &&
                 gh_r602_em64_grab_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
                 gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0)
             ? 0x33c0u
             : 0;
}
static inline const uint8_t *gh_r602_em64_grab_effect_record(const gh_actor_motion *m)
{
  const unsigned row = gh_r602_em64_grab_row(m);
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
  const unsigned frames[2] = {13u, 36u};
  const uint8_t *found = NULL;
  for (unsigned i = 0; i < 2; i++) {
    const uint8_t expected[12] = {
        255, 255, 255, 255, (uint8_t)frames[i], 0, 0, 0xbc, 1, (uint8_t)(i ? 25 : 35), 1, 0};
    const uint8_t *fx = seq + off + 12 * i;
    if (memcmp(fx, expected, 12))
      return NULL;
    if (gh_late_take_word(p + 0x3b8) == (0x100u + (i ? 25u : 35u)) && m->sequence_time >= frames[i] &&
        m->sequence_time < frames[i] + m->sequence_window)
      found = fx;
  }
  return found;
}
#endif
