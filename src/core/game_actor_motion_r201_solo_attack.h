#ifndef GH_GAME_ACTOR_MOTION_R201_SOLO_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R201_SOLO_ATTACK_H
#include "game_actor_motion_r201_solo_locomotion.h"
/*437150[20F-202]->21CAB8. PhysicalEM08 MD3 keeps its own DB0,
 * including the normal and Heat SEQs at+4/+8. */
static inline __attribute__((unused)) int gh_r201_solo_attack_parameters(const gh_actor_motion_bindings *b,
                                                                         size_t mot, size_t seq,
                                                                         uint32_t start, unsigned blend,
                                                                         uint16_t flags)
{
  if (!gh_r201_solo_unarmed_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7] &&
         flags == 2u * p[0x17c3] && mot == gh_r202_entry_word(b->resource + 0xdb0) &&
         (seq == gh_r202_entry_word(b->resource + 0xdb4) || seq == gh_r202_entry_word(b->resource + 0xdb8));
}
static inline __attribute__((unused)) int gh_r201_solo_attack_pair(const gh_actor_motion *m)
{
  return m && gh_r201_solo_unarmed_resource(&m->b) && m->b.model->motion_owner == m && m->bound &&
         m->complete && m->sequence_valid && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes && m->motion.frames == 85 && !m->start_frame_bits &&
         m->blend_frames == 10 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         m->motion.offset == gh_r202_entry_word(m->b.resource + 0xdb0) &&
         (m->sequence_offset == gh_r202_entry_word(m->b.resource + 0xdb4) ||
          m->sequence_offset == gh_r202_entry_word(m->b.resource + 0xdb8));
}
#endif
