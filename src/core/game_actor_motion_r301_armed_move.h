#ifndef GH_GAME_ACTOR_MOTION_R301_ARMED_MOVE_H
#define GH_GAME_ACTOR_MOTION_R301_ARMED_MOVE_H
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_call.h"
/* Original typed right-hand368 substitutes the same held pairs at
 *211EE8/21251C,213398,213A58 and214BA0. No raw guest pointer is invented. */
static inline int gh_r301_armed_move_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_armed_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r202_entry_word(p + 0x2f4) & 65535u;
  unsigned row = 0;
  if (!state && p[0x2f6] <= 3 && !p[0x2f7])
    row = p[0x2f6] < 2 ? 0x44c : 0x454;
  else if ((state == 0x6b00 || state == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7])
    row = 0x3e4;
  else if ((state == 0x500 || state == 0x600) && p[0x2f6] <= 1 && !p[0x2f7])
    row = state == 0x500 ? 0x454 : 0x4b8;
  else if (state == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2) {
    if ((p[0x2f7] == 0 || p[0x2f7] == 2) && mot == gh_r202_entry_word(b->resource + 0x464) &&
        seq == gh_r202_entry_word(b->resource + 0x468))
      return 1;
    row = 0x46c;
    if (p[0x2f7] == 0)
      return 0;
  }
  return row && mot == gh_r202_entry_word(b->resource + row) &&
         seq == gh_r202_entry_word(b->resource + row + 4);
}
static inline unsigned gh_r301_armed_move_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_cannon_armed_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {0x44c, 0x454, 0x4b8, 0x464, 0x46c};
  for (unsigned i = 0; i < 5; i++)
    if (m->motion.offset == gh_r202_entry_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r202_entry_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
#endif
