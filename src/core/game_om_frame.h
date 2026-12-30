#ifndef GH_GAME_OM_FRAME_H
#define GH_GAME_OM_FRAME_H
#include "game_om_initialize.h"
#include "game_object_step.h"
#include "game_object_opacity.h"
#include "game_om_damage.h"
#include "game_collision_solid_step.h"
#include "game_actor_motion.h"
#include "game_om_sub.h"
#include "game_effect_create.h"
#include "game_action_buttons.h"
#include "game_om_item_benefit.h"
#include "game_terrain_sphere.h"
#ifdef __cplusplus
extern "C" {
#endif
/* SAME factory actor companion, no second registry/model. Persistent634
 * replaces original door's actor pointer; reset only the invocation cursor
 * between completed calls, not this borrowed identity. */
typedef gh_object_step_status (*gh_om_break_effect)(void *, const gh_actor_model *,
 const uint32_t world_xyz[3], uint32_t yaw_bits, uint32_t *frontier);
typedef gh_object_step_status (*gh_om_break_collision)(void *, uint64_t key, uint32_t *frontier);
typedef gh_object_step_status (*gh_om_remove_sound)(void *, gh_actor_model *, uint32_t *frontier);
typedef gh_object_step_status (*gh_om_stop_sound)(void *,uint32_t handle,uint32_t *frontier);
typedef gh_object_step_status (*gh_om_catapult_impact_sound)(void *,const gh_title_player_view *,
 int16_t bank,int16_t program,uint32_t *frontier);
typedef gh_object_step_status (*gh_om_mount_release)(void *,gh_om_object *,uint8_t *stage,uint32_t *frontier);
typedef struct {
 gh_om_runtime_create create;
 gh_motion_sound_request sound;
 uint16_t selected_kind;
 uint8_t stage,configured;
} gh_om_box_item_drop;
typedef struct {
 gh_motion_sound_request sound;
 uint8_t stage;
 gh_om_item_heat_benefit heat_benefit;
 /* Gold commits before the player cue. A blocked cue belongs to one
  * already-credited item, even if a new object later uses its address. */
 const gh_om_object *currency_owner;
 const uint8_t *currency_save;
 uint64_t currency_generation;
 uint32_t currency_handle;
 uint16_t currency_kind;
} gh_om_item_pickup;
typedef gh_object_step_status (*gh_om_pickup_award)(void *,gh_om_item_pickup *,
    const gh_title_player_view *,uint32_t *frontier);
typedef gh_object_step_status (*gh_om_box_drop_item)(void *,gh_om_box_item_drop *,
 const gh_title_player_view *,uint32_t *frontier);
typedef struct gh_om_frame_runtime {
 gh_game_init_state *init;
 const float *canonical_rate;
 gh_game_collision_solids *solids;
 void *context;
 gh_om_break_effect break_effect;
 /* Explicit original SetEffect integer ABI; caller retains retry cursor. */
 gh_object_step_status (*create_effect)(void *,gh_effect_create_call *,const gh_actor_model *,uint32_t *);
 gh_motion_sound_consumer break_sound;
 gh_frame_random *frame_random; /* original independent31CEF8 owner */
 /* Original global2CB8A0 default-argument call. No actor attachment. */
 gh_object_step_status (*origin_sound)(void *,int16_t bank,int16_t program,uint32_t *frontier);
 gh_om_break_collision break_collision;
 gh_om_remove_sound remove_sound;
 gh_om_stop_sound stop_sound;
 gh_om_catapult_impact_sound catapult_impact_sound;
 const struct gh_motion_ik_globals *ik_globals;
 gh_motion_effect_consumer release_effect;
 const float *fragment_atan_coeff;
 gh_game_action_buttons *action_buttons;
 gh_object_move_resolve resolve_actor;
 gh_game_scene_tables *scene_tables;
 gh_om_box_drop_item drop_item;
 gh_om_pickup_award award_item;
 gh_om_mount_release mount_release;
 gh_object_step_status (*throw_fuse_effect)(void *,gh_om364_state *,uint32_t *);
 gh_object_step_status (*throw_blast_effect)(void *,gh_om364_state *,uint32_t *);
 gh_object_step_status (*stop_throw_voice)(void *,uint32_t,uint32_t *);
 gh_object_step_status (*lever_event)(void *,gh_om_object *,int begin,gh_game_pl_camera **,uint32_t *);
 gh_actor_motion_status (*release_effect_timed)(void *,const gh_title_player_view *,int32_t,uint32_t,uint8_t,uint32_t *);
 gh_object_step_status (*fade_sound)(void *,uint32_t handle,int16_t ticks,uint32_t *frontier);
} gh_om_frame_runtime;
typedef struct gh_om_frame_state {const gh_om_factory *factory;gh_om_object *object;
 const gh_title_player_view *contact634;uint32_t handle,entry,frontier;
 unsigned node_index;uint8_t phase,complete,bound;
 gh_object_opacity_environment environment;uint8_t environment_bound,opacity_complete;
 gh_om_damage_call damage_calls[4];unsigned hit_index;
 gh_om_frame_runtime runtime;gh_collision_solid_frame solid_frame;float runtime_rate;
 struct {gh_player_terrain_call wall,floor;gh_terrain_sphere_call sphere;
  float wall_position[3],floor_position[3];uint8_t phase,action_stage;} om35e;
 gh_motion_sound_request break_sound;
 uint32_t projectile_impact[3];
 gh_om_box_item_drop box_item_drop;
 gh_om_item_pickup pickup;
 gh_om_sub_binding sub_motion;gh_effect_create_call activation_effect;uint8_t om35d_activation_stage;
 uint8_t r300_3b3_move_stage; /* one Move invocation only; NextCall resets */
 /*R204 book20/21/22/23 transaction. Unlike om35d's per-call cursor,
  *6=display countdown,7=box fade,8=book/UI cleanup,9=done survive NextCall. */
 uint8_t r204_book_stage;
 /* Retry cursor for one original1AA510/1AA6C0 invocation, not a second HP ledger. */
 struct {uint8_t stage,base_phase,flash_done,fragments_done;} r201_damage;
 uint8_t runtime_bound,special_phase,box_lottery_phase;
 struct {uint8_t stage,mode,phase,root,bind_token,choice,fx_index;unsigned rank;int ended;} r201_arm;
 struct {float delta[3];uint32_t cursor;const gh_title_player_view*player;} ol21;
 gh_om_sub_rotation_call control_motion;uint32_t lever_action_entry;uint8_t lever_action_phase;
} gh_om_frame_state;
gh_object_step_status gh_om34f_button_action_001a4b90(gh_om_frame_state *,uint32_t,uint32_t *);
int gh_om_r700_casket_sound_request(const gh_actor_model *,const void *);
/* REL1D4's constructor-only mount, with no virtual Init or first node. */
int gh_om_pending_mount(const gh_om_object *,const gh_boot_work *);
gh_object_step_status gh_om_frame_move(gh_om_frame_state *,const gh_om_factory *,const gh_object_move_request *,const gh_boot_work *,gh_static_transform_policy,uint32_t *frontier);
/* Borrow same canonical init/PlCamera/Work5F4 publisher for original2A87E8. */
gh_object_step_status gh_om_frame_bind_environment(gh_om_frame_state *,const gh_object_opacity_environment *);
gh_object_step_status gh_om_frame_bind_runtime(gh_om_frame_state *,const gh_om_frame_runtime *);
gh_object_step_status gh_om_frame_next_call(gh_om_frame_state *);
/* Read-only checked borrow of the SAME initializer model. Never reconstruct
 * raw25C pointers or copy another actor/model. Output unchanged on failure. */
gh_object_step_status gh_om_frame_model_at(const gh_om_frame_state *,gh_actor_model **out);
/* Borrow without requiring or executing original Move. */
/* The family check classifies the root. Only the request check authenticates
 * the current owner and exact call, including its original bank/program. */
int gh_om_prop_break_model(const gh_actor_model *);
int gh_om_prop_break_sound_request(const gh_actor_model *, const void *key);
int gh_om3b0_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_om35e_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_om35e_origin_request(const gh_actor_model *,int program);
const gh_actor_model *gh_om35e_origin_source(const gh_om_factory *,int program);
int gh_om3be_r801_hit_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_om3be_r801_hit_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3be_em0b_trail_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3be_em56_effect_request(const gh_actor_model *,const gh_effect_create_call *);
const gh_om_object *gh_om35c_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3be_em0b_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source);
int gh_om3be_r801_give(const gh_room_pools *,const gh_boot_work *,const gh_title_player_view *);
int gh_om3be_em0d25_give(const gh_room_pools *,const gh_boot_work *,const gh_title_player_view *);
int gh_om3be_em60_give(const gh_room_pools *,const gh_boot_work *,const gh_title_player_view *);
int gh_om3be_r704_give(const gh_room_pools *,const gh_boot_work *,const gh_title_player_view *);
int gh_om3be_r202_em50_give(const gh_room_pools*p,const gh_boot_work*work,const gh_title_player_view*source);
gh_object_step_status gh_om_factory_model_at(const gh_om_factory *,uint32_t handle,gh_actor_model **out);
/* Canonical live non-runtime OMS owner; no Move or resource reconstruction. */
const gh_om_object *gh_om_registered_model_owner(const gh_actor_model *,const gh_om_factory **);
const gh_om_factory *gh_om30c_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om_r101_cylinder_break_factory(const gh_actor_model *,uint32_t *effect);
const gh_om_factory *gh_om301_r702_break_factory(const gh_actor_model *);
uint32_t gh_om_carry_move_entry(const gh_title_player_view *);
gh_object_step_status gh_om_carry_drop_0012b928(const gh_title_player_view *,
 const gh_title_player_view *,const gh_actor_part *);
const gh_om_factory *gh_om410_r801_break_factory(const gh_actor_model *);
/* Registered OM325 original1994A0 break/fade and its direct room cue. */
const gh_om_factory *gh_om325_break_factory(const gh_actor_model *);
int gh_om410_r801_configured_drop_owner(const gh_om_frame_state *,const gh_om_box_item_drop *,const gh_title_player_view *);
const gh_om_factory *gh_om30a_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om33f_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om42e_r703_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om309_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om305_break_factory(const gh_actor_model *,int retained);
const gh_om_factory *gh_om304_break_factory(const gh_actor_model *);
const gh_om_factory *gh_om310_rocker_factory(const gh_actor_model *);
/* Class and vtable lookup only. A zero result identifies no supported room. */
int16_t gh_om_door_break_room(const gh_title_player_view *);
/* Actual room for a registered reused door class; never infer it from kind alone. */
int16_t gh_om_door_break_model_room(const gh_actor_model *,const gh_title_player_view *);
const gh_om_factory *gh_om_fragment_break_factory(const gh_actor_model *);
/* R700 OL03..05 use attached room effects and two virtual sound calls. */
const gh_om_factory *gh_om_r700_pillar_factory(const gh_actor_model *);
/* 1C29D0 -> 1C2DA0 with the CORE 7 break effect. Live ownership
 * and the per-class segment count are verified separately. */
/* Six original R202 graves inherit1C2DA0 with CORE11 / room2:2E. */
static inline int gh_om_is_grave_fragment(unsigned kind)
{return kind>=0x340&&kind<=0x345;}
static inline int gh_om_is_ceramic_fragment(unsigned kind)
{
 return kind==0x303||kind==0x317||kind==0x318||kind==0x319||kind==0x31a||kind==0x31b||
        kind==0x32f||kind==0x336||kind==0x337||kind==0x338||kind==0x339;
}
const gh_om_factory *gh_om338_break_factory(const gh_actor_model *);
/* Resolve the registered OM338 owner from its canonical factory/model-root
 * view. Equal copied descriptors and objects from another pool are rejected. */
const gh_om_object *gh_om_thrown_owner(const gh_room_pools *,const gh_boot_work *,
 const gh_title_player_view *);
const gh_om_object *gh_om338_break_owner(const gh_room_pools *,const gh_title_player_view *actor);
/* Actual1BD430 contact consumer. Call once per original occurrence. */
gh_object_step_status gh_om_frame_contacts_001bd430(gh_om_frame_state *,uint32_t *frontier);
/* Original156488 bit conversion (exponent31 maps to finitefloat, not IEEE
 * half Inf/NaN). Original149220 uses this for MD+3E/+40 UV velocities. */
uint32_t gh_om_half_bits_00156488(uint16_t);
int gh_om3be_em0d25_impact_request(const gh_actor_model *,const uint32_t[3],uint32_t);
int gh_om3be_em0d25_effect_request(const gh_actor_model *,const gh_effect_create_call *);
#ifdef __cplusplus
}
#endif
#endif
