#ifndef GH_GAME_ACTOR_MOTION_R700_WARNING_H
#define GH_GAME_ACTOR_MOTION_R700_WARNING_H
#include "game_actor_motion_r700_throw.h"
#include "game_actor_motion_late_take.h"
/*4457B0 and436AE0 keep each real R700 MD occurrence separate.*/
static inline unsigned gh_r700_warning_row(const gh_actor_motion_bindings *b)
{
  /* 436AE0 dispatches native 275 and 276 to 21934C for 228C/2290. */
  const gh_late_boss *actor = gh_late_take_profile(b ? b->model : NULL);
  if (actor && (actor->dependency == 0x276 || actor->dependency == 0x275) &&
      b->model->enemy_entry->resource.bytes == b->resource &&
      b->model->enemy_entry->resource.file_extent == b->resource_bytes && b->work == b->model->work)
    return 0x228c;
  if (gh_r700_em0f_throw_binding(b))
    return 0xd10;
  if (gh_r700_wave_walk_binding(b) && gh_r702_word(b->model->root.bytes + 0x564) == 0x226)
    return 0xd38;
  if (gh_r700_em24_recovery_binding(b))
    return 0x1578;
  return 0;
}
static inline int gh_r700_warning_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  const unsigned row = gh_r700_warning_row(b);
  if (!row)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 0xffffu) == 0x1300 && gh_r702_word(p + 0x16c4) == 7 && p[0x2f6] <= 1 &&
         p[0x2f7] <= 1 && p[0x17c3] <= 1 && !start && blend == 10 && flags == 2u * p[0x17c3] &&
         gh_r702_pair(b, mot, seq, row);
}
#endif
