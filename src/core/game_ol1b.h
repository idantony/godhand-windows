#ifndef GH_GAME_OL1B_H
#define GH_GAME_OL1B_H
#include "game_om303.h"
#include "game_om_sub.h"
/* The original raw Sub pointers remain native typed bindings. */
typedef struct {gh_om303_state base;gh_om_sub_binding leaves[2];gh_om_sub_rotation_call calls[2];uint8_t initialized_leaves,leaf_cursor,moving[2];} gh_ol1b_state;
gh_scene_placement_status gh_ol1b_construct_0017aad8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol1b_initialize_0017ac90(gh_om303_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_ol1b_target_position_0017b568(gh_om303_state *,float [3],uint32_t *);
gh_scene_placement_status gh_ol1b_close_fix_0017b718(gh_om_object *,uint32_t *);
gh_scene_placement_status gh_ol1b_close_0017b6e8(gh_om_object *,uint32_t *);
#endif
