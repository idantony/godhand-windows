#ifndef GH_GAME_ACTOR_MOTION_R700_WAVE_TAKE19_H
#define GH_GAME_ACTOR_MOTION_R700_WAVE_TAKE19_H
#include "game_actor_motion_r701_em26.h"
/* The registered EM76/MD2 (226) and MD3 (20F) factories keep their
 * own occurrence and part count when a navigation/attack C1 changes.
 * Both native emNo entries share24F9B8/250270's E3C..E5C recoil family. */
static inline int gh_r700_wave_take19_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_wave_walk_binding(b);
}
/* Existing Take19/03 consumers retain their original public entry point. */
static inline int gh_r700_em26_take19_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_wave_take19_resource(b);
}
#endif
