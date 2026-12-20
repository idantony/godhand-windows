#ifndef GH_GAME_OM35A_H
#define GH_GAME_OM35A_H
#include "game_om_initialize.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {gh_om_init_state common;gh_hitarea_object attack;uint8_t attack_created;uint8_t stage;} gh_om35a_state;
gh_scene_placement_status gh_om35a_construct_001abd40(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om35a_initialize_001abe80(gh_om35a_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om35a_abort(gh_om35a_state *);
gh_scene_placement_status gh_om35a_set_face_001adae8(gh_om35a_state *,int show);
gh_scene_placement_status gh_om35a_set_mode_001ada88(gh_om35a_state *,int mode);
gh_scene_placement_status gh_om35a_set_fix(gh_om35a_state *,int open);
/* R0/sub0/no pendingdamage path; leaves the original prompt/opacity/model
 * tail to its shared Move owner. Unknown mechanical states remain strict. */
gh_scene_placement_status gh_om35a_wait_001ac980(gh_om35a_state *,gh_game_init_state *,uint8_t *,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
