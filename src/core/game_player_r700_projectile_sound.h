#ifndef GH_GAME_PLAYER_R700_PROJECTILE_SOUND_H
#define GH_GAME_PLAYER_R700_PROJECTILE_SOUND_H
#include "game_actor_motion.h"
int gh_player_held_hit_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
int gh_player_blade_followup_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
int gh_player_r700_projectile_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif
