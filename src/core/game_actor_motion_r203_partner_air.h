#ifndef GH_GAME_ACTOR_MOTION_R203_PARTNER_AIR_H
#define GH_GAME_ACTOR_MOTION_R203_PARTNER_AIR_H
#include "game_actor_motion.h"
#include <string.h>
static inline __attribute__((unused)) uint32_t gh_r203_air_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline __attribute__((unused)) unsigned gh_r203_air_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Retain the actual paid ledger and own MD after the transient Take is cleared. */
static inline __attribute__((unused)) int gh_r203_partner_air_resource(const gh_actor_motion_bindings *b)
{
  if (!b || (!gh_actor_motion_r203_em08_binding(b) && !gh_actor_motion_r203_em1c_binding(b)))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned before = gh_r203_air_word(p + 0x17ac), hp = gh_r203_air_half(p + 0x54a);
  return p[0x17c3] <= 1 && gh_r203_air_word(p + 0x17b4) == 3 && before &&
         before <= gh_r203_air_half(p + 0x548) && hp == (before > 3 ? before - 3 : 0);
}
static inline __attribute__((unused)) unsigned gh_r203_partner_air_row(const gh_actor_motion *m)
{
  if (!m || !gh_r203_partner_air_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned base = gh_actor_motion_r203_em1c_binding(&m->b) ? 0x12d8 : 0x1710;
  static const uint8_t frames[2][3] = {{46, 25, 25}, {31, 29, 27}};
  const unsigned shield = base == 0x12d8;
  for (unsigned i = 0; i < 3; i++) {
    const unsigned row = base + 8 * i;
    if (m->motion.frames == frames[shield][i] &&
        m->motion.offset == gh_r203_air_word(m->b.resource + row) &&
        m->sequence_offset == gh_r203_air_word(m->b.resource + row + 4))
      return row;
  }
  return 0;
}
static inline __attribute__((unused)) int gh_r203_partner_air_parameters(const gh_actor_motion_bindings *b,
                                                                         size_t motion, size_t seq,
                                                                         uint32_t start, uint32_t blend,
                                                                         uint16_t flags)
{
  if (!gh_r203_partner_air_resource(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r203_air_half(p + 0x2f4) != 0x801 || p[0x2f7] != 1 || p[0x2f6] > 5 || flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = (gh_actor_motion_r203_em1c_binding(b) ? 0x12d8 : 0x1710) + 8 * (p[0x2f6] / 2);
  return motion == gh_r203_air_word(b->resource + row) && seq == gh_r203_air_word(b->resource + row + 4);
}
int gh_enemy_r203_partner_air_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif
