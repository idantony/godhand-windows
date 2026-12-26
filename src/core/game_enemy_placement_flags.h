#ifndef GH_GAME_ENEMY_PLACEMENT_FLAGS_H
#define GH_GAME_ENEMY_PLACEMENT_FLAGS_H
#include <stdint.h>

/* 2736F8 clears both placement bits in the actor and saved EMS row.
 * The original request can still hold both bits. Permit the two exact
 * values only for consumers that run on either side of the clear. */
static inline uint32_t gh_enemy_cleared_placement_flags(uint32_t original)
{
  return original & UINT32_C(0xefff7fff);
}

static inline int gh_enemy_placement_flags_match(uint32_t original, uint32_t live)
{
  return live == original || live == gh_enemy_cleared_placement_flags(original);
}
#endif
