#include "game_poker.h"
#include "casino_dograce_fixture.inc"
#include "r007_poker_layout_fixture.inc"
#include "disc.h"
#include <stdlib.h>
static int r007_native_poker_regression(gh_disc *disc)
{
  int failure = 0;
  size_t size = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(size);
  gh_poker_rules rules = {0};
#define POKER_CHECK(x)                                                                                     \
  do {                                                                                                     \
    if (!(x)) {                                                                                            \
      failure = __LINE__;                                                                                  \
      goto done;                                                                                           \
    }                                                                                                      \
  } while (0)
  POKER_CHECK(elf && gh_disc_read_boot_elf(disc, 0, elf, size) == GH_DISC_OK);
  POKER_CHECK(!gh_poker_rules_from_elf(&rules, elf, size));
  POKER_CHECK(casino_dograce_regression(elf,size)==0);
  POKER_CHECK(r007_original_poker_layout_regression(elf,size)==0);
  /* Deliberately unsorted and with a low pair: original pays only 0..7. */
  const gh_poker_card hands[10][5] = {
      {{2, 12}, {2, 0}, {2, 11}, {2, 9}, {2, 10}}, {{1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}},
      {{0, 2}, {1, 2}, {2, 2}, {3, 2}, {0, 8}},    {{0, 9}, {1, 9}, {2, 9}, {0, 4}, {1, 4}},
      {{3, 0}, {3, 2}, {3, 5}, {3, 8}, {3, 12}},   {{0, 0}, {1, 9}, {2, 10}, {3, 11}, {0, 12}},
      {{0, 0}, {1, 0}, {2, 0}, {0, 4}, {2, 8}},    {{0, 3}, {2, 3}, {1, 9}, {3, 9}, {2, 0}},
      {{0, 1}, {1, 1}, {0, 4}, {2, 8}, {3, 12}},   {{0, 0}, {1, 2}, {2, 5}, {3, 8}, {0, 11}}};
  const uint8_t masks[10] = {31, 31, 15, 31, 31, 31, 7, 15, 3, 0};
  const unsigned odds[8] = {50, 20, 15, 10, 8, 8, 3, 2};
  for (unsigned category = 0; category < 10; ++category) {
    for (unsigned shift = 0; shift < 5; ++shift) {
      gh_poker_card cards[5];
      uint32_t flags[5];
      uint8_t expected = 0;
      for (unsigned i = 0; i < 5; ++i) {
        unsigned source = (i + shift) % 5;
        cards[i] = hands[category][source];
        flags[i] = 0xa3;
        if (masks[category] & (1u << source))
          expected |= (uint8_t)(1u << i);
      }
      gh_poker_hand result = {99, 99};
      POKER_CHECK(!gh_poker_evaluate_flags_001dcda8(&rules, cards, flags, &result));
      POKER_CHECK(result.category == category && result.winning_mask == expected);
      for (unsigned i = 0; i < 5; ++i)
        POKER_CHECK(flags[i] == (0xa3u | ((expected & (1u << i)) ? 4u : 0u)));
    }
    int32_t award = -123;
    POKER_CHECK(gh_poker_award_001d9dd0(&rules, category, 100, &award) == (category < 8 ? 1 : 0));
    POKER_CHECK(award == (category < 8 ? (int32_t)(100 * odds[category]) : -123));
  }
  for (unsigned start = 0; start < 9; ++start) {
    gh_poker_card cards[5];
    gh_poker_hand result;
    for (unsigned i = 0; i < 5; ++i) {
      cards[i].rank = (uint8_t)(start + i);
      cards[i].suit = 1;
    }
    POKER_CHECK(!gh_poker_evaluate_001dcda8(&rules, cards, &result) && result.category == 1 &&
                result.winning_mask == 31);
    for (unsigned i = 0; i < 5; ++i)
      cards[i].suit = (uint8_t)(i % 4);
    POKER_CHECK(!gh_poker_evaluate_001dcda8(&rules, cards, &result) && result.category == 5);
  }
  {
    uint32_t flags[5] = {4, 2, 0, 4, 0};
    gh_poker_hand result;
    POKER_CHECK(!gh_poker_evaluate_flags_001dcda8(&rules, hands[9], flags, &result) &&
                result.category == 9 && result.winning_mask == 9);
    POKER_CHECK(flags[0] == 4 && flags[1] == 2 && flags[3] == 4);
    gh_poker_card bad[5];
    memcpy(bad, hands[0], sizeof(bad));
    bad[1] = bad[0];
    result.category = 77;
    result.winning_mask = 88;
    POKER_CHECK(gh_poker_evaluate_flags_001dcda8(&rules, bad, flags, &result) == -1 &&
                result.category == 77 && flags[0] == 4);
    bad[1] = hands[0][1];
    bad[1].suit = 4;
    POKER_CHECK(gh_poker_evaluate_001dcda8(&rules, bad, &result) == -1 && result.category == 77);
    bad[1].suit = 0;
    bad[1].rank = 13;
    POKER_CHECK(gh_poker_evaluate_001dcda8(&rules, bad, &result) == -1);
  }
  for (unsigned holds = 0; holds < 32; ++holds) {
    uint32_t flags[5];
    uint8_t mask = 99;
    for (unsigned i = 0; i < 5; ++i)
      flags[i] = 0x85u | ((holds & (1u << i)) ? 2u : 0u);
    POKER_CHECK(!gh_poker_replacement_mask_001d95e4(flags, &mask) && mask == (holds ^ 31));
    POKER_CHECK(gh_poker_exchange_state_001d9404(mask) == (holds == 31 ? 8 : 7));
    POKER_CHECK(!gh_poker_toggle_hold_001d9130(flags, 3) && flags[3] == (0x85u | ((holds & 8) ? 0u : 2u)));
    uint32_t old = flags[3];
    POKER_CHECK(gh_poker_toggle_hold_001d9130(flags, 5) == -1 && flags[3] == old);
  }
  POKER_CHECK(gh_poker_exchange_state_001d9404(32) == -1);
  {
    uint32_t flags[52] = {0};
    unsigned slot = 999;
    flags[0] = 9;
    flags[7] = 15;
    flags[51] = 1;
    POKER_CHECK(gh_poker_take_available_001dbe18(flags, 1, &slot) == 1 && slot == 7 && flags[7] == 14);
    slot = 999;
    POKER_CHECK(!gh_poker_take_available_001dbe18(flags, 2, &slot) && slot == 999 && flags[0] == 9 &&
                flags[51] == 1);
  }
  {
    int32_t amount = 91;
    POKER_CHECK(gh_poker_award_001d9dd0(&rules, 10, 100, &amount) == -1 && amount == 91);
    POKER_CHECK(gh_poker_award_001d9dd0(&rules, 0, -1, &amount) == -1 && amount == 91);
    POKER_CHECK(gh_poker_award_001d9dd0(&rules, 0, INT32_MAX, &amount) == 1 && amount == -50);
  }
  {
    gh_poker_rules unchanged = rules;
    POKER_CHECK(gh_poker_rules_from_elf(&unchanged, elf, 52) == -1 &&
                !memcmp(&unchanged, &rules, sizeof(rules)));
    size_t offset = (size_t)(rules.payout - elf);
    elf[offset] ^= 1;
    int denied = gh_poker_rules_from_elf(&unchanged, elf, size);
    elf[offset] ^= 1;
    POKER_CHECK(denied == -1 && !memcmp(&unchanged, &rules, sizeof(rules)));
  }
done:
  free(elf);
#undef POKER_CHECK
  return failure;
}
