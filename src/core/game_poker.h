#ifndef GH_GAME_POKER_H
#define GH_GAME_POKER_H
#include "../assets/elf_file_span.h"
/* Original Poker 1DCDA8. Rank zero is Ace; physical suits are 0..3.
 * Rules borrow the verified boot ELF for their entire lifetime. No RNG/UI. */
typedef struct {
  uint8_t suit, rank;
} gh_poker_card;
typedef struct {
  unsigned category;
  uint8_t winning_mask;
} gh_poker_hand;
typedef struct {
  const uint8_t *payout, *straight_flush, *straight;
} gh_poker_rules;
static inline uint64_t gh_poker_hash(const uint8_t *p, size_t n)
{
  uint64_t h = UINT64_C(0xcbf29ce484222325);
  while (n--) {
    h ^= *p++;
    h *= UINT64_C(0x100000001b3);
  }
  return h;
}
static inline int gh_poker_rules_from_elf(gh_poker_rules *out, const void *elf, size_t size)
{
  gh_poker_rules r;
  const uint8_t *code = gh_elf_file_span(elf, size, 0x1dbf18, 3908);
  r.payout = gh_elf_file_span(elf, size, 0x42b2f0, 32);
  r.straight_flush = gh_elf_file_span(elf, size, 0x42b418, 180);
  r.straight = gh_elf_file_span(elf, size, 0x42b4d0, 200);
  if (!out || !code || !r.payout || !r.straight_flush || !r.straight ||
      gh_poker_hash(code, 3908) != UINT64_C(0xcf17a69e5bcd2c15) ||
      gh_poker_hash(r.payout, 32) != UINT64_C(0xd05c2d879d8adde7) ||
      gh_poker_hash(r.straight_flush, 180) != UINT64_C(0x3f578182f04bf5f9) ||
      gh_poker_hash(r.straight, 200) != UINT64_C(0xf2ff156a123b208d))
    return -1;
  *out = r;
  return 0;
}
static inline int gh_poker_rules_live(const gh_poker_rules *r)
{
  return r && r->payout && r->straight_flush && r->straight;
}
static inline int gh_poker_pattern(const uint8_t *table, unsigned rows, const unsigned rank[5])
{
  for (unsigned i = 0; i < rows; ++i) {
    unsigned j = 0;
    while (j < 5 && gh_elf_le32(table + 20 * i + 4 * j) == rank[j])
      ++j;
    if (j == 5)
      return 1;
  }
  return 0;
}
static inline int gh_poker_evaluate_001dcda8(const gh_poker_rules *rules, const gh_poker_card cards[5],
                                             gh_poker_hand *out)
{
  if (!gh_poker_rules_live(rules) || !cards || !out)
    return -1;
  unsigned count[13] = {0}, rank[5], pairs = 0, triple = 0, four = 0;
  int flush = 1;
  for (unsigned i = 0; i < 5; ++i) {
    if (cards[i].suit > 3 || cards[i].rank > 12)
      return -1;
    for (unsigned j = 0; j < i; ++j)
      if (cards[i].suit == cards[j].suit && cards[i].rank == cards[j].rank)
        return -1;
    ++count[cards[i].rank];
    rank[i] = cards[i].rank;
    if (cards[i].suit != cards[0].suit)
      flush = 0;
  }
  for (unsigned i = 1; i < 5; ++i) {
    unsigned v = rank[i], j = i;
    while (j && rank[j - 1] > v) {
      rank[j] = rank[j - 1];
      --j;
    }
    rank[j] = v;
  }
  for (unsigned i = 0; i < 13; ++i) {
    pairs += count[i] == 2;
    triple += count[i] == 3;
    four += count[i] == 4;
  }
  gh_poker_hand result = {9, 0};
  if (flush && rank[0] == 0 && rank[1] == 9 && rank[2] == 10 && rank[3] == 11 && rank[4] == 12)
    result.category = 0;
  else if (flush && gh_poker_pattern(rules->straight_flush, 9, rank))
    result.category = 1;
  else if (four)
    result.category = 2;
  else if (triple && pairs)
    result.category = 3;
  else if (flush)
    result.category = 4;
  else if (gh_poker_pattern(rules->straight, 10, rank))
    result.category = 5;
  else if (triple)
    result.category = 6;
  else if (pairs == 2)
    result.category = 7;
  else if (pairs)
    result.category = 8;
  if (result.category == 0 || result.category == 1 || result.category == 3 || result.category == 4 ||
      result.category == 5)
    result.winning_mask = 31;
  else
    for (unsigned i = 0; i < 5; ++i) {
      unsigned n = count[cards[i].rank];
      if ((result.category == 2 && n == 4) || (result.category == 6 && n == 3) ||
          ((result.category == 7 || result.category == 8) && n == 2))
        result.winning_mask |= (uint8_t)(1u << i);
    }
  *out = result;
  return 0;
}
/* Original None leaves old highlight bits intact. Other bits, including HOLD,
 * are never altered by evaluation. Fresh evaluation above starts at mask zero. */
static inline int gh_poker_evaluate_flags_001dcda8(const gh_poker_rules *r, const gh_poker_card cards[5],
                                                   uint32_t flags[5], gh_poker_hand *out)
{
  gh_poker_hand h;
  if (!flags || !out || gh_poker_evaluate_001dcda8(r, cards, &h))
    return -1;
  if (h.category == 9) {
    for (unsigned i = 0; i < 5; ++i)
      if (flags[i] & 4)
        h.winning_mask |= (uint8_t)(1u << i);
  } else
    for (unsigned i = 0; i < 5; ++i)
      flags[i] = (flags[i] & ~4u) | ((h.winning_mask & (1u << i)) ? 4u : 0u);
  *out = h;
  return 0;
}
/* 1D9CB4 excludes Pair/None. Return 1=award, 0=no award, -1=invalid;
 * no-award and invalid paths leave the caller's amount unchanged. */
static inline int gh_poker_award_001d9dd0(const gh_poker_rules *r, unsigned category, int32_t wager,
                                          int32_t *amount)
{
  if (!gh_poker_rules_live(r) || category > 9 || wager < 0 || !amount)
    return -1;
  if (category >= 8)
    return 0;
  uint32_t low = (uint32_t)((uint64_t)(uint32_t)wager * gh_elf_le32(r->payout + 4 * category));
  memcpy(amount, &low, sizeof(low));
  return 1;
}
static inline int gh_poker_toggle_hold_001d9130(uint32_t flags[5], unsigned index)
{
  if (!flags || index >= 5)
    return -1;
  flags[index] ^= 2u;
  return 0;
}
static inline int gh_poker_replacement_mask_001d95e4(const uint32_t flags[5], uint8_t *mask)
{
  if (!flags || !mask)
    return -1;
  uint8_t v = 0;
  for (unsigned i = 0; i < 5; ++i)
    if (!(flags[i] & 2))
      v |= (uint8_t)(1u << i);
  *mask = v;
  return 0;
}
static inline int gh_poker_exchange_state_001d9404(unsigned replacement_mask)
{
  return replacement_mask > 31 ? -1 : (replacement_mask ? 7 : 8);
}
/* Caller supplies the original random ordinal. This helper consumes no RNG. */
static inline int gh_poker_take_available_001dbe18(uint32_t flags[52], unsigned ordinal, unsigned *slot)
{
  if (!flags || !slot)
    return -1;
  for (unsigned i = 0; i < 52; ++i)
    if (flags[i] & 1) {
      if (!ordinal) {
        flags[i] &= ~1u;
        *slot = i;
        return 1;
      }
      --ordinal;
    }
  return 0;
}
#endif
