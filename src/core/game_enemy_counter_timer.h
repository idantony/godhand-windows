#ifndef GH_GAME_ENEMY_COUNTER_TIMER_H
#define GH_GAME_ENEMY_COUNTER_TIMER_H

#include "game_actor_motion.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 0 is invalid. The original defaults (including out of range) are valid. */
unsigned gh_enemy_ground_counter_mask_0020b60c(const void *elf, size_t size, uint32_t dependency);

/* Original 447130 dispatch uses the live dependency, including exchanges. */
typedef enum {
    GH_COUNTER_TIMER_ORDINARY,
    GH_COUNTER_TIMER_SHORT,
    GH_COUNTER_TIMER_EM27,
    GH_COUNTER_TIMER_ZERO,
    GH_COUNTER_TIMER_INVALID
} gh_counter_timer_arm;

gh_counter_timer_arm gh_enemy_counter_profile_00274238(const void *elf, size_t size, uint32_t dependency);

/* Consume at most one jitter draw from the supplied stream. On failure
 * both the stream and the result are unchanged. The caller owns the
 * 16D0 bit 2000 bypass, the 173C write, sound and the later reset draw. */
gh_actor_motion_status gh_enemy_counter_delay_00274238(gh_counter_timer_arm arm,
    unsigned rank, gh_game_mt *random, uint32_t *delay_bits, uint32_t *frontier);

/* Live Move and Take entry point.
 * The 2000 flag bypasses the refresh after validating the arguments. */
gh_actor_motion_status gh_enemy_counter_duration_00274238(const struct gh_enemy_entry *entry,
    unsigned rank, uint32_t *frontier);

#ifdef __cplusplus
}
#endif
#endif
