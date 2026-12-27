#ifndef GH_GAME_BLACKJACK_ROUND_H
#define GH_GAME_BLACKJACK_ROUND_H
#include "game_card_table.h"
#include "game_blackjack.h"
#include <string.h>
/* Original1D4670 sets each of52 card-slot flags to3. No Fisher-Yates
 * shuffle is substituted:1D45A0 chooses rand32 % available_count. */
typedef struct {
  uint8_t flags[52];
} gh_card_deck52;
static inline void gh_card_deck52_reset_001d4670(gh_card_deck52 *deck)
{
  if (deck)
    memset(deck->flags, 3, sizeof deck->flags);
}
/* 1=selected,0=original empty-pool no-write,-1=invalid host input.
 * FFFF consumes exactly one sharedMT word via31CFE0->30F348.
 * A named slot does not consume MT; original45A0 does not retest its
 * availability bit after checking that the whole pool is nonempty. */
static inline int gh_card_deck52_draw_001d45a0(gh_card_deck52 *deck, uint16_t named, gh_game_mt *random,
                                               uint16_t *selected)
{
  if (!deck || !selected || (named != UINT16_MAX && named >= 52))
    return -1;
  unsigned available[52], count = 0;
  for (unsigned i = 0; i < 52; ++i)
    if (deck->flags[i] & 1u)
      available[count++] = i;
  if (!count)
    return 0;
  unsigned card = named;
  if (named == UINT16_MAX) {
    uint32_t word;
    if (gh_game_mt_next_0030f348(random, &word))
      return -1;
    card = available[word % count];
  }
  deck->flags[card] &= (uint8_t)~1u;
  *selected = (uint16_t)card;
  return 1;
}
/* A provider implements the original card objects/UI/sounds/matrices.
 * These labels identify bounded original blocks, not synthetic completion.
 * Missing/pending providers never set a card's shown/face-up state here.
 * SLIDE is required at all21 samples20..0; it uses the original ELF layout
 * vectors and (20-timer)/20 interpolation, including the card-local sound
 * in SHOW. FLIP_POLL must read the real slot's flags bit1 after its Move. */
typedef enum {
  GH_BJ_VIEW_PREPARE_TEN, /*1D1F90..2338: hide/place all10 selected objects*/
  GH_BJ_VIEW_CONTROLS,    /*1D234C..239C: six original display state calls*/
  GH_BJ_VIEW_DOUBLE,      /*1D23B4..2418: two controls + eligibility display*/
  GH_BJ_VIEW_SHOW,        /*clear actor250 bit2; original bank2:0 actor call*/
  GH_BJ_VIEW_SLIDE,
  GH_BJ_VIEW_CHOICE,     /*original state6/7/8 UI exit/enter and core15E/F*/
  GH_BJ_VIEW_FLIP_START, /*1D2F40:1D0C98(a1=1), no invented completion*/
  GH_BJ_VIEW_FLIP_POLL   /*1D2F54: read actual slot flags bit1*/
} gh_blackjack_view_op;
typedef struct {
  gh_blackjack_view_op op;
  uint32_t pc;
  const uint16_t *player, *dealer;
  unsigned state, substate, side, index, timer, value;
} gh_blackjack_view_call;
/* Return1 only after this block completed,0 pending,-1 failure.
 * For FLIP_POLL also output the actual face-up flag (0 or1).
 * Provider-owned retry state must retain partial native block progress. */
typedef int (*gh_blackjack_view_provider)(void *, const gh_blackjack_view_call *, int *face_up);
typedef enum {
  GH_BJ_ROUND_ERROR = -1,
  GH_BJ_ROUND_PENDING,
  GH_BJ_ROUND_FRAME,
  GH_BJ_ROUND_RESULT
} gh_blackjack_round_status;
typedef struct {
  gh_card_deck52 deck;
  uint16_t player[5], dealer[5], preset_player[5], preset_dealer[5];
  gh_game_mt *random;
  gh_core_save_view save;
  const gh_boot_work *work;
  uint32_t stake, frontier;
  gh_blackjack_result result;
  uint8_t active, reservation, state, substate, timer, player_count, dealer_count;
  uint8_t double_allowed, pending_choice;
} gh_blackjack_round;
/* This starts original state5 AFTER a real paid wager/confirmation.
 * Preset52 is the constructor's random sentinel, not card52. NULL arrays
 * mean that same five52 default; no private winning-hand override is added. */
static inline int gh_blackjack_round_begin(gh_blackjack_round *s, unsigned table_type, uint32_t paid_stake,
                                           gh_core_save_view save, const gh_boot_work *work,
                                           gh_game_mt *random, const uint16_t preset_player[5],
                                           const uint16_t preset_dealer[5])
{
  if (!s || s->active || !random || !work || !save.bytes || save.size < 0x68 || !paid_stake ||
      paid_stake % 100 || table_type > 3 ||
      paid_stake > (uint32_t)gh_card_table_limit(GH_CARD_BLACKJACK, table_type))
    return 0;
  for (unsigned i = 0; i < 5; ++i)
    if ((preset_player && preset_player[i] > 52) || (preset_dealer && preset_dealer[i] > 52))
      return 0;
  *s = (gh_blackjack_round){
      .random = random, .save = save, .work = work, .stake = paid_stake, .active = 1, .state = 5};
  gh_card_deck52_reset_001d4670(&s->deck);
  for (unsigned i = 0; i < 5; ++i) {
    s->player[i] = s->dealer[i] = UINT16_MAX;
    s->preset_player[i] = preset_player ? preset_player[i] : 52;
    s->preset_dealer[i] = preset_dealer ? preset_dealer[i] : 52;
  }
  return 1;
}
static inline int gh_blackjack_round_view(gh_blackjack_round *s, gh_blackjack_view_provider provider,
                                          void *context, gh_blackjack_view_op op, uint32_t pc,
                                          unsigned side, unsigned index, unsigned value, int *face_up)
{
  s->frontier = pc;
  if (!provider)
    return 0;
  gh_blackjack_view_call call = {op,          pc,   s->player, s->dealer, s->state,
                                 s->substate, side, index,     s->timer,  value};
  int result = provider(context, &call, face_up);
  if (result == 1)
    s->frontier = 0;
  return result;
}
static inline int gh_blackjack_round_hand(const uint16_t cards[5], unsigned count, gh_blackjack_hand *hand)
{
  if (count > 5)
    return 0;
  uint8_t ranks[5];
  for (unsigned i = 0; i < count; ++i) {
    if (cards[i] >= 52)
      return 0;
    ranks[i] = (uint8_t)(cards[i] % 13);
  }
  return gh_blackjack_hand_001d4720(ranks, count, hand);
}
static inline gh_blackjack_round_status gh_blackjack_round_result(gh_blackjack_round *s,
                                                                  gh_blackjack_result result)
{
  s->result = result;
  s->state = (uint8_t)result;
  s->substate = 0;
  /* Exact next Main handler, not a claim its waits/HUD/award completed. */
  s->frontier = result == GH_BLACKJACK_WIN       ? 0x1d3508
                : result == GH_BLACKJACK_LOSE    ? 0x1d3808
                : result == GH_BLACKJACK_PUSH    ? 0x1d3a48
                : result == GH_BLACKJACK_NATURAL ? 0x1d3ce8
                                                 : 0x1d3fa0;
  return GH_BJ_ROUND_RESULT;
}
/* One original Main frame, or a retry of its pending view block.
 * Sys1A0 is press; Sys1B0 carries the original64-bit navigation/repeat.
 * This bounded controller stops at result-state entry: it never skips
 * the later outcome20/30/300 waits, confirmation, reward or table cleanup. */
static inline gh_blackjack_round_status gh_blackjack_round_step(gh_blackjack_round *s, uint64_t press,
                                                                uint64_t repeat,
                                                                gh_blackjack_view_provider provider,
                                                                void *context)
{
  if (!s || !s->active || !s->random || !s->work || !s->save.bytes || s->player_count > 5 ||
      s->dealer_count > 5 || s->reservation > 20)
    return GH_BJ_ROUND_ERROR;
  if (s->result)
    return gh_blackjack_round_result(s, s->result);
  s->frontier = 0;
  int v = 1, face_up = 0;
#define BJ_VIEW(op, pc, side, index, value)                                                                \
  do {                                                                                                     \
    v = gh_blackjack_round_view(s, provider, context, op, pc, side, index, value, &face_up);               \
    if (v != 1)                                                                                            \
      return v < 0 ? GH_BJ_ROUND_ERROR : GH_BJ_ROUND_PENDING;                                              \
  } while (0)
  if (s->state == 5) {
    if (!s->substate) {
      /* Original1F90 four passes: player named, player random,
       * dealer named, dealer random. Preselect ten BEFORE any reveal. */
      while (s->reservation < 20) {
        unsigned pass = s->reservation / 5, i = s->reservation % 5;
        uint16_t *hand = pass < 2 ? s->player : s->dealer;
        const uint16_t preset = pass < 2 ? s->preset_player[i] : s->preset_dealer[i];
        if ((pass % 2 == 0 && preset != 52) || (pass % 2 == 1 && preset == 52)) {
          int draw = gh_card_deck52_draw_001d45a0(&s->deck, preset == 52 ? UINT16_MAX : preset, s->random,
                                                  &hand[i]);
          if (draw != 1) {
            s->frontier = 0x1d45a0;
            return GH_BJ_ROUND_ERROR;
          }
        }
        ++s->reservation;
      }
      BJ_VIEW(GH_BJ_VIEW_PREPARE_TEN, 0x1d1f90, 0, 0, 0);
      s->substate = 1;
      s->timer = 20;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 1 || s->substate == 2 || s->substate == 3 || s->substate == 8) {
      if (s->substate != 8 && s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      if (s->substate == 1) {
        BJ_VIEW(GH_BJ_VIEW_CONTROLS, 0x1d234c, 0, 0, 3);
        s->substate = 2;
        s->timer = 20;
        return GH_BJ_ROUND_FRAME;
      }
      if (s->substate == 2) {
        unsigned eligible = gh_core_save_get_gold_001fa710(s->save, s->work) >= (int32_t)s->stake;
        BJ_VIEW(GH_BJ_VIEW_DOUBLE, 0x1d23b4, 0, 0, eligible);
        s->double_allowed = (uint8_t)eligible;
        s->substate = 3;
        s->timer = 20;
        return GH_BJ_ROUND_FRAME;
      }
      if (s->substate == 3) {
        BJ_VIEW(GH_BJ_VIEW_SHOW, 0x1d2440, 0, 0, 0);
        s->substate = 4;
        s->timer = 20;
        return GH_BJ_ROUND_FRAME;
      }
      gh_blackjack_hand p;
      if (!gh_blackjack_round_hand(s->player, s->player_count, &p))
        return GH_BJ_ROUND_ERROR;
      /*1D2834 checks only the player natural at this opening stage.*/
      if (p.natural)
        return gh_blackjack_round_result(s, GH_BLACKJACK_NATURAL);
      s->state = 6;
      s->substate = 0;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate >= 4 && s->substate <= 7) {
      unsigned side = s->substate == 5 || s->substate == 7;
      unsigned index = side ? s->dealer_count : s->player_count;
      BJ_VIEW(GH_BJ_VIEW_SLIDE,
              s->substate == 4   ? 0x1d24a4
              : s->substate == 5 ? 0x1d2548
              : s->substate == 6 ? 0x1d2644
                                 : 0x1d276c,
              side, index, 0);
      if (s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      /* Each original zero sample also shows the next alternating card.
       * Retry it in a separate microstage, never replaying the increment. */
      if (side)
        ++s->dealer_count;
      else
        ++s->player_count;
      s->substate = (uint8_t)(s->substate + 16);
    }
    if (s->substate >= 20 && s->substate <= 23) {
      unsigned previous = s->substate - 16;
      if (previous != 7) {
        unsigned side = previous == 4 || previous == 6;
        unsigned index = side ? s->dealer_count : s->player_count;
        BJ_VIEW(GH_BJ_VIEW_SHOW, previous == 5 ? 0x1d25e4 : 0x1d26e0, side, index, 0);
      }
      s->substate = (uint8_t)(previous + 1);
      s->timer = 20;
      return GH_BJ_ROUND_FRAME;
    }
    return GH_BJ_ROUND_ERROR;
  }
  if (s->state >= 6 && s->state <= 8) {
    if (s->pending_choice) {
      BJ_VIEW(GH_BJ_VIEW_CHOICE,
              s->state == 6   ? 0x1d2888
              : s->state == 7 ? 0x1d2a28
                              : 0x1d2bb0,
              0, 0, s->pending_choice);
      s->state = s->pending_choice;
      s->pending_choice = 0;
      s->substate = 0;
      return GH_BJ_ROUND_FRAME;
    }
    if (!s->substate) {
      BJ_VIEW(GH_BJ_VIEW_CHOICE,
              s->state == 6   ? 0x1d28b4
              : s->state == 7 ? 0x1d2a54
                              : 0x1d2bdc,
              0, 0, s->state);
      s->substate = 1; /* The original falls through to input this frame. */
    }
    unsigned selected = 0;
    if (s->state != 8 && (repeat & UINT64_C(0x000cc0000c000000)))
      selected = s->state == 6 ? 7 : 6;
    else if (repeat & UINT64_C(0x0003300003000000)) {
      if (s->state == 8)
        selected = 6;
      else if (s->double_allowed)
        selected = 8;
    } else if (press & UINT64_C(0x10000000)) {
      selected = s->state == 6 ? 9 : s->state == 7 ? 10 : 11;
      if (s->state == 6)
        s->double_allowed = 0;
      if (s->state == 8) {
        if (!s->double_allowed || !gh_core_save_sub_gold_001fa870(s->save, s->work, s->stake))
          return GH_BJ_ROUND_ERROR;
        s->stake *= 2;
      }
    }
    if (!selected)
      return GH_BJ_ROUND_FRAME;
    s->pending_choice = (uint8_t)selected;
    BJ_VIEW(GH_BJ_VIEW_CHOICE,
            s->state == 6   ? 0x1d2888
            : s->state == 7 ? 0x1d2a28
                            : 0x1d2bb0,
            0, 0, selected);
    s->state = (uint8_t)selected;
    s->pending_choice = 0;
    s->substate = 0;
    return GH_BJ_ROUND_FRAME;
  }
  if (s->state == 9 || s->state == 11) {
    if (s->player_count >= 5)
      return GH_BJ_ROUND_ERROR;
    if (!s->substate) {
      s->timer = 20;
      s->substate = 1;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 1) {
      if (s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      BJ_VIEW(GH_BJ_VIEW_SHOW, s->state == 9 ? 0x1d2d4c : 0x1d316c, 0, s->player_count, 0);
      s->substate = 2;
      s->timer = 20;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 2) {
      BJ_VIEW(GH_BJ_VIEW_SLIDE, s->state == 9 ? 0x1d2dc8 : 0x1d31e8, 0, s->player_count, 0);
      if (s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      ++s->player_count;
      gh_blackjack_hand p;
      if (!gh_blackjack_round_hand(s->player, s->player_count, &p))
        return GH_BJ_ROUND_ERROR;
      if (p.points > 21)
        return gh_blackjack_round_result(s, GH_BLACKJACK_LOSE);
      if (s->state == 9 && p.five_card)
        return gh_blackjack_round_result(s, GH_BLACKJACK_FIVE_CARD);
      s->substate = 3;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 3) {
      gh_blackjack_hand p;
      if (!gh_blackjack_round_hand(s->player, s->player_count, &p))
        return GH_BJ_ROUND_ERROR;
      s->state = (uint8_t)(s->state == 11 || p.points == 21 ? 10 : 6);
      s->substate = 0;
      return GH_BJ_ROUND_FRAME;
    }
    return GH_BJ_ROUND_ERROR;
  }
  if (s->state == 10) {
    if (!s->substate) {
      s->timer = 20;
      s->substate = 1;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 1) {
      if (s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      BJ_VIEW(GH_BJ_VIEW_FLIP_START, 0x1d2f40, 1, 1, 1);
      s->substate = 2;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 2) {
      BJ_VIEW(GH_BJ_VIEW_FLIP_POLL, 0x1d2f54, 1, 1, 0);
      if (face_up != 0 && face_up != 1)
        return GH_BJ_ROUND_ERROR;
      if (face_up)
        s->substate = 3;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 3) {
      gh_blackjack_hand d;
      if (!gh_blackjack_round_hand(s->dealer, s->dealer_count, &d))
        return GH_BJ_ROUND_ERROR;
      if (d.points >= 17 || s->dealer_count >= 5) {
        s->state = 13;
        s->substate = 0;
        return GH_BJ_ROUND_FRAME;
      }
      BJ_VIEW(GH_BJ_VIEW_SHOW, 0x1d2f90, 1, s->dealer_count, 0);
      s->substate = 4;
      s->timer = 20;
      return GH_BJ_ROUND_FRAME;
    }
    if (s->substate == 4) {
      BJ_VIEW(GH_BJ_VIEW_SLIDE, 0x1d3040, 1, s->dealer_count, 0);
      if (s->timer) {
        --s->timer;
        return GH_BJ_ROUND_FRAME;
      }
      ++s->dealer_count;
      s->substate = 3;
      return GH_BJ_ROUND_FRAME;
    }
    return GH_BJ_ROUND_ERROR;
  }
  if (s->state == 13) {
    uint8_t p[5], d[5];
    for (unsigned i = 0; i < s->player_count; ++i)
      p[i] = (uint8_t)(s->player[i] % 13);
    for (unsigned i = 0; i < s->dealer_count; ++i)
      d[i] = (uint8_t)(s->dealer[i] % 13);
    gh_blackjack_result result;
    if (!gh_blackjack_compare_001d3430(p, s->player_count, d, s->dealer_count, &result)) {
      s->frontier = 0x1d3430;
      return GH_BJ_ROUND_ERROR;
    }
    return gh_blackjack_round_result(s, result);
  }
  s->frontier = 0x1d1208;
#undef BJ_VIEW
  return GH_BJ_ROUND_ERROR;
}
#endif
