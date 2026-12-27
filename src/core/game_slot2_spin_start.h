#ifndef GH_GAME_SLOT2_SPIN_START_H
#define GH_GAME_SLOT2_SPIN_START_H
#include "game_slot2_wager.h"
typedef int (*gh_slot2_loop_begin)(void *, uint32_t *handle, uint32_t *pc);
static inline void gh_slot2_launch_reel(gh_slot2_native *slot, unsigned i)
{
  if (slot->reels[i].flags & 1) {
    slot->reels[i].phase = 2;
    slot->reels[i].subphase = slot->reels[i].subcounter = 0;
    gh_casino_hall_word(slot->bytes + 0x58 + i * 0xe8 + 4, 2);
    gh_casino_hall_word(slot->bytes + 0x58 + i * 0xe8 + 8, 0);
    gh_casino_hall_word(slot->bytes + 0x58 + i * 0xe8 + 0xc, 0);
  }
}
/* Original1E5268: lever before reel0, then5 countdown ticks plus the
 * zero-entry check before reels1/2. No additional debit or random draw. */
static inline int gh_slot2_spin_start_001e5268(gh_slot2_native *slot, gh_slot2_loop_begin begin,
                                               void *context, uint32_t *pc)
{
  if (!pc)
    return 0;
  *pc = 0x1e5268;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || slot->size != 0xa90 ||
      gh_slot2_word(slot->bytes + 4) != 1 || !gh_slot_machine_u16(slot->bytes + 0x3d2) ||
      gh_slot_machine_u16(slot->bytes + 0x3d2) > 3)
    return 0;
  uint8_t *p = slot->bytes;
  uint32_t sub = gh_slot2_word(p + 8);
  if (!sub) {
    gh_casino_hall_word(p + 0x314, 2);
    gh_casino_hall_word(p + 0x318, 0);
    gh_casino_hall_word(p + 0x31c, 0);
    gh_casino_hall_word(p + 8, 1);
    sub = 1;
  }
  if (sub == 1) {
    if (!(gh_slot2_word(p + 0x364) & 1)) {
      *pc = 0;
      return 1;
    }
    uint32_t handle = 0;
    *pc = 0x1e5300;
    if (!begin || !begin(context, &handle, pc))
      return 0;
    gh_casino_hall_word(p + 0x3ec, handle);
    gh_slot2_launch_reel(slot, 0);
    gh_casino_hall_word(p + 0x10, 5);
    gh_casino_hall_word(p + 8, 2);
  } else if (sub == 2 || sub == 3) {
    uint32_t timer = gh_slot2_word(p + 0x10);
    if (timer)
      gh_casino_hall_word(p + 0x10, timer - 1);
    else {
      gh_slot2_launch_reel(slot, sub - 1);
      gh_casino_hall_word(p + 0x10, 5);
      gh_casino_hall_word(p + 8, sub + 1);
    }
  } else if (sub == 4) {
    if ((slot->reels[0].flags & 2) && (slot->reels[1].flags & 2) && (slot->reels[2].flags & 2)) {
      gh_casino_hall_word(p + 4, 2);
      gh_casino_hall_word(p + 8, 0);
      gh_casino_hall_word(p + 0xc, 0);
    }
  } else
    return 0;
  *pc = 0;
  return 1;
}
typedef struct {
  void *context;
  int (*speed)(void *, const void *, float, uint32_t *);
  int (*snap)(void *, const void *, uint32_t angle_bits, uint32_t *);
  int (*cue)(void *, const void *, uint32_t *);
} gh_slot2_stick_bindings;
/* Real1E79E8, no synthetic integration. Hoststage survives only a failed
 * synchronous callback; caller resets it for the next actual frame call. */
static inline int gh_slot2_stick_move_001e79e8(gh_slot2_native *slot, uint8_t *stage,
                                               const gh_slot2_stick_bindings *b, uint32_t *pc)
{
  if (!pc)
    return 0;
  *pc = 0x1e79e8;
  if (!slot || !slot->constructed || !slot->bound || !slot->stick || !stage || !b || !b->speed ||
      !b->snap || !b->cue)
    return 0;
  uint8_t *p = slot->bytes + 0x310;
  uint32_t phase = gh_slot2_word(p + 4);
  if (!phase) {
    if (!b->speed(b->context, slot->stick, 0, pc))
      return 0;
    gh_casino_hall_word(p + 0x54, 0);
    gh_casino_hall_word(p + 4, 1);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
    *pc = 0;
    return 1;
  }
  if (phase == 1) {
    *pc = 0;
    return 1;
  }
  if (phase == 2) {
    if (!b->speed(b->context, slot->stick, gh_slot_reel_float(0x3db2b8c1), pc))
      return 0;
    gh_casino_hall_word(p + 0x10, 20);
    gh_casino_hall_word(p + 4, 3);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
    *stage = 1;
    phase = 3;
  }
  if (*stage == 1) {
    *pc = 0x1e7b98;
    if (!b->cue(b->context, slot->stick, pc))
      return 0;
    *stage = 2;
  }
  if (phase == 3) {
    uint32_t timer = gh_slot2_word(p + 0x10);
    if (timer) {
      gh_casino_hall_word(p + 0x10, timer - 1);
      *pc = 0;
      return 1;
    }
    if (*stage != 3) {
      if (!b->speed(b->context, slot->stick, 0, pc))
        return 0;
      *stage = 3;
    }
    if (!b->snap(b->context, slot->stick, 0x3fdf66f3, pc))
      return 0;
    gh_casino_hall_word(p + 4, 4);
    gh_casino_hall_word(p + 0x54, gh_slot2_word(p + 0x54) | 1);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
    *pc = 0;
    return 1;
  }
  if (phase == 4) {
    if (!b->speed(b->context, slot->stick, gh_slot_reel_float(0xbdb2b8c1), pc))
      return 0;
    gh_casino_hall_word(p + 0x10, 20);
    gh_casino_hall_word(p + 4, 5);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
    phase = 5;
  }
  if (phase == 5) {
    uint32_t timer = gh_slot2_word(p + 0x10);
    if (timer) {
      gh_casino_hall_word(p + 0x10, timer - 1);
      *pc = 0;
      return 1;
    }
    if (*stage != 5) {
      if (!b->speed(b->context, slot->stick, 0, pc))
        return 0;
      *stage = 5;
    }
    if (!b->snap(b->context, slot->stick, 0, pc))
      return 0;
    gh_casino_hall_word(p + 4, 0);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 0xc, 0);
    *pc = 0;
    return 1;
  }
  /* Original out-of-table phase falls through as a no-op. */
  *pc = 0;
  return 1;
}
#endif
