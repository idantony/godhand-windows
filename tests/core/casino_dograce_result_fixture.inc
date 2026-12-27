#include "game_dograce_result.h"
static int casino_dograce_result_regression(const void *elf, size_t bytes)
{
#define RESULT_CHECK(x)                                                                                    \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  gh_dograce_result_rules r = {0};
  RESULT_CHECK(!gh_dograce_result_rules_from_elf(&r, elf, bytes));
  float goal = gh_dograce_float(r.goal), edge = gh_casino_add(goal, .2f);
  float z[5] = {5, 2, 2, -1, 8};
  uint8_t order[5] = {99, 99, 99, 99, 99};
  const uint8_t expected[5] = {3, 2, 1, 0, 4};
  RESULT_CHECK(!gh_dograce_live_order_001ec388(z, order) && !memcmp(order, expected, 5));
  z[0] = NAN;
  uint8_t old[5];
  memcpy(old, order, 5);
  RESULT_CHECK(gh_dograce_live_order_001ec388(z, order) && !memcmp(old, order, 5));
  uint8_t arrivals[5] = {0xff, 0xff, 0xff, 0xff, 0xff};
  uint32_t flags[5] = {0, 0, 0x20, 0, 0};
  z[0] = goal - 2;
  z[1] = goal - .5f;
  z[2] = edge;
  z[3] = nextafterf(edge, INFINITY);
  z[4] = 0;
  RESULT_CHECK(!gh_dograce_finish_order_001ec540(&r, z, flags, arrivals));
  const uint8_t first[5] = {2, 1, 0, 0xff, 0xff};
  RESULT_CHECK(!memcmp(arrivals, first, 5) && flags[0] == 9 && flags[1] == 9 && flags[2] == 0x29 &&
               !flags[3]);
  /* A later dog at the exact goal cannot overtake already recorded results. */
  z[3] = goal;
  z[4] = goal - 3;
  RESULT_CHECK(!gh_dograce_finish_order_001ec540(&r, z, flags, arrivals));
  const uint8_t final[5] = {2, 1, 0, 3, 4};
  RESULT_CHECK(!memcmp(arrivals, final, 5));
  uint32_t saved_flags[5];
  memcpy(saved_flags, flags, sizeof(flags));
  RESULT_CHECK(!gh_dograce_finish_order_001ec540(&r, z, flags, arrivals) && !memcmp(arrivals, final, 5) &&
               !memcmp(saved_flags, flags, sizeof(flags)));
  uint8_t bad[5] = {2, 2, 0xff, 0xff, 0xff}, bad_before[5];
  memcpy(bad_before, bad, 5);
  RESULT_CHECK(gh_dograce_finish_order_001ec540(&r, z, flags, bad) && !memcmp(bad, bad_before, 5) &&
               !memcmp(flags, saved_flags, sizeof(flags)));
  uint32_t odds[5] = {20, 99, 100, 150, 199};
  for (unsigned winner = 0; winner < 5; winner++) {
    uint8_t finish[5] = {0xff, 0xff, 0xff, 0xff, 0xff};
    finish[0] = (uint8_t)winner;
    for (unsigned selected = 0; selected < 5; selected++)
      for (int wager = 0; wager <= 2000; wager += 500) {
        int32_t award = -1;
        RESULT_CHECK(!gh_dograce_payout_001eb25c(selected, finish, odds, wager, &award));
        RESULT_CHECK(award == (selected == winner ? (int32_t)odds[selected] * wager / 10 : 0));
      }
  }
  int32_t award = 123;
  RESULT_CHECK(gh_dograce_payout_001eb25c(5, final, odds, 500, &award) && award == 123);
  RESULT_CHECK(gh_dograce_payout_001eb25c(2, final, odds, 501, &award) && award == 123);
  RESULT_CHECK(gh_dograce_payout_001eb25c(2, bad, odds, 500, &award) && award == 123);
  uint8_t empty[5] = {0xff, 0xff, 0xff, 0xff, 0xff};
  RESULT_CHECK(gh_dograce_payout_001eb25c(2, empty, odds, 500, &award) && award == 123);
  gh_dograce_result_rules before = r;
  RESULT_CHECK(gh_dograce_result_rules_from_elf(&r, elf, 16) && r.goal == before.goal);
#undef RESULT_CHECK
  return 0;
}
