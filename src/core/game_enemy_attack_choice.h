#ifndef GH_GAME_ENEMY_ATTACK_CHOICE_H
#define GH_GAME_ENEMY_ATTACK_CHOICE_H

#include "game_enemy_hit_reaction.h"

/* 2725B4 reads the current dependency, including exchanges. Only
 * 2725E0 scans for a weapon. A bad table must not look like a miss. */
static inline unsigned gh_enemy_pickup_target(const void *elf, size_t bytes, unsigned dep)
{
  return gh_enemy_switch_target(elf, bytes, 0x4463a0, 0x4c, dep - 0x200u, 0x272670);
}

#endif
