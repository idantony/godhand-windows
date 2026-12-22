#ifndef GH_GAME_ENEMY_EM11_CHILD_H
#define GH_GAME_ENEMY_EM11_CHILD_H
#include "game_enemy_actor.h"
#include "game_om382.h"
#include "se_voice.h"
const gh_enemy_entry *gh_om3b8_parent(const gh_om_object *);
gh_scene_placement_status gh_om3b8_release_bank_pin(gh_om_object *);
gh_actor_motion_status gh_enemy211_child_defer_bank(gh_enemy_actor *,uint32_t *);
gh_effect_status gh_om3b8_finish_deferred_bank(gh_om_object *,gh_game_effects *,uint32_t *);
gh_effect_status gh_om3b8_prepare_deferred_retirement(gh_om_object *,gh_game_effects *,uint32_t *);
gh_actor_motion_status gh_enemy211_child_initialize_0026b9e8(gh_enemy_actor *);
gh_actor_motion_status gh_enemy211_child_mark(gh_enemy_actor *, gh_se_voice_engine *, uint32_t *);
void gh_enemy211_child_cancel_native(gh_enemy_actor *);
gh_object_step_status gh_om3b8_follow_001cd7a8(gh_om_object *, uint32_t *);
#endif
