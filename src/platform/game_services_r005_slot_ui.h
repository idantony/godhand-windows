#ifndef GH_SERVICES_R005_SLOT_UI_H
#define GH_SERVICES_R005_SLOT_UI_H
#include "../core/dvd_jobs.h"
#include "../core/id_jobs.h"
#include "../core/game_slot_machine.h"
typedef struct {
 gh_r207_allocation idd;gh_bundle_entry image;gh_id_pair pair;
 gh_slot2_native *owner;
  gh_id_entry *entry[10], *help[2];
  gh_id_draw_job draws[10];
  size_t draw_count, draw_cursor;
  uint32_t job;
  uint8_t stage, cursor, frame_stage, frame_cursor, draw_group, entry_layer_cursor;
} gh_r005_slot_ui;
#endif
