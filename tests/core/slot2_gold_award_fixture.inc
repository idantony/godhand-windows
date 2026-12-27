#include "../../src/core/game_slot2_gold_award.h"
#include "../../src/core/game_casino_ticket.h"
static void slot2_gold_award_fixture(void)
{
  uint8_t raw[0xa90] = {0}, money[0xb98] = {0};
  gh_slot2_native slot = {.bytes = raw, .size = sizeof raw, .constructed = 1, .bound = 1};
  gh_core_save_view save = {money, sizeof money};
  gh_boot_work work = {0};
  uint32_t pc, gold = 100;
  int flush = -1;
  memcpy(money + 0x20, &gold, 4);
  gh_casino_hall_word(raw + 4, 3);
  gh_casino_hall_word(raw + 8, 4);
  gh_casino_hall_word(raw + 0xc, 2);
  gh_casino_hall_word(raw + 0x28, 10);
  gh_casino_hall_word(raw + 0x2c, 70);
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && !flush &&
    gh_slot2_word(raw + 0x2c) == 69 && gh_core_save_get_gold_001fa710(save, &work) == 110);
  C(gh_slot2_word(money + 0x24) == 1 && gh_slot2_word(money + 0x28) == 10);
  /* Actual skip mask is four primary pressed bits32..35, not repeat input. */
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, UINT64_C(1) << 34, &flush, &pc) && flush &&
    gh_slot2_word(raw + 0x2c) == 69 && gh_core_save_get_gold_001fa710(save, &work) == 110);
  /* The helper deliberately does not pay before the real sound stop succeeds. */
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, UINT64_C(1) << 34, &flush, &pc) && flush &&
    gh_core_save_get_gold_001fa710(save, &work) == 110);
  C(gh_core_save_add_gold_001fa750(save, &work, gh_slot2_word(raw + 0x28) * gh_slot2_word(raw + 0x2c), 0));
  C(gh_core_save_get_gold_001fa710(save, &work) == 800 && gh_slot2_word(money + 0x24) == 2 &&
    gh_slot2_word(money + 0x2c) == 690);
  /* Queue capacity16 never loses the canonical balance payment. */
  gh_casino_hall_word(money + 0x24, 16);
  gh_casino_hall_word(raw + 0x2c, 1);
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && !flush &&
    !gh_slot2_word(raw + 0x2c) && gh_core_save_get_gold_001fa710(save, &work) == 810 &&
    gh_slot2_word(money + 0x24) == 16);
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && flush &&
    gh_core_save_get_gold_001fa710(save, &work) == 810);
  gold = 999999;
  memcpy(money + 0x20, &gold, 4);
  gh_casino_hall_word(raw + 0x2c, 20);
  C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && flush &&
    gh_slot2_word(raw + 0x2c) == 20);
  gh_casino_hall_word(raw + 0xc, 1);
  C(!gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc));
  gh_casino_hall_word(raw + 0xc, 2);
  gh_casino_hall_word(raw + 8, 2);
  C(!gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc));
  gh_casino_hall_word(raw + 8, 4);
  /* Both actual gold categories use 100 per pulse, independent of stake3. */
  for (unsigned vip = 0; vip < 2; vip++)
    for (unsigned category = 1; category <= 3; category += 2) {
      memset(money, 0, sizeof money);
      gh_casino_hall_word(raw + 8, category);
      gh_slot_machine_half(raw + 0x3d2, 3);
      gh_casino_hall_word(raw + 0x28, 100);
      unsigned payout = category == 1 ? (vip ? 30000 : 10000) : (vip ? 15000 : 5000);
      gh_casino_hall_word(raw + 0x2c, payout / 100);
      for (unsigned i = 0; i < payout / 100; i++)
        C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && !flush);
      C(gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc) && flush &&
        gh_core_save_get_gold_001fa710(save, &work) == (int32_t)payout &&
        gh_slot2_word(money + 0x24) == 16);
    }
  /* The same real CasinoTicket API used at6088 caps the one-voucher reward9. */
  gh_core_save_set_casino_tickets_001fc388(save, 8);
  gh_core_save_add_casino_tickets_001fc3e8(save, 1);
  C(gh_core_save_get_casino_tickets_001fc3d0(save) == 9);
  gh_core_save_add_casino_tickets_001fc3e8(save, 1);
  C(gh_core_save_get_casino_tickets_001fc3d0(save) == 9);
  gh_casino_hall_word(raw + 8, 2);
  C(!gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc));
  slot.bound = 0;
  C(!gh_slot2_gold_award_001e65e8(&slot, save, &work, 0, &flush, &pc));
  puts(
      "PASS original Slot2 gold10 queue, key skip without premature payout, remaining0/cap flush and invalid phase/source refusals");
}
