#ifndef GH_GAME_ACTOR_MOTION_CALL_H
#define GH_GAME_ACTOR_MOTION_CALL_H
#include "game_actor_motion.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Explicit ORIGINAL invocation companion, not a second actor/motion owner.
 * open marks a NEW2A8578 call (even identicalparams); step retries THAT call.
 * Calling stepaftercomplete is idempotent; nextoriginalcall mustopen again.
 * Caller exclusivelyborrows SAME motion untilcomplete/failureinspection; do
 * not sampleit during a pending originalcall. Oldresource remainsborrowed
 * until actualoldSEQ/effects release has finished. No cancel-as-success API. */
typedef struct {gh_actor_motion *current;gh_actor_motion_bindings next;
 size_t motion_offset,candidate_offset,index;uint32_t stage,frontier,pending_mode;
 int32_t pending_kind;uint16_t flags;uint8_t active,complete,pending;
 uint32_t start_frame_bits,blend_frames;uint8_t release_previous;
 gh_melee_directory melee;} gh_actor_motion_call;
/* Pure own-enemy pending 2A8578 receipt. This checks the caller's exact
 * directory pair/parameters and the same registered resource, never gameplay
 * eligibility. Old original_call is cleared by open; old bound/complete may
 * also be cleared while begin is suspended after effect release. */
int gh_actor_motion_matches_pending_enemy_call(const struct gh_enemy_entry *,
 const gh_actor_motion_call *,const gh_actor_motion *,size_t motion_row,size_t sequence_row,
 uint32_t start_frame_bits,uint32_t blend_frames,uint16_t flags,int release_previous_sequence);
/* Validate unsupported start/flags BEFORE any oldSEQ/effect release using
 * the same parameter domain as begin (mirror2 does not imply nonzero blend).
 * release_previous_sequence is semantic: 1 runs original2A84A8. It is the
 * inverse of guest2A8578 t1, whose nonzero value skips that release. */
gh_actor_motion_status gh_actor_motion_call_open_parameters_002a8578(gh_actor_motion_call *,gh_actor_motion *,const gh_actor_motion_bindings *,size_t motion_offset,size_t raw_a2_candidate_offset,uint32_t start_frame_bits,uint32_t blend_frames,uint16_t flags,int release_previous_sequence);
gh_actor_motion_status gh_actor_motion_call_open_002a8578(gh_actor_motion_call *,gh_actor_motion *current,const gh_actor_motion_bindings *,size_t motion_offset,size_t raw_a2_candidate_offset,uint16_t flags);
gh_actor_motion_status gh_actor_motion_call_step_002a8578(gh_actor_motion_call *);
/* Run original effect release without binding a replacement motion. */
gh_actor_motion_status gh_actor_motion_call_open_release_002a84a8(gh_actor_motion_call *,
 gh_actor_motion *,gh_motion_effect_consumer,void *);
gh_actor_motion_status gh_actor_motion_call_release_step_002a84a8(gh_actor_motion_call *);
#ifdef __cplusplus
}
#endif
#endif
