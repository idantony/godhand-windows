#ifndef GH_GAME_ENEMY_DESTINATION_H
#define GH_GAME_ENEMY_DESTINATION_H
#include "../assets/elf_file_span.h"
#include "game_actor_motion.h"

typedef struct {
  unsigned motion, sequence;
} gh_enemy_walk_pair;

/* 436690 routes modes 0, 2, 4, 6 and 8 through the same dispatcher.
 * Use the live dependency after model exchange. Special destinations
 * with an extra sound or linked-object call stay with their owners.
 * This covers the unarmed walk, before 219360 applies held overrides. */
static inline gh_actor_motion_status gh_enemy_walk_00218d04(const void *elf, size_t bytes,
                                                            unsigned dependency, unsigned variant,
                                                            unsigned mode, gh_enemy_walk_pair *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (mode > 8 || mode % 2 || variant > 1)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const uint8_t *modes = gh_elf_file_span(elf, bytes, 0x436690, 9 * 4);
  if (!modes)
    return GH_ACTOR_MOTION_BOUNDS;
  if (gh_elf_le32(modes + 4 * mode) != 0x218d04)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  uint32_t target = 0x218d30;
  const unsigned index = dependency - 0x202u;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x4366e0, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  unsigned row;
  switch (target) {
  case 0x218d30:
    row = 0xc0;
    break;
  case 0x218d5c:
    row = 0xc0;
    break;
  case 0x218d6c:
    row = 0x660;
    break;
  case 0x218d94:
    row = 0x25ec;
    break;
  case 0x218da4:
    row = variant ? 0x114 : 0x660;
    break;
  case 0x218df0:
    row = 0x35e4;
    break;
  case 0x218e00:
    row = 0x10c0;
    break;
  case 0x218e2c:
    row = 0x3ca0;
    break;
  case 0x218e3c:
    row = 0x1fc8;
    break;
  case 0x218e68:
    row = 0x840;
    break;
  case 0x218e94:
    row = 0x1ec4;
    break;
  case 0x218ec0:
    row = 0x1908;
    break;
  case 0x218eec:
    row = 0x3050;
    break;
  case 0x218efc:
    row = 0x3274;
    break;
  case 0x218f0c:
    row = 0x1578;
    break;
  case 0x218f38:
    row = 0x3a18;
    break;
  case 0x218f48:
    row = 0x3430;
    break;
  case 0x218f74:
    row = 0xd10;
    break;
  case 0x218f84:
    row = 0xd38;
    break;
  case 0x218f94:
    row = 0x2454;
    break;
  case 0x218fa4:
    row = 0x2154;
    break;
  case 0x218fb4:
    row = 0x2d54;
    break;
  case 0x21934c:
    row = 0x228c;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  *out = (gh_enemy_walk_pair){row, row + (target == 0x218d5c ? 8u : 4u)};
  return GH_ACTOR_MOTION_OK;
}
#endif
