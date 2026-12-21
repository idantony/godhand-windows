#ifndef GH_GAME_OM35EF_H
#define GH_GAME_OM35EF_H
#include "game_om_initialize.h"
#include "game_collision_solid_units.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 gh_om_init_state common;
 gh_collision_solid_unit *solid;
 gh_collision_native_sphere *sphere;
 struct gh_scene_dynamic_box *box;
 uint32_t stage,frontier;
 uint8_t solid_created;
} gh_om35ef_state;
gh_scene_placement_status gh_om35e_construct_001b0290(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om35f_construct_001b0b70(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om35ef_initialize(gh_om35ef_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_om35ef_registered_owner(const gh_actor_model *,const gh_om_factory **);
/* The real setter changes only state bytes; dynamic motion is not erased. */
gh_scene_placement_status gh_om35e_set_stop_001b0b08(gh_om_object *);
/* Derived destructor portion only; retains model/resource/registry until base. */
gh_scene_placement_status gh_om35ef_release_derived(gh_om35ef_state *);
gh_scene_placement_status gh_om35ef_abort(gh_om35ef_state *);
/* Original OL0E/316E70/171C90: registered tower, B600 and own DA8 box. */
typedef struct {gh_om_init_state common;struct gh_scene_dynamic_box *box;uint32_t frontier;uint8_t stage;} gh_ol0e_state;
gh_scene_placement_status gh_ol0e_construct_00171c90(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol0e_initialize_00171de8(gh_ol0e_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_ol0e_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_ol0e_set_fake_00173820(gh_om_object *,int,uint32_t *);
gh_scene_placement_status gh_ol0e_release_derived(gh_ol0e_state *);
gh_scene_placement_status gh_ol0e_abort(gh_ol0e_state *);
/* Actual3162A0/1B24E8 cOmb0. Its receiving sphere belongs to common.
 * Motion states remain explicit original frontiers until recovered. */
typedef struct {gh_om_init_state common;uint8_t stage;} gh_om3b0_state;
gh_scene_placement_status gh_om3b0_construct_001b24e8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3b0_initialize_001b2548(gh_om3b0_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_om3b0_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_om3b0_abort(gh_om3b0_state *);
/* Original cOmDoor2: OL0A/OL0D inherit the same layout and collision owner. */
typedef gh_om35ef_state gh_om_door2_state;
gh_scene_placement_status gh_om_door2_construct(uint16_t,void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om_door2_initialize(gh_om_door2_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_om_door2_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_om_door2_release_derived(gh_om_door2_state *);
gh_scene_placement_status gh_om_door2_abort(gh_om_door2_state *);
gh_scene_placement_status gh_om_door2_set_open_001bdbf8(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om_door2_set_close_001bdc20(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om_door2_set_open_fix_001bdc48(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om_door2_set_close_fix_001bdce8(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om_door2_set_open_type_001bdda0(gh_om_object *,int,uint32_t *);
gh_scene_placement_status gh_om_door2_is_open_001bdd90(const gh_om_object *,int *,uint32_t *);
gh_scene_placement_status gh_om_door2_is_moving_001bdd98(const gh_om_object *,int *,uint32_t *);
gh_scene_placement_status gh_om_door2_set_height_001bdd88(gh_om_object *,float,uint32_t *);
/* Lever owns a typed original790 relationship, without borrowing door models. */
typedef struct {gh_om_init_state common;const gh_om_factory *door_factory;
 const gh_room_pools *door_pools;uint32_t door_handle;const gh_om_object *door_cached;} gh_om34f_state;
const gh_om_object *gh_om34f_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_om34f_close_fix_001a4e88(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om34f_set_lock_001a4f28(gh_om_object *,int,uint32_t *);
gh_scene_placement_status gh_om34f_is_open_001a4f10(const gh_om_object *,int *,uint32_t *);
gh_scene_placement_status gh_om34f_connect_door_001a4f30(gh_om_object *,gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om34f_sync_door_001a4f38(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om35f_set_open_001bdbf8(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_om35f_set_close_001bdc20(gh_om_object *,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
