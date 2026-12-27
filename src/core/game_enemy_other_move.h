#ifndef GH_GAME_ENEMY_OTHER_MOVE_H
#define GH_GAME_ENEMY_OTHER_MOVE_H
#include "game_enemy_2a2_final.h"
#include "game_om_frame.h"
#include "game_enemy_weapon.h"
#include "game_player_targets.h"
#include "game_object_opacity.h"
#include "game_actor_motion_call.h"
#include "game_collision_solid_step.h"
#include "game_terrain_sphere.h"
#include "game_enemy_route_graph.h"
#include "game_room_state.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef gh_actor_motion_status (*gh_enemy2a2_offer_item)(void *,gh_om_box_item_drop *,
    const gh_actor_model *,uint32_t,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy2a2_release)(void *,uint32_t,uint32_t *);

enum { GH_OTHER_HIT_BEGIN=210, GH_OTHER_HIT_SOUND, GH_OTHER_HIT_EFFECT, GH_OTHER_HIT_FINISH };
typedef struct {
    const void *owner;
    const gh_title_player_view *player;
    const gh_player_target_bindings *target_bindings;
    const gh_object_opacity_environment *opacity;
    gh_motion_effect_consumer effect;
    void *effect_context;
    gh_motion_sound_consumer sound;
    void *sound_context;
    gh_actor_motion_call motion;
    gh_motion_solve solve;
    const gh_scene_nearcheck *navigation;
    gh_enemy_route_call route;
    gh_actor_finish_model_call finish;
    gh_collision_solid_frame solid;
    gh_terrain_sphere_call sphere;
    gh_player_terrain_call wall, floor;
    gh_scene_ray_report report;
    float old[3], home_distance;
    uint32_t frontier, timer_word;
    unsigned texture_cursor;
    uint8_t stage, original_returned, nearby;
    uint16_t reaction_resource_offset;
    uint16_t hit_source_kind;
    gh_motion_sound_request sound_request;
    gh_effect_create_call landing_effect;
    gh_object_step_status (*create_effect)(void *,gh_effect_create_call *,const gh_actor_model *,uint32_t *);
    void *create_effect_context;
    uint8_t ground_phase;
    gh_enemy2a2_offer_item offer_item;
    const gh_om_factory *offer_factory;
    gh_om_box_item_drop offer;
    uint32_t actor_handle;
    const gh_room_state *death_room;
    gh_core_save_view death_save;
    gh_enemy2a2_release death_release;
    void *death_context;
} gh_enemy_other_move;

gh_actor_motion_status gh_enemy_other_move_bind_death(gh_enemy_other_move *,
    const gh_room_state *,gh_core_save_view,gh_enemy2a2_release,void *);

/* Borrow the same room/player resolver and ELF as ordinary player target queries. */
gh_actor_motion_status gh_enemy_other_move_bind_targets(gh_enemy_other_move *,
    const gh_player_target_bindings *);
gh_actor_motion_status gh_enemy_other_move_bind_2a2_services(gh_enemy_other_move *,
    const gh_object_opacity_environment *,gh_motion_effect_consumer,void *,
    gh_motion_sound_consumer,void *);
gh_actor_motion_status gh_enemy_other_move_bind_2a2_offer(gh_enemy_other_move *,
    gh_enemy2a2_offer_item,const gh_om_factory *,uint32_t);
gh_actor_motion_status gh_enemy_other_move_bind_navigation(gh_enemy_other_move *,
    const gh_scene_nearcheck *);
/* Stable per-invocation cursors. Borrow existing EMS factory owners. */
gh_actor_motion_status gh_enemy_ema5_move_00289e38(gh_enemy_other_move *,
 gh_enemy2a2_virtual_init *,const gh_title_player_view *);
gh_actor_motion_status gh_enemy2a2_move_002856c0(gh_enemy_other_move *,
    gh_enemy2a2_virtual_init *,const gh_title_player_view *);
gh_actor_motion_status gh_enemy363_move_001c9860(gh_enemy_other_move *,
    gh_enemy_weapon_init *,gh_motion_effect_consumer effect,void *effect_context);
gh_actor_motion_status gh_enemy363_ground_move_001c9860(gh_enemy_other_move *,
    gh_enemy_weapon_init *,const gh_om_frame_runtime *);
#ifdef __cplusplus
}
#endif
#endif
