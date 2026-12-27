#ifndef GH_GAME_ACTOR_MOTION_R200_EM1A_COMBAT_H
#define GH_GAME_ACTOR_MOTION_R200_EM1A_COMBAT_H
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r205_em1a.h"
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
  static const uint16_t attacks[] = {0x1134, 0x114c, 0x1158, 0x1164}, grabs[] = {0x1460, 0x1494};
  const uint16_t *rows;
  unsigned count;
  if (state == 0x1500 && !p[0x2f7]) {
    rows = attacks;
    count = 4;
  } else if (state == 0x4b00 && p[0x2f7] <= 1) {
    rows = grabs;
    count = 2;
  } else
    return 0;
  for (unsigned i = 0; i < count; ++i) {
    unsigned r = rows[i];
    if (motion == gh_r200_1a_word(b->resource + r) && (sequence == gh_r200_1a_word(b->resource + r + 4) ||
                                                       sequence == gh_r200_1a_word(b->resource + r + 8)))
      return 1;
  }
  return 0;
}
static inline __attribute__((unused)) unsigned gh_r200_em1a_combat_row(const gh_actor_motion *m, int grab)
{
  if (!m || (!gh_r200_em1a_group_resource(&m->b)&&!gh_r205_em1a_resource(&m->b)) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t attacks[] = {0x1134, 0x114c, 0x1158, 0x1164}, grabs[] = {0x1460, 0x1494};
  const uint16_t *rows = grab ? grabs : attacks;
  const unsigned count = grab ? 2 : 4;
  for (unsigned i = 0; i < count; ++i) {
    unsigned r = rows[i];
    if (m->motion.offset == gh_r200_1a_word(m->b.resource + r) &&
        (m->sequence_offset == gh_r200_1a_word(m->b.resource + r + 4) ||
         m->sequence_offset == gh_r200_1a_word(m->b.resource + r + 8)))
      return r;
  }
  return 0;
}
#endif
