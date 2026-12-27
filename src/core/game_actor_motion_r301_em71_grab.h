#ifndef GH_R301_EM71_GRAB_H
#define GH_R301_EM71_GRAB_H
#include "game_actor_motion_r301_em71_turn.h"
/*439DC0[271-202]=23513C: ownFEC/FF0, all ranks, native mirror.
 *The paid source is the same registered stamp2 which actually left D40/D48. */
static inline int gh_r301_em71_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em71_turn_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return flags == 2u * p[0x17c3] && (p[0x2f4] + 256u * p[0x2f5]) == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] &&
         mot == gh_r607_light_word(b->resource + 0xfec) && seq == gh_r607_light_word(b->resource + 0xff0);
}
static inline int gh_r301_em71_grab_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em71_turn_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      m->step_stage || m->sequence_stage || m->sequence_pending ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  return m->motion.offset == gh_r607_light_word(m->b.resource + 0xfec) &&
         m->sequence_offset == gh_r607_light_word(m->b.resource + 0xff0);
}
#endif
