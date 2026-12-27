#ifndef GH_GAME_ACTOR_MOTION_R602_EM64_WAIT_H
#define GH_GAME_ACTOR_MOTION_R602_EM64_WAIT_H
#include "game_actor_motion_r602_em64_attack.h"
/* 43AC50/43AEE0[264-202] ->23C018/23CED4: fixed pair,
 * no motion-selection MT and no authored effect/interval records. */
static inline int gh_r602_em64_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  return gh_r602_em64_attack_resource(b) && !start && blend == 10 &&
         flags == 2u * b->model->root.bytes[0x17c3] && mot == gh_late_take_word(b->resource + 0x33b8) &&
         seq == gh_late_take_word(b->resource + 0x33bc);
}
static inline unsigned gh_r602_em64_wait_row(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->bound && m->complete && m->sequence_valid &&
                 m->motion.frames == 71 &&
                 gh_r602_em64_wait_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
                 gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0)
             ? 0x33b8u
             : 0;
}
#endif
