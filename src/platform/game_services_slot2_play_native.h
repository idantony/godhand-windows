#ifndef GH_SERVICES_SLOT2_PLAY_H
#define GH_SERVICES_SLOT2_PLAY_H
#include "../core/game_slot2_wager.h"
#include "../core/game_slot2_spin_start.h"
typedef struct {
  uint64_t frame, press, repeat;
  uint8_t active, complete, move_stage, control_stage, cursor;
  gh_slot2_input_result action;
  uint16_t cue;
  uint8_t stick_stage, sound_active;
  int16_t sound_program;
  uint32_t sound_call_pc;
  const void *sound_source;
  float sound_position[4];
  uint8_t result_stage, result_cursor, blink_clock, blink_stage, blink_cursor, result_next;
} gh_slot2_play_state;
#endif
