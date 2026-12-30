#ifndef GH_GAME_ENEMY_DAMAGE_H
#define GH_GAME_ENEMY_DAMAGE_H
#include "game_enemy_actor.h"
#include "game_enemy_md2_attacks.h"

#ifdef __cplusplus
extern "C" {
#endif
/* Pure original26ECD0 threshold and20C8D8 standing-wave selection. */
int gh_enemy_pressure_crossed_0026ecd0(unsigned dependency, unsigned room, int32_t points);
uint32_t gh_enemy_wave_reaction_0020c8d8(unsigned dependency);
/* 26ED68..26EE28, shared by threshold crossings and forced taunts.
 * Retain the same request and phase through a pending attached cue. */
gh_actor_motion_status gh_enemy_pressure_cues_0026ed68(gh_enemy_actor *,unsigned rank,
    gh_motion_sound_request *,uint8_t *phase,uint32_t *frontier);
/* Match the completed native Take to this actor's live balance and resource generation. */
int gh_enemy_current_take_debit(const gh_enemy_actor *, const uint8_t *, unsigned power);
int gh_enemy_r104_fatal_critical(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r104_fatal_kick(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r104_corpse_rekick(const gh_enemy_actor *,const gh_title_player_view *);
/* Original R400 standing lethal interruption: owning native6B/21BA1C sample. */
int gh_enemy_r400_standing_lethal_sample(const gh_enemy_actor *);
/* Fresh ordinary R103 MD2 26ECD0 attached pressure producer. */
int gh_enemy_r103_md2_pressure_voice(const gh_actor_model *);
/* Registered EM04/EM27 body Take, queued26ED68 before1101. */
int gh_enemy_r103_counter_body_pressure_voice(const gh_actor_model *);
/* Retained fast short C1 after a registered twin activation Take. */
int gh_enemy_r103_twin_activation_short_post(const gh_actor_model *);
/* The Take and its immediate direction check borrow the same Give source. */
int gh_enemy_r102_om338_take(const gh_enemy_actor *,const gh_title_player_view *);
/* Original stamp20 counter Heat gain uses the canonical R100 Heat owner. */
gh_actor_motion_status gh_enemy_counter_heat_002a9978(gh_enemy_actor *, uint32_t *frontier);
/* Original 0202 VT+AC arithmetic for the effect-7 player hit. Call at
 * 20A5DC with the signed power already selected by 20A178. Reads the
 * canonical Take ledger source and GameInit Heat, then updates current HP. */
gh_actor_motion_status gh_enemy202_damage_0028fb88(
    gh_enemy_actor *, const gh_title_player_view *current_player, int32_t selected_power,
    uint32_t *frontier);
typedef struct {
    float position[4], scale;
    uint32_t bank, index;
    int32_t mode;
    uint8_t heat_after_critical;
} gh_enemy202_impact_request;
typedef struct {
    gh_motion_sound_request sound;
    const gh_enemy_entry *owner;
    const gh_actor_motion *motion;
    const gh_boot_work *work;
    gh_motion_sound_consumer sound_consumer;
    void *sound_context;
    gh_object_view resource;
    const uint8_t *actor_bytes;
    size_t actor_size;
    uint32_t handle;
    unsigned rank;
    uint8_t phase;
} gh_enemy_default_counter_call;
/* Callee-only original274238 default timer/state/cue, ranks1..5/kind1.
 * The D140 caller owns HP restore, pending cue clear and counter reset.
 * One cursor retains the same entry/handle/motion and resource generation.
 * These are borrowed identities: keep their owners alive until completion or
 * cancellation, then abort any pending sound borrow before retiring resources. */
gh_actor_motion_status gh_enemy_default_counter_00274238(
    gh_enemy_default_counter_call *, gh_enemy_entry *, gh_actor_motion *, unsigned rank,
    unsigned kind, uint32_t *frontier);
/* Cancel the retained native C stack before existing voice/resource cleanup.
 * This does not abort a shared sound owner or roll back the executed prefix.
 * An unfinished call leaves a native abort barrier until owner teardown. */
gh_actor_motion_status gh_enemy_d140_cancel_native(gh_enemy_actor *,uint32_t *frontier);
int gh_enemy_registered_counter_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r700_em24_getup_sound_request(const gh_actor_model *,const gh_motion_sound_request *);

int gh_enemy_view_position(const gh_title_player_view *, float xyz[3]);

/* Immutable Give53 evidence owned by one hit invocation. Source metadata
 * is historical: no consumer may dereference or re-resolve its retired OM.
 * A complete call copy retains the receipt; a new Take resets the whole call. */
typedef struct {
  const gh_enemy_entry *owner;
  const gh_actor_model *model;
  gh_object_view resource;
  const uint8_t *actor_bytes;
  size_t actor_size;
  gh_object_source_witness source_resource;
  uint32_t handle, dependency, source_handle, source_kind, source_vtable;
  uint32_t bank, program, raw_power, give_flags, effective_power;
  uint32_t before, debit_after, after, total, chain;
  float position[3], source_xyz[3];
  uint8_t source_position_valid;
  uint16_t effect, debit_sequence_flags, sequence_flags;
  uint8_t debited, complete;
} gh_enemy_paid_contact;

typedef struct {
    gh_enemy202_impact_request impact;
    gh_motion_sound_request pressure_sound;
    gh_enemy_default_counter_call counter;
    /* Retained native20EF08 ->26F120 call; a pending cue must not
     * disappear when26F120 has already installed positive17CC. */
    unsigned live_recovery_phase;
    gh_motion_sound_request live_recovery_sound;

    uint8_t phase, reacted, effect;
    /* 20A348 can mask SEQ100 before Move inspects the interrupted C1. */
    uint8_t cleared_amplification;
    gh_enemy_paid_contact paid_contact;
} gh_enemy202_hit_call;
/* Completed Give53 only. Validate the invocation, recipient identity, current
 * resource epoch and native debit ledger; never the live source, B box or
 * newly selected reaction state. Valid until the Take sound is consumed. */
/* Only a completed reaction may continue across Move frames. */
int gh_enemy_retains_take(const gh_enemy_actor *, const uint8_t *, unsigned effect, unsigned power);
int gh_enemy_hit_paid_contact(const gh_enemy202_hit_call *, const gh_enemy_entry *);
/* Ordered positive effect-7 and OM304 effect-2E responses at 20A178. The caller keeps
 * this cursor across strict stops and only resets it for a new Move. */
/* Canonical registered EM0A receiver and retained original PL00 Triangle Take. */
/* Canonical registered receiver and original runtime OM3BE retained Give27. */
int gh_enemy_registered_roulette_shockwave_take(const gh_enemy_actor *);
int gh_enemy_transform_shockwave_take(const gh_enemy_entry *,const gh_hitarea_object *,
 const gh_title_player_view *);
/* Direct 271D5C before Move advances the just-completed Give7 timers.
 * The voice caller also validates the exact resource generation. */
int gh_enemy_transform_lethal_critical_post(const gh_actor_model *);
int gh_enemy_transform_takeoff_hit(const gh_actor_model *);
int gh_enemy_transform_critical_fall(const gh_actor_model *);
/* 26AB20 attachment, 21FD50 C1 and published Give12 are separate lifetimes. */
int gh_enemy_room363_attached(const gh_enemy_actor *);
int gh_enemy_em27_unarmed_exchange(const gh_enemy_actor *);
int gh_enemy_em27_pre_pickup_reply(const gh_enemy_actor *,const uint8_t *);
int gh_enemy_twin_radial_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em27_airborne_turn_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_wave4_grenade_post(const gh_enemy_actor *);
int gh_enemy_em27_room363_square_post(const gh_enemy_actor *,const uint8_t *,const gh_title_player_view *);
int gh_enemy_em27_room363_kick_post(const gh_enemy_actor *,const uint8_t *,const gh_title_player_view *);
int gh_enemy_room363_take_clip(const gh_actor_model *);
int gh_enemy_room363_triangle_take(const gh_enemy_actor *,const uint8_t *actor);
int gh_enemy_registered_om307_take(const gh_enemy_actor *);
int gh_enemy_md2_activation_reaction(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r302_critical_post(const gh_actor_model *);
int gh_enemy_r302_square_take(const gh_enemy_actor *,const gh_title_player_view *,int post);
int gh_enemy_md2_activation_critical(const gh_actor_model *);
/* Registered R103 twin Give2A critical producer before271D5C/271DF4. */
int gh_enemy_r103_twin_activation_critical(const gh_actor_model *);
int gh_enemy_md2_charge_critical_post(const gh_actor_model *);
int gh_enemy_md2_heat_critical_post(const gh_actor_model *);
int gh_enemy_md0_exhaustion_reaction(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_md2_landed_wave(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_md2_exhaustion_launch(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_heat_exhaustion_post(const gh_enemy_actor *,const uint8_t *,const gh_title_player_view *);
int gh_enemy_em27_activation_take(const gh_enemy_actor *,const uint8_t *,const gh_title_player_view *);
int gh_enemy_em27_fall_recovery_post(const gh_enemy_actor *enemy,const gh_title_player_view *player);
/* Validate the same live MD0 attack before and after 20CEE8 changes action. */
int gh_enemy_em00_attack_counter_sample(const gh_enemy_actor *enemy,const uint8_t *actor);
int gh_enemy_em00_approach_counter_sample(const gh_enemy_actor *enemy,const uint8_t *actor);
int gh_enemy_em27_wave_counter_owner(const gh_actor_model *);
int gh_enemy_em27_counter_sample(const gh_enemy_actor *enemy,const uint8_t *actor);
/* At 20A4CC the active Heat flag applies to the current square Take.
 * A bound 24C574/24DC38 can outlast Heat. On later samples +17AC and
 * +17B4 still describe the hit that issued the clip. Give2A has its own
 * fixed five-point debit and never enters this calculation. */
static inline int gh_enemy_front_combo_debit(const gh_enemy_entry *entry,unsigned prior,
    unsigned hp,unsigned power,int issued)
{
 if(entry&&entry->b.work&&entry->b.work->room==0x105&&entry->b.init&&
    entry->request.dependency_kind==0x200&&entry->request.dependency_flags==1&&
    entry->object.view.bytes&&entry->object.view.size>0x622&&!entry->object.view.bytes[0x622]){
    if(entry->b.init->heat[0x10])return prior==hp+power*2;
    if(issued&&prior==hp+power*2)return 1;
 }
 return prior==hp+power;
}

int gh_enemy_r105_combo_sample(const gh_enemy_actor *enemy);
int gh_enemy_r105_kick_fall(const gh_enemy_actor *enemy);
int gh_enemy_em03_attached_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player);
int gh_enemy_unarmed_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player);
int gh_enemy_r105_rise_flip(const gh_enemy_actor *enemy,const gh_title_player_view *player);
int gh_enemy_balcony_strike_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_grab_square_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r103_leap_critical_post(const gh_actor_model *);
int gh_enemy_r103_leap_pressure_voice(const gh_actor_model *);
int gh_enemy_r105_strong_square_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em27_knockdown_owner(const gh_actor_model *);
int gh_enemy_em27_street_stun_sample(const gh_enemy_actor *,const uint8_t *,int post);
int gh_enemy_em00_critical_post(const gh_actor_model *);
int gh_enemy_em27_critical_post(const gh_actor_model *);
int gh_enemy_em03_swing_critical_post(const gh_actor_model *);
int gh_enemy_em02_combo_critical_post(const gh_actor_model *);
int gh_enemy_em00_unarmed_knockdown(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em03_unarmed_knockdown(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em03_opening_counter(const gh_enemy_actor *);
int gh_enemy_attached_combo_knockdown(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em03_swing_recoil_entry(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em27_triangle_take(const gh_enemy_actor *,const uint8_t *actor);
int gh_enemy_md4_heat_debit(const gh_enemy_actor *);
int gh_enemy_md4_interrupted_sample(const gh_enemy_actor *);
const gh_md2_attack_track *gh_md2_issued_strike(const gh_actor_motion *motion, uint32_t prior);
int gh_enemy_md2_heat_reaction(const gh_enemy_actor *,const gh_title_player_view *player);
int gh_enemy_em0a_triangle_take(const gh_enemy_actor *,const uint8_t *actor);
int gh_enemy_r101_em0f_kick_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_em14_triangle_contact(const gh_enemy_actor *,const gh_title_player_view *player);
int gh_enemy_registered_body_collateral_take(const gh_enemy_actor *);
int gh_enemy_devil_projectile_take(const gh_enemy_actor *);
int gh_enemy_registered_charge_body_take(const gh_enemy_actor *);

gh_actor_motion_status gh_enemy202_hit_0020a178(
    gh_enemy202_hit_call *, gh_enemy_actor *, const gh_title_player_view *current_player,
    unsigned save_rank, uint32_t *frontier);

gh_actor_motion_status gh_enemy_devil_hit_0020a178(gh_enemy202_hit_call *,
    const gh_enemy_entry *,const gh_enemy_hitareas *,gh_game_scene_tables *,
    const gh_title_player_view *,unsigned save_rank,uint32_t *frontier);

gh_actor_motion_status gh_enemy_take_post_00208be0(gh_enemy202_hit_call *, const gh_enemy_entry *,
                                                   const gh_enemy_hitareas *, gh_enemy_actor *,
                                                   const gh_title_player_view *, const uint8_t *thresholds,
                                                   uint32_t *frontier);

gh_actor_motion_status gh_enemy_devil_take_post_00208be0(gh_enemy202_hit_call *,
    const gh_enemy_entry *,const gh_enemy_hitareas *,const gh_title_player_view *,
    const uint8_t *thresholds,uint32_t *frontier);

/* 208BE0 result-1 continuation for first effect 7. Thresholds are the
 * original CoreSave rank words at 3BF160. */
gh_actor_motion_status gh_enemy202_hit_rank_001fa280(
    gh_enemy_actor *, const uint8_t *thresholds, uint32_t *frontier);
gh_actor_motion_status gh_enemy202_hit_rank_points_001fa280(
    gh_enemy_actor *, const uint8_t *thresholds, unsigned points, uint32_t *frontier);
unsigned gh_enemy_stun_base_00208e08(uint32_t dependency,int variable);
gh_actor_motion_status gh_enemy202_hit_stun_0028ed28(gh_enemy_actor *, uint32_t *frontier);
/* Retained original Take19 source and completed damage ledger. */
int gh_enemy_late_boss_19_post(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_late_boss_19_retained(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r702_wake2a_recoil_entry(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r702_corpse19_retained(const gh_enemy_actor *,const gh_title_player_view *);
int gh_enemy_r702_em24_body_death_entry(const gh_enemy_actor *);
int gh_enemy_r702_body_retained(const gh_enemy_actor *);
int gh_enemy_r700_wave_body_retained(const gh_enemy_actor *);
int gh_enemy_r700_grenade_retained(const gh_enemy_actor *);
int gh_enemy_r702_armed_body_retained(const gh_enemy_actor *);
int gh_enemy_committed_wall_hit(const gh_enemy_actor *, const uint8_t *, unsigned power);
int gh_enemy_unarmed_skill_entry(const gh_enemy_actor *, const gh_title_player_view *, unsigned effect, uint32_t action);
int gh_enemy_md0_combo19_recoil(const gh_enemy_actor *, const gh_title_player_view *);
int gh_r104_skill37_critical_sample(const gh_enemy_actor *);
int gh_r104_skill37_critical_post(const gh_enemy_actor *, const gh_title_player_view *);
/* Position and stage the original unattached 306838 request. The effect
 * consumer owns allocation. A pending request keeps the three MT draws. */
gh_actor_motion_status gh_enemy202_impact_position_00271518(gh_enemy_actor *, float result[4], uint32_t *frontier);
gh_actor_motion_status gh_enemy_entry_impact_position_00271518(const gh_enemy_entry *,
 const gh_hitarea_object *,float result[4],uint32_t *frontier);
gh_actor_motion_status gh_enemy202_impact_00271810(gh_enemy202_hit_call *,
    gh_enemy_actor *, const gh_title_player_view *, uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
