#ifndef GH_GAME_OM382_H
#define GH_GAME_OM382_H

#include "game_om_frame.h"
#include "game_actor_motion_call.h"
#include "game_collision_scroll.h"
#include "se_voice.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    gh_om_init_state common;
    gh_hitarea_object hit[2];
    int shape_index[2];
    gh_actor_motion motion;
    gh_actor_motion_call select_motion;
    gh_effect_create_call landing_effect;
    gh_motion_sound_request landing_sound;
    uint8_t r506_attack_effect_stage;
    gh_bundle_entry clip[2];
    uint32_t frontier;
    uint8_t hit_owned,hit_phase;
    uint32_t r700_36a_launcher;uint8_t r700_shot_give_issued;
    uint32_t r700_373_launcher;
    float r700_shot_from[3],r700_shot_to[3],r700_shot_velocity[3];
    gh_game_effects *pod_effects;gh_effect_view pod_bank;gh_effect_create_call pod_effect;
    gh_object_view pod_resource;uint8_t pod_stage,pod_registered;
    gh_effect_create_call em11_effect[2];uint8_t em11_effect_stage;
    gh_effect_create_call dagger_effect[2];uint32_t dagger_owner;uint8_t dagger_launched,dagger_setup,dagger_impact_stage;
} gh_om382_state;

/* The two factories publish different owners. Keep the live model, exact
 * view and retryable sound/EST call addresses of the publishing factory. */
typedef struct {
    const gh_title_player_view *actor;
    gh_actor_model *model;
    gh_motion_sound_request *sound;
    gh_effect_create_call *effect;
} gh_om363_ground;
struct gh_enemy_entry;
int gh_om_r700_36a_view(const gh_object_view *);
int gh_om_r700_36a_resource(const gh_om_object *);
const gh_om_object *gh_om_r700_36a_effect_owner(const gh_actor_model *, const gh_om_factory **);
int gh_om_r700_36a_effect_request(const gh_actor_model *, const gh_effect_create_call *);
gh_actor_motion_status gh_om_r700_native36a_0026aa30(gh_om_runtime_create *, gh_om_factory *,
                                                     struct gh_enemy_entry *, gh_om_object **, uint32_t *);
gh_object_step_status gh_om363_ground_001c9af0(const gh_om363_ground *,const gh_om_frame_runtime *,
    uint8_t *phase,float rate,uint32_t *frontier);

gh_scene_placement_status gh_om382_construct_001c9140(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om382_initialize_001c9268(gh_om382_state *,gh_om_object *,
    const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om382_abort(gh_om382_state *);
struct gh_enemy_actor;
int gh_om_r506_37a_motion_parameters(const gh_actor_motion_bindings *, size_t, size_t, uint32_t, unsigned,
                                     uint16_t);
gh_actor_motion_status gh_enemy_r506_37a_entry_001d0778(struct gh_enemy_actor *, uint32_t *);
const gh_om_object *gh_enemy_r506_37a_object(const struct gh_enemy_actor *);
gh_actor_motion_status gh_enemy_r506_37a_idle_001d05c0(struct gh_enemy_actor *, uint32_t *);
gh_actor_motion_status gh_enemy_r506_37a_attack_001d0678(struct gh_enemy_actor *, unsigned, uint32_t *);
const gh_om_object *gh_om_r506_37a_model_owner(const gh_actor_model *);
int gh_om_r506_37a_attack_effect(const gh_actor_model *, const gh_effect_create_call *);
gh_actor_motion_status gh_enemy_r506_37a_initialize_00205e24(struct gh_enemy_actor *, uint32_t *);
gh_actor_motion_status gh_enemy_r506_37a_mark(struct gh_enemy_actor *, gh_se_voice_engine *, uint32_t *);

gh_scene_placement_status gh_om3ae_release_bank_001c921c(gh_om382_state *);
const gh_om_object *gh_om3b8_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3b8_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3b8_effect_row(const gh_actor_model *,uint32_t,gh_effect_view);
const gh_om_object *gh_om3ae_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3ae_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om_r500_1a_3b1_resource(const gh_om_object *);
int gh_om_r500_1a_3b1_bound(const gh_om_object *, const gh_actor_model *);
gh_scene_placement_status gh_om_r500_1a_3b1_attach(gh_om_factory *, gh_om_object *, gh_actor_model *,
                                                   gh_game_scene_tables *, gh_collision_scroll_mutation *,
                                                   uint32_t *);
gh_scene_placement_status gh_om_r500_1a_3b1_release(gh_om_object *, int, uint32_t *);
/* Use the already registered room-weapon owner for its original virtual Init. */
gh_scene_placement_status gh_om_factory_initialize_runtime_weapon_001c9268(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om_ev7b_36e_attach(gh_om_factory *,gh_om_object *,gh_actor_model *,uint32_t *);
gh_scene_placement_status gh_om_ev7b_36e_retire(gh_om_factory *,gh_om_object *,gh_actor_model *,gh_se_voice_engine *,uint32_t *);


typedef struct {
    gh_om_runtime_create create;
    gh_actor_model *player;
    uint8_t stage;
} gh_om376_paper;

/* Rooms verified to recreate the original carried OM376 from CoreSave. */
static inline int gh_om376_paper_room_supported(int16_t room)
{
    return room==2||room==0x102||room==0x103||room==0x105;
}

/* Actual pl00::setPaper. The live registered OM owns its model, while
 * PL00 borrows its handle and owns the attachment parent. */
gh_scene_placement_status gh_om376_set_paper_0012c8d8(gh_om376_paper *,gh_om_factory *,
    gh_actor_model *player,gh_core_save_view,gh_game_scene_tables *,
    gh_collision_scroll_mutation *,uint32_t *frontier);
gh_scene_placement_status gh_om376_release_paper_001cf6e0(gh_om376_paper *,
    const gh_title_player_view *player,gh_core_save_view,uint32_t *frontier);

/* Registered placed receiver for ordinary 1C9AF0 and its CORE1B producer. */
int gh_om_placed_ground_weapon(const gh_actor_model *);
int gh_om_placed_ground_sparkle(const gh_actor_model *,const uint32_t position[3],uint32_t yaw);
gh_object_step_status gh_om382_move_prefix_001c9860(gh_om382_state *,const gh_om_frame_runtime *,
    const gh_object_opacity_environment *,uint8_t *phase,float *rate,
    gh_static_transform_policy,uint32_t *frontier);

#ifdef __cplusplus
}
#endif
#endif
