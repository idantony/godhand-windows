#ifndef GH_GAME_ENEMY_GUARD_MOTION_H
#define GH_GAME_ENEMY_GUARD_MOTION_H

#include "game_enemy_hit_reaction.h"

/* 23AFD8 dispatches the guard and its exit separately. They have
 * different lower bounds and two unrelated exits reuse their opening
 * pair. Keep the entry side effect separate from the motion offset. */
typedef struct gh_enemy_guard_motion {
  unsigned row;
  unsigned callback;
} gh_enemy_guard_motion;

static inline gh_enemy_guard_motion gh_enemy_guard_row(const void *elf, size_t bytes, unsigned dep,
                                                       int exiting)
{
  const unsigned leaf = exiting
                            ? gh_enemy_switch_target(elf, bytes, 0x43a840, 0x7a, dep - 0x205u, 0x23b454)
                            : gh_enemy_switch_target(elf, bytes, 0x43a640, 0x7d, dep - 0x202u, 0x23b074);
  if (exiting) {
    switch (leaf) {
    case 0x23b454:
      return (gh_enemy_guard_motion){0x3a4, 0};
    case 0x23b464:
      return (gh_enemy_guard_motion){0x1b88, 0};
    case 0x23b474:
      return (gh_enemy_guard_motion){0x2bb8, 0};
    case 0x23b484:
      return (gh_enemy_guard_motion){0x36a0, 0};
    case 0x23b494:
      return (gh_enemy_guard_motion){0xb7c, 0};
    case 0x23b4a4:
      return (gh_enemy_guard_motion){0x3c14, 0};
    case 0x23b4b4:
      return (gh_enemy_guard_motion){0x3c24, 0};
    case 0x23b4c4:
      return (gh_enemy_guard_motion){0x1a20, 0};
    case 0x23b4d4:
      return (gh_enemy_guard_motion){0x1a20, 0};
    case 0x23b4e4:
      return (gh_enemy_guard_motion){0x326c, 0};
    case 0x23b4f4:
      return (gh_enemy_guard_motion){0x3724, 0};
    case 0x23b504:
      return (gh_enemy_guard_motion){0x1e3c, 0};
    case 0x23b514:
      return (gh_enemy_guard_motion){0x1f88, 0};
    case 0x23b524:
      return (gh_enemy_guard_motion){0x17e8, 0};
    case 0x23b534:
      return (gh_enemy_guard_motion){0x3b0c, 0};
    case 0x23b544:
      return (gh_enemy_guard_motion){0x346c, 0};
    case 0x23b554:
      return (gh_enemy_guard_motion){0x1d58, 0};
    case 0x23b564:
      return (gh_enemy_guard_motion){0x2ed4, 0};
    case 0x23b574:
      return (gh_enemy_guard_motion){0x23b0, 0};
    case 0x23b584:
      return (gh_enemy_guard_motion){0x13c0, 0};
    default:
      return (gh_enemy_guard_motion){0};
    }
  }
  switch (leaf) {
  case 0x23b074:
    return (gh_enemy_guard_motion){0x39c, 0};
  case 0x23b084:
    return (gh_enemy_guard_motion){0x1b80, 0};
  case 0x23b094:
    return (gh_enemy_guard_motion){0x7c4, 0};
  case 0x23b0a4:
    return (gh_enemy_guard_motion){0x2ba8, 0};
  case 0x23b0b4:
    return (gh_enemy_guard_motion){0x3698, 0};
  case 0x23b0c4:
    return (gh_enemy_guard_motion){0xb74, 0};
  case 0x23b0d4:
    return (gh_enemy_guard_motion){0x3c0c, 0};
  case 0x23b0e4:
    return (gh_enemy_guard_motion){0x3c1c, 0x26b1e8};
  case 0x23b0fc:
    return (gh_enemy_guard_motion){0x1e34, 0};
  case 0x23b10c:
    return (gh_enemy_guard_motion){0x1f80, 0};
  case 0x23b11c:
    return (gh_enemy_guard_motion){0x17d8, 0};
  case 0x23b12c:
    return (gh_enemy_guard_motion){0x3afc, 0};
  case 0x23b13c:
    return (gh_enemy_guard_motion){0x345c, 0};
  case 0x23b14c:
    return (gh_enemy_guard_motion){0x1a18, 0x2cba48};
  case 0x23b1a4:
    return (gh_enemy_guard_motion){0x1a18, 0};
  case 0x23b1b4:
    return (gh_enemy_guard_motion){0x326c, 0};
  case 0x23b1c4:
    return (gh_enemy_guard_motion){0x3724, 0};
  case 0x23b1d4:
    return (gh_enemy_guard_motion){0x1d50, 0};
  case 0x23b1e4:
    return (gh_enemy_guard_motion){0x2ecc, 0};
  case 0x23b1f4:
    return (gh_enemy_guard_motion){0x23a8, 0};
  case 0x23b204:
    return (gh_enemy_guard_motion){0x13b8, 0};
  default:
    return (gh_enemy_guard_motion){0};
  }
}
#endif
