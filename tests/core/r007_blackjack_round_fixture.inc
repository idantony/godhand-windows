#include "game_blackjack_round.h"
#include <string.h>
typedef struct {
  unsigned prepare_calls, slides[2][5], flip_polls, choice_calls;
  unsigned pause_prepare, pause_double, face_up, errors;
} r007_bj_round_view_fixture;
static int r007_bj_round_view(void *context, const gh_blackjack_view_call *call, int *face_up)
{
  r007_bj_round_view_fixture *s = context;
  if (!call || !face_up || call->side > 1 || call->index >= 5 || !call->player || !call->dealer) {
    ++s->errors;
    return -1;
  }
  if (call->op == GH_BJ_VIEW_PREPARE_TEN) {
    ++s->prepare_calls;
    if (s->pause_prepare) {
      --s->pause_prepare;
      return 0;
    }
  }
  if (call->op == GH_BJ_VIEW_SLIDE) {
    if (call->timer > 20) {
      ++s->errors;
      return -1;
    }
    ++s->slides[call->side][call->index];
  }
  if (call->op == GH_BJ_VIEW_CHOICE) {
    ++s->choice_calls;
    if (call->state == 8 && call->value == 11 && s->pause_double) {
      --s->pause_double;
      return 0;
    }
  }
  if (call->op == GH_BJ_VIEW_FLIP_POLL) {
    ++s->flip_polls;
    *face_up = (int)s->face_up;
  }
  return 1;
}
static int r007_native_blackjack_round_regression(void)
{
#define BJR_CHECK(x)                                                                                       \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  gh_game_mt random;
  gh_game_mt_seed_0030f2b0(&random, 5489);
  gh_card_deck52 deck;
  gh_card_deck52_reset_001d4670(&deck);
  static const uint16_t first_ten[] = {0, 1, 36, 39, 30, 40, 9, 42, 46, 15};
  uint64_t seen = 0;
  for (unsigned i = 0; i < 52; ++i) {
    uint16_t card = UINT16_MAX;
    BJR_CHECK(gh_card_deck52_draw_001d45a0(&deck, UINT16_MAX, &random, &card) == 1 && card < 52);
    BJR_CHECK(!(seen & (UINT64_C(1) << card)));
    seen |= UINT64_C(1) << card;
    if (i < 10)
      BJR_CHECK(card == first_ten[i]);
  }
  BJR_CHECK(random.index == 52 && seen == ((UINT64_C(1) << 52) - 1));
  gh_game_mt before = random;
  uint16_t card = 999;
  BJR_CHECK(!gh_card_deck52_draw_001d45a0(&deck, UINT16_MAX, &random, &card));
  BJR_CHECK(card == 999 && !memcmp(&before, &random, sizeof random));
  gh_card_deck52_reset_001d4670(&deck);
  BJR_CHECK(gh_card_deck52_draw_001d45a0(&deck, 7, NULL, &card) == 1 && card == 7);
  BJR_CHECK(gh_card_deck52_draw_001d45a0(&deck, 7, NULL, &card) == 1 && card == 7);
  BJR_CHECK(!memcmp(&before, &random, sizeof random));
  BJR_CHECK(gh_card_deck52_draw_001d45a0(&deck, 52, &random, &card) == -1);
  BJR_CHECK(!memcmp(&before, &random, sizeof random));

  uint8_t raw[GH_CORE_SAVE_BYTES] = {0};
  gh_core_save_view save = {raw, sizeof raw};
  gh_boot_work work = {0};
  BJR_CHECK(gh_core_save_system_init(save) == GH_INIT_OK);
  BJR_CHECK(gh_core_save_add_gold_001fa750(save, &work, 1000, 1));
  gh_card_table_wager wager = {GH_CARD_BLACKJACK, 0, 0};
  BJR_CHECK(gh_card_table_wager_input(&wager, UINT64_C(0x10000000), save, &work) ==
            GH_CARD_WAGER_INCREASED);
  gh_game_mt_seed_0030f2b0(&random, 5489);
  gh_blackjack_round round = {0};
  BJR_CHECK(gh_blackjack_round_begin(&round, 0, (uint32_t)wager.amount, save, &work, &random, NULL, NULL));
  /* Missing actual view provider blocks after the real ten selections. */
  BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, NULL, NULL) == GH_BJ_ROUND_PENDING);
  BJR_CHECK(round.frontier == 0x1d1f90 && random.index == 10 && round.reservation == 20);
  BJR_CHECK(!round.player_count && !round.dealer_count);
  for (unsigned i = 0; i < 5; ++i)
    BJR_CHECK(round.player[i] == first_ten[i] && round.dealer[i] == first_ten[i + 5]);
  before = random;
  r007_bj_round_view_fixture view = {.pause_prepare = 1};
  BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_PENDING);
  BJR_CHECK(!memcmp(&before, &random, sizeof random));
  unsigned frames = 0;
  while (round.state == 5 && frames++ < 240)
    BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.state == 6 && round.player_count == 2 && round.dealer_count == 2 && !view.errors);
  BJR_CHECK(view.slides[0][0] == 21 && view.slides[0][1] == 21 && view.slides[1][0] == 21 &&
            view.slides[1][1] == 21);
  /* No key does not choose a move, consumeMT or reveal another card. */
  for (unsigned i = 0; i < 30; ++i)
    BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.state == 6 && round.player_count == 2 && !memcmp(&before, &random, sizeof random));
  BJR_CHECK(gh_blackjack_round_step(&round, 0, UINT64_C(0x000cc0000c000000), r007_bj_round_view, &view) ==
            GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.state == 7);
  BJR_CHECK(gh_blackjack_round_step(&round, UINT64_C(0x10000000), 0, r007_bj_round_view, &view) ==
            GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.state == 10);
  frames = 0;
  while (!(round.state == 10 && round.substate == 2) && frames++ < 40)
    BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.state == 10 && round.substate == 2);
  /* The actual flip flag, not a synthetic timer, releases this wait. */
  for (unsigned i = 0; i < 80; ++i)
    BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
  BJR_CHECK(round.substate == 2 && round.dealer_count == 2 && view.flip_polls == 80);
  BJR_CHECK(!memcmp(&before, &random, sizeof random));
  view.face_up = 1;
  gh_blackjack_round_status status = GH_BJ_ROUND_FRAME;
  frames = 0;
  while (status != GH_BJ_ROUND_RESULT && frames++ < 160) {
    status = gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view);
    BJR_CHECK(status == GH_BJ_ROUND_FRAME || status == GH_BJ_ROUND_RESULT);
  }
  BJR_CHECK(status == GH_BJ_ROUND_RESULT && round.result == GH_BLACKJACK_WIN && round.frontier == 0x1d3508);
  BJR_CHECK(round.dealer_count == 4 && view.slides[1][2] == 21 && view.slides[1][3] == 21);
  BJR_CHECK(!memcmp(&before, &random, sizeof random) && gh_core_save_get_gold_001fa710(save, &work) == 900);
  gh_blackjack_payout payout = {0};
  BJR_CHECK(gh_blackjack_payout_begin(&payout, round.result, round.stake, save, &work));
  BJR_CHECK(gh_blackjack_payout_step(&payout, 1) == 1 &&
            gh_core_save_get_gold_001fa710(save, &work) == 1100);
  BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, NULL, NULL) == GH_BJ_ROUND_RESULT);
  BJR_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 1100);

  /* Seed 3 deals 3, K, K (23). Seed 5489 would give A, 2, J (13). */
  for (unsigned doubled = 0; doubled < 2; ++doubled) {
    memset(raw, 0, sizeof raw);
    BJR_CHECK(gh_core_save_add_gold_001fa750(save, &work, 1000, 1));
    BJR_CHECK(gh_core_save_sub_gold_001fa870(save, &work, 100));
    gh_game_mt_seed_0030f2b0(&random, 3);
    round = (gh_blackjack_round){0};
    view = (r007_bj_round_view_fixture){0};
    BJR_CHECK(gh_blackjack_round_begin(&round, 0, 100, save, &work, &random, NULL, NULL));
    frames = 0;
    while (round.state == 5 && frames++ < 240)
      BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
    BJR_CHECK(round.state == 6 && round.double_allowed && random.index == 10);
    if (doubled) {
      BJR_CHECK(gh_blackjack_round_step(&round, 0, UINT64_C(0x0003300003000000), r007_bj_round_view,
                                        &view) == GH_BJ_ROUND_FRAME);
      BJR_CHECK(round.state == 8);
      view.pause_double = 1;
      BJR_CHECK(gh_blackjack_round_step(&round, UINT64_C(0x10000000), 0, r007_bj_round_view, &view) ==
                GH_BJ_ROUND_PENDING);
      BJR_CHECK(round.stake == 200 && gh_core_save_get_gold_001fa710(save, &work) == 800);
      BJR_CHECK(gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view) == GH_BJ_ROUND_FRAME);
      BJR_CHECK(round.state == 11 && round.stake == 200 &&
                gh_core_save_get_gold_001fa710(save, &work) == 800);
    } else {
      BJR_CHECK(gh_blackjack_round_step(&round, UINT64_C(0x10000000), 0, r007_bj_round_view, &view) ==
                GH_BJ_ROUND_FRAME);
      BJR_CHECK(round.state == 9 && !round.double_allowed);
    }
    status = GH_BJ_ROUND_FRAME;
    frames = 0;
    while (status != GH_BJ_ROUND_RESULT && frames++ < 100) {
      status = gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view);
      BJR_CHECK(status == GH_BJ_ROUND_FRAME || status == GH_BJ_ROUND_RESULT);
    }
    BJR_CHECK(round.player[0] == 2 && round.player[1] == 51 && round.player[2] == 38);
    BJR_CHECK(round.result == GH_BLACKJACK_LOSE && round.player_count == 3 && random.index == 10);
    BJR_CHECK(gh_core_save_get_gold_001fa710(save, &work) == (doubled ? 800 : 900));
  }
  /* Original named-card passes run before random placeholders. Both
   * opening naturals still route11 at1D2834, not3430's later push. */
  const uint16_t p_named[] = {0, 9, 2, 3, 4}, d_named[] = {13, 22, 15, 16, 17};
  round = (gh_blackjack_round){0};
  view = (r007_bj_round_view_fixture){0};
  gh_game_mt_seed_0030f2b0(&random, 5489);
  before = random;
  BJR_CHECK(gh_blackjack_round_begin(&round, 0, 100, save, &work, &random, p_named, d_named));
  status = GH_BJ_ROUND_FRAME;
  frames = 0;
  while (status != GH_BJ_ROUND_RESULT && frames++ < 240) {
    status = gh_blackjack_round_step(&round, 0, 0, r007_bj_round_view, &view);
    BJR_CHECK(status == GH_BJ_ROUND_FRAME || status == GH_BJ_ROUND_RESULT);
  }
  BJR_CHECK(round.result == GH_BLACKJACK_NATURAL && round.frontier == 0x1d3ce8);
  BJR_CHECK(!memcmp(&before, &random, sizeof random));
  BJR_CHECK(!gh_blackjack_round_begin(&round, 0, 100, save, &work, &random, NULL, NULL));
#undef BJR_CHECK
  return 0;
}
