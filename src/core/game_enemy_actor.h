#ifndef GH_GAME_ENEMY_ACTOR_H
#define GH_GAME_ENEMY_ACTOR_H
#include "game_enemy_finalize.h"
#include "game_actor_motion_ik.h"
#include "game_world_light.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {gh_enemy_entry_bindings entry;gh_game_cockpit *cockpit;const gh_motion_ik_globals *ik;
 gh_game_scene_tables *actors;const float *atan_coeff,*canonical_rate;gh_motion_solve_ray ray;void *ray_context;
 gh_motion_effect_consumer effect;void *effect_context;
 const gh_effect_create_bindings *spawn_effect;gh_game_collision_solids *solids;gh_heap *default_heap;
 const gh_enemy_node_names *node_names;
 gh_hitarea_shape_bindings shapes;
 gh_em_numeric_policy numeric_policy;
 gh_collision_scroll_mutation *weapon_scroll;
 gh_game_world_light *world_light;
 gh_om_factory *om_factory;
} gh_enemy_actor_bindings;
/* ONEoriginalEntryEm invocation anditsownedactor metadata. NOT a second
 * enemylist: canonicalinit64slots/top/last andpools remain authoritative.
 * Keepthisownerandallborrowedbindings alive after originalactor return. */
typedef struct gh_enemy_actor {gh_enemy_entry entry;gh_enemy_entry_tail tail;gh_enemy_hp hp;gh_enemy_motion motion;gh_enemy_pose pose;
 gh_enemy_shadow shadow;gh_enemy_solids solids;gh_effect_create_call spawn_effect;gh_enemy_node_cache nodes;gh_enemy_timers timers;gh_enemy_behavior behavior;
 gh_enemy_hitareas hitareas;gh_enemy_finalize final;gh_enemy_actor_bindings b;gh_enemy_request request;
 gh_om_runtime_create r506_37a;uint8_t r506_37a_stage;
 gh_om_runtime_create em11_child;uint8_t em11_child_stage;
 /* Original2937C0 mutually stores cEm00+6B4. Native partners retain
  * generation-bearing registry identity instead of a truncated host pointer. */
 struct {const gh_enemy_entry *entry;gh_object_source_witness resource;uint32_t handle;} em70_team_partner;
 struct gh_enemy_d140_invocation *d140_invocation;
 uint8_t d140_cancelled; /* Native abort barrier; cleared by owner teardown. */
 /* Real lethalTake19 producer receipt. HitArea clears its packet next frame;
  * this native owner retains values/resource identity until its teardown. */
 struct {
   const gh_title_player_view *source;
   const uint8_t *source_bytes;
   gh_object_source_witness resource;
   uint32_t before, power;
   uint8_t valid;
 } late19;
 /* 20A524 saves HP even for a hit on an already depleted target.
  * Record the committed Take separately from the following wall hit. */
 struct {
   uint64_t owner_identity, generation;
   uint32_t handle, before, after, power, total, chain;
   uint16_t effect;
   uint8_t valid;
   uint32_t item; /* Item carried at the committed hit, before the death drop. */
 } take_debit;
 /* 272134 makes a second debit without replacing the original hit.
  * Both amounts belong to this actor until the next Take. */
 struct {uint32_t before,after,debit;uint8_t stage,valid;} wall_hit;
 /* Original272134 debit after an authenticated R102 Take19 recoil. */
 struct {
   gh_object_source_witness resource;
   const gh_title_player_view *source;
   const uint8_t *source_bytes;
   uint32_t handle, request_flags, before, after, debit, saved, power;
   uint8_t stage, valid;
 } r102_wall19;
 struct {
   gh_object_source_witness resource;
   size_t motion, sequence;
   uint32_t start, blend, flags, from_state, own_y, limit;
   uint8_t valid;
 } r600_void_death;
 /*251614's actual wall timeout has a separate origin from209E10. */
 struct {
   gh_object_source_witness resource;
   size_t motion, sequence;
   uint32_t start, blend, flags, from_state, elapsed, before, power;
   uint8_t valid;
 } r600_wall_timeout_death;
 /* Native receipt for20A178 on the already dead0102 owner. The original
  * lethal producer remains immutable when17AC is correctly overwritten0. */
 struct {uint32_t ledger_a,ledger_b,counter_draw;uint8_t stage;} r702_corpse19;

 /* Actual R200 Give07/power3 at SEQ100 commits six HP. Retain that
  * producer proof for the original strong recoil after HitArea resets. */
 struct {
   gh_object_source_witness resource;
   const gh_title_player_view *source;
   const uint8_t *source_bytes;
   uint32_t handle, before, after, paid;
   uint8_t valid;
 } r200_square;
 /* Committed non-player Give2E receipt. It never impersonates late19. */
 struct {gh_object_source_witness resource;uint32_t sender_handle,before,power,ledger_a,ledger_b;uint8_t valid;} r702_body_hit;
 int32_t manager_kind;uint32_t argument,stage,frontier;uint8_t bound,null_request,original_null;} gh_enemy_actor;

/* Standalone EntryEm and full enemy actors both publish registered models.
 * A live model alone cannot establish that timers, weapons or combat
 * receipts exist beyond the end of gh_enemy_entry. */
static inline const gh_enemy_actor *gh_enemy_actor_from_entry(const gh_enemy_entry *entry)
{
  const gh_enemy_actor *actor = entry ? entry->actor_owner : NULL;
  return actor && &actor->entry == entry ? actor : NULL;
}

static inline int gh_enemy_actor_active(const gh_enemy_entry *entry)
{
  const gh_enemy_actor *actor = gh_enemy_actor_from_entry(entry);
  return actor && actor->stage == 13;
}

static inline const gh_enemy_actor *gh_enemy_actor_motion_owner(const gh_actor_model *model)
{
  const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
  const gh_enemy_actor *actor = gh_enemy_actor_from_entry(entry);
  if (!actor || model != &entry->initialize.model.model || model->motion_owner != &actor->motion.motion)
    return NULL;
  return actor;
}
int gh_enemy_r202_reaction_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r302_square_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
int gh_enemy_r302_attack_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_enemy_r703_attack_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_enemy_r302_death_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
/* Supportedoriginal202/20A weaponlessappearance0/3 initialization. Genuine
 * originalactor isreturned ONLYafter2022D0 originalbool1. Everyunknowncallee
 * retains frontier/prefix; noAI/frame/renderer readiness isacknowledged. */
gh_actor_motion_status gh_enemy_actor_enter_002905d0(gh_enemy_actor *,const gh_enemy_actor_bindings *,const gh_enemy_request *,int32_t manager_kind,uint32_t argument,gh_game_title_player **original_actor);
/* Nativecancel/shutdown only, after task/consumer cancellation, BEFORE
 * canonicalmanager reset/pools/solids/HitArea globalcleanup. Not290770 ack. */
gh_actor_motion_status gh_enemy_actor_shutdown_native(gh_enemy_actor *);
/* Native model lifetime detach; original lights never dereference a retired owner. */
gh_actor_motion_status gh_enemy_actor_release_lights_native(gh_enemy_actor *);
/* Exact original205368 pending producer; never a raw actor field passport. */
int gh_enemy203_spawn_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_enemy_r600_void_death(const gh_actor_model *);
int gh_enemy_r600_wall_timeout_death(const gh_actor_model *);
#ifdef __cplusplus
}
#endif
#endif
