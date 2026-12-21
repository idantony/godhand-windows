#ifndef GH_GAME_OM350_H
#define GH_GAME_OM350_H
#include "game_om_initialize.h"
#include "game_actor_motion_call.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {gh_om_init_state common;gh_hitarea_object attack;gh_collision_solid_unit*solid;gh_collision_native_sphere*sphere;gh_actor_motion motion;gh_actor_motion_call transition;gh_effect_create_call effect;uint8_t attack_created,solid_created,cold_ended;} gh_om350_state;
gh_scene_placement_status gh_om350_construct_001a5100(void*,size_t,gh_title_player_view*);
gh_scene_placement_status gh_om350_initialize_001a5208(gh_om350_state*,gh_om_object*,const gh_om_initializer_bindings*,int*);
gh_scene_placement_status gh_om350_abort(gh_om350_state*);
const gh_om_object*gh_om350_registered_owner(const gh_actor_model*,const gh_om_factory**);
const gh_om_object*gh_om350_sequence_owner(const gh_actor_motion*);
int gh_om350_motion_parameters(const gh_actor_motion_bindings*,size_t,size_t,uint32_t,uint32_t,uint16_t);
int gh_om350_effect_request(const gh_actor_model*,const gh_effect_create_call*);
#ifdef __cplusplus
}
#endif
#endif
