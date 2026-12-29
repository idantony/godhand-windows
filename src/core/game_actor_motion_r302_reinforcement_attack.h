#ifndef GH_GAME_ACTOR_MOTION_R302_REINFORCEMENT_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R302_REINFORCEMENT_ATTACK_H
#include "game_actor_motion_r302_reinforcement.h"
#include "game_enemy_recovery_rows.h"
/*437150/437350: runtime22B ->21A654/21AC0C;22F ->21BA1C.
 * Keep the EM52 MD1/MD2 registered resource, not EM00/EM1E packs. */
static inline unsigned gh_r302_reinforcement_attack_pair(const gh_actor_motion_bindings *b, size_t mot,
                                                         size_t seq)
{
  if (!gh_r302_reinforcement_resource(b))
    return 0;
  if (b->model->enemy_entry->request.entry_number != 2)
    return gh_md0_attack_row(b->resource, b->resource_bytes, mot, seq, GH_MD0_SHORT);
  static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
    if (gh_attack_pair_at(b->resource, b->resource_bytes, mot, seq, rows[i], 0))
      return rows[i];
  return 0;
}
static inline int gh_r302_reinforcement_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                          size_t seq, uint32_t start, unsigned blend,
                                                          uint16_t flags)
{
  if (!gh_r302_reinforcement_attack_pair(b, mot, seq) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r302_square_half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] &&
         gh_r302_square_half(p + 0x54a) > 0 && gh_r302_square_half(p + 0x54a) < 0x8000;
}
static inline unsigned gh_r302_reinforcement_attack_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->blend_frames != 10 || !gh_r302_reinforcement_resource(&m->b) ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r302_reinforcement_attack_pair(&m->b, m->motion.offset, m->sequence_offset);
}
#endif
