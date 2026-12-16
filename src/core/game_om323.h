#ifndef GH_GAME_OM323_H
#define GH_GAME_OM323_H
#include "game_om_plank.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef gh_om_plank_state gh_om323_state;
gh_scene_placement_status gh_om323_construct_00197680(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om323_initialize_001977b0(gh_om323_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om323_abort(gh_om323_state *);
#ifdef __cplusplus
}
#endif
#endif
