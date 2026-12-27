#ifndef GH_GAME_ACTOR_MOTION_R603_CHASE_H
#define GH_GAME_ACTOR_MOTION_R603_CHASE_H
#include "game_actor_motion_r603_pair_getup.h"
/*The registered EM70 family retains its own original D08 chase C1. */
static inline unsigned gh_r603_chase_row(const gh_actor_motion *m)
{
  if (!m || !gh_r603_pair_getup_resource(&m->b) || m->flags || m->blend_frames != 10 ||
      m->motion.frames != 40 || !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  return m->motion.offset == gh_r607_light_word(m->b.resource + 0xd08) &&
                 m->sequence_offset == gh_r607_light_word(m->b.resource + 0xd0c)
             ? 0xd08
             : 0;
}
#endif
