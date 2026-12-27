#include "../../src/core/game_slot2_wager.h"
static void slot2_wager_fixture(void)
{
  for (unsigned vip = 0; vip < 2; vip++) {
    uint8_t raw[0xa90] = {0}, money[0xb98] = {0};
    gh_boot_work work = {0};
    gh_slot2_native slot = {0};
    gh_core_save_view save = {money, sizeof(money)};
    unsigned root[4] = {0};
    uint8_t row[84] = {0};
    const void *scroll[] = {root, root + 1, root + 2};
    const uint8_t *rows[] = {row, row, row};
    const size_t bytes[] = {84, 84, 84};
    uint32_t cost = vip ? 300 : 100, gold = cost * 4, pc;
    uint16_t cue;
    gh_slot2_input_result result;
    C(gh_slot2_construct_001e4730(&slot, raw, sizeof(raw)) &&
      gh_slot2_bind_001e47c0(&slot, 0, scroll, rows, bytes, 21, root + 3));
    gh_casino_hall_word(raw + 0x368, cost);
    gh_casino_hall_word(raw + 8, 1);
    memcpy(money + 0x20, &gold, 4);
    /* Before real reels publish ready bit1, no input can debit gold. */
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc) &&
      result == GH_SLOT2_WAIT && !cue);
    C(gh_core_save_get_gold_001fa710(save, &work) == (int32_t)gold);
    for (unsigned i = 0; i < 3; i++)
      slot.reels[i].flags = 1;
    for (unsigned i = 1; i <= 3; i++) {
      C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc) &&
        result == GH_SLOT2_BET && cue == 0x15f);
      C(gh_slot_machine_u16(raw + 0x3d2) == i &&
        gh_core_save_get_gold_001fa710(save, &work) == (int32_t)(gold - i * cost));
    }
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x420000000), &result, &cue, &pc) &&
      result == GH_SLOT2_WAIT && !cue);
    C(gh_slot_machine_u16(raw + 0x3d2) == 3); /* Square at cap wins over simultaneous cancel */
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x20000000), &result, &cue, &pc) &&
      result == GH_SLOT2_REFUND && cue == 0x161);
    C(gh_slot_machine_u16(raw + 0x3d2) == 2 &&
      gh_core_save_get_gold_001fa710(save, &work) == (int32_t)(gold - 2 * cost));
    C(gh_slot2_word(money + 0x24) == 1 && gh_slot2_word(money + 0x28) == cost); /* original addGold queue */
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x10000000), &result, &cue, &pc) &&
      result == GH_SLOT2_SPIN && !cue);
    C(gh_slot2_word(raw + 4) == 1 && !gh_slot2_word(raw + 8) && gh_slot_machine_u16(raw + 0x3d2) == 2);
    uint8_t before[sizeof(money)];
    memcpy(before, money, sizeof(money));
    C(!gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc) &&
      !memcmp(before, money, sizeof(money)));
    gh_casino_hall_word(raw + 4, 0);
    gh_casino_hall_word(raw + 8, 1);
    gh_slot_machine_half(raw + 0x3d2, 0);
    gh_casino_hall_word(money + 0x20, cost - 1);
    memcpy(before, money, sizeof(money));
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc) &&
      result == GH_SLOT2_WAIT && !cue && !memcmp(before, money, sizeof(money)));
    C(gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x420000000), &result, &cue, &pc) &&
      result == GH_SLOT2_LEAVE && cue == 0x161);
    C(!gh_slot2_word(raw + 4) && gh_slot2_word(raw + 8) == 1 &&
      !memcmp(before, money, sizeof(money))); /* exit phase follows cue, never before */
    gh_casino_hall_word(raw + 0x368, 999);
    C(!gh_slot2_wager_001e4fb4(&slot, save, &work, UINT64_C(0x400000000), &result, &cue, &pc));
    C(!memcmp(before, money, sizeof(money)));
  }
  puts(
      "PASS real Slot2 Gold100/300 stakes, three-bet cap, refund ledger queue, original press priority, spin paid-state and wrong-phase/source refusals");
}
