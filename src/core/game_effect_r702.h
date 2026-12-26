#ifndef GH_GAME_EFFECT_R702_H
#define GH_GAME_EFFECT_R702_H
#include "game_effect_create.h"
gh_effect_status gh_effect_create_r702_wave_begin_00306838(gh_effect_create_call *, const gh_actor_model *);
int gh_effect_r702_wave_emitter_is_bound(const gh_game_effects *, const gh_effect_emitter_view *);
int gh_effect_r702_wave_esp_is_bound(const gh_game_effects *, const gh_effect_esp_view *);
int gh_effect_r700_tower_ring(const gh_game_effects *, gh_effect_view, unsigned);
int gh_effect_r702_row_is_bound(const gh_game_effects *, gh_effect_view, unsigned, unsigned);
gh_effect_status gh_effect_r702_kill_00306168(const gh_effect_release_bindings *, unsigned *, uint32_t *);
#endif
