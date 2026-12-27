#include "game_blackjack.h"
#include "r007_blackjack_round_fixture.inc"
#include "r007_blackjack_result_fixture.inc"
#include <string.h>
static int r007_native_blackjack_regression(void)
{
#define BJ_CHECK(x)                                                                                        \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  const uint8_t soft17[] = {0, 5}, hard17[] = {9, 6}, soft16[] = {0, 4};
  const uint8_t aces20[] = {0, 0, 8, 8}, aces21[] = {0, 0, 8};
  const uint8_t natural[] = {0, 12}, natural_reverse[] = {9, 0};
  const uint8_t three21[] = {0, 4, 4}, five18[] = {1, 2, 3, 3, 4};
  const uint8_t five22[] = {1, 2, 3, 4, 7}, bust[] = {9, 9, 1};
  const uint8_t twenty[] = {9, 12}, nineteen[] = {9, 8}, invalid[] = {13, 0};
  gh_blackjack_hand hand;
  BJ_CHECK(gh_blackjack_hand_001d4720(soft17, 2, &hand) && hand.points == 17 && hand.soft);
  BJ_CHECK(!gh_blackjack_dealer_hit_001d2f7c(soft17, 2));
  BJ_CHECK(!gh_blackjack_dealer_hit_001d2f7c(hard17, 2));
  BJ_CHECK(gh_blackjack_dealer_hit_001d2f7c(soft16, 2) == 1);
  BJ_CHECK(gh_blackjack_hand_001d4720(aces20, 4, &hand) && hand.points == 20 && !hand.soft);
  BJ_CHECK(gh_blackjack_hand_001d4720(aces21, 3, &hand) && hand.points == 21 && hand.soft);
  BJ_CHECK(gh_blackjack_hand_001d4720(natural, 2, &hand) && hand.natural && hand.points == 21);
  BJ_CHECK(gh_blackjack_hand_001d4720(natural_reverse, 2, &hand) && hand.natural);
  BJ_CHECK(gh_blackjack_hand_001d4720(three21, 3, &hand) && hand.points == 21 && !hand.natural);
  /* Exhaust the thirteen original rank values: A11,2..10,J/Q/K10. */
  for (unsigned rank = 0; rank < 13; ++rank) {
    uint8_t card = (uint8_t)rank;
    BJ_CHECK(gh_blackjack_hand_001d4720(&card, 1, &hand));
    BJ_CHECK(hand.points == (rank == 0 ? 11u : rank < 10 ? rank + 1 : 10u));
  }
  gh_blackjack_result result = GH_BLACKJACK_CONTINUE;
  BJ_CHECK(gh_blackjack_player_hit_result_001d2e70(five18, 5, &result) && result == GH_BLACKJACK_FIVE_CARD);
  BJ_CHECK(gh_blackjack_player_hit_result_001d2e70(five22, 5, &result) && result == GH_BLACKJACK_LOSE);
  BJ_CHECK(gh_blackjack_compare_001d3430(natural, 2, natural_reverse, 2, &result) &&
           result == GH_BLACKJACK_PUSH);
  BJ_CHECK(gh_blackjack_compare_001d3430(natural, 2, five18, 5, &result) && result == GH_BLACKJACK_NATURAL);
  BJ_CHECK(gh_blackjack_compare_001d3430(three21, 3, natural, 2, &result) && result == GH_BLACKJACK_LOSE);
  BJ_CHECK(gh_blackjack_compare_001d3430(twenty, 2, five18, 5, &result) && result == GH_BLACKJACK_LOSE);
  BJ_CHECK(gh_blackjack_compare_001d3430(twenty, 2, nineteen, 2, &result) && result == GH_BLACKJACK_WIN);
  BJ_CHECK(gh_blackjack_compare_001d3430(nineteen, 2, nineteen, 2, &result) && result == GH_BLACKJACK_PUSH);
  BJ_CHECK(gh_blackjack_compare_001d3430(nineteen, 2, bust, 3, &result) && result == GH_BLACKJACK_WIN);
  /* Preserve3430's no-write bust branch: the hit stage owns0F. */
  result = GH_BLACKJACK_CONTINUE;
  BJ_CHECK(!gh_blackjack_compare_001d3430(bust, 3, nineteen, 2, &result));
  BJ_CHECK(result == GH_BLACKJACK_CONTINUE);
  gh_blackjack_hand before = hand;
  BJ_CHECK(!gh_blackjack_hand_001d4720(invalid, 2, &hand));
  BJ_CHECK(!memcmp(&before, &hand, sizeof hand));
  BJ_CHECK(!gh_blackjack_hand_001d4720(natural, 6, &hand));
  BJ_CHECK(!gh_blackjack_hand_001d4720(NULL, 1, &hand));

  const gh_blackjack_result outcomes[] = {GH_BLACKJACK_LOSE, GH_BLACKJACK_PUSH, GH_BLACKJACK_WIN,
                                          GH_BLACKJACK_NATURAL, GH_BLACKJACK_FIVE_CARD};
  const uint32_t returns[] = {0, 100, 200, 400, 600};
  uint8_t raw[GH_CORE_SAVE_BYTES] = {0};
  gh_core_save_view save = {raw, sizeof raw};
  gh_boot_work work = {0};
  BJ_CHECK(gh_core_save_system_init(save) == GH_INIT_OK);
  for (unsigned i = 0; i < sizeof(outcomes) / sizeof(*outcomes); ++i) {
    memset(raw, 0, sizeof raw);
    BJ_CHECK(gh_core_save_add_gold_001fa750(save, &work, 1000, 1));
    BJ_CHECK(gh_core_save_sub_gold_001fa870(save, &work, 100));
    gh_blackjack_payout payout = {0};
    BJ_CHECK(gh_blackjack_payout_begin(&payout, outcomes[i], 100, save, &work));
    BJ_CHECK(payout.total == returns[i]);
    /* One real10 tick, then the original fast-finish cash branch. */
    int status = gh_blackjack_payout_step(&payout, 0);
    BJ_CHECK(status >= 0);
    if (returns[i])
      BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 910);
    if (!status)
      BJ_CHECK(gh_blackjack_payout_step(&payout, 1) == 1);
    BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 900 + (int32_t)returns[i]);
    BJ_CHECK(gh_blackjack_payout_step(&payout, 0) == 1);
    BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 900 + (int32_t)returns[i]);
    BJ_CHECK(!gh_blackjack_payout_begin(&payout, outcomes[i], 100, save, &work));
  }
  /* The ordinary path pays20 tens and the original terminal zero once. */
  memset(raw, 0, sizeof raw);
  gh_blackjack_payout payout = {0};
  BJ_CHECK(gh_blackjack_payout_begin(&payout, GH_BLACKJACK_WIN, 100, save, &work));
  for (unsigned i = 0; i < 20; ++i)
    BJ_CHECK(gh_blackjack_payout_step(&payout, 0) == 0);
  BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 200);
  BJ_CHECK(gh_blackjack_payout_step(&payout, 0) == 1);
  BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 200);
  uint32_t amount = 123;
  BJ_CHECK(!gh_blackjack_return_amount(GH_BLACKJACK_CONTINUE, 100, &amount) && amount == 123);
  BJ_CHECK(!gh_blackjack_return_amount(GH_BLACKJACK_WIN, 99, &amount) && amount == 123);
  BJ_CHECK(!gh_blackjack_return_amount(GH_BLACKJACK_WIN, 4100, &amount) && amount == 123);
  BJ_CHECK(gh_blackjack_return_amount(GH_BLACKJACK_FIVE_CARD, 4000, &amount) && amount == 24000);
  payout = (gh_blackjack_payout){0};
  gh_core_save_view short_save = {raw, 0x24};
  BJ_CHECK(!gh_blackjack_payout_begin(&payout, GH_BLACKJACK_WIN, 100, short_save, &work));
  BJ_CHECK(!payout.active && gh_core_save_get_gold_001fa710(save, &work) == 200);
  BJ_CHECK(gh_blackjack_payout_begin(&payout, GH_BLACKJACK_PUSH, 100, save, &work));
  int32_t bad_count = -1;
  memcpy(raw + 0x24, &bad_count, sizeof bad_count);
  BJ_CHECK(gh_blackjack_payout_step(&payout, 1) == -1 && payout.remaining == 100 && !payout.complete);
  BJ_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 200);
  BJ_CHECK(r007_native_blackjack_round_regression() == 0);
  BJ_CHECK(r007_native_blackjack_result_regression() == 0);
#undef BJ_CHECK
  return 0;
}
