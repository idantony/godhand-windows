#ifndef GH_GAME_EFFECT_EM6A_H
#define GH_GAME_EFFECT_EM6A_H
#include "game_effect_create.h"
/* Original202708 registers the dependency+3D30 bundle as C2. */
gh_effect_status gh_game_effects_register_26a_00305758(gh_game_effects *,gh_effect_view);
gh_effect_status gh_game_effects_release_26a_00305778(gh_game_effects *,gh_effect_view);
/* Exact2049AC pending call on the canonical registered EntryEm owner. */
int gh_enemy26a_entry_effect_request(const gh_actor_model *,const gh_effect_create_call *);
#endif
