#ifndef GH_SERVICES_R007_NATIVE_H
#define GH_SERVICES_R007_NATIVE_H
#include "../core/game_om_card.h"
#include "../core/game_blackjack_round.h"
#include "../core/id_base.h"
#include "../core/game_custom_id.h"
#include "../core/game_poker.h"
/* Original Poker uses two distinct IDBase runs (groups0/1, slot12).
 * Blackjack's group0/slot13 and 45 work records remain separate. */
typedef struct {
  gh_id_base help;
  gh_custom_id_work custom[77], help_custom[17];
  gh_id_entry *entries[77], *help_entries[17];
  gh_id_draw_job draws[77];
  gh_poker_rules rules;
  size_t draw_count, draw_cursor;
  uint8_t ui_phase, entry_cursor, help_cursor, hand[5], deal_cursor;
  uint8_t state, substate, flags, main_phase, pending_cue, help_state;
  uint16_t cue;
  int32_t timer, award;
  uint8_t selected, category, flip_cursor, replace_cursor, anim_sampled, cursor_live;
  uint8_t queue_count, queue_cursor, win_scale_live[5];
  uint16_t queue[3], cursor_phase, win_scale_phase[5];
  float win_scale_base[5];
  uint8_t collect_choice, reset_sound_cursor, help_cursor_live;
  uint16_t help_cursor_phase;
  uint8_t guess_high, double_wins, double_sound_cursor;
  int32_t payout_ticks;
} gh_r007_poker_native;

typedef struct {
  gh_r207_allocation work, idd;
  gh_bundle_entry image;
  gh_id_pair pair;
  gh_id_base base;
  gh_om_runtime_create create;
  gh_blackjack_card_slot cards[52];
  gh_blackjack_round round;
  gh_r007_poker_native poker;
  gh_card_table_entry entry;
  gh_card_table_wager wager;
  gh_custom_id_work custom[45];
  gh_id_entry *entries[45];
  gh_id_draw_job draws[45];
  size_t draw_count, draw_cursor;
  gh_motion_sound_request sound;
  uint8_t state, substate, flags, main_phase, ui_phase, task_stage, pending_cue, view_active;
  uint16_t cue;
  uint32_t result_timer, result_award;
  uint32_t job, frontier;
  uint8_t init_stage, attempt, count, id_stage, entry_cursor, move_stage;
} gh_r007_native_state;
#endif
