#ifndef GH_GAME_ACTOR_MOTION_H
#define GH_GAME_ACTOR_MOTION_H
#include "game_actor_model.h"
#include "game_objects.h"
#include "../assets/motion.h"
#include "game_init.h"
#include "frame_state.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {GH_ACTOR_MOTION_OK,GH_ACTOR_MOTION_ARGUMENT,GH_ACTOR_MOTION_BOUNDS,GH_ACTOR_MOTION_BUSY,GH_ACTOR_MOTION_UNSUPPORTED,GH_ACTOR_MOTION_CALLEE} gh_actor_motion_status;
typedef gh_actor_motion_status (*gh_motion_effect_consumer)(void *,const gh_title_player_view *,int32_t kind,uint32_t mode,uint32_t *frontier);
struct gh_motion_ik_globals;
struct gh_actor_motion;
typedef struct gh_motion_sound_request {gh_actor_model *model;const gh_title_player_view *actor,*other_actor;const gh_actor_part *part;int16_t bank,program;uint32_t argument7,argument8;
 const struct gh_actor_motion *sequence_owner;size_t sequence_record_index;uint8_t sequence_record[12];uint32_t sequence_surface;} gh_motion_sound_request;
/* Actual2CBA48 actor-attached path; Originalhandle0(poolfull) isdistinct from
 * unsupported. Provider must reallyown/queue the voice; originisnotasubstitute. */
typedef gh_actor_motion_status (*gh_motion_sound_consumer)(void *,const gh_motion_sound_request *,uint32_t *original_handle,uint32_t *frontier);
typedef struct gh_actor_motion_bindings {gh_actor_model *model;const uint8_t *resource;size_t resource_bytes;gh_boot_work *work;
 gh_motion_effect_consumer effect;void *context;const struct gh_motion_ik_globals *ik_globals;
 gh_core_save_view save;uint8_t save_binding_known;gh_motion_sound_consumer sound;void *sound_context;
 gh_frame_random *sequence_random;
 /* Same registered source retained by the authenticated player motion bind.
  * Handle survives slot/model address reuse; every SEQ proof rechecks it. */
 const gh_actor_model *borrowed_resource_owner;
 const struct gh_enemy_entry *borrowed_resource_entry;gh_room_pools *borrowed_resource_pools;
 uint32_t borrowed_resource_handle;
 /* Captured while the lender is registered. The resource outlives its actor;
  * sampling validates this source generation, never the later lender slot. */
 gh_object_view borrowed_resource_snapshot;gh_model_view borrowed_resource_md;
 uint8_t borrowed_resource_snapshot_known,borrowed_resource_occurrence;
 /* Resolve the live lender for a player's borrowed sequence, during its callback. */
 const gh_object_view *(*borrowed_sequence_resource)(void *,const struct gh_actor_motion *);
} gh_actor_motion_bindings;
int gh_actor_motion_capture_borrowed_resource(gh_actor_motion_bindings *,const gh_actor_model *);
/* Issued11CEE8 row1DA0 remains lent until PL00 finishes, independent of
 * the same live lender's later AI selector. Registry/resource/C1 proof only. */
int gh_actor_motion_bound_devil_hold(const struct gh_actor_motion *);
int gh_actor_motion_bound_r203_hold(const struct gh_actor_motion *);
int gh_actor_motion_r203_charge_owner(const gh_actor_motion_bindings *);
/* Optional 21F658 provenance. Preserve the two directory positions as
 * issued, even if heat changes before the final SEQ interval. */
typedef struct {
  uint32_t dependency;
  uint16_t motion_row, sequence_row;
} gh_melee_directory;
/* Host-only evidence of a completed explicit original2A8578 invocation.
 * No guest fields, control decisions or random draws are represented here. */
typedef struct {const gh_actor_model *model;const gh_boot_work *work;const uint8_t *resource;
 size_t resource_bytes,motion_offset,candidate_offset;uint32_t start_frame_bits,blend_frames;
 uint16_t flags;uint8_t complete,release_previous;
 gh_melee_directory melee;} gh_actor_motion_invocation;
typedef struct gh_actor_motion {gh_actor_motion_bindings b;gh_motion_view motion;size_t sequence_offset;
 gh_motion_cache caches[255];uint32_t stage,frontier,detail;size_t release_index;
 uint16_t flags;uint8_t bound,complete,sequence_valid,initial_zero_rate;
 uint32_t start_frame_bits,blend_frames,step_rate_bits;float step_dt,step_ratio;uint8_t step_stage;
 uint32_t sequence_stage,sequence_index,sequence_rate_bits;float sequence_time,sequence_window;gh_motion_sound_request pending_sound;uint16_t sequence_variations;uint8_t sequence_pending,sequence_source_flags,sequence_costume_override,sequence_effect_gate;
 const gh_title_player_view *sequence_held_weapon;
 gh_actor_motion_invocation original_call;} gh_actor_motion;
/* Actual2A8578 initialzero-blend/start0 binding. Secondoffset is RAW a2 candidate, not forcedSEQ:
 * sameMTB3 candidate produces absentSEQ through actual2C7F88; SIZE_MAX isNULL.
 * Includes originaloldSEQ release,
 * 158198 SAMEparts bindrestore,1595F8 typedcaches,152448 initialflags.
 * ActiveIK without sharedik_globals remains a precise152448 frontier;
 * this never acknowledges sampledpose/animationstep for that branch.
 * Raw guest428/42C remain zero: this owner supplies their native identities. */
/* start0, flags0 or positive-blend flag40 native domain; positiveblend uses original SAMEpart+40
 * capturedlocalmatrices and438/43C counters, sameIKglobals binding. */
/* Shared pre-release admission; includes255EB0's typed EM02 mirror2 rows
 * with blend3/zero respectively. Flags and blend remain separate arguments. */
/* Registered EM06/R203 leader identity for shared224A28/225E30 C1 calls. */
int gh_actor_motion_r203_em0b_owner(const gh_actor_motion_bindings *);
int gh_actor_motion_r203_partner_lethal(const uint8_t *);
int gh_actor_motion_r203_em1c_binding(const gh_actor_motion_bindings *);
int gh_actor_motion_r203_em08_binding(const gh_actor_motion_bindings *);
int gh_actor_motion_r203_em08_owner(const gh_actor_motion_bindings *);
int gh_actor_motion_r203_em0b_binding(const gh_actor_motion_bindings *);
unsigned gh_r501_deck_jump_row(const gh_actor_motion_bindings *);
int gh_r501_deck_native_binding(const gh_actor_motion_bindings *);
unsigned gh_r501_deck_walk_row(const gh_actor_motion_bindings *,unsigned *sequence);
int gh_actor_motion_parameters_supported(const gh_actor_motion_bindings *,size_t motion,
 size_t raw_a2_candidate,uint32_t start_bits,uint32_t blend_frames,uint16_t flags);
/* 23F118 divides the unsigned serial by three before the 41C call. */
static inline uint32_t gh_state71_start_bits(uint32_t serial)
{
 const unsigned r=serial%3u;
 return r==1?0x41a00000u:r==2?0x42700000u:0;
}
/* Shared original nonzero start admission, before 2A84A8 releases old SEQ. */
/* Registered EM0A owner for the original 24FA18/2502A8 recoil rows. */
int gh_actor_motion_registered_md0_wave_counter(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_arena_md0_counter(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_em00_recoil(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_md2_recoil(const gh_actor_motion *);
int gh_actor_motion_bound_md2_exhaustion(const gh_actor_motion *);
int gh_actor_motion_bound_em00_recoil(const gh_actor_motion *);
int gh_actor_motion_bound_em27_recoil(const gh_actor_motion *);
int gh_actor_motion_bound_wave4_blast(const gh_actor_motion *);
int gh_actor_motion_em27_wall_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_em27_wall(const gh_actor_motion *);
/* Actual R200201/MD1 owner of213794 C0/C4, including deferred spawns. */
int gh_actor_motion_r200_em01_approach_owner(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_arena_recoil(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_arena_recoil(const gh_actor_motion *);
int gh_actor_motion_bound_arena_wall(const gh_actor_motion *);
int gh_actor_motion_bound_arena_throw(const gh_actor_motion *);
int gh_actor_motion_arena_landing_flip(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_arena_counter(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_arena_deflect(const gh_actor_motion_bindings *);
int gh_actor_motion_arena_default_deflect(const gh_actor_motion_bindings *);
/* 23D7D0 completed call only. The caller authenticates the resource owner. */
int gh_actor_motion_bound_deflect(const gh_actor_motion *,size_t row);
int gh_actor_motion_bound_arena_death(const gh_actor_motion *);
int gh_actor_motion_bound_em00_air_recovery(const gh_actor_motion *motion);
int gh_actor_motion_registered_em00_wall_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_em00_wall(const gh_actor_motion *);
int gh_actor_motion_bound_em00_death(const gh_actor_motion *);
int gh_actor_motion_bound_em0a_standing_death(const gh_actor_motion *);
int gh_actor_motion_matches_enemy_call(const struct gh_enemy_entry *,const gh_actor_motion *,
    unsigned allowed_flags,int release_previous,uint32_t start_frame_bits);
int gh_actor_motion_registered_em0a_recoil(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_em0a_fall(const gh_actor_motion_bindings *);
/* Canonical resource ownership only; callers still authenticate the action. */
int gh_actor_motion_registered_em0a_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_opening_md2_air(const gh_actor_motion_bindings *);
/* Registered own-MD2 mirrored 253DE8 fall after an ordinary lethal Give12.
 * Context only: the caller still authenticates its incoming or pending C1. */
int gh_actor_motion_registered_arena_md2_lethal_fall(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_arena_md2_front(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_arena_md2_front(const gh_actor_motion *);
int gh_actor_motion_bound_landed_wave(const gh_actor_motion *);
int gh_actor_motion_bound_md2_wall(const gh_actor_motion *);
int gh_actor_motion_md2_landed_hit(const gh_actor_motion_bindings *);
int gh_actor_motion_md2_wall_landing(const gh_actor_motion *);
int gh_actor_motion_md2_getup_landing(const gh_actor_motion *);
int gh_actor_motion_registered_em0a_wall_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_registered_em0a_wall_clip(const gh_actor_motion_bindings *,size_t motion,size_t sequence);
int gh_actor_motion_registered_em0a_recover(const gh_actor_motion_bindings *);
/* 217980 selects adjacent launch/landing pairs and a separate hold. */
size_t gh_actor_motion_transform_retreat_row(unsigned variant,int mirror,unsigned phase);
int gh_actor_motion_registered_transform_retreat(const gh_actor_motion_bindings *,
 size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags);
int gh_actor_motion_bound_transform_recovery(const gh_actor_motion *);
int gh_actor_motion_bound_transform_scenery(const gh_actor_motion *);
int gh_actor_motion_bound_transform_front(const gh_actor_motion *,int strong);
int gh_actor_motion_bound_transform_recoil(const gh_actor_motion *,int landing);
int gh_actor_motion_bound_transform_air(const gh_actor_motion *,int landed);
int gh_actor_motion_bound_transform_fall(const gh_actor_motion *);
unsigned gh_actor_motion_transform_ranged_effect(const gh_actor_motion *);
int gh_actor_motion_street_melee(const gh_actor_motion *,unsigned *effect);
int gh_actor_motion_bound_transform_wall(const gh_actor_motion *,int recovery);
int gh_actor_motion_bound_transform_wait(const gh_actor_motion *);
int gh_actor_motion_mirror_supported(const gh_actor_model *);
unsigned gh_actor_motion_begin_flags(const gh_actor_motion_bindings *);
int gh_actor_motion_seek_start(const gh_actor_motion_bindings *,uint32_t start_bits,
 uint32_t blend_frames,uint16_t flags);
/* Combo seeks also prove the exact original motion/SEQ row before release. */
int gh_actor_motion_seek_start_for_motion(const gh_actor_motion_bindings *,
 size_t motion,size_t candidate,uint32_t start_bits,uint32_t blend_frames,uint16_t flags);

gh_actor_motion_status gh_actor_motion_begin_parameters_002a8578(gh_actor_motion *,const gh_actor_motion_bindings *,size_t motion_offset,size_t raw_a2_candidate_offset,uint32_t start_frame_bits,uint32_t blend_frames,uint16_t flags);
/* Direct 157568 initial call: f12=1, f13=0, a3/t0=0. Start with a fresh
 * owner and retry through this same entry. No old-SEQ/effect release. */
gh_actor_motion_status gh_actor_motion_begin_initial_00157568(gh_actor_motion *,
 const gh_actor_motion_bindings *,size_t motion_offset,size_t raw_a2_candidate_offset);
/* Same direct original157568, with f12=0/f13=0. Pins the rate choice
 * through a suspended bind; native444 is zero before pose initialization. */
gh_actor_motion_status gh_actor_motion_begin_initial_zero_rate_00157568(gh_actor_motion *,
 const gh_actor_motion_bindings *,size_t motion_offset,size_t raw_a2_candidate_offset);

gh_actor_motion_status gh_actor_motion_begin_002a8578(gh_actor_motion *,const gh_actor_motion_bindings *,size_t motion_offset,size_t sequence_offset,uint16_t flags);
#ifdef __cplusplus
}
#endif
#endif
