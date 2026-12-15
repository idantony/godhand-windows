#ifndef GH_GAME_ACTOR_MOTION_ARENA_MD2_H
#define GH_GAME_ACTOR_MOTION_ARENA_MD2_H

#include "game_actor_motion.h"

/* Shared by the lethal Take and 25E600 before the flip clip is released. */
int gh_actor_motion_arena_md2_flip_sample(const gh_actor_motion *,const uint8_t *);
int gh_actor_motion_arena_md2_standing_death(const gh_actor_motion_bindings *);

int gh_actor_motion_arena_md2_critical(const gh_actor_motion *);

int gh_actor_motion_arena_md2_deflect(const gh_actor_motion_bindings *);

#endif
