#ifndef GH_GAME_ACTOR_MOTION_R500_EM0E_WAIT_H
#define GH_GAME_ACTOR_MOTION_R500_EM0E_WAIT_H
#include "game_actor_motion_r500_em0e.h"
#include "game_enemy_recovery_rows.h"
#include "game_actor_motion_call.h"
static inline unsigned gh_r500_em0e_wait_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r500_em0e_resource(b))
    return 0;
  const unsigned dep = gh_r500_word(b->model->root.bytes + 0x564), md2 = dep == 0x20a || dep == 0x245;
  if (md2)
    return gh_md2_wait_pair(b->resource, b->resource_bytes, mot, seq, 0);
  for (unsigned row = 0x3c4; row < 0x3f4; row += 8)
    if (mot == gh_r500_word(b->resource + row) && seq == gh_r500_word(b->resource + row + 4))
      return row;
  return 0;
}
static inline int gh_r500_em0e_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 10 || !gh_r500_em0e_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r500_half(p + 0x2f4), row = gh_r500_em0e_wait_pair(b, mot, seq);
  return row && (state == 0x6b00 || state == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && (state == 0x6b00 ? row != 0x3e4 : (row < 0xb84 || row < 0xbb4));
}
static inline unsigned gh_r500_em0e_wait_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r500_em0e_resource(&m->b) ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r500_em0e_wait_pair(&m->b, m->motion.offset, m->sequence_offset);
  static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec, 0xb84, 0xb8c,
                                  0xb94, 0xb9c, 0xba4, 0xbac, 0xbb4, 0xbbc, 0xbc4};
  static const uint16_t frames[] = {26, 41, 51, 36, 91, 73, 126, 129, 156, 127, 147, 101, 61, 61, 141};
  for (unsigned i = 0; i < 15; i++)
    if (row == rows[i])
      return m->motion.frames == frames[i] ? row : 0;
  return 0;
}
int gh_enemy_r500_em0e_wait_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif
