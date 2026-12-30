#ifndef GH_GAME_ACTOR_SEQUENCE_H
#define GH_GAME_ACTOR_SEQUENCE_H
#include "game_actor_motion.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Actual2C7FD0 flags0: originalspeed records and sound event timegates.
 * Sound emission requires sameactor attachedconsumer; Savecostume/floormaps
 * areoriginal. Pendingrecords survive lateerror withoutduplicateemission.
 * Format-one flag and effect records preserve the original timing and slots.
 * Original418 NULL domain; unknownpositiveguestidentity isnot discarded. */
/* A transient call-site proof: valid only during this actual pending callback.
 * Consumers must copy admitted facts before the next SEQ record can replace it. */
typedef struct {const gh_actor_model *model;const uint8_t *resource;size_t resource_bytes,sequence_offset,record_index;
 uint32_t surface;uint16_t source_program,variations;uint8_t source_bank,source_flags,borrowed_grab_impact,borrowed_r104_pair;int16_t bank,program;} gh_sequence_sound_proof;
/* Compare committed normalized request against the original shared surface map.
 * Returns a CORE base program, or -1 for non-CORE/variable/unknown families. */
/* Callers validate the extent of count format-1 SEQ records (8 bytes each).
 * Use the completed sample's time and window, before +430 advances. */
unsigned gh_actor_sequence_interval_mask(const uint8_t *records,unsigned count,float time,float window);
/* Validate an already selected motion/sequence pair and its +41C sample.
 * A negative record count accepts the count in the sequence header.
 * The caller owns the actor through +41F and any live/cleared +3AC bits. */
int gh_actor_sequence_completed_mask(const gh_actor_motion *, const uint8_t *actor, int expected_count,
                                     unsigned expected_mask);
/* Transient, ordered format-1 effects from a completed nonempty sample.
 * Records point into the caller's live resource. The caller verifies the
 * owning motion and resource registration before consuming any of them. */
typedef struct gh_sequence_effect_queue {
  const uint8_t *records[8];
  unsigned count;
} gh_sequence_effect_queue;
int gh_actor_sequence_effect_queue(const gh_actor_motion *, const gh_title_player_view *,
                                   gh_sequence_effect_queue *);
int gh_actor_sequence_core_footstep_base(const gh_sequence_sound_proof *);
int gh_actor_motion_sequence_sound_proof(const gh_motion_sound_request *,gh_sequence_sound_proof *);
gh_actor_motion_status gh_actor_motion_sequence_002c7fd0(gh_actor_motion *,float canonical_rate,gh_static_transform_policy,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
