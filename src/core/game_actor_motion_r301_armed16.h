#ifndef GH_R301_ARMED16_H
#define GH_R301_ARMED16_H
#include "game_actor_motion_r301_armed47.h"
static inline unsigned gh_r301_armed16_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_cannon_armed_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[3] = {0x4c0, 0x4cc, 0x4e0}, frames[3] = {13, 38, 65};
  for (unsigned i = 0; i < 3; i++) {
    const unsigned row = rows[i];
    if (m->motion.frames == frames[i] && m->blend_frames == (i ? 2u : 5u) &&
        m->motion.offset == gh_r202_entry_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r202_entry_word(m->b.resource + row + 4) ||
         (!i && m->sequence_offset == gh_r202_entry_word(m->b.resource + row + 8))))
      return row;
  }
  return 0;
}
static inline int gh_r301_armed16_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_armed_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0x1600 || phase < 2 || phase > 7 || p[0x2f7])
    return 0;
  const unsigned row = phase <= 3 ? 0x4c0 : phase <= 5 ? 0x4cc : 0x4e0;
  return blend == (phase <= 3 ? 5u : 2u) && mot == gh_r202_entry_word(b->resource + row) &&
         (seq == gh_r202_entry_word(b->resource + row + 4) ||
          (phase <= 3 && seq == gh_r202_entry_word(b->resource + row + 8)));
}
#endif
