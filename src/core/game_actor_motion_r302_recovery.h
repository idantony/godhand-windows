#ifndef GH_GAME_ACTOR_MOTION_R302_RECOVERY_H
#define GH_GAME_ACTOR_MOTION_R302_RECOVERY_H
#include "game_actor_motion_r302_reinforcement_attack.h"
#include "game_actor_motion_r302_shield48.h"
#include "game_enemy_recovery_rows.h"
/*43AC50/43AEE0:22B->23B9EC/23C6A4;22F->23BBF4/23C998.
 *Logical dependencies own the row selection, physical EM52 MD1/2
 *retains its actual resource.6B skips3E4;22F reverses its low-bit pair. */
static inline int gh_r302_recovery_row_allowed(const gh_actor_motion_bindings *b, unsigned row, int six_c)
{
  if (!gh_r302_reinforcement_resource(b))
    return 0;
  if (b->model->enemy_entry->request.entry_number == 2)
    return row == 0x13e8 || row == 0x13f0;
  for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
    if (row == default_6c_rows[i] && (six_c || row != 0x3e4))
      return 1;
  return 0;
}
static inline unsigned gh_r302_recovery_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r302_reinforcement_resource(&m->b) ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec, 0x13e8, 0x13f0};
  for (unsigned i = 0; i < 8; i++)
    if (gh_r302_recovery_row_allowed(&m->b, rows[i], 1) &&
        m->motion.offset == gh_r302_square_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r302_square_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r302_recovery_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r302_square_half(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec, 0x13e8, 0x13f0};
  for (unsigned i = 0; i < 8; i++)
    if (gh_r302_recovery_row_allowed(b, rows[i], state == 0x6c00) &&
        mot == gh_r302_square_word(b->resource + rows[i]) &&
        seq == gh_r302_square_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
#endif
