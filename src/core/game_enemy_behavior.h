#ifndef GH_GAME_ENEMY_BEHAVIOR_H
#define GH_GAME_ENEMY_BEHAVIOR_H
#include "game_enemy_timers.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {gh_enemy_timers *timers;uint32_t stage,frontier;} gh_enemy_behavior;
/* Resolve +17B8..+17BD together. A truncated ELF or unknown arm
 * leaves the output unchanged. */
int gh_enemy_behavior_selectors(const gh_enemy_entry *, uint8_t out[6]);
/* The staged initializer preserves published selectors on a retry. */
gh_actor_motion_status gh_enemy_behavior_initialize_002064fc(gh_enemy_behavior *,gh_enemy_timers *);
#ifdef __cplusplus
}
#endif
#endif
