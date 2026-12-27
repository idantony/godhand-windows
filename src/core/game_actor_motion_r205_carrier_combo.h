#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIER_COMBO_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIER_COMBO_H
#include "game_actor_motion_r205_carrier_attack.h"
static inline unsigned gh_r205_carrier_combo_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r205_carrier_attack_resource(b))
    return 0;
  unsigned r = gh_r202_entry_word(b->model->root.bytes+0x564)==0x229?0x6c4u:0x174u;
  return mot == gh_r202_entry_word(b->resource + r) && (seq == gh_r202_entry_word(b->resource + r + 4) ||
                                                        seq == gh_r202_entry_word(b->resource + r + 8))
             ? r
             : 0;
}
static inline int gh_r205_carrier_combo_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r205_carrier_attack_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0x1600 &&
         p[0x2f6] <= 1 && !p[0x2f7] && gh_r205_carrier_combo_pair(b, mot, seq);
}
static inline unsigned gh_r205_carrier_combo_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->start_frame_bits || m->blend_frames != 10 ||
      (m->flags & ~2u) || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r205_carrier_combo_pair(&m->b, m->motion.offset, m->sequence_offset);
}
#endif
