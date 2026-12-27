#ifndef GH_SERVICES_SLOT2_PLAY_H
#define GH_SERVICES_SLOT2_PLAY_H
#include "../core/game_slot2_wager.h"
typedef struct {
  uint64_t frame, press, repeat;
  uint8_t active, complete, move_stage, control_stage, cursor;
  gh_slot2_input_result action;
  uint16_t cue;
} gh_slot2_play_state;
#endif
