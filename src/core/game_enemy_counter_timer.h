#ifndef GH_GAME_ENEMY_COUNTER_TIMER_H
#define GH_GAME_ENEMY_COUNTER_TIMER_H

#include "game_actor_motion.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Internal 274238 calculation. Callers authenticate the actor and select
 * the already supported arm before requesting a timer refresh. */
typedef enum {
    GH_COUNTER_TIMER_ORDINARY,
    GH_COUNTER_TIMER_SHORT,
    GH_COUNTER_TIMER_EM27,
    GH_COUNTER_TIMER_R104_FIXED
} gh_counter_timer_arm;

/* Consume at most one jitter draw from the supplied stream. On failure
 * both the stream and the result are unchanged. The caller owns the
 * 16D0 bit 2000 bypass, the 173C write, sound and the later reset draw. */
gh_actor_motion_status gh_enemy_counter_delay_00274238(gh_counter_timer_arm arm,
    unsigned rank, gh_game_mt *random, uint32_t *delay_bits, uint32_t *frontier);

/* Existing Move and Take entry point. short_arm is exactly 0 or 1.
 * The 2000 flag bypasses the refresh after validating the arguments. */
gh_actor_motion_status gh_enemy_counter_duration_00274238(const struct gh_enemy_entry *entry,
    unsigned rank, int short_arm, uint32_t *frontier);

#ifdef __cplusplus
}
#endif
#endif
