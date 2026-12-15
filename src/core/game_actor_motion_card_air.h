#ifndef GH_GAME_ACTOR_MOTION_CARD_AIR_H
#define GH_GAME_ACTOR_MOTION_CARD_AIR_H
#include "game_actor_motion.h"

/* 2557F8 uses the registered R101 card carrier's own 5D0 and 5D8.
 * The four opening sounds precede the store of phase one. */
int gh_actor_motion_registered_card_air(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_card_air(const gh_actor_motion *);
#endif
