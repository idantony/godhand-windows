#ifndef GH_GAME_CARD_TABLE_H
#define GH_GAME_CARD_TABLE_H
#include "game_core_gold.h"

/* R007 REL 1A0..3E4. These are entry/type rules, not completion of
 * Poker/BlackJack constructors, 52 card objects, Main, UI or camera. */
typedef enum { GH_CARD_POKER, GH_CARD_BLACKJACK } gh_card_table_kind;
typedef struct {
  gh_card_table_kind game;
  unsigned type;
} gh_card_table_entry;
/* 1 = original Initialize branch; 0 = original task without Initialize;
 * -1 = invalid host argument. No invented fallback for the latter branch. */
static inline int gh_r007_card_entry_000001a0(float x, float z, gh_card_table_entry *entry)
{
  if (!entry)
    return -1;
  entry->game = x > 0.0f ? GH_CARD_POKER : GH_CARD_BLACKJACK;
  entry->type = UINT32_MAX;
  const float axis = entry->game == GH_CARD_POKER ? x : z;
  if (axis < 10.0f)
    entry->type = 0;
  else if (axis < 20.0f)
    entry->type = 1;
  else if (axis < 30.0f)
    entry->type = 2;
  else if (axis < 40.0f)
    entry->type = 3;
  return entry->type != UINT32_MAX;
}
/* Immediate branches at 1D7144..7160 / 1D104C..1068, not asset data. */
static inline int32_t gh_card_table_limit(gh_card_table_kind game, unsigned type)
{
  if (type > 3 || (game != GH_CARD_POKER && game != GH_CARD_BLACKJACK))
    return 0;
  if (game == GH_CARD_POKER)
    return type == 0 ? 100 : type == 1 ? 300 : type == 2 ? 500 : 1000;
  return type == 0 ? 300 : type == 1 ? 500 : type == 2 ? 1000 : 2000;
}
/* Native projection of Poker +3034 / BlackJack +1814. The original
 * controller owns phases, input polling, card result, sound and HUD. */
typedef struct {
  gh_card_table_kind game;
  unsigned type;
  int32_t amount;
} gh_card_table_wager;
typedef enum {
  GH_CARD_WAGER_ERROR = -1,
  GH_CARD_WAGER_UNCHANGED,
  GH_CARD_WAGER_INCREASED,
  GH_CARD_WAGER_DECREASED,
  GH_CARD_WAGER_REFUNDED
} gh_card_wager_status;
static inline int gh_card_table_wager_valid(const gh_card_table_wager *wager)
{
  if (!wager)
    return 0;
  const int32_t limit = gh_card_table_limit(wager->game, wager->type);
  return limit && wager->amount >= 0 && wager->amount <= limit && !(wager->amount % 100);
}
/* Cash segment of Poker 1D7708..7840 / BlackJack 1D15C0..16EC.
 * Original +100 takes priority over -100 when both input bits are set.
 * A refused wallet operation never publishes an unpaid local stake. */
static inline gh_card_wager_status gh_card_table_wager_input(gh_card_table_wager *wager, uint64_t buttons,
                                                             gh_core_save_view save,
                                                             const gh_boot_work *work)
{
  if (!gh_card_table_wager_valid(wager) || !work || !save.bytes || save.size < 0x24)
    return GH_CARD_WAGER_ERROR;
  if (buttons & UINT64_C(0x10000000)) {
    if (wager->amount >= gh_card_table_limit(wager->game, wager->type) ||
        gh_core_save_get_gold_001fa710(save, work) < 100)
      return GH_CARD_WAGER_UNCHANGED;
    if (!gh_core_save_sub_gold_001fa870(save, work, 100))
      return GH_CARD_WAGER_ERROR;
    wager->amount += 100;
    return GH_CARD_WAGER_INCREASED;
  }
  if (buttons & UINT64_C(0x20000000)) {
    if (wager->amount <= 0)
      return GH_CARD_WAGER_UNCHANGED;
    if (!gh_core_save_add_gold_001fa750(save, work, 100, 0))
      return GH_CARD_WAGER_ERROR;
    wager->amount -= 100;
    return GH_CARD_WAGER_DECREASED;
  }
  return GH_CARD_WAGER_UNCHANGED;
}
/* Original cancellation: Poker 1D8240..8264 / BlackJack 1D1E04..28.
 * The caller selects this branch; this is not an arbitrary win payout.
 * Keep clear=0, including the original queued zero gain for an empty stake. */
static inline gh_card_wager_status
gh_card_table_wager_cancel(gh_card_table_wager *wager, gh_core_save_view save, const gh_boot_work *work)
{
  if (!gh_card_table_wager_valid(wager) ||
      !gh_core_save_add_gold_001fa750(save, work, (uint32_t)wager->amount, 0))
    return GH_CARD_WAGER_ERROR;
  wager->amount = 0;
  return GH_CARD_WAGER_REFUNDED;
}
#include "game_blackjack.h"
#include "game_blackjack_round.h"
#endif
