#ifndef GH_GAME_ACTOR_MOTION_R302_RECOVERY_H
#define GH_GAME_ACTOR_MOTION_R302_RECOVERY_H
#include "game_actor_motion_r302_reinforcement_attack.h"
#include "game_actor_motion_r302_shield48.h"
#include "game_enemy_recovery_rows.h"
/*43AC50/43AEE0:22B->23B9EC/23C6A4;22F->23BBF4/23C998.
 *Logical dependencies own the row selection, physical EM52 MD1/2
 *retains its actual resource.6B skips3E4;22F reverses its low-bit pair. */
static inline gh_enemy_wait_plan gh_r302_recovery_plan(const gh_actor_motion_bindings *b, int six_c)
{
  return gh_r302_square_word(b->model->root.bytes + 0x564) == 0x22f ? gh_reverse_wait_plan()
                                                                    : gh_default_wait_plan(six_c);
}

static inline int gh_r302_recovery_row_allowed(const gh_actor_motion_bindings *b, unsigned row, int six_c)
{
  if (!gh_r302_reinforcement_resource(b))
    return 0;
  const gh_enemy_wait_plan plan = gh_r302_recovery_plan(b, six_c);
  return gh_enemy_wait_accepts(&plan, row, 0);
}
static inline unsigned gh_r302_recovery_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r302_reinforcement_resource(&m->b) ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const gh_enemy_wait_plan plan = gh_r302_recovery_plan(&m->b, 1);
  return gh_enemy_wait_bound(&plan, m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset);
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
  const gh_enemy_wait_plan plan = gh_r302_recovery_plan(b, state == 0x6c00);
  return gh_enemy_wait_bound(&plan, b->resource, b->resource_bytes, mot, seq) != 0;
}
#endif
