#ifndef GH_GAME_ACTOR_MOTION_R200_EM1A_COMBAT_H
#define GH_GAME_ACTOR_MOTION_R200_EM1A_COMBAT_H
#include "game_enemy_high_attack.h"
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r205_em1a.h"
static inline unsigned gh_em1a_combat_pair(const gh_actor_motion_bindings *b, size_t motion, size_t seq,
                                           int grab)
{
  if (!grab)
    return gh_high_attack_row(b->resource, b->resource_bytes, motion, seq);
  static const uint16_t grabs[] = {0x1460, 0x1494};
  for (unsigned i = 0; i < sizeof(grabs) / sizeof(*grabs); ++i)
    if (gh_attack_pair_at(b->resource, b->resource_bytes, motion, seq, grabs[i], 0))
      return grabs[i];
  return 0;
}

static inline __attribute__((unused)) int gh_r200_em1a_combat_parameters(const gh_actor_motion_bindings *b,
                                                                         size_t motion, size_t sequence,
                                                                         uint32_t start, uint32_t blend,
                                                                         uint16_t flags)
{
  if ((!gh_r200_em1a_group_resource(b)&&!gh_r205_em1a_resource(b)) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r200_1a_half(p + 0x2f4);
  if (p[0x2f6] > 1)
    return 0;
  if (state == 0x1500 && !p[0x2f7])
    return gh_em1a_combat_pair(b, motion, sequence, 0) != 0;
  return state == 0x4b00 && p[0x2f7] <= 1 && gh_em1a_combat_pair(b, motion, sequence, 1) != 0;
}
static inline __attribute__((unused)) unsigned gh_r200_em1a_combat_row(const gh_actor_motion *m, int grab)
{
  if (!m || (!gh_r200_em1a_group_resource(&m->b)&&!gh_r205_em1a_resource(&m->b)) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_em1a_combat_pair(&m->b, m->motion.offset, m->sequence_offset, grab);
}
#endif
