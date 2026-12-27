#ifndef GH_GAME_ACTOR_MOTION_R201_SOLO_TURN_H
#define GH_GAME_ACTOR_MOTION_R201_SOLO_TURN_H
#include "game_actor_motion_r201_solo_locomotion.h"
/* Original435940/435B40[20F-200]: variant0 D28/D30,
 * variant1 D40/D48. Start0/blend5/rawt1=0, preserving either mirror. */
static inline __attribute__((unused)) int gh_r201_solo_turn_parameters(const gh_actor_motion_bindings *b,
                                                                       size_t mot, size_t seq,
                                                                       uint32_t start, unsigned blend,
                                                                       uint16_t flags)
{
  if (!gh_r201_solo_unarmed_resource(b) || start || blend != 5)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r202_entry_word(p + 0x2f4) & 0xffffu) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = p[0x2f7] ? 0xd40u : 0xd28u;
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r202_entry_word(b->resource + row + 8 * i) &&
        seq == gh_r202_entry_word(b->resource + row + 8 * i + 4))
      return 1;
  return 0;
}
/* Issued C1 survives the chooser clearing its selector or changing the
 * next action. Never reconstruct variant1 from the already cleared2F7. */
static inline __attribute__((unused)) unsigned gh_r201_solo_turn_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r201_solo_unarmed_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags != 2u * m->b.model->root.bytes[0x17c3] || (m->motion.flags & 1u) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t rows[] = {0xd28, 0xd30, 0xd40, 0xd48};
  static const uint8_t frames[] = {43, 45, 15, 15};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_r202_entry_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r202_entry_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
#endif
