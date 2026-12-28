#ifndef GH_GAME_ACTOR_MOTION_MD1_RECOIL_H
#define GH_GAME_ACTOR_MOTION_MD1_RECOIL_H
#include "game_actor_motion.h"
/* 24F638 MD1 recoil after the 233738 Give19 interruption. */
int gh_actor_motion_r103_wake_recoil_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_md1_recoil(const gh_actor_motion *);
int gh_actor_motion_md1_wall_resource(const gh_actor_motion_bindings *);
int gh_actor_motion_bound_md1_wall(const gh_actor_motion *);
/* 21A538's real unarmed motion/sequence pairs. The returned count
 * describes the expected interval table. A zero return rejects the pair. */
unsigned gh_arena_md1_attack_intervals(const gh_actor_motion_bindings *,size_t,size_t);
#endif
