#ifndef GH_GAME_ACTOR_MOTION_R301_CANNON_STEP_H
#define GH_GAME_ACTOR_MOTION_R301_CANNON_STEP_H
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_call.h"
/*435D60[229-202]->2148A4; actual selector0/1 own66C/674. */
static inline unsigned gh_r301_cannon_step_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_cannon_attack_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {gh_r301_cannon_armed_resource(&m->b) ? 0x464u : 0x66cu,
                           gh_r301_cannon_armed_resource(&m->b) ? 0x46cu : 0x674u};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.offset == gh_r202_entry_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r202_entry_word(m->b.resource + rows[i] + 4))
      return rows[i];
  return 0;
}
#endif
