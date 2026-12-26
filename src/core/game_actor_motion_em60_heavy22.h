#ifndef GH_GAME_ACTOR_MOTION_EM60_HEAVY22_H
#define GH_GAME_ACTOR_MOTION_EM60_HEAVY22_H
#include "game_actor_motion_em08_em60_melee.h"
/*2267B4 owns30BC/30C0, independent of EM50's19AC.*/
static inline int gh_em60_heavy22_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, uint32_t blend, uint16_t flags)
{
  if (gh_em08_em60_melee_family(b) != 0x260 || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_late_take_half(p + 0x2f4) == 0x2200 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && mot == gh_late_take_word(b->resource + 0x30bc) &&
         seq == gh_late_take_word(b->resource + 0x30c0);
}
/*Completed C1 remains valid after2705D8 changes the raw action.*/
static inline int gh_em60_heavy22_bound(const gh_actor_motion *m)
{
  return m && gh_em08_em60_melee_family(&m->b) == 0x260 && m->bound && m->complete && m->sequence_valid &&
         m->b.model->motion_owner == m && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && !m->start_frame_bits && m->blend_frames == 10 &&
         m->b.model->root.bytes[0x17c3] <= 1 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         m->motion.offset == gh_late_take_word(m->b.resource + 0x30bc) &&
         m->sequence_offset == gh_late_take_word(m->b.resource + 0x30c0);
}
#endif
