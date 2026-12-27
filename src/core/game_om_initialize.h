#ifndef GH_GAME_OM_INITIALIZE_H
#define GH_GAME_OM_INITIALIZE_H
#include "game_om_factory.h"
#include "game_actor_model.h"
#include "game_actor_finish_model.h"
#include "game_hitarea_objects.h"
#include "game_hitarea_shapes.h"
#include "game_om_door_geometry.h"
#include "game_collision_solid_units.h"
#include "game_effect_create.h"
#include "game_actor_motion.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_om_initializer_bindings {gh_boot_work *work;gh_heap *packet_heap;const void *fog_rgb;
 gh_game_init_state *init;const gh_hitarea_shape_bindings *shapes;
 gh_scene_dynamic_owner *dynamic;const gh_om_door_shared *door_shared;
 const gh_title_player_view *player;gh_game_collision_solids *solids;
 const void *elf;size_t elf_bytes;gh_core_save_view save;
 const gh_room_state *room_state;
 const gh_effect_create_bindings *effects; /* borrowed real room effects for placed Init */
} gh_om_initializer_bindings;
typedef struct gh_om_init_state {gh_actor_model model;gh_bundle_entry geometry,texture;
 gh_hitarea_object hitarea;gh_om_door_geometry geometry_state;uint8_t *door_segments;gh_om_object *object;const gh_om_initializer_bindings *bindings;
 uint32_t stage,texture_mode,frontier;int model_return;uint8_t hitarea_created;
 const gh_actor_model *item_attachment_owner;
 gh_hitarea_object catapult_attack;uint8_t catapult_attack_created;} gh_om_init_state;
/* OL16 owns the second matrix pass after its normal OM update. */
typedef struct {gh_om_init_state common; gh_actor_finish_model_call finish;} gh_ol16_state;
/* Original3177A0 ->17EC08, placed OL25 with an owned27D effect bank. */
typedef struct {gh_om_init_state common;gh_effect_create_call effect;
 gh_game_effects *effects;gh_effect_view effect_data;gh_object_view resource;uint8_t stage,bank_registered;} gh_ol25_state;
gh_scene_placement_status gh_ol25_construct_0017ec08(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol25_initialize_0017ec98(gh_ol25_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_ol25_release_effect_0017ec40(gh_ol25_state *);
gh_scene_placement_status gh_ol25_abort(gh_ol25_state *);
const gh_om_object *gh_ol25_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_ol25_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);

/* Actual1B7118->door virtual1867E8->1B6FB8. Genuine model/source binding,
 * zeroanimation-source path, flags and direct semantic boundary at1FE218.
 * Future box/dynamicshape work continues SAME owner, nevermetadata-ready. */
/* Sharedactual1B6FB8 plus1B7118 sourcebinding; one modelowner peractor.
 * Runtime3EB has no OMS source; its constructor5E0==NULL genuinely skips
 * placement-action selection. No synthetic zero-filled OMS is supplied. */
gh_scene_placement_status gh_om_common_initialize_001b6fb8(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om_door_initialize_001b7118(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *original_return);
gh_scene_placement_status gh_om_r101_item_construct_001c0068(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om_r101_item_initialize_001c0128(gh_om_init_state *,gh_om_object *,
 const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om_r101_item_collect_001c24e8(gh_om_init_state *);
gh_scene_placement_status gh_om_r101_item_save_001fb1c0(gh_om_init_state *,const uint8_t *);
/* Existing OMS cOmItem fixPos call, before original Init44/9C. */
gh_scene_placement_status gh_om_r101_item_fix_position_001c25f0(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *);
gh_scene_placement_status gh_om_r101_item_position_001c2630(gh_om_init_state *,const uint8_t *);
gh_scene_placement_status gh_om_r101_item_follow_001c2378(gh_om_init_state *);
gh_scene_placement_status gh_om3bd_construct_001b87a8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3bd_initialize_001b8868(gh_om_init_state *,gh_om_object *,
 const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om_initialize_abort(gh_om_init_state *);
gh_scene_placement_status gh_om34f_construct_001a42e8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om34f_initialize_001a4430(gh_om_init_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
/* cOm5C stores two borrowed original cOm59 pointers. Native handles retain
 * the original relation without converting a guest word into a host pointer. */
typedef struct {
 gh_om_init_state common;
 gh_om_object *arms[2];const gh_om_factory *arm_factories[2];uint32_t arm_handles[2];
 const struct gh_om_frame_state *pending_frame; /* native direct2:7D callback only */
} gh_om35c_state;
gh_scene_placement_status gh_om35c_construct_001adb88(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om35c_initialize_001adbe8(gh_om35c_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om_factory_initialize_runtime_35c(gh_om_factory *,gh_om_object *);
gh_scene_placement_status gh_om35c_set_arm_001ae5b0(gh_om_object *,unsigned,gh_om_object *,const float [4],const float [4]);
struct gh_motion_sound_request;
int gh_om35c_sound_request(const gh_actor_model *,const struct gh_motion_sound_request *);


typedef struct {
 gh_om_init_state common;
 gh_hitarea_object attack,contact;
 gh_effect_create_call launch_effect;
 const gh_title_player_view *shooter;
 int attack_index,contact_index;
 uint8_t stage,attack_created,contact_created;
 gh_motion_sound_request em0b_sound;const struct gh_enemy_entry*em0b_shooter;
 uint32_t em0b_shooter_handle,em0b_sound_handle;uint8_t em0b_issued;
 gh_motion_sound_consumer em0b_sound_consumer;void*em0b_sound_context;
 const struct gh_om_frame_state*projectile_effect_frame;
 const struct gh_enemy_entry *em50_shooter;gh_object_view em50_resource;uint8_t em50_issued;
 const struct gh_om_frame_state *em50_impact_frame;
 const struct gh_enemy_entry *r704_shooter;gh_object_view r704_resource;uint8_t r704_issued;
 const struct gh_enemy_entry *em70_shooter;gh_object_view em70_resource;uint8_t em70_type,em70_give_issued;
 const struct gh_enemy_entry *r406_shooter;gh_object_view r406_resource;uint8_t r406_issued;
 const struct gh_enemy_entry *em60_shooter;gh_object_view em60_resource;uint8_t em60_issued,em60_give_issued;
 const struct gh_enemy_entry *r801_shooter;gh_object_view r801_resource;uint8_t r801_issued_type, r801_trail_released;
 const struct gh_enemy_entry *em0d25_shooter;gh_object_view em0d25_resource;uint8_t em0d25_issued;
} gh_om3be_state;
int gh_om3be_em0d25_launch_source(const struct gh_enemy_entry *);
const gh_om_object *gh_om3be_em0d25_registered_owner(const gh_actor_model *, const gh_om_factory **);
gh_scene_placement_status gh_om_factory_create_em0d25_3be(gh_om_factory *, gh_om_runtime_create *,
                                                          const struct gh_enemy_entry *, gh_om_object **);
gh_scene_placement_status gh_om3be_launch_em0d25_001bb548(gh_om3be_state *, const struct gh_enemy_entry *,
                                                          const float[3], const float[3], unsigned,
                                                          const gh_effect_create_bindings *);
gh_scene_placement_status gh_om3be_construct_001b8ff8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om3be_initialize_001b90d0(gh_om3be_state *,gh_om_object *,
 const gh_om_initializer_bindings *);
gh_scene_placement_status gh_om3be_launch_001bb548(gh_om3be_state *,
 const gh_title_player_view *shooter,const float origin[3],const float velocity[3],
 unsigned heat,unsigned launch_type,const gh_effect_create_bindings *);
gh_scene_placement_status gh_om3be_launch_roulette_001bb548(gh_om3be_state *,
 const gh_title_player_view *shooter,const float origin[3],const float velocity[3],unsigned rank);
gh_scene_placement_status gh_om3be_launch_r801_001bb548(gh_om3be_state *,const struct gh_enemy_entry *,const float [3],const float [3],unsigned,unsigned,const gh_effect_create_bindings *);
const gh_om_object *gh_om3be_r801_spread_request(const gh_actor_model *,const gh_effect_create_call *,const gh_om_factory **);
const gh_om_object *gh_om3be_r801_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3be_r704_launch_source(const struct gh_enemy_entry *);
gh_scene_placement_status gh_om3be_launch_r704_001bb548(gh_om3be_state *, const struct gh_enemy_entry *,
                                                        const float[3], const float[3], unsigned,
                                                        const gh_effect_create_bindings *);
int gh_om3be_r406_launch_source(const struct gh_enemy_entry *);
int gh_om3be_em60_launch_source(const struct gh_enemy_entry *);
const gh_om_object *gh_om3be_em60_registered_owner(const gh_actor_model *, const gh_om_factory **);
int gh_om3be_em60_launch_request(const gh_actor_model *, const gh_effect_create_call *);
int gh_om3be_em60_impact_request(const gh_actor_model *, const gh_effect_create_call *);
gh_scene_placement_status gh_om_factory_create_em60_3be(gh_om_factory *, gh_om_runtime_create *,
                                                        const struct gh_enemy_entry *, gh_om_object **);
gh_scene_placement_status gh_om3be_launch_em60_001bb548(gh_om3be_state *, const struct gh_enemy_entry *,
                                                        const float[3], const float[3], unsigned,
                                                        const gh_effect_create_bindings *);

const gh_om_object *gh_om3be_em56_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3be_em56_init_effect_request(const gh_actor_model *,const gh_effect_create_call *);
gh_scene_placement_status gh_om3be_launch_r406_001bb548(gh_om3be_state *,const struct gh_enemy_entry *,const float [3],const float [3],unsigned,unsigned,const gh_effect_create_bindings *);
int gh_om3be_r202_em50_launch_source(const struct gh_enemy_entry *);
const gh_om_object *gh_om3be_r202_em50_registered_owner(const gh_actor_model *,const gh_om_factory **);
const gh_om_object *gh_om3be_r704_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3be_r704_launch_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3be_r704_impact_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3be_r202_em50_launch_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om3be_r202_em50_impact_request(const gh_actor_model *,const gh_effect_create_call *);
gh_scene_placement_status gh_om3be_launch_r202_em50_001bb548(gh_om3be_state *,const struct gh_enemy_entry *,const float [3],const float [3],unsigned,const gh_effect_create_bindings *);
int gh_om3be_em0b_launch_source(const struct gh_enemy_entry *);
const gh_om_object*gh_om3be_em0b_registered_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om3be_em0b_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
gh_scene_placement_status gh_om3be_launch_em0b_001bb548(gh_om3be_state *,const struct gh_enemy_entry *,
 const float [3],const float [3],unsigned,gh_motion_sound_consumer,void *);
gh_scene_placement_status gh_om3be_abort(gh_om3be_state *);
typedef struct {
 gh_om_init_state common;
 gh_hitarea_object areas[2];
 gh_effect_create_call effect,blast;
 const gh_actor_model *parent;
 uint32_t parent_handle;
 int sphere_indices[2];
 uint8_t setup_stage,areas_created[2],fuse_sound_submitted;
} gh_om364_state;
gh_scene_placement_status gh_om364_construct_001b0ce8(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om364_initialize_001b0de8(gh_om364_state *,gh_om_object *,
 const gh_om_initializer_bindings *);
gh_scene_placement_status gh_om364_abort(gh_om364_state *);
#ifdef __cplusplus
}
#endif
#endif
