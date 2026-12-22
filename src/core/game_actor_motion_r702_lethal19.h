#ifndef GH_R702_LETHAL19_RECOIL_H
#define GH_R702_LETHAL19_RECOIL_H
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r702_em09.h"
#include "game_actor_motion_r702_em25.h"
/* 43E860[228-205]=24F958; 43EA40[228-205]=250210.
 * The armed 43E790[228-227]=24F74C bypasses random weapon drop. */
static inline int gh_r702_19_recoil_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t sequence, uint32_t start, unsigned blend,
                                               uint16_t flags)
{
  if ((!gh_r702_native_binding(b) && !gh_r702_em09_binding(b)) ||
      (!gh_r702_armed_binding(b) && !gh_r702_plain_binding(b) && !gh_r702_em25_binding(b) &&
       !gh_r702_em24_binding(b) && !gh_r702_em09_binding(b) && !gh_r702_md2_binding(b)))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r702_word(p + 0x2f4) % 0x10000u != 0x301 || p[0x2f6] > 3 || p[0x2f7] || p[0x54a] || p[0x54b] ||
      !gh_r702_word(p + 0x17ac) || (gh_r702_word(p + 0x17b4) != 10 && gh_r702_word(p + 0x17b4) != 20) ||
      gh_r702_word(p + 0x17ac) > gh_r702_word(p + 0x17b4) || p[0x17c3] > 1 || start ||
      flags != 2u * p[0x17c3])
    return 0;
  if (gh_r702_md2_binding(b)) {
    const unsigned base = p[0x2f6] >= 2 ? 0xa10u : 0x9f8u;
    if (blend != (p[0x2f6] >= 2 ? 5u : 2u))
      return 0;
    return gh_r702_pair(b, motion, sequence, base) || gh_r702_pair(b, motion, sequence, base + 8) ||
           gh_r702_pair(b, motion, sequence, base + 16);
  }
  if ((gh_r702_em24_binding(b)||gh_r702_em09_binding(b))) {
    if (blend == 2 && p[0x2f6] <= 2)
      return gh_r702_pair(b, motion, sequence, 0x16b0) || gh_r702_pair(b, motion, sequence, 0x16b8);
    if (blend == 5 && p[0x2f6] >= 2)
      return gh_r702_pair(b, motion, sequence, 0x16c0) || gh_r702_pair(b, motion, sequence, 0x16c8);
    return 0;
  }
  if (gh_r702_em25_binding(b)) {
    if (blend == 2 && p[0x2f6] <= 2)
      return gh_r702_pair(b, motion, sequence, 0x1270) || gh_r702_pair(b, motion, sequence, 0x1278) ||
             gh_r702_pair(b, motion, sequence, 0x1280);
    if (blend == 5 && p[0x2f6] >= 2)
      return gh_r702_pair(b, motion, sequence, 0x1288) || gh_r702_pair(b, motion, sequence, 0x1290);
    return 0;
  }
  if (blend == 2 && p[0x2f6] <= 2)
    return gh_r702_pair(b, motion, sequence, 0x548) || gh_r702_pair(b, motion, sequence, 0x550) ||
           gh_r702_pair(b, motion, sequence, 0x558);
  if (blend == 5 && p[0x2f6] >= 2)
    return gh_r702_pair(b, motion, sequence, 0x560) || gh_r702_pair(b, motion, sequence, 0x568);
  return 0;
}
static inline int gh_r702_19_bound_recoil(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r702_19_recoil_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                      m->blend_frames, m->flags);
}
static inline int gh_r702_19_landing_tail(const gh_actor_motion *m)
{
  if (!m || (!gh_r702_native_binding(&m->b) && !gh_r702_em09_binding(&m->b)) ||
      (!gh_r702_armed_binding(&m->b) && !gh_r702_plain_binding(&m->b) && !gh_r702_em25_binding(&m->b) &&
       !gh_r702_em24_binding(&m->b) && !gh_r702_em09_binding(&m->b) && !gh_r702_md2_binding(&m->b)))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return gh_r702_word(p + 0x2f4) == 0x102u && !p[0x54a] && !p[0x54b] && p[0x17c3] <= 1 &&
         !m->start_frame_bits && m->blend_frames == 5 && m->flags == 2u * p[0x17c3] && m->bound &&
         m->complete && m->sequence_valid &&
         (gh_r702_md2_binding(&m->b) ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa10) ||
                                        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa18) ||
                                        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa20))
          : (gh_r702_em24_binding(&m->b) || gh_r702_em09_binding(&m->b))
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x16c0) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x16c8))
          : gh_r702_em25_binding(&m->b)
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1288) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1290))
              : (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x560) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x568)));
}
#endif
