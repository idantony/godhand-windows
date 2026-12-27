#ifndef GH_GAME_OM3B3_H
#define GH_GAME_OM3B3_H
#include "game_om_initialize.h"
#include "game_scene_dynamic.h"
typedef struct {
  gh_om_init_state common;
  gh_hitarea_object hurt, attack, contact;
  struct gh_scene_dynamic_box *box;
  const float (*points)[4];
  unsigned point_count;
  uint8_t stage, created[3], shaped[3];
  const struct gh_om_frame_state *pending_frame;
  uint32_t loop_sound_handle;
  uint8_t sound_stage, move_sound_pending, retirement_authorized;
} gh_om3b3_state;
int gh_om3b3_resource(const gh_om_object *);
int gh_om3b3_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
const gh_om_object *gh_om3b3_registered_owner(const gh_actor_model *, const gh_om_factory **);
gh_scene_placement_status gh_om3b3_construct_001b39d0(void *, size_t, gh_title_player_view *);
gh_scene_placement_status gh_om_factory_initialize_runtime_3b3_001b3ab8(gh_om_factory *, gh_om_object *);
gh_scene_placement_status gh_om3b3_initialize_001b3ab8(gh_om3b3_state *, gh_om_object *,
                                                       const gh_om_initializer_bindings *, int *);
gh_scene_placement_status gh_om3b3_set_point_table_001b5180(gh_om_object *, const float (*)[4], unsigned);
gh_scene_placement_status gh_om3b3_set_next_point_001b5190(gh_om_object *, unsigned);
/* 1B55A0 releases only the four collision slots; model/fragments stay alive. */
gh_scene_placement_status gh_om3b3_release_collision_001b55a0(gh_om3b3_state *);
const gh_om_object *gh_om3b3_retirement_owner(const gh_actor_model *);
gh_scene_placement_status gh_om3b3_abort(gh_om3b3_state *);
#endif
