#ifndef GH_GAME_ENEMY_3031_H
#define GH_GAME_ENEMY_3031_H
#include "game_enemy_actor.h"
#include "frame_state.h"
#include "game_player_targets.h"
#include "game_terrain_sphere.h"
#include "game_collision_solid_step.h"
#include "game_enemy_base_init.h"
#include "game_actor_motion_call.h"
#include "game_actor_finish_model.h"
#include "game_actor_motion_solve.h"
#include "game_player_node_cache.h"
#include "game_collision_solid_units.h"
#include "game_hitarea_shapes.h"
/* Original independent factories313510/313580, not3130E0 or313820. */
int gh_enemy3031_is_entry(const gh_enemy_request *, uint16_t);
gh_title_player_status gh_enemy3031_allocate(gh_game_title_player *, gh_heap *, const gh_boot_work *,
                                             unsigned, int *);
typedef struct gh_enemy3031 {
  gh_enemy_entry entry;
  gh_enemy_model model;
  gh_enemy_base_initialize base;
  gh_actor_motion motion;
  gh_actor_motion_call call;
 gh_effect_create_call sequence_effect;
 uint8_t sequence_effect_done;
  gh_motion_solve solve;
  gh_actor_finish_model_call finish;
  gh_hitarea_object hitarea;
  gh_collision_solid_unit *unit;
  gh_collision_native_sphere *sphere;
  gh_player_mesh_reference nodes[2];
 gh_collision_solid_frame solid_frame;gh_terrain_sphere_call terrain_sphere;
 gh_player_terrain_call wall,floor;float move_ground_y;
  uint32_t stage, frontier, move_start;
  uint16_t move_row;
  int hit_index;
  uint8_t hitarea_created, move_stage, move_returned, move_ended, shadow_constructor_empty,
      retirement_started;
} gh_enemy3031;
gh_actor_model_status gh_enemy3031_initialize(gh_enemy3031 *, const gh_enemy_actor_bindings *, int *);
gh_actor_model_status gh_enemy3031_abort_native(gh_enemy3031 *, const gh_enemy_actor_bindings *);
int gh_enemy3031_model_owner(const gh_actor_model *);
gh_actor_motion_status gh_enemy3031_start_action_00279c88(gh_enemy3031 *,uint32_t *);
int gh_enemy3031_em30_effect_row_bound(const gh_game_effects *,gh_effect_view);
int gh_enemy3031_em30_emitter_bound(const gh_game_effects *,const gh_effect_emitter_view *);
int gh_enemy3031_model_retained(const gh_actor_model *);
gh_actor_motion_status gh_enemy3031_mark_solid(gh_enemy3031 *, gh_game_collision_solids *, uint32_t *);
int gh_enemy3031_shadow_absent(const gh_actor_model *);
int gh_enemy3031_motion_parameters(const gh_actor_motion_bindings *, size_t, size_t, uint32_t, unsigned,
                                   uint16_t);
gh_actor_motion_status gh_enemy3031_move(gh_enemy3031 *, const gh_enemy_actor_bindings *,
                                         const gh_title_player_view *,gh_frame_random *,const gh_player_target_bindings *,gh_motion_sound_consumer,void *);
#endif
