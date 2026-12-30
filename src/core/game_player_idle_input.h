#ifndef GH_GAME_PLAYER_IDLE_INPUT_H
#define GH_GAME_PLAYER_IDLE_INPUT_H
#include "game_player_frame.h"
#include "game_player_targets.h"
#include "game_action_buttons.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Actual123938(player,0), not the param2!=0 animation-gated caller.
 * The state owns canonical typed69C/6A4 values across calls; use begin, never
 * memset a live state to start the next invocation. Bindings address must remain stable through an invocation. Original return is published only on a genuinely completed branch. */
typedef struct gh_player_idle_input_bindings {gh_player_frame_bindings frame;gh_player_target_bindings targets;gh_game_action_buttons *action_buttons;} gh_player_idle_input_bindings;
typedef struct gh_player_idle_input {gh_player_idle_input_bindings b;const gh_player_idle_input_bindings *source_bindings;uint32_t phase,frontier;uint8_t bound;gh_player_frame_effect_request effect;gh_player_target pickup,interaction;} gh_player_idle_input;
/* Native invocation boundary only, preserves typed targetfield values.
 * Caller still executes original12BFB8 if original_return==0. */
gh_player_frame_status gh_player_idle_input_begin(gh_player_idle_input *);
gh_player_frame_status gh_game_player_idle_cleanup_0012bfb8(gh_player_idle_input *);
gh_player_frame_status gh_game_player_interact_prompt_002dc108(
 const gh_player_idle_input_bindings *,const gh_player_target *,uint32_t *frontier);
/* 2DB7E0 family. Publication and acceptance each sample the live gate. */
int gh_player_prompt_disabled(const uint8_t *player, const gh_game_init_state *init);
gh_player_frame_status gh_game_player_prompt_begin(gh_title_player_view *,
 const gh_game_init_state *,uint32_t callback,int *camera_exit);
gh_player_frame_status gh_game_player_pickup_prompt_002dbd40(
 const gh_player_idle_input_bindings *,const gh_player_target *,uint32_t *frontier);
gh_player_frame_status gh_game_player_input_cleanup_0012bfb8(const gh_player_frame_bindings *,uint32_t *frontier);
/* 124110 selects dodge variant 0 on a buffered forward stick input. */
int gh_game_player_buffered_evade_00124110(uint8_t *player);
/* Shared right-stick selection in original 123938, after the camera gate. */
gh_player_frame_status gh_game_player_directional_dodge_00124154(
 const gh_title_player_view *,uint32_t *frontier);
/* Call after the original modal/sequence gates, before face-button dispatch. */
gh_player_frame_status gh_game_player_input_release_00123acc(
 const gh_player_frame_bindings *,int *release,uint32_t *frontier);
gh_player_frame_status gh_game_player_input_heat_00123938(
 const gh_player_frame_bindings *,int mode_one,int *expired,uint32_t *frontier);
gh_player_frame_status gh_game_player_idle_input_00123938(gh_player_idle_input *,const gh_player_idle_input_bindings *,int *original_return);
/* Original 123938(player,1), ordinary evade cancel windows. */
gh_player_frame_status gh_game_player_dodge_input_00123938(gh_player_idle_input *,
 const gh_player_idle_input_bindings *,int *original_return);
/* Shared1169D8 query used by idle and mode1 SEQ40 callers. A hit
 * publishes580/598; the caller performs the original state37 transition. */
gh_player_frame_status gh_game_player_r700_area_input_001169d8(const gh_player_frame_bindings *, int *found,
                                                               uint32_t *frontier);
/* Shared12C758 type13 input query; no-hit continues, positive jump prompt
 * retains its original2DBE98 entry until that producer is recovered. */
gh_player_frame_status gh_game_player_area13_input_0012c758(
 const gh_player_frame_bindings *,uint32_t *frontier);
/* Original mode1's SEQ bit10 window shares 123ACC's neutral target queries. */
gh_player_frame_status gh_game_player_reaction_input_active_00123acc(
 gh_player_idle_input *,const gh_player_idle_input_bindings *,int *original_return);
#ifdef __cplusplus
}
#endif
#endif
