#ifndef GH_GAME_SERVICES_R000_DOGRACE_NATIVE_H
#define GH_GAME_SERVICES_R000_DOGRACE_NATIVE_H
#include "../core/game_dograce.h"
#include "../core/game_dograce_result.h"
#include "../core/game_custom_id.h"
#include "../core/game_om371.h"
#include "../core/game_scenario_soft_event.h"
#include "../core/game_scenario_end_soft_event.h"
typedef struct {
  gh_soft_event_start soft;
  gh_dograce_rules rules;
  gh_om_runtime_create create[5];
  gh_om_object *dogs[5];
  uint8_t row[5][36], dog_stage[5];
  unsigned cursor, prepare_stage, task_stage;
  uint32_t frontier;
  uint8_t scheduled, area_disabled;
  gh_r207_allocation idd;
  gh_bundle_entry image;
  gh_id_pair pair;
  uint32_t job;
  gh_custom_id_work custom[80];
  gh_id_entry *entries[80];
  uint8_t id_stage, panel_stage[3], panel_cursor[3], panel;
  gh_actor_motion_call wait[5];
  unsigned wait_cursor;
  gh_id_draw_job draws[45];
  size_t draw_count, draw_cursor, move_cursor;
  uint8_t camera_bound, main_phase, ui_phase;
  uint8_t control_phase, control_op;
  uint32_t control_next;
  gh_dograce_result_rules result_rules;
  gh_actor_motion_call race_run[5], race_stumble[5];
  unsigned race_phase, race_cursor, race_frame_phase, door_cursor, door_phase;
  uint8_t arrivals[5], live_order[5], race_stage_ready, countdown_phase;
  uint8_t sound_active, sound_lane, door_finish;
  int16_t sound_program;
  uint32_t sound_site;
  float sound_position[4];
  gh_actor_motion_call result_motion;
  unsigned result_phase, result_frame_phase;
  uint8_t result_ready;
  unsigned close_stage, close_release_cursor;
  gh_soft_event_end close_soft;
} gh_r000_dograce_native;
#endif
