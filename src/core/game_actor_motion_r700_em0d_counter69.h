#ifndef GH_GAME_ACTOR_MOTION_R700_EM0D_COUNTER69_H
#define GH_GAME_ACTOR_MOTION_R700_EM0D_COUNTER69_H
#include "game_actor_motion_r700_em0d_hurt.h"
/* Native D140 refunds the actual Take HP before variant-one69. The
 * variant-zero recovery keeps the paid ledger. Both use the same ownMD1. */
static inline int gh_r700_em0d_counter_receipt(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_em0d25_owner(b) && !gh_r700_em24_recovery_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] | (unsigned)p[0x54b] << 8, before = gh_em0d_hurt_word(p + 0x17ac);
  const unsigned power = gh_em0d_hurt_word(p + 0x17b4);
  if (!hp || hp >= 0x8000u || !before || before > (unsigned)(p[0x548] | (unsigned)p[0x549] << 8) ||
      (power != 10 && power != 20) || gh_em0d_hurt_word(p + 0x17a4) < power ||
      gh_em0d_hurt_word(p + 0x17a8) < power || p[0x17c3] > 1 || gh_em0d_hurt_word(p + 0x6e4) ||
      gh_em0d_hurt_word(p + 0x6e8) || gh_em0d_hurt_word(p + 0x6ec) || gh_em0d_hurt_word(p + 0x6f0) ||
      gh_em0d_hurt_word(p + 0x708))
    return 0;
  if (hp == before)
    return gh_em0d_hurt_word(p + 0x17c4) == UINT32_MAX && !p[0x17c8] && !p[0x17c9] && p[0x17bf] <= 2;
  return before == hp + power;
}
static inline unsigned gh_r700_em0d_counter_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0d_counter_receipt(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  if (m->flags != 2u * p[0x17c3])
    return 0;
  if (gh_r700_em24_recovery_binding(&m->b)) {
    const unsigned row = m->blend_frames == 3 ? 0x17d8u : m->blend_frames == 10 ? 0x17e8u : 0;
    return row && m->motion.offset == gh_em0d_hurt_word(r + row) &&
                   m->sequence_offset == gh_em0d_hurt_word(r + row + 4)
               ? row
               : 0;
  }
  if (m->blend_frames == 3 && m->motion.offset == gh_em0d_hurt_word(r + 0xb74) &&
      m->sequence_offset == gh_em0d_hurt_word(r + 0xb78))
    return 0xb74;
  if (m->blend_frames == 10 && m->motion.offset == gh_em0d_hurt_word(r + 0xb7c) &&
      m->sequence_offset == gh_em0d_hurt_word(r + 0xb80))
    return 0xb7c;
  return 0;
}
static inline int gh_r700_em0d_counter_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                  uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em0d_counter_receipt(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((gh_em0d_hurt_word(p + 0x2f4) & 65535u) != 0x6900u || p[0x2f6] > 3 || p[0x2f7] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const int em24=gh_r700_em24_recovery_binding(b);
  const unsigned row = p[0x2f6] >= 2 ? (em24?0x17e8u:0xb7cu) : (em24?0x17d8u:0xb74u);
  return blend == (p[0x2f6] >= 2 ? 10u : 3u) && mo == gh_em0d_hurt_word(r + row) &&
         se == gh_em0d_hurt_word(r + row + 4);
}
#endif
