/* Actual production payout + panel + integer UI helpers; only native owner
 * types are reduced, following the Blackjack outcome fixture. */
typedef struct {
  gh_custom_id_work help_custom[17];
  int32_t payout_ticks, timer;
  uint8_t substate;
} r007_payout_poker;
typedef struct {
  gh_card_table_wager wager;
  r007_payout_poker poker;
} r007_payout_state;
typedef struct {
  r007_payout_state r007;
  struct {
    gh_core_save_view save;
    const gh_boot_work *work;
  } b;
} r007_payout_services;
#define gh_r007_poker_native r007_payout_poker
#define gh_r007_native_state r007_payout_state
#define gh_game_services r007_payout_services
#include "../../src/platform/game_services_r007_poker_payout_native.inc"
#undef gh_game_services
#undef gh_r007_native_state
#undef gh_r007_poker_native
static int r007_poker_payout_retry_regression(void)
{
#define PAY_CHECK(x)                                                                                       \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  for (unsigned panel = 0; panel <= 2; panel += 2)
    for (unsigned partial = 0; partial < 2; ++partial)
      for (unsigned full_queue = 0; full_queue < 2; ++full_queue) {
        uint8_t raw[GH_CORE_SAVE_BYTES] = {0}, committed[GH_CORE_SAVE_BYTES];
        gh_core_save_view save = {raw, sizeof raw};
        gh_boot_work work = {0};
        r007_payout_services s = {0};
        gh_id_entry entries[17] = {0};
        uint32_t pc = 0;
        s.b.save = save;
        s.b.work = &work;
        s.r007.wager.amount = 200;
        s.r007.poker.payout_ticks = 20;
        s.r007.poker.substate = panel ? 7 : 8;
        for (unsigned i = 0; i < 17; ++i)
          PAY_CHECK(gh_custom_id_initialize_002d5da8(&s.r007.poker.help_custom[i], &entries[i]));
        PAY_CHECK(gh_core_save_add_gold_001fa750(save, &work, 1000, 1));
        if (full_queue) {
          int32_t count = 16;
          memcpy(raw + 0x24, &count, 4);
        }
        unsigned initial = s.r007.poker.substate, next = panel ? 8 : 9;
        /* Ledger refusal is atomic and keeps all unpaid progress. */
        s.b.save.size = 0x24;
        memcpy(committed, raw, sizeof raw);
        PAY_CHECK(room_r007_poker_double_pay(&s, UINT64_C(0x10000000), panel, next, &pc) == 1 &&
                  pc == 0x1fa750);
        PAY_CHECK(!memcmp(committed, raw, sizeof raw) && s.r007.wager.amount == 200 &&
                  s.r007.poker.payout_ticks == 20);
        s.b.save = save;
        if (partial) {
          PAY_CHECK(!room_r007_poker_double_pay(&s, 0, panel, next, &pc));
          PAY_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 1010 && s.r007.wager.amount == 190 &&
                    s.r007.poker.payout_ticks == 19);
        }
        s.r007.poker.help_custom[11 + panel].entry = NULL;
        PAY_CHECK(room_r007_poker_double_pay(&s, UINT64_C(0x10000000), panel, next, &pc) == 1 &&
                  pc == 0x1df528);
        PAY_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 1200 && s.r007.wager.amount == 0 &&
                  s.r007.poker.payout_ticks == -1 && s.r007.poker.substate == initial);
        memcpy(committed, raw, sizeof raw);
        /* Repeated refusal and recovery must preserve the entire wallet/HUD
         * ledger, including the original full-queue successful-credit case. */
        PAY_CHECK(room_r007_poker_double_pay(&s, 0, panel, next, &pc) == 1);
        PAY_CHECK(!memcmp(committed, raw, sizeof raw));
        s.r007.poker.help_custom[11 + panel].entry = &entries[11 + panel];
        PAY_CHECK(!room_r007_poker_double_pay(&s, 0, panel, next, &pc));
        PAY_CHECK(!memcmp(committed, raw, sizeof raw) && s.r007.poker.substate == next &&
                  s.r007.poker.timer == 30 && s.r007.poker.payout_ticks == 0);
        PAY_CHECK(s.r007.poker.help_custom[11 + panel].offset_flags == 3 &&
                  s.r007.poker.help_custom[11 + panel].offset_count == 10);
      }
  /* Ordinary unskipped payout retains the original final zero-gain call. */
  {
    uint8_t raw[GH_CORE_SAVE_BYTES] = {0};
    gh_boot_work work = {0};
    r007_payout_services s = {0};
    gh_id_entry entries[17] = {0};
    uint32_t pc = 0;
    s.b.save = (gh_core_save_view){raw, sizeof raw};
    s.b.work = &work;
    s.r007.wager.amount = 20;
    s.r007.poker.payout_ticks = 2;
    for (unsigned i = 0; i < 17; ++i)
      PAY_CHECK(gh_custom_id_initialize_002d5da8(&s.r007.poker.help_custom[i], &entries[i]));
    PAY_CHECK(!room_r007_poker_double_pay(&s, 0, 0, 9, &pc) && s.r007.poker.payout_ticks == 1);
    PAY_CHECK(!room_r007_poker_double_pay(&s, 0, 0, 9, &pc) && s.r007.poker.payout_ticks == 0);
    PAY_CHECK(!room_r007_poker_double_pay(&s, 0, 0, 9, &pc) && s.r007.poker.substate == 9);
    int32_t count;
    memcpy(&count, raw + 0x24, 4);
    PAY_CHECK(count == 3 && gh_core_save_get_gold_001fa710(s.b.save, &work) == 20);
  }
#undef PAY_CHECK
  return 0;
}
