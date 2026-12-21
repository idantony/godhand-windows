#ifndef GH_GAME_OM354_H
#define GH_GAME_OM354_H
#include "game_om_initialize.h"
#include "game_om_sub.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef gh_om_init_state gh_om354_state;
gh_scene_placement_status gh_ol26_construct_0017ee40(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol26_initialize_0017eea0(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
const gh_om_object *gh_ol26_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_ol26_open_0017f1f0(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_ol26_is_open_0017f218(const gh_om_object *,int *,uint32_t *);
/* Original429's600 cOmSub keeps typed root identity and a pending numeric
 * result across failed callbacks/hierarchy updates, never guest pointers. */
typedef struct {gh_om_init_state common;gh_om_sub_binding travel;gh_om_sub_output output;
 float offset[3];gh_motion_sound_request sound;uint8_t pending,applied,sound_active;} gh_ol29_state;
int gh_ol29_direct_sound_request(const gh_actor_model *,const gh_motion_sound_request *);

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
const gh_om_object *gh_ol23_28_registered_owner(const gh_actor_model *,const gh_om_factory **);
gh_scene_placement_status gh_om_single_door_construct(unsigned,void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om_single_door_initialize(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om354_construct_001a8150(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om354_initialize_001a8200(gh_om354_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om354_abort(gh_om354_state *);
#ifdef __cplusplus
}
#endif
#endif
