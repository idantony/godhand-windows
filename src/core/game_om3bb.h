#ifndef GH_GAME_OM3BB_H
#define GH_GAME_OM3BB_H
#include "game_om_initialize.h"
#include "game_actor_motion_call.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Real cOmbb, factory3164D0,610 bytes, VT428B58. Not cOmb6/630. */
typedef struct {gh_om_init_state common;gh_actor_motion motion;gh_actor_motion_call select;
 gh_bundle_entry clip;uint8_t registered_rate;} gh_om3bb_state;
gh_scene_placement_status gh_om3bb_construct_001b8108(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3bb_initialize_001b81a8(gh_om3bb_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om3bb_abort(gh_om3bb_state *);
#ifdef __cplusplus
}
#endif
#endif
