#include "game_enemy_counter_timer.h"
#include "game_enemy_entry.h"
#include <fenv.h>
#include <string.h>

/* 20B60C dispatches a grounded contact by the runtime dependency.
 * The two leaves draw once and test either one or three low bits. */
unsigned gh_enemy_ground_counter_mask_0020b60c(uint32_t dependency)
{
    switch (dependency) {
    case 0x204: case 0x205: case 0x206: case 0x207: case 0x208: case 0x209:
    case 0x20b: case 0x20c: case 0x20d: case 0x210: case 0x211: case 0x213:
    case 0x217: case 0x21c: case 0x21f: case 0x224: case 0x226: case 0x227:
    case 0x228: case 0x229: case 0x22a: case 0x22b: case 0x22c: case 0x22d: case 0x22e: case 0x22f:
    case 0x23a: case 0x241: case 0x24a: case 0x24b: case 0x24f: case 0x250:
    case 0x251: case 0x252: case 0x256: case 0x25a: case 0x25b: case 0x260:
    case 0x264: case 0x265: case 0x275: case 0x276: case 0x278: case 0x279: case 0x27e:
        return 1;
    default:
        return 7;
    }
}

/* 274260 reads actor+564. The 123 entries at 447130 select four
 * leaves. Out-of-range dependencies take 27428C as well. */
gh_counter_timer_arm gh_enemy_counter_profile_00274238(uint32_t dependency)
{
    switch (dependency) {
    case 0x204: case 0x208: case 0x209: case 0x20b: case 0x20e:
    case 0x211: case 0x213: case 0x214: case 0x215: case 0x217: case 0x218: case 0x21c: case 0x21f:
    case 0x220: case 0x221: case 0x222: case 0x223: case 0x241: case 0x244: case 0x247:
    case 0x250: case 0x251: case 0x252: case 0x256: case 0x25b:
    case 0x260: case 0x264: case 0x265: case 0x26a:
    case 0x270: case 0x271: case 0x272: case 0x273: case 0x274: case 0x275: case 0x276: case 0x27e:
        return GH_COUNTER_TIMER_SHORT;
    case 0x206: case 0x20c: case 0x20d: case 0x224: case 0x225:
    case 0x227: case 0x228: case 0x229: case 0x22a: case 0x22b: case 0x22c: case 0x22d: case 0x22e: case 0x22f:
    case 0x23a: case 0x246: case 0x24b: case 0x24d: case 0x25a:
        return GH_COUNTER_TIMER_EM27;
    case 0x24f: case 0x278: case 0x279:
        return GH_COUNTER_TIMER_ZERO;
    default:
        return GH_COUNTER_TIMER_ORDINARY;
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
        gh_enemy_counter_profile_00274238(dependency),
        rank, &entry->b.init->random, &delay, frontier);
    if (!status) memcpy(p + 0x173c, &delay, sizeof(delay));
    return status;
}
