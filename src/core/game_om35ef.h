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
#ifdef __cplusplus
}
#endif
#endif
