#ifndef GH_APPROACH_SAMPLE_FIXTURE_H
#define GH_APPROACH_SAMPLE_FIXTURE_H
#include "game_actor_motion_step.h"

/* A fixture entering at 213E14 must have run the same 157C18 sample
 * as the normal 213710 caller. Do not synthesize the time or flags. */
static inline int sample_approach_before_choice(gh_actor_motion *motion)
{
  int ended;
  uint32_t pc;
  return !gh_actor_motion_step_00157c18(motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
         gh_actor_motion_completed_sample(motion, &ended) && !ended;
}
#endif
