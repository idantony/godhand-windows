#include "game_dograce.h"
#include "casino_dograce_result_fixture.inc"
/* Real ELF tables and executable fingerprints. Zero-filled MT with index0
 * is a valid deterministic input state: every tempered draw is exactly zero,
 * so the original chopped range path is fixed and every mishap fires. */
static int casino_dograce_regression(const void *elf, size_t bytes)
{
  gh_dograce_rules r = {0};
  gh_game_mt mt = {0}, before;
  uint8_t dogs[320] = {0}, row[36], guard[36];
  const int32_t ratings[5] = {-86, -154, -76, -75, -78};
  const uint32_t aval[5] = {0x3f5df3b6, 0x3f53126f, 0x3f4eb852, 0x3f6e5603, 0x3f68d4ff};
  const uint32_t bval[5] = {0x3f8b4395, 0x3f92e148, 0x3f92e148, 0x3f8f7cec, 0x3f83a5e3};
  const uint32_t odds[5] = {80, 100, 30, 20, 50};
#define DOG_CHECK(x)                                                                                       \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  DOG_CHECK(!gh_dograce_rules_from_elf(&r, elf, bytes));
  DOG_CHECK(casino_dograce_result_regression(elf,bytes)==0);
  for (unsigned i = 0; i < 5; i++) {
    unsigned start = mt.index;
    DOG_CHECK(!gh_dograce_choose_001e9880(&r, &mt, i, row));
    DOG_CHECK(mt.index == start + (i == 2 ? 1u : 2u));
    DOG_CHECK(gh_dograce_word(row) == 4097 + 5 * i && gh_dograce_word(row + 4) == 30);
    DOG_CHECK(!memcmp(row + 8, r.dogs + i * 180 + 8, 28));
    start = mt.index;
    DOG_CHECK(!gh_dograce_finish_001ee868(&mt, row, dogs + 64 * i));
    DOG_CHECK(mt.index == start + 3);
    DOG_CHECK(gh_dograce_word(dogs + 64 * i + 0x10) == aval[i]);
    DOG_CHECK(gh_dograce_word(dogs + 64 * i + 0x18) == bval[i]);
    DOG_CHECK((int32_t)gh_dograce_word(dogs + 64 * i + 0x38) == ratings[i]);
    DOG_CHECK(gh_dograce_float(dogs + 64 * i + 0x1c) == -43);
    DOG_CHECK(gh_dograce_word(dogs + 64 * i + 0x2c) == 11 && !gh_dograce_word(dogs + 64 * i + 0x30));
  }
  unsigned start = mt.index;
  DOG_CHECK(!gh_dograce_odds_001e9954(&r, &mt, dogs) && mt.index == start + 5);
  for (unsigned i = 0; i < 5; i++)
    DOG_CHECK(gh_dograce_word(dogs + 64 * i + 0x2c) == odds[i]);
  /* Tie handling retains original lane order; no generic unstable sort. */
  memset(dogs, 0, sizeof(dogs));
  start = mt.index;
  DOG_CHECK(!gh_dograce_odds_001e9954(&r, &mt, dogs) && mt.index == start + 5);
  const uint32_t tied[5] = {20, 30, 50, 80, 100};
  for (unsigned i = 0; i < 5; i++)
    DOG_CHECK(gh_dograce_word(dogs + 64 * i + 0x2c) == tied[i]);
  before = mt;
  memset(row, 0xa5, sizeof(row));
  memcpy(guard, row, sizeof(row));
  DOG_CHECK(gh_dograce_choose_001e9880(&r, &mt, 5, row) && !memcmp(row, guard, 36) &&
            !memcmp(&mt, &before, sizeof(mt)));
  DOG_CHECK(gh_dograce_choose_001e9880(NULL, &mt, 0, row) && !memcmp(&mt, &before, sizeof(mt)));
  DOG_CHECK(gh_dograce_finish_001ee868(&mt, NULL, dogs) && !memcmp(&mt, &before, sizeof(mt)));
  DOG_CHECK(gh_dograce_odds_001e9954(NULL, &mt, dogs) && !memcmp(&mt, &before, sizeof(mt)));
  gh_dograce_rules saved = r;
  DOG_CHECK(gh_dograce_rules_from_elf(&r, elf, 16) && r.dogs == saved.dogs && r.odds == saved.odds);
  DOG_CHECK(gh_dograce_rules_from_elf(NULL, elf, bytes));
#undef DOG_CHECK
  return 0;
}
