#ifndef GH_GAME_OM_ITEM_BENEFIT_H
#define GH_GAME_OM_ITEM_BENEFIT_H
#include "game_om_factory.h"
#include "game_actor_attached_sound.h"
#include "game_object_step.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 const gh_om_factory *factory;
 gh_game_init_state *init;gh_boot_work *work;gh_core_save_view save;
 const gh_game_title_player *player;gh_actor_model *player_model;
} gh_om_item_heat_benefit_bindings;
typedef struct gh_om_item_heat_benefit {
 const struct gh_om_item_heat_benefit *identity;
 gh_om_item_heat_benefit_bindings bindings;
 const gh_om_object *object;uint32_t handle,frontier,sound_handle;
 gh_object_source_witness source;
 gh_motion_sound_request sound;
 /* Borrow the stable scene provider. Only this pending request is cancelled;
  * completed audio is independent of the collected item's lifetime. */
 gh_actor_attached_sound *sound_source,*sound_owner;
 uint8_t stage,bound,full,complete,cancelled;
} gh_om_item_heat_benefit;
/* Apply the price once before requesting the pickup cue. */
typedef struct {
 uint16_t kind;
 float fraction;
 int16_t gold,program;
} gh_om_health_pickup;
const gh_om_health_pickup *gh_om_item_health_001c0678(const gh_om_factory *,const gh_title_player_view *,uint16_t);
gh_object_step_status gh_om_item_gold_001c2408(gh_core_save_view,const gh_boot_work *,uint32_t);
/* Typed direct request from the live stage-3 roulette benefit. */
int gh_om_item_roulette_sound_owner(const gh_om_item_heat_benefit *);
gh_actor_motion_status gh_actor_attached_sound_roulette(const gh_om_item_heat_benefit *,uint32_t *,uint32_t *);
gh_voice_status gh_se_voice_request_roulette(const gh_om_item_heat_benefit *,gh_se_attached_probe,gh_se_attached_random,uint32_t *);
/* Exact registered E2 benefit owner, independent of constructor capability. */
int gh_om_item_heat_benefit_owner(const gh_om_factory *,const gh_title_player_view *,const gh_om_object **);
/* 1C0678 registered E0/E1/DE and E2 share 1C2408 and the pending player
 * sound lifetime. The heat-specific entry below still accepts only E2. */
gh_object_step_status gh_om_item_registered_benefit_001c0678(gh_om_item_heat_benefit *,
 const gh_om_item_heat_benefit_bindings *,const gh_title_player_view *,uint32_t *);
/* Original 1C1370: optional 1C2408(1000), force1 Heat120,12C530,2CBA48.
 * Unbound/unsupported sound pauses after the completed gold/Heat prefix. */
gh_object_step_status gh_om_item_heat_benefit_001c1370(gh_om_item_heat_benefit *,
 const gh_om_item_heat_benefit_bindings *,const gh_title_player_view *,uint32_t *);
/* Native cancellation releases only this invocation's pending audio; committed
 * original gold/Heat writes remain committed. Repeated abort is idempotent. */
gh_object_step_status gh_om_item_heat_benefit_abort(gh_om_item_heat_benefit *,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
