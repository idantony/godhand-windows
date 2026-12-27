#ifndef GH_GAME_OM371_H
#define GH_GAME_OM371_H
#include "game_om_initialize.h"
#include "game_actor_motion_call.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 gh_om_init_state common;gh_collision_solid_unit *solid;gh_collision_native_sphere *sphere;
 gh_actor_motion motion;gh_actor_motion_call default_wait,loop_run;uint8_t solid_created;
 const struct gh_om_frame_state *pending_frame;
} gh_om371_state;
gh_scene_placement_status gh_om371_construct_001b1b38(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om371_initialize_001b1bd0(gh_om371_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om371_abort(gh_om371_state *);
gh_scene_placement_status gh_om_factory_initialize_runtime_371(gh_om_factory *,gh_om_object *);
const gh_om_object *gh_om371_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om371_sequence_row(uint32_t bank, uint32_t index, unsigned ordinal, const uint8_t *row, size_t row_bytes);
int gh_om371_sequence_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om371_wait_parameters(const gh_actor_motion_bindings *,size_t,size_t,uint32_t,uint32_t,uint16_t);
int gh_om371_motion_parameters(const gh_actor_motion_bindings *,size_t,size_t,uint32_t,uint32_t,uint16_t);
/* One original setter invocation. Zero a new cursor for a new call;
 * repeated calls with a pending/completed cursor resume that invocation. */
gh_actor_motion_status gh_om371_set_motion(gh_om_object *,gh_actor_motion_call *,const gh_actor_motion_bindings *,uint32_t entry,uint32_t *);

gh_actor_motion_status gh_om371_wait_001b1f00(gh_om_object *,gh_actor_motion_call *,const gh_actor_motion_bindings *,uint32_t *);
gh_scene_placement_status gh_om371_texture_001b2118(gh_om_object *,uint16_t,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
