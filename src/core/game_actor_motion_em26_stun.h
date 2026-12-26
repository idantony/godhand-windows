#ifndef GH_GAME_ACTOR_MOTION_EM26_STUN_H
#define GH_GAME_ACTOR_MOTION_EM26_STUN_H
#include "game_actor_motion_em26_32.h"
/*442670[226-205] ->25824C/F1C;442860[226-202] ->25899C/CF8.*/
static inline int gh_em26_stun_resource(const gh_actor_motion_bindings *b)
{
  return gh_em26_32_resource(b);
}
static inline unsigned gh_em26_stun_row(const gh_actor_motion *m)
{
  if (!m || !gh_em26_stun_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  if (m->blend_frames == 3 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xf1c))
    return 0xf1c;
  if (m->blend_frames == 10 && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xcf8))
    return 0xcf8;
  return 0;
}
static inline int gh_em26_stun_bound(const gh_actor_motion *m)
{
  return gh_em26_stun_row(m) != 0;
}
static inline int gh_em26_stun_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_em26_stun_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if ((gh_r702_word(p + 0x2f4) & 65535u) != 0xf01 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  return ((phase <= 1 && blend == 3 && gh_r702_pair(b, mot, seq, 0xf1c)) ||
          ((phase == 8 || phase == 9) && blend == 10 && gh_r702_pair(b, mot, seq, 0xcf8)));
}
#endif
