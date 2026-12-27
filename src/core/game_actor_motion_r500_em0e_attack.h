#ifndef GH_GAME_ACTOR_MOTION_R500_EM0E_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R500_EM0E_ATTACK_H
#include "game_actor_motion_r500_em0e.h"
#include "game_actor_motion_call.h"
/* Original437150:203/216->21B1C8;24B->21B5C4. These three
 * released hostages keep their OWN EM0E MD1, not a borrowed EM03 pack. */
static inline int gh_r500_em0e_attack_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r500_em0e_resource(b))
    return 0;
  const unsigned dep = gh_r500_word(b->model->root.bytes + 0x564);
  return dep == 0x203 || dep == 0x216 || dep == 0x24b;
}
static inline unsigned gh_r500_em0e_attack_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r500_em0e_attack_resource(b))
    return 0;
  static const uint16_t rows[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
  const unsigned dep = gh_r500_word(b->model->root.bytes + 0x564);
  for (unsigned i = 0; i < 5; i++) {
    const unsigned row = rows[i];
    if (dep == 0x24b && (row == 0x6a4 || row == 0x6b0))
      continue;
    if (mot == gh_r500_word(b->resource + row) &&
        (seq == gh_r500_word(b->resource + row + 4) ||
         ((row == 0x6a4 || row == 0x6dc || row == 0x6f4) && seq == gh_r500_word(b->resource + row + 8))))
      return row;
  }
  return 0;
}
static inline int gh_r500_em0e_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r500_em0e_attack_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r500_half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && gh_r500_em0e_attack_pair(b, mot, seq);
}
static inline unsigned gh_r500_em0e_attack_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r500_em0e_attack_resource(&m->b) ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r500_em0e_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
  const unsigned frames = row == 0x69c   ? 137
                          : row == 0x6a4 ? 64
                          : row == 0x6b0 ? 123
                          : row == 0x6dc ? 81
                          : row == 0x6f4 ? 64
                                         : 0;
  return frames && m->motion.frames == frames ? row : 0;
}
#endif
