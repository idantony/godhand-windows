#ifndef GH_GAME_ENEMY_ENTRY_H
#define GH_GAME_ENEMY_ENTRY_H
#include "game_enemy_initialize.h"
#include "game_enemy_manager.h"
#include "game_object_sounds.h"
#include "game_enemy_em1f_clone.h"
#ifdef __cplusplus
extern "C" {
#endif
enum {GH_ROOM_OBJECT_ENEMY=0x200};
typedef struct {gh_game_init_state *init;gh_room_pools *pools;gh_game_objects *room_objects,*global_objects;
 gh_boot_work *work;gh_heap *room_heap,*packet_heap;const void *fog_rgb;gh_core_save_view save;
 const uint8_t *scenario14,*borrowed586aa4;uint8_t *factory_serial;gh_enemy_se_banks *banks;
 gh_object_resource_bindings resources;gh_static_transform_policy policy;gh_game_effects *effects;const void *boot_elf;size_t boot_elf_bytes;} gh_enemy_entry_bindings;
typedef struct gh_enemy_entry {gh_enemy_entry_bindings b;gh_enemy_request request;int32_t manager_kind;uint32_t argument,stage,frontier,handle;
 int slot;uint8_t resource_from_room,room_reference,global_reference,published,preload_reference;
 uint16_t entry_room; /* Work is reused across scenes. Capture the room at factory admission. */
 uint16_t exchange_item; /* Native copy of the selection at 207DA8. */
 gh_game_title_player object;gh_object_view resource;gh_object_resource_load load,global_load;gh_object_sound_load sound;
 /* Separate virtual Init owns the heavy model; never the ordinary initialize member. */
 const gh_actor_model *heavy_model;
 const struct gh_enemy_devil_entry *transform_owner;
 gh_enemy_em1f_parent em1f_parent;
 gh_enemy_initialize initialize;
 /*239184: native receipt for the completed real EM65 escape death.
  *The original self-damage does not publish a player Take19 ledger. */
 struct {gh_object_source_witness resource;size_t motion,sequence;uint8_t valid;} r704_hold_escape_death;
 /* Set only during a synchronous native hit or death sound callback. */
 const struct gh_enemy202_move *reaction_move;
 /* Only the full actor factory owns combat state beyond this entry. */
 struct gh_enemy_actor *actor_owner;
} gh_enemy_entry;
/* Authenticates the original immutable request through the same published owner. */
gh_actor_model_status gh_enemy_set_no_lost_00274140(const gh_actor_model *,uint32_t *);
int gh_enemy_entry_model_is_registered(const gh_actor_model *);
int gh_enemy_entry_matches_spawn(const gh_enemy_entry *,const gh_boot_work *,const gh_game_init_state *);
/* Existing borrows only. The manager no longer publishes this model. */
int gh_enemy_entry_model_has_marked_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r300_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r205_carrier_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r301_guard_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r600_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r501_death_tail_resource(const gh_actor_model *);
/* Same-Move final R400 death tail after original object mark-bit consumption. */
int gh_enemy_entry_model_has_r400_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r700_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r703_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r702_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_has_r802_death_tail_resource(const gh_actor_model *);
int gh_enemy_entry_model_is_marked_em27(const gh_actor_model *);
/* Same published model plus its constructor-captured resource generation,
 * selected room/global holder and authored MD. Does not require a live clip. */
int gh_enemy_entry_model_has_registered_resource(const gh_actor_model *);
int gh_enemy_entry_model_is_placed_em27(const gh_actor_model *);
int gh_enemy_entry_model_is_r103_balcony(const gh_actor_model *);
int gh_enemy_entry_model_is_r105_em27(const gh_actor_model *);
int gh_enemy_entry_has_exchange_item(const gh_enemy_entry *);
int gh_enemy_entry_model_is_r101_gate_guard(const gh_actor_model *);
int gh_enemy_entry_model_is_r101_wave4(const gh_actor_model *);
int gh_enemy_entry_model_is_registered_heavy(const gh_actor_model *);
int gh_enemy_entry_model_is_r101_ema3(const gh_actor_model *);
/* 28645C publishes only on the original cue. 290770 unlinks the carrier
 * before the final 1C2378 and 284A90 on an existing attachment. */
int gh_enemy_entry_offer_carrier(const gh_actor_model *, uint32_t handle);
int gh_enemy_entry_offer_ready(const gh_actor_model *, uint32_t handle);
int gh_enemy_entry_offer_attached(const gh_actor_model *, uint32_t handle, uint32_t item);
/* Canonical released unarmed EM02/EM03 formation descriptor, independent of
 * placement and room. Timers and the current producer remain caller-owned. */
int gh_enemy_entry_is_released_formation(const gh_enemy_entry *);
/* Same registered native ordinary200..203 owner for the original default
 * counter timer, motion rows and mirror parameter. No room/placement filter. */
int gh_enemy_entry_model_is_default_counter(const gh_actor_model *);
/* Original11C608 MD1/MD4 lender, including the registered R103 EM04 MD1. */
int gh_enemy_entry_model_is_long_grab_lender(const gh_actor_model *);
int gh_enemy_entry_model_is_md2_grab_lender(const gh_actor_model *);
int gh_enemy_entry_model_is_r101_md2_carrier(const gh_actor_model *);
int gh_enemy_entry_model_is_r101_slide_owner(const gh_actor_model *);
int gh_enemy_entry_model_has_r101_md2_recovery(const gh_actor_model *);
int gh_enemy_entry_model_is_r200(const gh_actor_model *);
/* Original EM0C actor in either authenticated stage2 cEm00 resource family. */
int gh_enemy_entry_model_is_em0c(const gh_actor_model *);
/* Immutable original placement flags, with the canonical registered model. */
int gh_enemy_entry_model_requests_weapon(const gh_actor_model *,uint16_t kind);
/* Actual2905D0 resource/factory/manager/virtual9C ordered prefix for202/20A.
 * Original actor return remainsNULL until wholevirtualInit is recovered.
 * Current successful model prefix stops precisely28EBF0 with published=1. */
gh_actor_model_status gh_enemy_entry_002905d0(gh_enemy_entry *,const gh_enemy_entry_bindings *,const gh_enemy_request *,int32_t manager_kind,uint32_t argument,int *original_nonnull);
/* Entry-6 2A2 sibling. ready means slot/resource/actor publication completed;
 * the virtual 284AF8 provider still owns the original return. */
gh_actor_model_status gh_enemy_entry_prepare_2a2_002905d0(gh_enemy_entry *,
 const gh_enemy_entry_bindings *,const gh_enemy_request *,int32_t manager_kind,uint32_t argument,int *ready);
/* Independent original CEm30/CEm31 factories through canonical publication. */
gh_actor_model_status gh_enemy_entry_prepare_3031_002905d0(gh_enemy_entry *,
 const gh_enemy_entry_bindings *,const gh_enemy_request *,int *ready);
/* R105 scenery, through canonical publication before original VT+98. */
gh_actor_model_status gh_enemy_entry_prepare_2ad_002905d0(gh_enemy_entry *,
 const gh_enemy_entry_bindings *,const gh_enemy_request *,int *ready);
typedef struct gh_enemy_devil_entry {
 gh_enemy_entry entry;
 const gh_enemy_entry *parent;
 const gh_game_title_player *parent_object;
 gh_room_pools *parent_pools;gh_game_init_state *parent_init;gh_boot_work *parent_work;
 gh_enemy_request request;uint32_t parent_handle;uint8_t bound,original_null;
} gh_enemy_devil_entry;
/* Typed transform child: shared cEm factory/model, then strict at28EBF0.
 * A live typed parent is retained for the original virtual argument. */
gh_actor_model_status gh_enemy_devil_entry_002905d0(gh_enemy_devil_entry *,
 const gh_enemy_entry_bindings *,const gh_enemy_request *,const gh_enemy_entry *parent);
/* Native alias of original entryParent+628; validate pool handle before owner access. */
/* Pending factory admission: genuine own220 MD/TM3/source and typed parent. */
int gh_enemy_entry_is_registered_transform(const gh_enemy_entry *);
/* Completed consumer retries: retain own child/resource proof without re-reading parent. */
int gh_enemy_entry_has_registered_transform_resource(const gh_enemy_entry *);
/* Standing 25E790 child, independent of its retired parent. */
int gh_enemy_entry_standing_transform(const gh_enemy_entry *);
/* EM20's 235A18 arg5 dispatch is shared by the two spawn modes. */
int gh_enemy_entry_em20_variant_matches(const gh_enemy_entry *,const uint8_t *);
int gh_enemy_entry_r101_devil_matches(const gh_enemy_entry *,const uint8_t *);
int gh_enemy_entry_r101_standing_survivor(const gh_enemy_entry *, const uint8_t *);
int gh_enemy_entry_devil_hold_source(const gh_enemy_entry *);
const gh_title_player_view *gh_enemy_devil_entry_parent_view(const gh_enemy_devil_entry *);
gh_actor_model_status gh_enemy_devil_entry_abort_prefix(gh_enemy_devil_entry *);
/* Nativeabort only ownpausedprefix, not original290770/virtual destructor. */
gh_actor_model_status gh_enemy_entry_abort_prefix(gh_enemy_entry *);
#ifdef __cplusplus
}
#endif
#endif
