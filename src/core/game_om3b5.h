#ifndef GH_GAME_OM3B5_H
#define GH_GAME_OM3B5_H
#include "game_om_initialize.h"
#include "game_actor_finish_model.h"
/* 3163F0/1B56D8 cOmB5 and its two genuine316460 cOmB6 children. */
typedef struct {
 gh_om_init_state common;
 gh_om_runtime_create create[2];gh_om_object *children[2];uint32_t child_handle[2];
 gh_object_source_witness resource_source;const uint8_t *resource_identity;size_t resource_extent;
 gh_actor_finish_model_call finish;uint8_t stage;
} gh_om3b5_state;
gh_scene_placement_status gh_om3b5_construct_001b56d8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3b6_construct_001b6710(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3b6_initialize_001b67d0(gh_om3b5_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om3b5_initialize_001b57e8(gh_om3b5_state *,gh_om_object *,const gh_om_initializer_bindings *,gh_om_factory *,int *);
const gh_om_object *gh_om3b5_registered_owner(const gh_actor_model *,const gh_om_factory **);
#endif
