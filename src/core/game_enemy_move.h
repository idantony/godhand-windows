#ifndef GH_GAME_ENEMY_MOVE_H
#define GH_GAME_ENEMY_MOVE_H
#include "game_enemy_damage.h"
#include "game_enemy_em1f_clone.h"
#include "game_camera_follow.h"
int gh_enemy_r302_recovery_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
/* Caller must resolve the live EMS model before passing the raw action argument. */
int gh_enemy_r804_hold56_prompt_002376c0(const gh_actor_model *,const void *argument);
#include "game_enemy_counter_timer.h"
#include "game_action_button_set.h"
#include "game_enemy_near.h"
#include "game_player_targets.h"
#include "game_effect_create.h"
#include "game_actor_motion_call.h"
#include "game_object_opacity.h"
#include "game_collision_solid_step.h"
#include "game_terrain_sphere.h"
#include "game_enemy_route_graph.h"
#include "game_room_state.h"
#include "game_om_factory.h"
#include "game_om_frame.h"
#include "game_om_r202_dagger.h"
#include "game_cloth_finish.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Original twins22FAE0: variant0 selects thrust without any MT call;
 * variant1 consumes one original unit draw. Other variants remain unknown. */
gh_actor_motion_status gh_enemy_boss_pair_thrust_0022fae0(gh_game_mt *,unsigned variant,int *thrust);

/* Original 224090 resource words for supported charge dependencies/phases.
 * Returns -1 without writing either output when the selection is unsupported. */
int gh_enemy_charge_sequence_00224090(unsigned dependency,unsigned phase,unsigned heat,
    size_t *motion_word,size_t *sequence_word);

/* Original 21A654 selection. The active dependency indexes 437150, then
 * 437350 on the alternate path. The optional five-way draw uses 437440.
 * This leaf selects rows/parameters only; live callers authenticate the entry
 * and retain the actual model/resource before admitting attack execution. */
typedef struct {
    uint16_t row;
    uint8_t power,shape,kind,tracking,timed;
    uint32_t speed_bits;
} gh_enemy_attack_selection;
/* 437150 selects 21B1C8 or 21B5C4 by runtime dependency. */
gh_actor_motion_status gh_enemy_unarmed_attack_select_0021b1c8(gh_game_mt *, uint32_t dependency,
    unsigned heat, uint32_t distance_bits, gh_enemy_attack_selection *, uint32_t *frontier);
/* Original 2709A4 pending-action switch. Zero action falls through
 * to the target-angle query. A requested 273960 query runs first. */
typedef struct {
  uint8_t action, variant, try_evade;
} gh_enemy_pending_choice;
gh_actor_motion_status gh_enemy_pending_choice_002709a4(const void *elf, size_t bytes, uint32_t dependency,
                                                        uint16_t player_mode, float distance_squared,
                                                        gh_game_mt *random, gh_enemy_pending_choice *out,
                                                        uint32_t *frontier);

/* 25E874 selects a directory row after the owner has been verified.
 * 25E908 plays a cue before C1. 25EA24 releases effect 1 in mode 2. */
typedef struct {
  uint16_t row;
  uint8_t opening_voice, release_effect, companion;
} gh_enemy_death_choice;
gh_actor_motion_status gh_enemy_death_choice_0025e874(const void *elf, size_t bytes, uint32_t dependency,
                                                      uint32_t route, size_t extent, gh_game_mt *random,
                                                      gh_enemy_death_choice *out, uint32_t *frontier);

/* 21F5A0 follows row selection. The caller supplies the active
 * dependency, which may differ from the one owning the model. */
gh_actor_motion_status gh_enemy_attack_tracking_0021f5a0(const void *elf, size_t bytes, uint32_t dependency,
                                                         unsigned heat, uint32_t base, uint32_t *ticks);
gh_actor_motion_status gh_enemy_attack_select_0021a654(const uint8_t *elf, size_t bytes, gh_game_mt *,gh_frame_random *,
    uint32_t dependency,unsigned heat,unsigned rank,uint32_t distance_bits,
    gh_enemy_attack_selection *,uint32_t *frontier);

/* Original EM0C selector and timed parameter rewrite; live caller retains
 * canonical request/model/resource ownership and the old-SEQ continuation. */
gh_actor_motion_status gh_enemy_em0c_attack_select_0021da24(gh_game_mt *,
    gh_enemy_attack_selection *,uint32_t *frontier);
gh_actor_motion_status gh_enemy_em0c_attack_parameters_0021fa24(gh_enemy_entry *,unsigned hit_flags);

/* Original EM0C 263214 early near/rear choice; common eligibility and
 * target-angle calculation remain with 262AA8. No RNG is consumed here. */
gh_actor_motion_status gh_enemy_em0c_near_choice_00263214(gh_enemy_entry *,
    float distance_squared,float target_angle,int *chosen);

/* Existing 26F120 leaf; retain this continuation during host callback retry. */
typedef struct {
    unsigned phase;
    gh_motion_sound_request sound;
} gh_enemy_recovery_call;
gh_actor_motion_status gh_enemy_recovery_0026f120(gh_enemy_recovery_call *,
    const gh_title_player_view *,gh_actor_model *,gh_motion_sound_consumer,void *,
    gh_game_mt *,int *triggered,uint32_t *frontier);

typedef gh_actor_motion_status (*gh_enemy202_player_grab)(void *,const gh_enemy_actor *,unsigned,uint32_t *);

typedef gh_actor_motion_status (*gh_enemy202_devil_spawn)(void *,const gh_enemy_actor *,
    const gh_enemy_request *,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy202_death_release)(void *,const gh_enemy_actor *,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy_devil_release)(void *,const gh_enemy_entry *,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy_devil_player_grab)(void *,const gh_enemy_entry *,unsigned,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy_devil_item_drop)(void *,gh_om_box_item_drop *,
    const gh_title_player_view *,uint16_t,uint32_t *);
typedef gh_actor_motion_status (*gh_enemy202_item_drop)(void *,gh_om_box_item_drop *,const gh_enemy_actor *,uint16_t,uint32_t *);

typedef struct {
    gh_enemy_entry *entry;
    const gh_enemy_actor_bindings *bindings;
    gh_enemy_node_cache *nodes;
    gh_enemy_hitareas *hitareas;
    gh_actor_motion *motion;
    gh_enemy_timers *timers;
} gh_enemy_move_actor;
typedef gh_actor_motion_status (*gh_enemy_devil_selector)(void *,uint32_t *);

typedef struct gh_enemy202_move {
    gh_enemy_actor *enemy;
    gh_enemy_move_actor runtime;
    gh_enemy_devil_selector devil_selector;
    void *devil_selector_context;
    gh_om_factory *projectile_factory;
    gh_game_devil_camera *r704_split_camera;
    gh_camera_follow *r704_split_follow;
    gh_motion_sound_request r704_periodic_sound;
    uint8_t r704_periodic_stage,r704_periodic_delay;
    struct gh_enemy_ems *enemies;
    gh_enemy_em1f_clone_call split_spawn;
    uint8_t split_count, split_cursor;
    gh_om_runtime_create projectile_create[2];
    float r301_shot_origin[3],r301_shot_velocity[3];
    uint8_t r301_shot_stage,r301_shot_heat;
    float r801_a6_velocity[3];
    uint8_t selector_rear_pending; /* Preserve the committed268300 draw across a ray retry. */
    uint8_t r801_a6_variants[4],r801_a6_shot_index,r801_a6_shot_count,r801_a6_rank_checked,r801_a6_choice_drawn,r801_a6_choice_bit;
    uint32_t r801_ac_count_total;uint8_t r801_ac_calls_left,r801_ac_drawn,r801_ac_draw_bit,r801_ac_count_index;
    float r801_projectile_origin[4];uint32_t r801_projectile_yaw,r801_projectile_sound[2];uint8_t r801_projectile_stage;
    gh_om_r202_dagger_call dagger[2];
    const gh_title_player_view *player;
    const void *elf;
    size_t elf_bytes;
    unsigned stage, texture_node, hit_index;
    uint32_t frontier, dispatch_pc, pending_ai_pc;
    float path_target[3];
    const gh_scene_nearcheck *navigation;
    gh_enemy_route_call route;
    gh_enemy202_hit_call damage;
    gh_motion_sound_request hit_sound;
    const gh_motion_sound_request *issued_take_cue; /* synchronous 271D5C or 271DF4 only */
    gh_effect_create_call impact_create;
    gh_effect_create_bindings impact_bindings;
    uint32_t pickup_weapon_handle;
    uint8_t visibility_done, path_target_ready, visibility_hit;
    uint8_t original_returned, substate67_stage, post_body_index, post_node_index, substate67_phase;
    uint8_t devil_wake_stage, pose_camera_prechecked;
    gh_actor_motion_call substate67_motion;
    const gh_object_opacity_environment *opacity;
    gh_motion_solve post_solve;
    gh_actor_finish_model_call post_finish;
    gh_collision_solid_frame post_solid;
    gh_player_terrain_call wall_call, floor_call;
    gh_terrain_sphere_call sphere_call;
    gh_scene_ray_report floor_report;
    float terrain_start[3], terrain_point[3], terrain_normal[3];
    uint8_t floor_hit, water_effect;
    const gh_title_player_view *player_aux_698;
    uint8_t player_aux_698_known, state1_phase, state71_phase, state71_exit;
    uint16_t reaction_resource_offset;
    gh_object_source_witness wait_resource;
    gh_motion_sound_request reaction_sound;
    gh_enemy_recovery_call recovery;
    float reaction_ray_from[4],reaction_ray_to[4];
    gh_enemy_ema2_damage_call near_damage;
    gh_enemy_ema2_hit_sound near_sound;
    void *near_sound_context;
    const gh_room_state *room_state;
    gh_player_target_bindings targets;
    gh_enemy_request death_transform_request;
    uint16_t pending_transform_resource;
    uint8_t transform_submit_stage;
    gh_frame_random *grab_frame_random; /* Original31CEF8 byte stream, not MT. */
    gh_enemy202_player_grab player_grab;
    void *player_grab_context;
    gh_enemy_devil_player_grab devil_player_grab;
    void *devil_grab_context;
    gh_game_action_buttons *grab_buttons;
    gh_enemy202_devil_spawn devil_spawn;
    void *devil_spawn_context;
    uint8_t death_phase,death_effect_cursor,death_ground_cursor;
    float death_ground[2][4];
    gh_enemy202_death_release death_release;
    void *death_release_context;
    uint16_t death_item;
    uint8_t death_fade_phase,death_drop_registered;
    /* Both death call sites retain the same 273D30 selection. */
    uint64_t death_drop_generation;
    uint32_t death_drop_handle;
    const gh_enemy_entry *death_drop_entry;
    const gh_actor_motion *death_drop_motion;
    const uint8_t *death_drop_bytes;
    uint32_t death_drop_original;
    /* The terminal animation may already have released its C1. Retain the
     * issued call and damage values as they were when 273D30 ran. */
    gh_actor_motion_invocation death_drop_call;
    uint32_t death_drop_sample, death_drop_vital, death_drop_power, death_drop_state;
    uint32_t death_drop_draw;
    uint16_t death_drop_choice;
    uint8_t death_drop_rank, death_drop_drawn;
    gh_om_box_item_drop death_drop;
    gh_enemy_devil_item_drop devil_item_spawn;
    void *devil_item_context;
    gh_enemy_devil_release devil_release;
    void *devil_release_context;
    gh_enemy202_item_drop death_item_spawn;
    void *death_item_context;
    gh_effect_create_call death_effect_create, ambient_light_effect, stun_effect_create, blowaway_effect;
    gh_effect_create_call timer_effect_create;
    uint32_t timer_effect_scale;
    uint8_t timer_effect_stage, timer_tint_node;
    gh_scene_at_manager *scene_jump_at;
    gh_bundle scene_jump_room;
    gh_cloth_step_bindings spring_bindings;
    gh_player_shared_vector *spring_pivot;
    gh_cloth_frame spring_frame;
} gh_enemy202_move;

/* Shared rear response after 2DA038. A zero choice continues at 263464. */
gh_actor_motion_status gh_enemy_rear_choice_002631e8(gh_enemy202_move *, float turn, int *chosen);

/* Registered own-220, 212C08 steps 0/1. The Move invocation owns retries. */
gh_actor_motion_status gh_enemy_devil_choose_rise_002705d8(gh_enemy202_move *);
gh_actor_motion_status gh_enemy_devil_wake_00212c08(gh_enemy202_move *);

/* Actual260B30 Give update using this invocation's borrowed actor/model/
 * hitareas. Alias profile admission authenticates the original entry owner. */
/* 21FEF8 chooses clip, tracking duration and both Give rows together.
 * Motion and sequence are offsets into this actor's own resource. */
typedef struct {
  unsigned power, shape, kind;
  int bank;
  unsigned cue;
} gh_combo_hit;
typedef struct {
  unsigned motion, sequence, ticks;
  gh_combo_hit hit[2];
  unsigned shield_state;
  unsigned blend,turn_delay_bits;
  unsigned effect_bank,effect_index,object_state;
  unsigned write_flags,followup;
} gh_combo_opening;
enum { GH_COMBO_WRITE_TICKS = 1, GH_COMBO_WRITE_HITS = 2, GH_COMBO_WRITE_FOLLOWUP = 4 };
typedef struct {
  int held_shield;
  float distance;
  uint8_t count_186b;
  uint32_t flags_16d4;
  int attached_708;
} gh_combo_conditions;
int gh_enemy_combo_opening_0021fef8(const void *elf, size_t bytes, unsigned runtime_kind, unsigned heat,
                                    const gh_combo_conditions *actor, gh_game_mt *random, gh_combo_opening *out);

/* 222448 and the original 437F90 runtime switch. On failure both
 * the generator and the caller's output remain unchanged. */
int gh_enemy_combo_repetitions_00222448(const void *elf, size_t bytes, unsigned runtime_kind, unsigned heat,
                                        gh_game_mt *random, uint16_t *count);
gh_actor_motion_status gh_enemy_attack_area_00260b30(gh_enemy202_move *);
/* Actual14FB48 queue consumption. Original R200 alias admission follows the
 * bound original motion/SEQ, with no dependence on a mutable Move cursor. */
gh_actor_motion_status gh_enemy_sequence_effects_0014fb48(gh_enemy202_move *);
/* One 268788 invocation after the ordinary ground/pose path. */
gh_actor_motion_status gh_enemy_timer_effect_00268788(gh_enemy202_move *);

/* Borrow original Main+18C bound PFD2 owner before entering Move. */
gh_actor_motion_status gh_enemy204_move_bind_springs(gh_enemy202_move *,const gh_cloth_step_bindings *,
    gh_player_shared_vector *);
gh_actor_motion_status gh_enemy_core01_sound_00271d5c(gh_enemy202_move *);
gh_actor_motion_status gh_enemy_heat_sound_00271df4(gh_enemy202_move *);
gh_actor_motion_status gh_enemy202_move_bind_navigation(gh_enemy202_move *,const gh_scene_nearcheck *);
gh_actor_motion_status gh_enemy202_move_bind_opacity(gh_enemy202_move *,const gh_object_opacity_environment *);
/* Borrow the canonical player auxiliary; NULL is an explicit known-empty binding. */
gh_actor_motion_status gh_enemy202_move_bind_player_aux_698(gh_enemy202_move *,const gh_title_player_view *);
/* Borrows the existing scene effect owner for the original impact call. */
gh_actor_motion_status gh_enemy202_move_bind_impact(gh_enemy202_move *,const gh_effect_create_bindings *);
/* Canonical room actor registry, borrowed by the periodic weapon search. */
gh_actor_motion_status gh_enemy202_move_bind_targets(gh_enemy202_move *,const gh_player_target_bindings *);
/* Same actor-attached sound owner for original 292D18 -> 288F00. */
gh_actor_motion_status gh_enemy202_move_bind_near_sound(gh_enemy202_move *,gh_enemy_ema2_hit_sound,void *);
/* Borrow the selected RoomSave for original 2736F8 -> 295498. */
int gh_enemy_r704_death_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r804_weak_death_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r704_knockdown_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r704_periodic_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r704_throw31_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r704_recovery_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r801_wait_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r801_a6_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r801_projectile_sound_source(const gh_actor_model *,const float *,int16_t);
int gh_enemy_r801_a45_effect_source(const gh_actor_model *,const gh_effect_create_call *,const gh_effect_create_request *);

gh_actor_motion_status gh_enemy202_move_bind_room_state(gh_enemy202_move *,const gh_room_state *);
/* Canonical room AT and bundle for original 24BDA0 same-room jumps. */
gh_actor_motion_status gh_enemy202_move_bind_scene_jump(gh_enemy202_move *,gh_scene_at_manager *,const gh_bundle *);
/* Original actor-only24BDA0 leaf through an already bound canonical AT/room.
 * Same call used by shared Move; no frame/scene cursor is advanced here. */
/* 212BC0 checks the EM11 retreat before the door and wall queries. */
gh_actor_motion_status gh_enemy_idle_route_0026e7d8(gh_enemy202_move *,int *);
gh_actor_motion_status gh_enemy_door_jump_0024bda0(gh_enemy202_move *,const gh_enemy_entry *,const void *,size_t);
gh_actor_motion_status gh_enemy202_move_bind_devil_spawn(gh_enemy202_move *,
    gh_enemy202_devil_spawn,void *);
int gh_enemy_r700_native19_selected_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
gh_actor_motion_status gh_enemy202_move_bind_death_release(gh_enemy202_move *,
    gh_enemy202_death_release,void *);
gh_actor_motion_status gh_enemy202_move_bind_player_grab(gh_enemy202_move *,gh_enemy202_player_grab,void *,gh_game_action_buttons *);
/* One invocation of original 208BE0. Keep the cursor on a suspended result;
 * clear it only before a new Move after an original return. The borrowed
 * player is the canonical Work.playerObj, never a raw guest address. */
/* Read-only evidence for 2923E8's already selected currency/fallback calls.
 * The service still authenticates its live EMS cursor and exact drop owner. */
int gh_enemy202_move_has_selected_fallback_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
/* 292048 uses signed SLTI, including its branch delay slots. */
static inline uint32_t gh_enemy_drop_item_00292048(uint32_t item)
{
  if (item >= 0x80000000u || item < 0x900u)
    return item;
  if (item < 0x940u)
    return 0x3dau;
  if (item < 0xa00u)
    return item == 0x9c2u ? 0x3dcu : item;
  return item < 0xb00u ? 0x3dbu : 0xffffu;
}
int gh_enemy202_move_has_selected_currency_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
int gh_enemy_r703_lethal19_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r703_square_death_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r702_take19_selected_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
int gh_enemy_r702_take19_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r300_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r301_pair_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r204_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r201_wave_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r201_pair_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r201_guard_recovery_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r205_carrier_recovery_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r201_small_hurt_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r205_carrier_small_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r201_operator_recovery_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r201_operator206_key_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
int gh_enemy_r205_carrier_key_drop(const gh_enemy202_move *,const gh_enemy_actor *,uint16_t);
int gh_enemy_r205_carrier_death_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r205_carrier_retirement_owner(const gh_enemy202_move *,const gh_enemy_actor *);
int gh_enemy_r300_md2_death_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
int gh_enemy_r300_md4_death_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r204_unarmed_death_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_transform_selected_drop(const gh_actor_model *,const gh_om_box_item_drop *,uint16_t);

/* Registered right-hand attachment and its issued selection sample. */
int gh_enemy_equipped_locomotion_choice(const gh_enemy202_move *, const uint8_t *);
gh_actor_motion_status gh_enemy202_move_00208be0(gh_enemy202_move *,
    gh_enemy_actor *, const gh_title_player_view *player, const void *elf, size_t elf_bytes);
gh_actor_motion_status gh_enemy_devil_move_00208be0(gh_enemy202_move *,
    const gh_enemy_move_actor *,const gh_title_player_view *,const void *,size_t);
#ifdef __cplusplus
}
#endif
#endif
