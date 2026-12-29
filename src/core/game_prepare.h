#ifndef GH_GAME_PREPARE_H
#define GH_GAME_PREPARE_H
#include "game_init.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Original global5E8658 span through5F38E8. This is distinct from original
 * Work-area *3C264C=5F3970 and VBS5E80E0; never duplicate their storage. */
typedef struct {uint8_t fields[0xb290];uint32_t global_0061a994;} gh_game_prepare;
/* 2D9D50 returns whole time components. The native ID callers
 * store them in seconds, minutes, hours order. */
static inline void gh_game_clock_parts_002d9d50(uint32_t ticks, uint32_t parts[3])
{
  parts[0] = ticks / 30 % 60;
  parts[1] = ticks / 1800 % 60;
  parts[2] = ticks / 108000;
}

/* R021 REL2CA0, 2CC0 and 2CE0, keyed by the stage just cleared. */
typedef struct {
 uint16_t destination;
 uint8_t outro_event,intro_event,interlude_room;
} gh_stage_route;
const gh_stage_route *gh_game_stage_route(unsigned cleared);
uint32_t gh_game_stage_clear_mask_001fbf90(unsigned cleared);
gh_init_status gh_game_stage_clear_002bf8c8(gh_game_prepare *,gh_core_save_view,int16_t room);
/* Actual2A5D40:2BF8C8->1F9B10(save),2BEB80(global);2CABE0 really is a
 * single return in this ELF; then state3. No platform completion fabricated.
 * NULL/zero save view follows the original absent-save pointer branches. */
gh_init_status gh_game_prepare_002a5d40(gh_game_prepare *,gh_core_save_view,int16_t room,uint8_t *game_state);
#ifdef __cplusplus
}
#endif
#endif
