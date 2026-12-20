#ifndef GH_GAME_OM31F_H
#define GH_GAME_OM31F_H
#include "game_om_initialize.h"
#include "game_om_sub.h"
typedef struct {
 gh_om_init_state common;
 gh_hitarea_object attack;
 gh_collision_solid_unit *solid;
 gh_effect_view effect_bank;
 gh_game_effects *effects;
 gh_effect_create_call init_effect;
 uint8_t stage,attack_created,bank_registered;
 gh_effect_create_call cycle_effect;
 gh_om_sub_binding press_motion;gh_om_sub_output press_output;uint8_t press_applied;
 gh_motion_sound_request direct_sound;uint32_t direct_sound_site;uint8_t direct_sound_active;
} gh_om31f_state;
gh_scene_placement_status gh_om31f_construct_00193ea8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om31f_initialize_00194080(gh_om31f_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om31f_abort(gh_om31f_state *);
const gh_om_object *gh_om31f_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om31f_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om31f_direct_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_om31f_cycle_effect_request(const gh_actor_model *,const gh_effect_create_call *);
#endif
