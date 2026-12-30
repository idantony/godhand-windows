#ifndef GH_GAME_ACTOR_MOTION_STEP_H
#define GH_GAME_ACTOR_MOTION_STEP_H
#include "game_actor_motion.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Registered lender/row proof for original11C5B8 bit8; no sampling side effects. */
int gh_actor_motion_bound_short_grab_death(const gh_actor_motion *);
int gh_actor_motion_bound_paired_grab_death(const gh_actor_motion *);
int gh_actor_motion_bound_long_grab_death(const gh_actor_motion *);
/* Actual158328 sampled local channels into SAMEparts/rootmotion fields.
 * Current realflags0/unmirrored profile; no hierarchy/IKsolve acknowledgment. */
gh_actor_motion_status gh_actor_motion_sample_00158328(gh_actor_motion *,gh_static_transform_policy,uint32_t *frontier);
/* Check the last completed SEQ sample and its published endpoint without
 * advancing animation, including a loop wrap or fractional play rate. */
int gh_actor_motion_completed_sample(const gh_actor_motion *, int *ended);
int gh_actor_motion_ended_sample(const gh_actor_motion *);

/* Actual157C18 flags0 profile including positive438/43C blend, including realemptySEQ processing,
 * rootmotion deltas, originalSDK rotation, counter/end/loop progression.
 * Native continuation retains counter/sample/rootdelta progress on error;
 * retry requires same canonical_rate. canonical_rate is borrowed Root rate (original747A14), NOT Work padding.
 * phase569==1 applies originalhalf rate. ended is original functionreturn. */
gh_actor_motion_status gh_actor_motion_step_00157c18(gh_actor_motion *,float canonical_rate,gh_static_transform_policy,int *ended,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
