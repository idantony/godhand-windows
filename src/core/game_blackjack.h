#ifndef GH_GAME_BLACKJACK_H
#define GH_GAME_BLACKJACK_H
#include "game_core_gold.h"

/* Card +604 stores zero-based rank, not the face's displayed number.
 * The caller projects ranks from actual dealt objects; no deal/RNG is implied. */
typedef struct {
  unsigned count, points;
  uint8_t natural, five_card, soft;
} gh_blackjack_hand;
static inline int gh_blackjack_hand_001d4720(const uint8_t *ranks, unsigned count, gh_blackjack_hand *out)
{
  if (!out || count > 5 || (count && !ranks))
    return 0;
  unsigned points = 0, aces = 0;
  for (unsigned i = 0; i < count; ++i) {
    if (ranks[i] > 12)
      return 0;
    if (!ranks[i])
      ++aces;
    else
      points += ranks[i] <= 9 ? (unsigned)ranks[i] + 1u : 10u;
  }
  /* 1D47B8: all but the last ace count one; the last counts eleven
   * only if that total is <22. Dealer 1D47E8 is the same algorithm. */
  points += aces;
  const unsigned soft = aces && points + 10u < 22u;
  if (soft)
    points += 10;
  const unsigned natural = count == 2 && ((!ranks[0] && ranks[1] >= 9) || (!ranks[1] && ranks[0] >= 9));
  *out = (gh_blackjack_hand){count, points, (uint8_t)natural, (uint8_t)(count == 5 && points < 22),
                             (uint8_t)soft};
  return 1;
}
/* Native +1804 result states. They are not the generic casino odds. */
typedef enum {
  GH_BLACKJACK_CONTINUE = 0,
  GH_BLACKJACK_WIN = 0x0e,
  GH_BLACKJACK_LOSE = 0x0f,
  GH_BLACKJACK_PUSH = 0x10,
  GH_BLACKJACK_NATURAL = 0x11,
  GH_BLACKJACK_FIVE_CARD = 0x12
} gh_blackjack_result;
/* 1D2F7C..3038: soft17 stands too; a fifth card stops further draws. */
static inline int gh_blackjack_dealer_hit_001d2f7c(const uint8_t *ranks, unsigned count)
{
  gh_blackjack_hand hand;
  if (!count || !gh_blackjack_hand_001d4720(ranks, count, &hand))
    return -1;
  return hand.points < 17 && count < 5;
}
/* 1D2E70..2ECC is tested immediately after the player's hit, BEFORE
 * the dealer phase. Its five-card win must not be folded into3430. */
static inline int gh_blackjack_player_hit_result_001d2e70(const uint8_t *ranks, unsigned count,
                                                          gh_blackjack_result *result)
{
  gh_blackjack_hand hand;
  if (!result || !count || !gh_blackjack_hand_001d4720(ranks, count, &hand))
    return 0;
  *result = hand.points > 21 ? GH_BLACKJACK_LOSE
            : hand.five_card ? GH_BLACKJACK_FIVE_CARD
                             : GH_BLACKJACK_CONTINUE;
  return 1;
}
/* Original3430's final comparison. A busted player was already routed
 * to0F by the hit handler; preserve its no-state-write branch here. */
static inline int gh_blackjack_compare_001d3430(const uint8_t *player, unsigned player_count,
                                                const uint8_t *dealer, unsigned dealer_count,
                                                gh_blackjack_result *result)
{
  gh_blackjack_hand p, d;
  if (!result || player_count < 2 || dealer_count < 2 ||
      !gh_blackjack_hand_001d4720(player, player_count, &p) ||
      !gh_blackjack_hand_001d4720(dealer, dealer_count, &d) || p.points > 21)
    return 0;
  gh_blackjack_result selected;
  if (p.natural)
    selected = d.natural ? GH_BLACKJACK_PUSH : GH_BLACKJACK_NATURAL;
  else if (d.five_card)
    selected = GH_BLACKJACK_LOSE;
  else if (p.points == 21)
    selected = d.natural ? GH_BLACKJACK_LOSE : d.points == 21 ? GH_BLACKJACK_PUSH : GH_BLACKJACK_WIN;
  else if (d.points < p.points || d.points > 21)
    selected = GH_BLACKJACK_WIN;
  else
    selected = p.points == d.points ? GH_BLACKJACK_PUSH : GH_BLACKJACK_LOSE;
  *result = selected;
  return 1;
}
/* 1D3558 double, 1D3A48 push, 1D3D28 4.0f and1D3FE0 6.0f.
 * Amounts include the already-debited stake. Actual maximum is the
 * type3 limit2000 doubled once; all valid results are exact binary32 ints. */
static inline int gh_blackjack_return_amount(gh_blackjack_result result, uint32_t stake, uint32_t *amount)
{
  if (!amount || stake > 4000 || stake % 100)
    return 0;
  unsigned multiplier;
  switch (result) {
  case GH_BLACKJACK_LOSE:
    multiplier = 0;
    break;
  case GH_BLACKJACK_PUSH:
    multiplier = 1;
    break;
  case GH_BLACKJACK_WIN:
    multiplier = 2;
    break;
  case GH_BLACKJACK_NATURAL:
    multiplier = 4;
    break;
  case GH_BLACKJACK_FIVE_CARD:
    multiplier = 6;
    break;
  default:
    return 0;
  }
  *amount = stake * multiplier;
  return 1;
}
/* Cash segment only: original controller owns the20/30/300-frame UI
 * waits and invokes this once per payout frame. Normal path credits10;
 * explicit fast-finish credits the remainder, not another full award. */
typedef struct {
  gh_core_save_view save;
  const gh_boot_work *work;
  uint32_t remaining, total;
  uint8_t active, complete;
} gh_blackjack_payout;
static inline int gh_blackjack_payout_begin(gh_blackjack_payout *s, gh_blackjack_result result,
                                            uint32_t paid_stake, gh_core_save_view save,
                                            const gh_boot_work *work)
{
  uint32_t amount;
  if (!s || s->active || !work || !save.bytes || save.size < 0x68 ||
      !gh_blackjack_return_amount(result, paid_stake, &amount))
    return 0;
  *s = (gh_blackjack_payout){save, work, amount, amount, 1, (uint8_t)(result == GH_BLACKJACK_LOSE)};
  return 1;
}
/* -1 error,0 pending,1 complete. Retrying completion cannot pay twice.
 * The final zero add is intentional: original normal payout also queues it. */
static inline int gh_blackjack_payout_step(gh_blackjack_payout *s, int fast_finish)
{
  if (!s || !s->active || !s->work || !s->save.bytes || s->save.size < 0x68 || s->total > 24000 ||
      s->remaining > s->total || s->remaining % 10 || (fast_finish != 0 && fast_finish != 1))
    return -1;
  if (s->complete)
    return 1;
  const uint32_t credit = fast_finish || !s->remaining ? s->remaining : 10u;
  if (!gh_core_save_add_gold_001fa750(s->save, s->work, credit, 0))
    return -1;
  if (fast_finish || !s->remaining) {
    s->remaining = 0;
    s->complete = 1;
    return 1;
  }
  s->remaining -= credit;
  return 0;
}
#endif
