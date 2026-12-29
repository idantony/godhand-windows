#ifndef GH_GAME_PLAYER_PICKUP_H
#define GH_GAME_PLAYER_PICKUP_H

#include "game_player_targets.h"

/* 12A610 player target query. The independent 2DDAB0 ground
 * search compares a narrower set of object types. */
typedef enum { GH_PICKUP_UNKNOWN, GH_PICKUP_SKIP, GH_PICKUP_TEST } gh_pickup_branch;
gh_pickup_branch gh_player_pickup_kind_0012a610(const gh_player_target_bindings *, unsigned kind);

#endif
