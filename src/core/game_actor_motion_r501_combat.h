#ifndef GH_R501_NATIVE_COMBAT_H
#define GH_R501_NATIVE_COMBAT_H
#include "game_actor_motion_r701_walk.h"
/* One registered EMS[1] resource/call certificate across native selectors. */
static inline int gh_r501_combat_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r501_em17_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned dep = m->b.model->enemy_entry->request.dependency_kind;
  const unsigned state = incoming ? (gh_r701_word(incoming + 0x2f4) & 65535u) : 0;
  if (incoming && incoming[0x2f7] > 2)
    return 0;
  /* 211C08 publishes idle phase2 while retaining648; phase3 samples
  * the original650 turn C1. Neither transition replaces the receiver
  * resource or changes Take19's interval/armor/cooldown requirements. */
  if (incoming && incoming[0x2f6] > 1) {
    if (state || incoming[0x2f6] > 3 || m->blend_frames != 10 ||
        (dep != 0x202 && dep != 0x203 && dep != 0x216) ||
        !gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset,
                           incoming[0x2f6] == 2 ? 0x648 : 0x650))
      return 0;
  }
  if (incoming && state != 0 && state != 0x500 && state != 0x600 && state != 0x700 && state != 0x800 &&
      state != 0x900 && state != 0x1500 && state != 0x4b00 && state != 0x6b00 && state != 0x6c00)
    return 0;
  if (m->blend_frames == 5)
    return (!incoming || state == 0x800) &&
           (gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x67c) ||
            gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x684));
  if (m->blend_frames != 10)
    return 0;
  const uint8_t *r = m->b.resource;
  size_t mot = m->motion.offset, seq = m->sequence_offset;
  if (!incoming || state == 0x1500) {
    const unsigned attacks[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
    if (dep == 0x217) {
      if (mot == gh_r701_word(r + 0x2f60) &&
          (seq == gh_r701_word(r + 0x2f64) || seq == gh_r701_word(r + 0x2f68)))
        return 1;
    } else
      for (unsigned i = 0; i < 5; i++)
        if (mot == gh_r701_word(r + attacks[i]) &&
            (seq == gh_r701_word(r + attacks[i] + 4) || seq == gh_r701_word(r + attacks[i] + 8)))
          return 1;
  }
  if ((!incoming || state == 0x4b00) && mot == gh_r701_word(r + 0x7cc) &&
      (seq == gh_r701_word(r + 0x7d0) || seq == gh_r701_word(r + 0x7d4)))
    return 1;
  if (!incoming || state == 0x6b00 || state == 0x6c00) {
    if (dep == 0x217) {
      if (gh_r701_walk_pair(&m->b, mot, seq, 0x2fa4) || gh_r701_walk_pair(&m->b, mot, seq, 0x2fac))
        return 1;
    } else
      for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
        if (gh_r701_walk_pair(&m->b, mot, seq, default_6c_rows[i]))
          return 1;
  }
  const unsigned nav[] = {0x648, 0x650, 0x658, 0x660, 0x66c, 0x674};
  if (incoming && (state == 0x1500 || state == 0x4b00) && incoming[0x2f6])
    return 0;
  for (unsigned i = 0; i < 6; i++)
    if (gh_r701_walk_pair(&m->b, mot, seq, nav[i]))
      return 1;
  return 0;
}
static inline int gh_r501_square_result(const gh_actor_motion *m)
{
  if (!gh_r501_combat_pair(m, NULL)&&!gh_r600_square_call(m))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return gh_r701_word(p + 0x2f4) == 2 && !p[0x54a] && !p[0x54b] && gh_r701_word(p + 0x17ac) > 0 &&
         gh_r701_word(p + 0x17ac) <= gh_r701_word(p + 0x17b4) &&
         (gh_r701_word(p + 0x17b4) == 3 || gh_r701_word(p + 0x17b4) == 4) &&
         gh_r701_word(p + 0x17a4) >= gh_r701_word(p + 0x17b4) &&
         gh_r701_word(p + 0x17a8) >= gh_r701_word(p + 0x17b4) && gh_r701_word(p + 0x54c) == 0x40400000u;
}
#endif
