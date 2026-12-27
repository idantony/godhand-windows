#ifndef GH_GAME_ACTOR_MOTION_R603_PAIR3E_H
#define GH_GAME_ACTOR_MOTION_R603_PAIR3E_H
#include "game_actor_motion_r603_attack.h"
#include "game_actor_motion_call.h"
static inline int gh_r603_pair3e_resource(const gh_actor_motion_bindings *b)
{
  /* The native pair controllers are shared by R301's same five
   * registered EM70 roles. The base owner still proves exact EMS,
   * runtime mapping, own MD and resource epoch in either room. */
  return b && b->work && (b->work->room == 0x603 || b->work->room == 0x301) && gh_r603_attack_owner(b);
}
static inline unsigned gh_r603_pair3e_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r603_pair3e_resource(b))
    return 0;
  static const uint16_t rows[] = {0x215c, 0x216c, 0x2194, 0x217c, 0x2184};
  for (unsigned i = 0; i < 5; i++)
    if (mot == gh_r607_light_word(b->resource + rows[i]) &&
        seq == gh_r607_light_word(b->resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r603_pair3e_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || flags || !gh_r603_pair3e_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r607_light_word(p + 0x2f4) & 65535u) != 0x3e00 || p[0x2f6] > 9 || p[0x2f7])
    return 0;
  const unsigned phase = p[0x2f6], row = phase < 2   ? 0x215c
                                         : phase < 4 ? 0x216c
                                         : phase < 6 ? 0x2194
                                         : phase < 8 ? 0x217c
                                                     : 0x2184;
  return blend == (phase < 4 ? 3u : 0u) && gh_r603_pair3e_pair(b, mot, seq) == row;
}
/* Persistent issued C1 proof; peer/AI phase changes do not revoke audio/FX. */
static inline unsigned gh_r603_pair3e_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r603_pair3e_resource(&m->b) ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->flags || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned row = gh_r603_pair3e_pair(&m->b, m->motion.offset, m->sequence_offset);
  const unsigned frames = row == 0x215c   ? 39
                          : row == 0x216c ? 31
                          : row == 0x2194 ? 10
                          : row == 0x217c ? 18
                          : row == 0x2184 ? 66
                                          : 0;
  return frames && m->motion.frames == frames &&
                 m->blend_frames == (row == 0x215c || row == 0x216c ? 3u : 0u)
             ? row
             : 0;
}
#endif
