#ifndef GH_GAME_ACTOR_MOTION_R602_EM64_HURT_H
#define GH_GAME_ACTOR_MOTION_R602_EM64_HURT_H
#include "game_actor_motion_r602_em64_attack.h"
static inline int gh_r602_em64_hurt_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r602_em64_attack_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_late_take_half(p + 0x54a);
  return hp && hp < 0x8000 && gh_late_take_word(p + 0x17b4) == 3 &&
         gh_late_take_word(p + 0x17ac) == hp + 3u && hp + 3u <= gh_late_take_half(p + 0x548) &&
         !p[0x17c3] && !p[0x2f7] && !gh_late_take_half(p + 0x3ac) &&
         !(gh_late_take_word(p + 0x16d4) & 0x10040000u) && gh_late_take_half(p + 0x2f4) == 1 &&
         p[0x2f6] <= 1;
}
static inline unsigned gh_r602_em64_hurt_row(const gh_actor_motion *m)
{
  if (!m || !gh_r602_em64_attack_resource(&m->b) || m->motion.frames != 21 || m->start_frame_bits ||
      m->blend_frames != 2 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  for (unsigned row = 0x3300; row <= 0x3310; row += 8)
    if (m->motion.offset == gh_late_take_word(r + row) &&
        m->sequence_offset == gh_late_take_word(r + row + 4))
      return row;
  return 0;
}
static inline int gh_r602_em64_hurt_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r602_em64_hurt_paid(b) || start || blend != 2 || flags)
    return 0;
  for (unsigned row = 0x3300; row <= 0x3310; row += 8)
    if (mo == gh_late_take_word(b->resource + row) && se == gh_late_take_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
