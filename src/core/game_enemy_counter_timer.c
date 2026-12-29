#include "game_enemy_counter_timer.h"
#include "game_enemy_entry.h"
#include "game_enemy_hit_reaction.h"
#include <fenv.h>
#include <string.h>

/* 20B60C dispatches a grounded contact by the runtime dependency.
 * The two leaves draw once and test either one or three low bits. */
unsigned gh_enemy_ground_counter_mask_0020b60c(const void *elf, size_t size, uint32_t dependency)
{
  switch (gh_enemy_switch_target(elf, size, 0x430fb0, 0x7b, dependency - 0x204u, 0x20b630)) {
  case 0x20b630:
    return 7;
  case 0x20b644:
    return 1;
  default:
    return 0;
  }
}

/* 274260 reads actor+564 again. A missing or invalid in-range target
 * must not silently take the out-of-range delay or spend its RNG draw. */
gh_counter_timer_arm gh_enemy_counter_profile_00274238(const void *elf, size_t size, uint32_t dependency)
{
  switch (gh_enemy_switch_target(elf, size, 0x447130, 0x7b, dependency - 0x204u, 0x27428c)) {
  case 0x27428c:
    return GH_COUNTER_TIMER_ORDINARY;
  case 0x274310:
    return GH_COUNTER_TIMER_SHORT;
  case 0x27438c:
    return GH_COUNTER_TIMER_EM27;
  case 0x274384:
    return GH_COUNTER_TIMER_ZERO;
  default:
    return GH_COUNTER_TIMER_INVALID;
  }
}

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
    case GH_COUNTER_TIMER_ZERO:
        /* 274384 branches past both the rank lookup and the jitter draw. */
        *delay_bits = 0;
        *frontier = 0;
        return GH_ACTOR_MOTION_OK;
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
    unsigned rank, uint32_t *frontier)
{
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!entry || !entry->b.init || !entry->object.view.bytes ||
        entry->object.view.size < 0x1740 || rank < 1 || rank > 5) {
        *frontier = 0x274238;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    uint8_t *p = entry->object.view.bytes;
    uint32_t flags, delay, dependency;
    memcpy(&flags, p + 0x16d0, sizeof(flags));
    if (flags & 0x2000u) return GH_ACTOR_MOTION_OK;
    memcpy(&dependency, p + 0x564, sizeof(dependency));
    gh_actor_motion_status status = gh_enemy_counter_delay_00274238(
        gh_enemy_counter_profile_00274238(entry->b.boot_elf, entry->b.boot_elf_bytes, dependency),
        rank, &entry->b.init->random, &delay, frontier);
    if (!status) memcpy(p + 0x173c, &delay, sizeof(delay));
    return status;
}
