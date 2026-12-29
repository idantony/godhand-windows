#ifndef GH_GAME_ENEMY_FRONT_REACTION_H
#define GH_GAME_ENEMY_FRONT_REACTION_H

#include "game_enemy_hit_reaction.h"

/* 24DC10 indexes 43E0B0 by current dependency. Rows are in MT residue
 * order. Fixed pairs never draw. 24DFE8 overrides the selected pair
 * after the draw if the actor still holds a right-hand weapon. */
typedef struct gh_enemy_front_clips {
  uint16_t row[4];
  unsigned count;
  uint32_t callback;
} gh_enemy_front_clips;

static inline gh_enemy_front_clips gh_enemy_front_rows(const void *elf, size_t size, unsigned dep,
                                                       uint32_t route)
{
  switch (gh_enemy_switch_target(elf, size, 0x43e0b0, 0x7f, dep - 0x200u, 0x24dcd8)) {
  case 0x24dc38:
    return (gh_enemy_front_clips){{0x2e0, 0x2e8}, 2, 0};
  case 0x24dc70:
    return (gh_enemy_front_clips){{0x26e0, 0x26e8, 0x2bc8, 0x2bd0}, 4, 0};
  case 0x24dcd8:
    return (gh_enemy_front_clips){{0x784, 0x78c}, 2, 0};
  case 0x24dd10:
    return (gh_enemy_front_clips){{0x1250, 0x1248}, 2, 0};
  case 0x24dd3c:
    return (gh_enemy_front_clips){{0x9d8, 0x9d0}, 2, 0};
  case 0x24dd68:
    return (gh_enemy_front_clips){{0x9d8, 0x9d0}, 2, 0x2cba48};
  case 0x24ddd8:
    return (gh_enemy_front_clips){{0x313c, 0x3134}, 2, 0};
  case 0x24de04:
    if (route & 0x10000000u)
      return (gh_enemy_front_clips){{0x3398, 0x33a0}, 2, 0};
    return (gh_enemy_front_clips){{0x3318}, 1, 0x27db08};
  case 0x24de78:
    if (route & 0x20000000u)
      return (gh_enemy_front_clips){{0x3948, 0x3950}, 2, 0};
    return (gh_enemy_front_clips){{0x3818, 0x3820, 0x3828}, 3, 0x27ea50};
  case 0x24df84:
  case 0x24dfa4:
    return (gh_enemy_front_clips){{0x1690}, 1, 0};
  case 0x24df94:
    return (gh_enemy_front_clips){{0x3a94}, 1, 0};
  case 0x24dfb4:
    return (gh_enemy_front_clips){{0x1d08}, 1, 0};
  case 0x24dfc4:
    return (gh_enemy_front_clips){{0x2e4c}, 1, 0};
  case 0x24dfd4:
    return (gh_enemy_front_clips){{0x2364}, 1, 0};
  default:
    return (gh_enemy_front_clips){0};
  }
}

static inline unsigned gh_enemy_front_row(gh_enemy_front_clips clips, uint32_t draw, int held)
{
  if (!clips.count || clips.count > 4)
    return 0;
  return held ? 0x784u : clips.row[draw % clips.count];
}
#endif
