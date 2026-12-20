#ifndef GH_GAME_OM359_H
#define GH_GAME_OM359_H
#include "game_om_initialize.h"
#include "game_actor_motion_call.h"
#include "game_actor_finish_model.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 gh_om_init_state common;
 gh_hitarea_object attack;uint8_t attack_created,stage,retire_effect;
 gh_collision_solid_unit *solid;
 struct gh_scene_dynamic_box *boxes[3];
 gh_effect_create_call init_effects[2];
 gh_actor_motion motion;gh_actor_finish_model_call finish;gh_game_effects *effects;
 const gh_om_object *parent;const gh_om_factory *parent_factory;
 gh_object_source_witness resource_source;const uint8_t *resource_identity;size_t resource_extent;
 gh_object_source_witness parent_source;uint32_t parent_handle;
} gh_om359_state;
gh_scene_placement_status gh_om359_construct_001a9858(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om359_initialize_001a9a30(gh_om359_state *,gh_om_object *,const gh_om_initializer_bindings *,const gh_effect_create_bindings *,int *);
gh_scene_placement_status gh_om359_abort(gh_om359_state *);
const gh_om_object *gh_om359_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om359_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);
gh_scene_placement_status gh_om359_set_parent_001aad88(gh_om_object *arm,gh_om_object *parent,int32_t part,const float position[4],const float rotation[4]);
gh_scene_placement_status gh_om359_follow_001aade0(gh_om359_state *);
gh_scene_placement_status gh_om31f_target_position_00195850(gh_om_init_state *,const gh_title_player_view *player,float position[3]);
gh_scene_placement_status gh_om359_target_position_001aa058(gh_om359_state *,const gh_title_player_view *player,float position[3]);
gh_scene_placement_status gh_om_factory_initialize_runtime_359(gh_om_factory *,gh_om_object *,const gh_effect_create_bindings *);
#ifdef __cplusplus
}
#endif
#endif
