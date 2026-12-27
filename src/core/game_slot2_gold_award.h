#ifndef GH_GAME_SLOT2_GOLD_AWARD_H
#define GH_GAME_SLOT2_GOLD_AWARD_H
#include "game_slot2_result.h"
/*1E65E8 etc: ordinary pulses pay step10/100; skip/cap/remaining0 flushes
 * the remaining original product once, using CoreSave's real HUD gain queue. */
static inline int gh_slot2_gold_award_001e65e8(gh_slot2_native *slot, gh_core_save_view save,
                                               const gh_boot_work *work, uint64_t press, int *flush,
                                               uint32_t *pc)
{
  if (!pc || !flush)
    return 0;
  *pc = 0x1e65e8;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || !work || !save.bytes ||
      save.size < 0x68 || gh_slot2_word(slot->bytes + 4) != 3 || gh_slot2_word(slot->bytes + 0xc) != 2)
    return 0;
  unsigned sub = gh_slot2_word(slot->bytes + 8);
  if (sub != 1 && sub != 3 && sub != 4)
    return 0;
  uint32_t left = gh_slot2_word(slot->bytes + 0x2c), step = gh_slot2_word(slot->bytes + 0x28);
  int32_t gold = gh_core_save_get_gold_001fa710(save, work);
  *flush = !left || gold >= 999999 || (press & (UINT64_C(0xf000) << 20)) != 0;
  if (*flush) {
    *pc = 0;
    return 1;
  } /* caller must stop the real3F0 loop before flush. */
  if (!gh_core_save_add_gold_001fa750(save, work, step, 0)) {
    *pc = 0x1fa750;
    return 0;
  }
  gh_casino_hall_word(slot->bytes + 0x2c, left - 1);
  *pc = 0;
  return 1;
}
#endif
