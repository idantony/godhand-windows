#ifndef GH_GAME_ENEMY_ENTRY_RETAINED_H
#define GH_GAME_ENEMY_ENTRY_RETAINED_H
#include "game_enemy_entry.h"

/* Existing references only, after 25F1F0 unlinks the actor and
 * the common final body update consumes the original mark. */
int gh_enemy_entry_model_has_released_body(const gh_actor_model *);
#endif
