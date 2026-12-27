#include "game_card_table.h"
#include "r007_blackjack_fixture.inc"
#include "r007_poker_fixture.inc"
#include "r007_poker_payout_fixture.inc"
#include <string.h>
/* Resource-free original numeric branches, using the real core-save view
 * and gold routines. This does not manufacture a running card scene. */
static int r007_native_card_table_regression(void)
{
#define CARD_CHECK(x)                                                                                      \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  gh_card_table_entry entry;
  const float axes[] = {1.0f, 10.0f, 20.0f, 30.0f};
  const int32_t poker[] = {100, 300, 500, 1000};
  const int32_t blackjack[] = {300, 500, 1000, 2000};
  for (unsigned type = 0; type < 4; ++type) {
    CARD_CHECK(gh_r007_card_entry_000001a0(axes[type], -99.0f, &entry) == 1);
    CARD_CHECK(entry.game == GH_CARD_POKER && entry.type == type);
    CARD_CHECK(gh_card_table_limit(entry.game, entry.type) == poker[type]);
    CARD_CHECK(gh_r007_card_entry_000001a0(0.0f, axes[type], &entry) == 1);
    CARD_CHECK(entry.game == GH_CARD_BLACKJACK && entry.type == type);
    CARD_CHECK(gh_card_table_limit(entry.game, entry.type) == blackjack[type]);
  }
  CARD_CHECK(gh_r007_card_entry_000001a0(40.0f, 1.0f, &entry) == 0);
  CARD_CHECK(entry.game == GH_CARD_POKER && entry.type == UINT32_MAX);
  CARD_CHECK(gh_r007_card_entry_000001a0(-1.0f, 40.0f, &entry) == 0);
  CARD_CHECK(entry.game == GH_CARD_BLACKJACK && entry.type == UINT32_MAX);
  uint32_t nan_bits = UINT32_C(0x7fc00000);
  float nan;
  memcpy(&nan, &nan_bits, sizeof nan);
  CARD_CHECK(gh_r007_card_entry_000001a0(nan, 1.0f, &entry) == 1);
  CARD_CHECK(entry.game == GH_CARD_BLACKJACK && entry.type == 0);
  CARD_CHECK(gh_r007_card_entry_000001a0(-1.0f, nan, &entry) == 0);
  CARD_CHECK(gh_r007_card_entry_000001a0(1.0f, 1.0f, NULL) == -1);

  uint8_t raw[GH_CORE_SAVE_BYTES] = {0};
  gh_core_save_view save = {raw, sizeof raw};
  gh_boot_work work = {0};
  CARD_CHECK(gh_core_save_system_init(save) == GH_INIT_OK);
  for (unsigned game = 0; game < 2; ++game) {
    for (unsigned type = 0; type < 4; ++type) {
      memset(raw, 0, sizeof raw);
      CARD_CHECK(gh_core_save_add_gold_001fa750(save, &work, 5000, 1));
      gh_card_table_wager wager = {(gh_card_table_kind)game, type, 0};
      const int32_t limit = gh_card_table_limit(wager.game, type);
      for (int32_t stake = 100; stake <= limit; stake += 100) {
        CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x10000000), save, &work) ==
                   GH_CARD_WAGER_INCREASED);
        CARD_CHECK(wager.amount == stake);
        CARD_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 5000 - stake);
      }
      /* Both buttons at the cap must not fall through to a withdrawal. */
      CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x30000000), save, &work) ==
                 GH_CARD_WAGER_UNCHANGED);
      CARD_CHECK(wager.amount == limit);
      CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x20000000), save, &work) ==
                 GH_CARD_WAGER_DECREASED);
      CARD_CHECK(wager.amount == limit - 100);
      CARD_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 5100 - limit);
      CARD_CHECK(gh_card_table_wager_cancel(&wager, save, &work) == GH_CARD_WAGER_REFUNDED);
      CARD_CHECK(wager.amount == 0 && gh_core_save_get_gold_001fa710(save, &work) == 5000);
      /* Repeating cannot refund the old stake a second time. */
      CARD_CHECK(gh_card_table_wager_cancel(&wager, save, &work) == GH_CARD_WAGER_REFUNDED);
      CARD_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 5000);
    }
  }
  memset(raw, 0, sizeof raw);
  CARD_CHECK(gh_core_save_add_gold_001fa750(save, &work, 99, 1));
  gh_card_table_wager wager = {GH_CARD_BLACKJACK, 0, 0};
  CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x10000000), save, &work) ==
             GH_CARD_WAGER_UNCHANGED);
  CARD_CHECK(!wager.amount && gh_core_save_get_gold_001fa710(save, &work) == 99);
  CARD_CHECK(gh_core_save_add_gold_001fa750(save, &work, 1, 1));
  CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x30000000), save, &work) ==
             GH_CARD_WAGER_INCREASED);
  CARD_CHECK(wager.amount == 100 && !gh_core_save_get_gold_001fa710(save, &work));
  /* Native add(clear=0) enqueues the actual refund, without item premium. */
  raw[0x10] = 1;
  raw[0x11] = 1;
  CARD_CHECK(gh_card_table_wager_cancel(&wager, save, &work) == GH_CARD_WAGER_REFUNDED);
  CARD_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 100);
  int32_t queued;
  uint32_t amount;
  memcpy(&queued, raw + 0x24, sizeof queued);
  memcpy(&amount, raw + 0x28, sizeof amount);
  CARD_CHECK(queued == 1 && amount == 100);

  uint8_t before[GH_CORE_SAVE_BYTES];
  memcpy(before, raw, sizeof raw);
  wager.amount = 99;
  CARD_CHECK(gh_card_table_wager_cancel(&wager, save, &work) == GH_CARD_WAGER_ERROR);
  CARD_CHECK(!memcmp(before, raw, sizeof raw) && wager.amount == 99);
  wager.amount = 100;
  wager.type = 4;
  CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x10000000), save, &work) == GH_CARD_WAGER_ERROR);
  CARD_CHECK(!memcmp(before, raw, sizeof raw) && wager.amount == 100);
  wager.type = 0;
  gh_core_save_view short_save = {raw, 0x24};
  CARD_CHECK(gh_card_table_wager_cancel(&wager, short_save, &work) == GH_CARD_WAGER_ERROR);
  CARD_CHECK(!memcmp(before, raw, sizeof raw) && wager.amount == 100);
  CARD_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x20000000), save, NULL) == GH_CARD_WAGER_ERROR);
  CARD_CHECK(!memcmp(before, raw, sizeof raw) && wager.amount == 100);
  CARD_CHECK(r007_native_blackjack_regression() == 0);
  CARD_CHECK(r007_poker_payout_retry_regression() == 0);
#undef CARD_CHECK
  return 0;
}
