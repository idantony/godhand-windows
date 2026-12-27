#ifndef GH_GAME_ACTOR_MOTION_R302_SHIELD48_H
#define GH_GAME_ACTOR_MOTION_R302_SHIELD48_H
#include "game_actor_motion_r302_reinforcement.h"
/*233E54 branches on live564==21C, not the physical MD index.
 *Actual R302 EM52/MD2 is22F: one draw selects0/1,1170/1188.
 *The21C-only choices2/3 and11A8/1194 are intentionally absent. */
static inline int gh_r302_shield48_resource(const gh_actor_motion_bindings *b)
{
  return gh_r302_reinforcement_resource(b) && b->model->enemy_entry->request.entry_number == 2 &&
         gh_r302_square_word(b->model->root.bytes + 0x564) == 0x22f;
}
static inline int gh_r302_shield48_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r302_shield48_resource(b) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) != 0x4800 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  static const uint16_t rows[] = {0x1170, 0x1188};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r302_square_word(b->resource + rows[i]) &&
        (seq == gh_r302_square_word(b->resource + rows[i] + 4) ||
         seq == gh_r302_square_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline unsigned gh_r302_shield48_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r302_shield48_resource(&m->b) ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = i ? 0x1188 : 0x1170;
    if (m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
        (m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4) ||
         m->sequence_offset == gh_r302_square_word(m->b.resource + row + 8)))
      return row;
  }
  return 0;
}
#endif
