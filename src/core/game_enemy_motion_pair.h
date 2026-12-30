#ifndef GH_GAME_ENEMY_MOTION_PAIR_H
#define GH_GAME_ENEMY_MOTION_PAIR_H
#include "game_actor_motion_call.h"
#include <string.h>

/* A 2A8578 call can suspend while releasing the previous SEQ. Once
 * active, the call owns its offsets and arguments. Do not re-read the
 * caller's row during a retry. Non-adjacent SEQ words keep their delta. */
static inline gh_actor_motion_status bind_enemy_pair_002a8578(gh_actor_motion_call *call,
                                                              gh_actor_motion *motion, const uint8_t *row,
                                                              size_t sequence_delta, uint32_t start,
                                                              uint32_t blend, uint16_t flags,
                                                              int release_previous)
{
  if (!call || !motion)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (!call->active) {
    if (!row)
      return GH_ACTOR_MOTION_ARGUMENT;
    uint32_t motion_offset, sequence_offset;
    memcpy(&motion_offset, row, 4);
    memcpy(&sequence_offset, row + sequence_delta, 4);
    const gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
        call, motion, &motion->b, motion_offset, sequence_offset, start, blend, flags, release_previous);
    if (status)
      return status;
  }
  return gh_actor_motion_call_step_002a8578(call);
}

#endif
