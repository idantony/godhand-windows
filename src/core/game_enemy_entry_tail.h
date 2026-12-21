#ifndef GH_GAME_ENEMY_ENTRY_TAIL_H
#define GH_GAME_ENEMY_ENTRY_TAIL_H
#include "game_enemy_entry.h"
#include "game_enemy_base_init.h"
#include "game_player_springs.h"
#include "game_cloth_finish.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 gh_enemy_entry *entry;gh_enemy_base_initialize base;uint32_t stage,frontier,original_counter;
 gh_r207_allocation spring_records;gh_event_spring_profile spring_profile;uint8_t springs_ready;
} gh_enemy_entry_tail;
/* Resume actual2022D0 after208268 complete. Same canonicalCockpit/manager/MT.
 * CurrentEM202/20A continues through271410 default to202B88 HPselector. */
gh_actor_model_status gh_enemy_entry_continue_002022d0(gh_enemy_entry_tail *,gh_enemy_entry *,gh_game_cockpit *);
gh_actor_model_status gh_enemy_devil_continue_002022d0(gh_enemy_entry_tail *,gh_enemy_devil_entry *,gh_game_cockpit *);
gh_actor_model_status gh_enemy_entry_tail_abort(gh_enemy_entry_tail *);
/* Registered native2714E8 caller. A NULL original spring pointer is a real
 * no-op; positive records use the shared complete104010 solver. */
gh_cloth_status gh_enemy_spring_frame_002714e8(gh_enemy_entry_tail *,gh_cloth_frame *,
 const gh_cloth_step_bindings *,gh_player_shared_vector *,uint32_t *);

#ifdef __cplusplus
}
#endif
#endif
