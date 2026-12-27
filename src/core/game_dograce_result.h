#ifndef GH_GAME_DOGRACE_RESULT_H
#define GH_GAME_DOGRACE_RESULT_H
#include "game_dograce.h"
/* Pure projections of original root positions and work+5C lane records.
 * Arrival FF represents the original null pointer at work+19C. No MT,
 * object, wallet or UI mutation is hidden in these algorithms. */
typedef struct {
  const uint8_t *goal;
} gh_dograce_result_rules;
static inline int gh_dograce_result_rules_from_elf(gh_dograce_result_rules *out, const void *elf,
                                                   size_t bytes)
{
  if (!out)
    return 1;
  const uint8_t *goal = gh_elf_file_span(elf, bytes, 0x3be198, 4),
                *live = gh_elf_file_span(elf, bytes, 0x1ec388, 0x1b4),
                *finish = gh_elf_file_span(elf, bytes, 0x1ec540, 0x2e0),
                *pay = gh_elf_file_span(elf, bytes, 0x1eb250, 0x38);
  if (!goal || !live || !finish || !pay || gh_dograce_word(goal) != 0xc2363333u ||
      gh_dograce_hash(live, 0x1b4) != UINT64_C(0xe72f5473949e097a) ||
      gh_dograce_hash(finish, 0x2e0) != UINT64_C(0x4ae57e5910b7676b) ||
      gh_dograce_hash(pay, 0x38) != UINT64_C(0x78e7cf3eab08ea07))
    return 1;
  *out = (gh_dograce_result_rules){goal};
  return 0;
}
static inline int gh_dograce_live_order_001ec388(const float z[5], uint8_t order[5])
{
  if (!z || !order)
    return 1;
  for (unsigned i = 0; i < 5; i++)
    if (!isfinite(z[i]))
      return 1;
  uint8_t next[5] = {0, 1, 2, 3, 4};
  /* Strict pairwise swaps are observable for ties; do not replace by qsort. */
  for (unsigned i = 0; i < 4; i++)
    for (unsigned j = i + 1; j < 5; j++)
      if (z[next[j]] < z[next[i]]) {
        uint8_t t = next[i];
        next[i] = next[j];
        next[j] = t;
      }
  memcpy(order, next, 5);
  return 0;
}
static inline int gh_dograce_arrivals_valid(const uint8_t arrivals[5])
{
  if (!arrivals)
    return 0;
  unsigned seen = 0;
  for (unsigned i = 0; i < 5; i++)
    if (arrivals[i] != 0xff) {
      if (arrivals[i] >= 5 || (seen & (1u << arrivals[i])))
        return 0;
      seen |= 1u << arrivals[i];
    }
  return 1;
}
static inline int gh_dograce_finish_order_001ec540(const gh_dograce_result_rules *rules, const float z[5],
                                                   uint32_t flags30[5], uint8_t arrivals[5])
{
  if (!rules || !rules->goal || gh_dograce_word(rules->goal) != 0xc2363333u || !z || !flags30 ||
      !gh_dograce_arrivals_valid(arrivals))
    return 1;
  for (unsigned i = 0; i < 5; i++)
    if (!isfinite(z[i]) || (arrivals[i] != 0xff && !(flags30[arrivals[i]] & 1u)))
      return 1;
  const float goal = gh_dograce_float(rules->goal), edge = gh_casino_add(goal, .2f);
  uint32_t flags[5];
  uint8_t added[5], next[5];
  unsigned count = 0;
  memcpy(flags, flags30, sizeof(flags));
  memcpy(next, arrivals, 5);
  for (unsigned i = 0; i < 5; i++)
    if (!(flags[i] & 1u) && z[i] <= edge) {
      flags[i] |= 9u;
      added[count++] = (uint8_t)i;
    }
  /* Only this tick's new arrivals are sorted by distance to the finish.
  * Previously published arrivals retain their exact order across frames. */
  for (unsigned i = 0; i + 1 < count; i++)
    for (unsigned j = i + 1; j < count; j++) {
      float a = fabsf(gh_casino_add(goal, -z[added[i]])), b = fabsf(gh_casino_add(goal, -z[added[j]]));
      if (b < a) {
        uint8_t t = added[i];
        added[i] = added[j];
        added[j] = t;
      }
    }
  unsigned cursor = 0;
  for (unsigned i = 0; i < 5; i++)
    if (next[i] == 0xff && cursor < count)
      next[i] = added[cursor++];
  if (cursor != count)
    return 1;
  memcpy(flags30, flags, sizeof(flags));
  memcpy(arrivals, next, 5);
  return 0;
}
static inline int gh_dograce_payout_001eb25c(unsigned selected, const uint8_t arrivals[5],
                                             const uint32_t odds_tenths[5], int32_t wager, int32_t *award)
{
  if (selected >= 5 || !award || !odds_tenths || !gh_dograce_arrivals_valid(arrivals) ||
      arrivals[0] == 0xff || wager < 0 || wager > 2000 || wager % 500)
    return 1;
  for (unsigned i = 0; i < 5; i++)
    if (odds_tenths[i] < 20 || odds_tenths[i] >= 200)
      return 1;
  /* Original MULT writes its low word into v0, then signed DIV by ten.
  * Verified authored wager/odds bounds keep this product nonnegative. */
  int32_t result = arrivals[0] == selected ? (int32_t)(odds_tenths[selected] * (uint32_t)wager) / 10 : 0;
  *award = result;
  return 0;
}
#endif
