/* Exercise the actual production outcome handler, not a duplicate payout
 * algorithm. Resource-free call boundaries below record UI visibility,
 * controls and BGM submission only. CustomID interpolation and gold ledger are
 * the real core functions. No fake card factory grants reset permission. */
#include "game_blackjack_round.h"
#include "game_custom_id.h"
#include "game_om_card.h"
#include "game_casino_table_route.h"
#include "bgm_requests.h"
#include <string.h>
#include <math.h>
typedef struct {
  gh_blackjack_round round;
  gh_card_table_wager wager;
  gh_blackjack_card_slot cards[52];
  gh_custom_id_work custom[45];
  gh_id_entry *entries[45];
  gh_id_entry entry_storage[45];
  gh_motion_sound_request sound;
  uint8_t state, substate, flags;
  uint32_t result_timer, result_award;
  unsigned shown[45], panels[7], panel_calls;
} r007_result_native_state;
typedef struct {
  r007_result_native_state r007;
  struct {
    gh_core_save_view save;
    const gh_boot_work *work;
    gh_bgm_requests *bgm_requests;
  } b;
} r007_result_native_services;
static unsigned r007_result_bgm_calls, r007_result_bgm_event, r007_result_sound_calls;
static int r007_result_show(r007_result_native_state *s, unsigned index, unsigned show)
{
  if (index >= 45 || show > 1)
    return 0;
  s->shown[index] = show;
  return 1;
}
static int r007_result_panel(r007_result_native_state *s, unsigned index, unsigned mode)
{
  if (index >= 7 || mode > 4)
    return 0;
  s->panels[index] = mode;
  ++s->panel_calls;
  return 1;
}
static gh_bgm_status r007_result_bgm(gh_bgm_requests *p, uint32_t event, int16_t a, int16_t b)
{
  if (!p || a || b || (event != 0x28 && event != 0x29))
    return GH_BGM_ARGUMENT;
  ++r007_result_bgm_calls;
  r007_result_bgm_event = event;
  return GH_BGM_OK;
}
static uint32_t r007_result_bgm_frontier(const gh_bgm_requests *p)
{
  (void)p;
  return 0x2d1610;
}
static void r007_result_word(void *p, uint32_t value)
{
  memcpy(p, &value, 4);
}
static uint32_t r007_result_readword(const void *p)
{
  uint32_t value;
  memcpy(&value, p, 4);
  return value;
}
static gh_actor_motion_status r007_result_sound(void *s, const gh_motion_sound_request *q, uint32_t *handle,
                                                uint32_t *pc)
{
  (void)s;
  (void)q;
  (void)handle;
  ++r007_result_sound_calls;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
#define gh_r007_native_state r007_result_native_state
#define gh_game_services r007_result_native_services
#define room_r007_show r007_result_show
#define room_r007_panel r007_result_panel
#define om_break_sound r007_result_sound
#define gh_bgm_event_start_002d1610 r007_result_bgm
#define gh_bgm_requests_frontier r007_result_bgm_frontier
#define w32 r007_result_word
#define u32 r007_result_readword
#include "../../src/platform/game_services_r007_blackjack_result.inc"
#undef u32
#undef w32
#undef gh_bgm_requests_frontier
#undef gh_bgm_event_start_002d1610
#undef om_break_sound
#undef room_r007_panel
#undef room_r007_show
#undef gh_game_services
#undef gh_r007_native_state
static int r007_result_prepare(r007_result_native_services *s, gh_core_save_view save,
                               const gh_boot_work *work, unsigned state, uint32_t stake)
{
  memset(s, 0, sizeof(*s));
  s->b.save = save;
  s->b.work = work;
  /* A non-null opaque token is used only by the recorded BGM boundary. */
  s->b.bgm_requests = (gh_bgm_requests *)(void *)s;
  if (!gh_core_save_add_gold_001fa750(save, work, 1000, 1) ||
      !gh_core_save_sub_gold_001fa870(save, work, stake))
    return 0;
  r007_result_native_state *r = &s->r007;
  r->state = (uint8_t)state;
  r->round.active = 1;
  r->round.stake = stake;
  r->round.player_count = r->round.dealer_count = 2;
  r->round.player[0] = 9;
  r->round.player[1] = 6;
  r->round.dealer[0] = 8;
  r->round.dealer[1] = 6;
  r->wager = (gh_card_table_wager){GH_CARD_BLACKJACK, 0, (int32_t)stake};
  for (unsigned i = 0; i < 45; i++) {
    r->entries[i] = &r->entry_storage[i];
    r->entries[i]->layer = (int8_t)(i % 3);
    r->entries[i]->color_base = 0x80808080;
    gh_custom_id_construct_002d5d60(r->custom + i);
    if (!gh_custom_id_initialize_002d5da8(r->custom + i, r->entries[i]))
      return 0;
  }
  r007_result_bgm_calls = r007_result_bgm_event = r007_result_sound_calls = 0;
  return 1;
}
static int r007_native_blackjack_result_regression(void)
{
#define BJO_CHECK(x)                                                                                       \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  uint8_t raw[GH_CORE_SAVE_BYTES] = {0};
  gh_core_save_view save = {raw, sizeof raw};
  gh_boot_work work = {0};
  r007_result_native_services s;
  uint32_t pc = 0;
  static const unsigned states[] = {14, 15, 16, 17, 18}, multipliers[] = {2, 0, 1, 4, 6};
  for (unsigned k = 0; k < 5; k++)
    for (unsigned doubled = 0; doubled < 2; doubled++) {
      uint32_t stake = doubled ? 200 : 100;
      memset(raw, 0, sizeof raw);
      BJO_CHECK(r007_result_prepare(&s, save, &work, states[k], stake));
      unsigned frames = 0, cash_frames = 0;
      int32_t before = 1000 - (int32_t)stake;
      while (s.r007.state != 19 && frames < 800) {
        unsigned sub = s.r007.substate;
        BJO_CHECK(!room_r007_result(&s, 0, &pc) && !pc);
        int32_t after = gh_core_save_get_gold_001fa710(save, &work);
        BJO_CHECK(after >= before && after - before <= 10);
        if (after != before) {
          BJO_CHECK(sub == 5 && states[k] != 15);
          ++cash_frames;
        }
        before = after;
        ++frames;
      }
      BJO_CHECK(s.r007.state == 19 && !s.r007.substate);
      BJO_CHECK(before == 1000 - (int32_t)stake + (int32_t)(stake * multipliers[k]));
      BJO_CHECK(cash_frames == stake * multipliers[k] / 10);
      unsigned expected = states[k] == 15 ? 438 : 479 + stake * multipliers[k] / 10 + (states[k] == 16);
      BJO_CHECK(frames == expected);
      BJO_CHECK(r007_result_bgm_calls == (states[k] == 16 ? 0u : 1u));
      BJO_CHECK(states[k] == 16 || r007_result_bgm_event == (states[k] == 15 ? 0x28u : 0x29u));
      BJO_CHECK(!s.r007.shown[28] && !s.r007.shown[29] && !s.r007.shown[26] && !s.r007.shown[27]);
      BJO_CHECK(s.r007.custom[30].color_to == 0x00808080);
    }
  /* Both confirm keys are equivalent here; unrelated presses do not shorten
  * a wait. Skip only the remaining amount after one real ten-gold credit. */
  for (unsigned key = 0; key < 2; key++)
    for (unsigned k = 0; k < 5; k++) {
      memset(raw, 0, sizeof raw);
      BJO_CHECK(r007_result_prepare(&s, save, &work, states[k], 100));
      BJO_CHECK(!room_r007_result(&s, UINT64_C(0x30000000), &pc));
      BJO_CHECK(s.r007.substate == 1 && s.r007.result_timer == 20);
      for (unsigned i = 0; i < 20; i++)
        BJO_CHECK(!room_r007_result(&s, UINT64_C(0x30000000), &pc));
      BJO_CHECK(s.r007.substate == 1 && !s.r007.result_timer);
      BJO_CHECK(!room_r007_result(&s, 0, &pc) && s.r007.substate == 2);
      BJO_CHECK(s.r007.entries[1]->layer == (states[k] == 15 ? s.r007.custom[1].base_layer : 3));
      unsigned guard = 0;
      while (s.r007.substate != 4 && guard++ < 80)
        BJO_CHECK(!room_r007_result(&s, 0, &pc));
      BJO_CHECK(s.r007.substate == 4 && s.r007.result_timer == 300);
      BJO_CHECK(!room_r007_result(&s, UINT64_C(1), &pc) && s.r007.result_timer == 299);
      uint64_t press = key ? UINT64_C(0x20000000) : UINT64_C(0x10000000);
      BJO_CHECK(!room_r007_result(&s, press, &pc) && s.r007.substate == 5);
      BJO_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 900);
      if (states[k] != 15) {
        BJO_CHECK(!room_r007_result(&s, 0, &pc));
        BJO_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 910);
        BJO_CHECK(s.r007.result_timer == multipliers[k] * 10 - 1);
        BJO_CHECK(!room_r007_result(&s, press, &pc) && s.r007.substate == 6);
        BJO_CHECK(gh_core_save_get_gold_001fa710(save, &work) == 900 + (int32_t)(100 * multipliers[k]));
        BJO_CHECK(!s.r007.result_award && s.r007.result_timer == 30);
        int32_t paid = gh_core_save_get_gold_001fa710(save, &work);
        BJO_CHECK(!room_r007_result(&s, press, &pc) && gh_core_save_get_gold_001fa710(save, &work) == paid);
      }
    }
  /* The original special payout wait acts on decrement1->0. Push's wait
  * instead leaves that frame at sub6 and proceeds on the next frame. */
  for (unsigned push = 0; push < 2; push++) {
    memset(raw, 0, sizeof raw);
    BJO_CHECK(r007_result_prepare(&s, save, &work, push ? 16 : 14, 100));
    s.r007.substate = 6;
    s.r007.result_timer = 1;
    BJO_CHECK(!room_r007_result(&s, 0, &pc));
    BJO_CHECK(s.r007.substate == (push ? 6 : 7));
    if (push) {
      BJO_CHECK(!room_r007_result(&s, 0, &pc));
      BJO_CHECK(s.r007.substate == 7);
    }
  }
  /* Reset tail really clears reservation/result/active before another deal;
  * the missing-object entry still refuses and never invents card ownership. */
  memset(raw, 0, sizeof raw);
  BJO_CHECK(r007_result_prepare(&s, save, &work, 19, 100));
  s.r007.substate = 2;
  s.r007.result_timer = 30;
  s.r007.round.reservation = 20;
  s.r007.round.result = GH_BLACKJACK_WIN;
  for (unsigned i = 0; i < 30; i++)
    BJO_CHECK(!room_r007_round_reset(&s, &pc));
  BJO_CHECK(s.r007.substate == 2 && !s.r007.result_timer && !s.r007.panel_calls);
  BJO_CHECK(!room_r007_round_reset(&s, &pc) && s.r007.substate == 3 && s.r007.panel_calls == 4);
  for (unsigned i = 0; i < 4; i++)
    BJO_CHECK(s.r007.panels[i] == 2);
  for (unsigned i = 0; i < 31; i++)
    BJO_CHECK(!room_r007_round_reset(&s, &pc));
  BJO_CHECK(s.r007.substate == 4);
  BJO_CHECK(!room_r007_round_reset(&s, &pc) && !s.r007.state && !s.r007.substate);
  const gh_blackjack_round empty = {0};
  BJO_CHECK(!memcmp(&s.r007.round, &empty, sizeof empty));
  s.r007.state = 19;
  s.r007.round.player[0] = 0;
  int32_t cash = gh_core_save_get_gold_001fa710(save, &work);
  pc = 0;
  BJO_CHECK(room_r007_round_reset(&s, &pc) && pc == 0x2cba48);
  BJO_CHECK(!r007_result_sound_calls && gh_core_save_get_gold_001fa710(save, &work) == cash);
  /* BC8 saved source is distinct from the R007 table's destination position.
  * Returning to R001 must preserve all three float bit patterns and yaw. */
  uint8_t scenario[0x18] = {0};
  const float source[3] = {3.5f, -0.0f, -17.25f}, angle = -1.25f;
  memcpy(scenario, source, sizeof source);
  memcpy(scenario + 0x10, &angle, 4);
  scenario[0x16] = 1;
  uint16_t room = 99;
  float position[3] = {99, 99, 99}, yaw = 99;
  BJO_CHECK(gh_r007_table_return_pose(scenario, sizeof scenario, &room, position, &yaw));
  BJO_CHECK(room == 1 && !memcmp(position, source, sizeof source) && !memcmp(&yaw, &angle, 4));
  const float held[3] = {91, 92, 93};
  memcpy(position, held, sizeof held);
  room = 77;
  yaw = 94;
  scenario[0x16] = 7;
  BJO_CHECK(!gh_r007_table_return_pose(scenario, sizeof scenario, &room, position, &yaw));
  BJO_CHECK(room == 77 && yaw == 94 && !memcmp(position, held, sizeof held));
  scenario[0x16] = 1;
  scenario[0x17] = 1;
  BJO_CHECK(!gh_r007_table_return_pose(scenario, sizeof scenario, &room, position, &yaw));
  scenario[0x17] = 0;
  BJO_CHECK(!gh_r007_table_return_pose(scenario, 0x17, &room, position, &yaw));
  const uint32_t nanbits = 0x7fc00000;
  memcpy(scenario + 0x10, &nanbits, 4);
  BJO_CHECK(!gh_r007_table_return_pose(scenario, sizeof scenario, &room, position, &yaw));
  BJO_CHECK(room == 77 && yaw == 94 && !memcmp(position, held, sizeof held));
#undef BJO_CHECK
  return 0;
}
