#ifndef GH_R700_EM0D25_H
#define GH_R700_EM0D25_H
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r700_em0d_resource.h"
/*2276B0's five actually issued calls survive selector publication in
 *the shared209B28 tail. This receipt does not authorize a new C1 call. */
static inline unsigned gh_r700_em0d25_issued_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0d25_owner(&m->b) || !m->b.model || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || (m->flags & ~2u) ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  static const struct {
    uint16_t row;
    uint8_t blend, frames;
  } calls[] = {{0x1f10, 10, 44}, {0x1f18, 3, 39}, {0x1f2c, 10, 61}, {0x1f24, 10, 40}, {0x1f34, 3, 54}};
  for (unsigned i = 0; i < sizeof(calls) / sizeof(*calls); i++)
    if (m->blend_frames == calls[i].blend && m->motion.frames == calls[i].frames &&
        m->motion.offset == gh_r702_word(m->b.resource + calls[i].row) &&
        m->sequence_offset == gh_r702_word(m->b.resource + calls[i].row + 4))
      return calls[i].row;
  return 0;
}
/* EM0D uses the original EM0A wait tables in its own registered MD1. */
static inline unsigned gh_r700_em0d_wait_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0d25_owner(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || m->b.model->root.bytes[0x17c3] > 1 ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  for (unsigned row = 0xb84; row < 0xbcc; row += 8)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row))
      return row;
  return 0;
}
static inline int gh_r700_em0d_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em0d25_owner(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 65535u;
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  for (unsigned row = 0xb84; row < (state == 0x6c00 ? 0xbb4u : 0xbccu); row += 8)
    if (gh_r702_pair(b, mot, seq, row))
      return 1;
  return 0;
}
static inline int gh_r700_em0d25_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if(gh_r700_em0d_wait_parameters(b,mot,seq,start,blend,flags))return 1;
  if (!gh_r700_em0d25_owner(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if ((gh_r702_word(p + 0x2f4) & 65535u) != 0x2500u || phase > 9 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned rows[] = {0x1f10, 0x1f18, 0x1f2c, 0x1f24, 0x1f34};
  const unsigned row = rows[phase / 2];
  return blend == ((phase / 2 == 1 || phase / 2 == 4) ? 3u : 10u) &&
         mot == gh_r702_word(b->resource + row) && seq == gh_r702_word(b->resource + row + 4);
}
#endif
