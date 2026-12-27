#ifndef GH_R200_EM1A_STUN_H
#define GH_R200_EM1A_STUN_H
#include "game_actor_motion_r200_em1a_square.h"
/* The paid native Square keeps its real MD owner through010F. */
static inline int gh_r200_em1a_stun_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r200_em1a_square_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r200_sq_half(p + 0x54a), paid = gh_r200_sq_word(p + 0x17b4);
  return hp && hp < 0x8000 && p[0x17c3] <= 1 && gh_r200_sq_word(p + 0x17ac) == hp + paid &&
         hp + paid <= gh_r200_sq_half(p + 0x548) &&
         (paid == 3 || (paid == 6 && gh_r200_em1a_amplified_square_receipt(b))) && p[0x17b9] == 1 &&
         !p[0x17ba] && p[0x17bb] == 1 && !p[0x17bc] && p[0x17bd] == 1;
}
static inline int gh_r200_em1a_stun_pair(const gh_actor_motion *m, unsigned row, unsigned blend)
{
  if (!m || !gh_r200_em1a_stun_resource(&m->b) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != blend ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return m->motion.offset == gh_r200_sq_word(m->b.resource + row) &&
         m->sequence_offset == gh_r200_sq_word(m->b.resource + row + 4);
}
static inline unsigned gh_r200_em1a_stun_row(const gh_actor_motion *m)
{
  if (m && m->motion.frames == 111 && gh_r200_em1a_stun_pair(m, 0x1348, 3))
    return 0x1348;
  if (m && m->motion.frames == 121 && gh_r200_em1a_stun_pair(m, 0x10a8, 10))
    return 0x10a8;
  return 0;
}
static inline int gh_r200_em1a_stun_bound(const gh_actor_motion *m)
{
  return gh_r200_em1a_stun_row(m) != 0;
}
static inline int gh_r200_em1a_stun_prior(const gh_actor_motion *m)
{
  const unsigned rows[] = {0x1238, 0x1240, 0x1248, 0x1250};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (gh_r200_em1a_stun_pair(m, rows[i], 2))
      return 1;
  return 0;
}
static inline int gh_r200_em1a_stun_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r200_em1a_stun_resource(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if (gh_r200_sq_half(p + 0x2f4) != 0xf01 || p[0x2f7] || (phase != 0 && phase != 8))
    return 0;
  const unsigned row = phase == 8 ? 0x10a8 : 0x1348;
  return blend == (phase == 8 ? 10u : 3u) && mo == gh_r200_sq_word(b->resource + row) &&
         se == gh_r200_sq_word(b->resource + row + 4);
}
#endif
