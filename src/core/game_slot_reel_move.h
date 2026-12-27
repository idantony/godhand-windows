#ifndef GH_GAME_SLOT_REEL_MOVE_H
#define GH_GAME_SLOT_REEL_MOVE_H
#include "game_slot_reel.h"
/* Slot1.Move1E0210 calls 1E7EA0 for reels+58/+160/+268. Slot2's
 * control loop calls1E8830 for+58/+140/+228. Only the Base is shared.
 * Host callbacks must resolve the actual same objScroll owner: read+100,
 * write speed/zeroY/zeroZ/oneW at+340 then original31A0B8/31A088 dirty3.
 * A failed callback must not publish a partial operation. */
typedef struct {
  void *context;
  int (*rotation)(void *, const void *scroll, float *rotation);
  int (*speed)(void *, const void *scroll, float speed, uint32_t *pc);
  /* Write objScroll+100 then150128(bit4)/149EB8; failure is atomic. */
  int (*position)(void *, const void *scroll, float rotation, uint32_t *pc);
} gh_slot_reel_move_bindings;
typedef struct {
  gh_slot_reel reel;
  uint32_t phase, subphase, subcounter, timer, flags;
  uint32_t requests[5][3]; /* Slot1 C4..FC; Slot2 first seven words C4..DC */
  uint32_t extra_e0;
  uint8_t extra_c8;
  float speed_limit;
  uint16_t stop_slip; /* Slot1 original104 inclusive lookup limit */
  float target_degrees, settle_rotation;
  unsigned target_index;
  /* Retry cursor is host-only; no original phase/timer is consumed twice. */
  uint64_t frame;
  uint8_t active, done, stage, family;
} gh_slot_reel_move;
/* Original1F7D48: EE CVT.W.S chop-zero, positive-bit adjustment, clear bit0.
 * It is not libc remainder and its endpoint convention matters at pi. */
static inline float gh_slot_reel_finish_angle(float degrees)
{
  volatile float radians = degrees * gh_slot_reel_float(0x3c8efa35);
  volatile float scaled = radians * gh_slot_reel_float(0x3ea2f983);
  int32_t turns = (int32_t)scaled;
  uint32_t bits;
  memcpy(&bits, (const void *)&radians, 4);
  turns = (turns + ((int32_t)bits > 0)) & ~1;
  volatile float amount = (float)turns * gh_slot_reel_float(0x40490fdb);
  volatile float result = radians - amount;
  return result;
}
static inline int gh_slot_reel_member(uint32_t value, const uint32_t group[3])
{
  return value == group[0] || value == group[1] || value == group[2];
}
static inline unsigned gh_slot_reel_wrap(int index)
{
  return (unsigned)(index < 0 ? index + 21 : index >= 21 ? index - 21 : index);
}
/* Stop selectors use authored21 positions, a different operation from Base's
 * count-based visible sampling. No random draw or payout occurs here. */
static inline int gh_slot_reel_stop_target(gh_slot_reel_move *w, float rotation, unsigned family,
                                           uint32_t *pc)
{
  if (!w || !pc || !(family == 1 || family == 2))
    return 0;
  if (w->reel.count != 21) {
    *pc = family == 1 ? 0x1e8010 : 0x1e8928;
    return 0;
  }
  float degrees;
  if (!gh_slot_reel_degrees_001e9078(rotation, &degrees)) {
    *pc = 0x1e9078;
    return 0;
  }
  fenv_t env;
  if (fegetenv(&env) || fesetround(FE_TONEAREST))
    return 0;
  volatile float quotient = degrees / gh_slot_reel_float(0x41892492);
  unsigned at = gh_slot_reel_wrap((int)quotient + 1);
  int found = 0;
  if (family == 1) {
    /* C8=center first, CC=previous second, C4=next third. Bit8 bypasses
   * these forced requests and enters the authored three-row deny scan. */
    static const unsigned order[] = {1, 2, 0};
    if (!(w->flags & 8))
      for (unsigned k = 0; k < 3; k++) {
        unsigned lane = order[k];
        uint32_t requested = w->requests[0][lane];
        if (requested == 9)
          continue;
        for (unsigned slip = 0; slip <= (unsigned)w->stop_slip; slip++) {
          unsigned candidate = (at + slip) % 21;
          unsigned position = gh_slot_reel_wrap((int)candidate + (lane == 0 ? 1 : lane == 2 ? -1 : 0));
          if (w->reel.pattern[position] == requested) {
            at = candidate;
            found = 1;
            break;
          }
        }
        /* First supplied lane has priority even if its bounded search misses. */
        if (!found)
          at = gh_slot_reel_wrap((int)quotient + 1);
        found = 1;
        break;
      }
    if (!found) {
      for (unsigned n = 0; n < 21; n++) {
        unsigned next = gh_slot_reel_wrap((int)at + 1), prev = gh_slot_reel_wrap((int)at - 1);
        if (!gh_slot_reel_member(w->reel.pattern[next], w->requests[1]) &&
            !gh_slot_reel_member(w->reel.pattern[at], w->requests[2]) &&
            !gh_slot_reel_member(w->reel.pattern[prev], w->requests[3])) {
          found = 1;
          break;
        }
        at = gh_slot_reel_wrap((int)at + 1);
      }
    }
  } else {
    uint32_t requested = w->requests[0][0];
    if (requested != 9) {
      if (w->extra_c8 > 2)
        found = 1;
      int lane = w->extra_c8 == 0 ? 1 : w->extra_c8 == 2 ? -1 : 0;
      for (unsigned n = 0; !found && n < 21; n++) {
        if (w->reel.pattern[gh_slot_reel_wrap((int)at + lane)] == requested) {
          found = 1;
          break;
        }
        at = gh_slot_reel_wrap((int)at + 1);
      }
    } else {
      uint32_t deny[3] = {w->requests[0][2], w->requests[1][0], w->requests[1][1]};
      for (unsigned n = 0; n < 21; n++) {
        if (!gh_slot_reel_member(w->reel.pattern[gh_slot_reel_wrap((int)at + 1)], deny) &&
            !gh_slot_reel_member(w->reel.pattern[at], deny) &&
            !gh_slot_reel_member(w->reel.pattern[gh_slot_reel_wrap((int)at - 1)], deny)) {
          found = 1;
          break;
        }
        at = gh_slot_reel_wrap((int)at + 1);
      }
    }
  }
  if (!found) {
    *pc = family == 1 ? ((w->flags & 8) ? 0x1e84f8 : 0x1e83a0)
                      : (w->requests[0][0] == 9 ? 0x1e8b10
                         : w->extra_c8 == 0     ? 0x1e89e8
                         : w->extra_c8 == 1     ? 0x1e8a40
                                                : 0x1e8aa0);
    fesetenv(&env);
    return 0;
  }
  volatile float target = (float)at * gh_slot_reel_float(0x41892492);
  float value = target;
  if (fesetenv(&env))
    return 0;
  w->target_degrees = value;
  w->target_index = at;
  uint32_t next = w->reel.pattern[gh_slot_reel_wrap((int)at + 1)], current = w->reel.pattern[at],
           previous = w->reel.pattern[gh_slot_reel_wrap((int)at - 1)];
  if (family == 1) {
    w->requests[4][0] = next;
    w->requests[4][1] = current;
    w->requests[4][2] = previous;
    w->phase = 5;
    w->subphase = w->subcounter = 0;
  } else {
    w->requests[1][2] = next;
    w->requests[2][0] = current;
    w->extra_e0 = previous;
  }
  w->flags &= ~2u;
  *pc = 0;
  return 1;
}
static inline int gh_slot_reel_stop_move(gh_slot_reel_move *w, const gh_slot_reel_move_bindings *b,
                                         unsigned family, uint32_t *pc)
{
  if (!w->stage) {
    if (w->phase == 4) {
      float rotation;
      *pc = 0x1e9078;
      if (!b->rotation(b->context, w->reel.scroll, &rotation))
        return 0;
      gh_slot_reel_move next = *w;
      if (!gh_slot_reel_stop_target(&next, rotation, family, pc))
        return 0;
      *w = next;
    }
    w->stage = 8;
  }
  if (w->stage == 8) {
    float rotation, current;
    *pc = 0x1e9078;
    if (!b->rotation(b->context, w->reel.scroll, &rotation) ||
        !gh_slot_reel_degrees_001e9078(rotation, &current))
      return 0;
    fenv_t env;
    if (fegetenv(&env) || fesetround(FE_TONEAREST))
      return 0;
    volatile float distance = w->target_degrees - current;
    if (distance < 0) {
      volatile float upper = w->target_degrees + 360.f;
      distance = upper - current;
    }
    volatile float step = w->reel.speed * gh_slot_reel_float(0x42652ee0);
    int finish = distance <= step;
    float angle = finish ? gh_slot_reel_finish_angle(w->target_degrees) : 0;
    if (fesetenv(&env))
      return 0;
    w->settle_rotation = angle;
    w->stage = finish ? 10 : 9;
  }
  if (w->stage == 10) {
    *pc = 0x1e8f78;
    if (!b->speed || !b->speed(b->context, w->reel.scroll, 0, pc))
      return 0;
    w->reel.speed = 0;
    w->stage = 11;
  }
  if (w->stage == 11) {
    *pc = 0x150128;
    if (!b->position || !b->position(b->context, w->reel.scroll, w->settle_rotation, pc))
      return 0;
    w->phase = 6;
    w->flags |= 4;
    w->subphase = w->subcounter = 0;
    w->stage = 9;
  }
  if (w->stage == 9) {
    float rotation;
    *pc = 0x1e9078;
    if (!b->rotation(b->context, w->reel.scroll, &rotation))
      return 0;
    unsigned index;
    *pc = 0x1e8eb8;
    if (!gh_slot_reel_sample_001e8eb8(&w->reel, rotation, &index))
      return 0;
    w->done = 1;
    *pc = 0;
    return 1;
  }
  *pc = family == 1 ? 0x1e7ea0 : 0x1e8830;
  return 0;
}

/* Returns1 completed this frame,0 exact remaining original boundary. A frame
 * id must be monotonic while this cursor is active. There is no room/task/UI
 * acknowledgment here. Phase4/5 use their distinct original stop/settle paths. */
static inline int gh_slot_reel_move_native(gh_slot_reel_move *w, const gh_slot_reel_move_bindings *b,
                                           uint64_t frame, unsigned family, uint32_t *pc)
{
  if (!w || !pc || !(family == 1 || family == 2))
    return 0;
  if (!w->reel.scroll) {
    *pc = 0;
    return 1;
  }
  if (w->active && frame < w->frame) {
    *pc = family == 1 ? 0x1e7ea0 : 0x1e8830;
    return 0;
  }
  if (w->active && frame == w->frame) {
    if (w->family != family) {
      *pc = family == 1 ? 0x1e7ea0 : 0x1e8830;
      return 0;
    }
    if (w->done) {
      *pc = 0;
      return 1;
    }
  } else {
    if (w->active && !w->done) {
      *pc = family == 1 ? 0x1e7ea0 : 0x1e8830;
      return 0;
    }
    w->active = 1;
    w->done = 0;
    w->frame = frame;
    w->family = (uint8_t)family;
    w->stage = 0;
  }
  if (!b || !b->rotation) {
    *pc = 0x1e9078;
    return 0;
  }
  if (w->phase == 4 || w->phase == 5 || w->stage >= 8)
    return gh_slot_reel_stop_move(w, b, family, pc);
  if (!w->stage) {
    gh_slot_reel_move next = *w;
    int writes = 0;
    if (!w->phase) {
      next.flags = 0;
      next.reel.speed = 0;
      writes = 1;
      if (family == 1) {
        for (unsigned i = 0; i < 5; i++)
          for (unsigned j = 0; j < 3; j++)
            next.requests[i][j] = 9;
      } else {
        /* These are seven distinct fields, not Slot1's five 3-symbol requests. */
        next.requests[0][0] = 9;
        next.extra_c8 = 0;
        next.requests[0][2] = 9;
        next.requests[1][0] = 9;
        next.requests[1][1] = 9;
        next.requests[1][2] = 9;
        next.requests[2][0] = 9;
        next.extra_e0 = 9;
      }
      next.timer = 30;
      next.phase = 1;
      next.flags |= 1;
      next.subphase = next.subcounter = 0;
    } else if (w->phase == 2) {
      if (w->timer) {
        next.timer--;
        if (!gh_slot_reel_speed_001e9028(&next.reel, gh_slot_reel_float(0x3c0efa35), w->speed_limit)) {
          *pc = 0x1e9028;
          return 0;
        }
        writes = 1;
      } else {
        next.phase = 3;
        next.flags |= 2;
        next.subphase = next.subcounter = 0;
      }
    }
    if (writes) {
      *pc = 0x1e8f78;
      if (!b->speed || !b->speed(b->context, w->reel.scroll, next.reel.speed, pc))
        return 0;
    }
    next.stage = 1;
    *w = next;
  }
  float rotation;
  *pc = 0x1e9078;
  if (!b->rotation(b->context, w->reel.scroll, &rotation))
    return 0;
  unsigned index;
  *pc = 0x1e8eb8;
  if (!gh_slot_reel_sample_001e8eb8(&w->reel, rotation, &index))
    return 0;
  w->done = 1;
  *pc = 0;
  return 1;
}
static inline int gh_slot1_reel_move_001e7ea0(gh_slot_reel_move *w, const gh_slot_reel_move_bindings *b,
                                              uint64_t frame, uint32_t *pc)
{
  return gh_slot_reel_move_native(w, b, frame, 1, pc);
}
static inline int gh_slot2_reel_move_001e8830(gh_slot_reel_move *w, const gh_slot_reel_move_bindings *b,
                                              uint64_t frame, uint32_t *pc)
{
  return gh_slot_reel_move_native(w, b, frame, 2, pc);
}
#endif
