#ifndef GH_GAME_OM3BB_H
#define GH_GAME_OM3BB_H
#include "game_om_initialize.h"
#include "game_actor_motion_call.h"
#include "game_object_step.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Real cOmbb, factory3164D0,610 bytes, VT428B58. Not cOmb6/630. */
typedef struct {gh_om_init_state common;gh_actor_motion motion;gh_actor_motion_call select;
 gh_bundle_entry clip;uint8_t registered_rate;const struct gh_om3bb_fire_call *sound_call;} gh_om3bb_state;
gh_scene_placement_status gh_om3bb_construct_001b8108(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3bb_initialize_001b81a8(gh_om3bb_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om3bb_abort(gh_om3bb_state *);
struct gh_om_frame_runtime;
/* Canonical runtime factory/model/resource owner; survives action changes. */
const gh_om_object *gh_om3bb_registered_owner(const gh_actor_model *,const gh_om_factory **);
typedef struct gh_om3bb_fire_call {const gh_om_factory *factory;gh_om_object *object;
 const struct gh_om_frame_runtime *runtime;uint32_t handle;uint8_t stage,clear,complete,bound;
 gh_effect_create_call effect;gh_motion_sound_request sound;} gh_om3bb_fire_call;
gh_object_step_status gh_om3bb_set_fire_001b8480(gh_om3bb_fire_call *,const gh_om_factory *,gh_om_object *,const struct gh_om_frame_runtime *,uint32_t *);
gh_object_step_status gh_om3bb_clear_fire_001b8518(gh_om3bb_fire_call *,const gh_om_factory *,gh_om_object *,const struct gh_om_frame_runtime *,uint32_t *);
int gh_om3bb_fire_voice_issued(const gh_actor_model *,int16_t program,const void *request_key);
gh_object_step_status gh_om3bb_ck_bomb_001b8718(const gh_om_factory *,const gh_om_object *,unsigned *);
#ifdef __cplusplus
}
#endif
#endif
