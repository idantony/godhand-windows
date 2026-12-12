#include "game_enemy_counter_timer.h"
#include "game_enemy_entry.h"
#include <fenv.h>
#include <string.h>

/* 447130 selects the ordinary, short or EM27 table. Keep the existing
 * R104 caller's fixed ten-unit base distinct from the full short table. */
gh_actor_motion_status gh_enemy_counter_delay_00274238(gh_counter_timer_arm arm,
    unsigned rank, gh_game_mt *random, uint32_t *delay_bits, uint32_t *frontier)
{
    static const float ordinary[] = {40, 30, 20, 20, 15};
    static const float short_arm[] = {10, 8, 6, 6, 5};
    static const float em27[] = {15, 13, 12, 12, 10};
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0x274238;
    if (!random || !delay_bits) return GH_ACTOR_MOTION_ARGUMENT;
    if (rank < 1 || rank > 5) return GH_ACTOR_MOTION_UNSUPPORTED;
    float base;
    switch (arm) {
    case GH_COUNTER_TIMER_ORDINARY: base = ordinary[rank - 1]; break;
    case GH_COUNTER_TIMER_SHORT: base = short_arm[rank - 1]; break;
    case GH_COUNTER_TIMER_EM27: base = em27[rank - 1]; break;
    case GH_COUNTER_TIMER_R104_FIXED: base = 10; break;
    default: return GH_ACTOR_MOTION_UNSUPPORTED;
    }

    if (rank < 5) {
        gh_game_mt next = *random;
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&next, &draw)) {
            *frontier = 0x31d000;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        /* 31D000 chops the integer conversion before scaling. Multiplying
         * by four is exact. Round the subsequent addition toward zero. */
        const uint32_t bits = gh_frame_unit_bits_0030f518_word(draw);
        float unit;
        memcpy(&unit, &bits, sizeof(unit));
        fenv_t env;
        if (feholdexcept(&env)) return GH_ACTOR_MOTION_CALLEE;
        if (fesetround(FE_TOWARDZERO)) {
            (void)fesetenv(&env);
            return GH_ACTOR_MOTION_CALLEE;
        }
        volatile float delta = unit * 4.0f;
        volatile float result = base + delta;
        base = result;
        if (fesetenv(&env)) return GH_ACTOR_MOTION_CALLEE;
        *random = next;
    }
    memcpy(delay_bits, &base, sizeof(base));
    *frontier = 0;
    return GH_ACTOR_MOTION_OK;
}

/* Move and the registered counter cue can commit the timer immediately.
 * 20D140 instead computes it on a staged stream with earlier draws. */
gh_actor_motion_status gh_enemy_counter_duration_00274238(const gh_enemy_entry *entry,
    unsigned rank, int short_arm, uint32_t *frontier)
{
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!entry || !entry->b.init || !entry->object.view.bytes ||
        entry->object.view.size < 0x1740 || rank < 1 || rank > 5 ||
        (short_arm != 0 && short_arm != 1)) {
        *frontier = 0x274238;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    uint8_t *p = entry->object.view.bytes;
    uint32_t flags, delay;
    memcpy(&flags, p + 0x16d0, sizeof(flags));
    if (flags & 0x2000u) return GH_ACTOR_MOTION_OK;
    gh_actor_motion_status status = gh_enemy_counter_delay_00274238(
        short_arm ? GH_COUNTER_TIMER_SHORT : GH_COUNTER_TIMER_ORDINARY,
        rank, &entry->b.init->random, &delay, frontier);
    if (!status) memcpy(p + 0x173c, &delay, sizeof(delay));
    return status;
}
