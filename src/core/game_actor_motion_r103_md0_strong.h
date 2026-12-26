#ifndef GH_GAME_ACTOR_MOTION_R103_MD0_STRONG_H
#define GH_GAME_ACTOR_MOTION_R103_MD0_STRONG_H
#include "game_actor_motion.h"
#include <string.h>
static inline uint32_t gh_r103_md0_strong_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline uint16_t gh_r103_md0_strong_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Actual amplified Give07 has already committed6/8 and preserved the
 * native HP ledger. This own-MD certificate survives the transient Take. */
static inline int gh_r103_md0_strong_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_actor_motion_registered_arena_md0_counter(b) || b->resource_bytes < 0x548 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r103_md0_strong_half(p + 0x54a), power = gh_r103_md0_strong_word(p + 0x17b4);
  return hp && hp < 0x8000 && (power == 6 || power == 8) &&
         gh_r103_md0_strong_word(p + 0x17ac) == hp + power &&
         hp + power <= gh_r103_md0_strong_half(p + 0x548) &&
         gh_r103_md0_strong_word(p + 0x16d0) == 0x04200002u &&
         gh_r103_md0_strong_word(p + 0x16d4) == 0x08000000u && !gh_r103_md0_strong_word(p + 0x6ec) &&
         !gh_r103_md0_strong_word(p + 0x6f0) && !gh_r103_md0_strong_word(p + 0x708) && p[0x17b9] == 1 &&
         p[0x17ba] == 1 && p[0x17bb] == 1 && p[0x17bc] == 1 && p[0x17bd] == 1;
}
static inline unsigned gh_r103_md0_strong_row(const gh_actor_motion *m)
{
  if (!m || !gh_r103_md0_strong_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 2 || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes)
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const gh_actor_motion_invocation *c = &m->original_call;
  const unsigned mirror = 2u * p[0x17c3];
  if (!c->complete || !c->release_previous || c->model != m->b.model || c->work != m->b.work ||
      c->resource != r || c->resource_bytes != m->b.resource_bytes ||
      c->motion_offset != m->motion.offset || c->candidate_offset != m->sequence_offset ||
      c->start_frame_bits || c->blend_frames != 2 || c->flags != m->flags)
    return 0;
  static const uint16_t rows[] = {0x2e0, 0x2e8, 0x540};
  for (unsigned i = 0; i < 3; i++)
    if (m->flags == ((i == 2 ? 0x40u : 0u) | mirror) &&
        m->motion.offset == gh_r103_md0_strong_word(r + rows[i]) &&
        m->sequence_offset == gh_r103_md0_strong_word(r + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r103_md0_strong_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                size_t sequence, uint32_t start, unsigned blend,
                                                uint16_t flags)
{
  if (!gh_r103_md0_strong_paid(b) || start || blend != 2)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if (gh_r103_md0_strong_half(p + 0x2f4) != 0x101 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned mirror = 2u * p[0x17c3];
  if (p[0x2f6] >= 2)
    return flags == (0x40u | mirror) && motion == gh_r103_md0_strong_word(r + 0x540) &&
           sequence == gh_r103_md0_strong_word(r + 0x544);
  return flags == mirror &&
         ((motion == gh_r103_md0_strong_word(r + 0x2e0) &&
           sequence == gh_r103_md0_strong_word(r + 0x2e4)) ||
          (motion == gh_r103_md0_strong_word(r + 0x2e8) && sequence == gh_r103_md0_strong_word(r + 0x2ec)));
}
#endif
