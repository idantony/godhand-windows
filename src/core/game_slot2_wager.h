#ifndef GH_GAME_SLOT2_WAGER_H
#define GH_GAME_SLOT2_WAGER_H
#include "game_slot_machine.h"
#include "game_core_gold.h"
typedef enum {
  GH_SLOT2_WAIT,
  GH_SLOT2_BET,
  GH_SLOT2_REFUND,
  GH_SLOT2_SPIN,
  GH_SLOT2_LEAVE,
  GH_SLOT2_HELP
} gh_slot2_input_result;
static inline uint32_t gh_slot2_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
/* Actual1E4FB4..1E5134, only ready-state0/sub1. Gold and queued refund
 * are canonical CoreSave operations. No RNG/outcome/payout is manufactured.
 * The caller commits an emitted cue separately and must not re-run this
 * paid input while retrying that synchronous sound callback. */
static inline int gh_slot2_wager_001e4fb4(gh_slot2_native *slot, gh_core_save_view save,
                                          const gh_boot_work *work, uint64_t press,
                                          gh_slot2_input_result *result, uint16_t *cue, uint32_t *pc)
{
  if (!pc || !result || !cue)
    return 0;
  *result = GH_SLOT2_WAIT;
  *cue = 0;
  *pc = 0x1e4e28;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || slot->size != 0xa90 ||
      gh_slot2_word(slot->bytes + 4) || gh_slot2_word(slot->bytes + 8) != 1 || !work || !save.bytes ||
      save.size < 0x68)
    return 0;
  for (unsigned i = 0; i < 3; i++)
    if (!(slot->reels[i].flags & 1)) {
      *pc = 0;
      return 1;
    }
  uint16_t bet = gh_slot_machine_u16(slot->bytes + 0x3d2);
  uint32_t cost = gh_slot2_word(slot->bytes + 0x368);
  if (bet > 3 || (cost != 100 && cost != 300))
    return 0;
  const uint64_t cancel = UINT64_C(0x20000000), add = UINT64_C(0x400000000),
                 spin = UINT64_C(0x2200012000000), help = UINT64_C(0x10000000000);
  if (!bet && (press & cancel)) {
    /* Original exit cue precedes phase4 write: caller commits that phase
   * only after the actual synchronous cue succeeds. */
    *result = GH_SLOT2_LEAVE;
    *cue = 0x161;
  } else if (press & add) {
    if (bet < 3 && gh_core_save_get_gold_001fa710(save, work) >= (int32_t)cost) {
      if (!gh_core_save_sub_gold_001fa870(save, work, cost)) {
        *pc = 0x1fa870;
        return 0;
      }
      gh_slot_machine_half(slot->bytes + 0x3d2, (uint16_t)(bet + 1));
      *result = GH_SLOT2_BET;
      *cue = 0x15f;
    }
  } else if (press & cancel) {
    if (bet) {
      if (!gh_core_save_add_gold_001fa750(save, work, cost, 0)) {
        *pc = 0x1fa750;
        return 0;
      }
      gh_slot_machine_half(slot->bytes + 0x3d2, (uint16_t)(bet - 1));
      *result = GH_SLOT2_REFUND;
      *cue = 0x161;
    }
  } else if (bet && (press & spin)) {
    gh_casino_hall_word(slot->bytes + 4, 1);
    gh_casino_hall_word(slot->bytes + 8, 0);
    gh_casino_hall_word(slot->bytes + 0xc, 0);
    *result = GH_SLOT2_SPIN;
  } else if (press & help) {
    *result = GH_SLOT2_HELP;
    *cue = 0x15e;
  }
  *pc = 0;
  return 1;
}
#endif
