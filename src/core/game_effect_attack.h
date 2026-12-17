#ifndef GH_GAME_EFFECT_ATTACK_H
#define GH_GAME_EFFECT_ATTACK_H
#include "game_effect_create.h"
/* The complete 6B8/6C0 call owns the same SEQ beyond its first effect. */
const uint8_t *gh_effect_registered_em27_long_source(const gh_actor_model *,const gh_title_player_view *);
/* The short strike can reach 260B30 after frame zero. */
const uint8_t *gh_effect_registered_em27_short_source(const gh_actor_model *,const gh_title_player_view *);
/* The current SEQ authenticates a new request, never a live emitter. */
const uint8_t *gh_effect_registered_em27_long_record(const gh_actor_model *,const gh_title_player_view *);
const uint8_t *gh_effect_registered_em27_short_record(const gh_actor_model *,const gh_title_player_view *);
#endif
