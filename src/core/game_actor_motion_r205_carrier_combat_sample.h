#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIER_COMBAT_SAMPLE_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIER_COMBAT_SAMPLE_H
#include "game_actor_motion_r205_carrier_attack.h"
#include "game_actor_motion_r205_carrier_combo.h"
#include "game_actor_motion_r301_armed47.h"
#include "game_actor_motion_r301_armed16.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_sequence.h"
#include <math.h>
/* This is an issued sample, independent of the AI state rewritten by Take.
 * 20A178/20A574 and25E600 retain the interrupted original C1. */
static inline unsigned gh_r205_carrier_combat_sample(const gh_actor_motion *m)
{
  if (!m || !m->b.model || !m->b.model->enemy_entry || m->b.model->motion_owner != m)
    return 0;
  unsigned family = gh_r205_carrier_attack_row(m) ? 0x15u : gh_r205_carrier_combo_row(m) ? 0x16u :
                    gh_r301_armed16_row(m) ? 0x16u : gh_r301_armed47_bound(m) ? 0x47u : 0;
  if (!family)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] || m->step_stage || m->sequence_stage ||
      m->sequence_pending || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= m->motion.frames || !isfinite(m->sequence_window) || m->sequence_window < 0)
    return 0;
  uint16_t count, observed;
  const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return records && gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window) ==
                        observed
             ? family
             : 0;
}
#endif
