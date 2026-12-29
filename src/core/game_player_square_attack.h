#ifndef GH_GAME_PLAYER_SQUARE_ATTACK_H
#define GH_GAME_PLAYER_SQUARE_ATTACK_H
#include "game_player_frame.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 const gh_player_frame_bindings *bindings;
 gh_player_motion_request motion;
 uint32_t frontier;
 uint8_t stage,skill;
} gh_player_square_attack;
int gh_player_combo_motion_supported(uint32_t skill);
/* Only already verified entries of the original switch are aliases. */
int gh_player_combo_motion_alias(uint32_t skill,uint32_t known_skill);
int gh_player_combo_motion_ca_cue(uint32_t skill,
 const uint8_t *resource,size_t bytes,size_t motion,size_t sequence,size_t index,
 const uint8_t record[12]);
int gh_player_combo_motion_e2_cue(uint32_t skill,
 const uint8_t *resource,size_t bytes,size_t motion,size_t sequence,size_t index,
 const uint8_t record[12]);
int gh_player_combo_motion_shape_supported(uint32_t skill,unsigned side,
 uint32_t shape,uint32_t effect);
struct gh_actor_motion_bindings;
int gh_player_combo_motion_seek_supported(const struct gh_actor_motion_bindings *,
 size_t motion,size_t candidate,uint32_t start_bits,uint32_t blend_frames);
/* Original ComboObj_startNext, for skills with a verified native motion binding.
 * Caller already completed the attack target/distance prefix of 10D3A8.
 * On success the same motion owner is ready to advance. */
gh_player_frame_status gh_player_square_attack_begin_00126918(
 gh_player_square_attack *,const gh_player_frame_bindings *);
#ifdef __cplusplus
}
#endif
#endif
