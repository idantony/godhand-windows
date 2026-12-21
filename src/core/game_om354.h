#ifndef GH_GAME_OM354_H
#define GH_GAME_OM354_H
#include "game_om_initialize.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef gh_om_init_state gh_om354_state;
/* Original OL29 owns its motion-controller storage, no collision box. */
gh_scene_placement_status gh_ol29_construct_0017f4e0(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol29_initialize_0017f5d0(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_ol29_registered_owner(const gh_actor_model *,const gh_om_factory **);
/* Original17F9B0/D8/FA00/FA78; commands open/close/openFix/closeFix. */
gh_scene_placement_status gh_ol29_control(gh_om_object *,unsigned,uint32_t *);
gh_scene_placement_status gh_ol29_is_open_0017faf0(const gh_om_object *,int *,uint32_t *);
const gh_om_object *gh_ol20_registered_owner(const gh_actor_model *,const gh_om_factory **);
const gh_om_object *gh_ol2d_registered_owner(const gh_actor_model *,const gh_om_factory **);
/* Original191FA0/192050 and1A8150/1A8200 share a single fragment. */
gh_scene_placement_status gh_om_single_door_construct(unsigned,void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om_single_door_initialize(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om354_construct_001a8150(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om354_initialize_001a8200(gh_om354_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om354_abort(gh_om354_state *);
#ifdef __cplusplus
}
#endif
#endif
