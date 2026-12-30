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
/* 218FC4 and 21915C use the same dependency index as 218D04.
 * Runs of four-instruction leaves load adjacent MOT and SEQ words.
 * The linked object at 219248 and the voice calls at 2190F0 / 2192E8
 * must keep their own service order. Neither is a load-only leaf. */
static inline gh_actor_motion_status gh_enemy_destination_pair(const void *elf, size_t bytes,
                                                               unsigned dependency, unsigned mode,
                                                               gh_enemy_walk_pair *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (!(mode & 1u))
    return gh_enemy_walk_00218d04(elf, bytes, dependency, 0, mode, out);
  if (mode > 7)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const int escape = mode == 7;
  const uint8_t *modes = gh_elf_file_span(elf, bytes, 0x436690, 9 * 4);
  if (!modes)
    return GH_ACTOR_MOTION_BOUNDS;
  if (gh_elf_le32(modes + 4 * mode) != (escape ? 0x21915cu : 0x218fc4u))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const unsigned index = dependency - 0x202u;
  unsigned target = escape ? 0x219188 : 0x218ff0;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, escape ? 0x436ae0 : 0x4368e0, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }

  static const uint16_t pursuit[] = {0xb0,   0x650,  0x35d4, 0x25dc, 0x10b0, 0x3c90, 0x830,  0x1fb8,
                                     0x18f8, 0x3040, 0x3274, 0x1eb4, 0x1568, 0x3a08, 0x3420, 0xd00};
  static const uint16_t retreat[] = {0x114, 0x114,  0xc0,   0x35e4, 0x10c0, 0x3ca0,
                                     0x840, 0x1fc8, 0x1ec4, 0x1908, 0x3050, 0x3274};
  static const uint16_t retreat_tail[] = {0x1578, 0x3a18, 0x3430, 0xd10, 0xd38, 0x2454, 0x2154};
  unsigned row;
  if (!escape && target >= 0x218ff0 && target <= 0x2190e0 && !(target & 15u))
    row = pursuit[(target - 0x218ff0) / 16];
  else if (!escape && (target == 0x21913c || target == 0x21914c))
    row = target == 0x21913c ? 0x2d48 : 0x227c;
  else if (escape && target >= 0x219188 && target <= 0x219238 && (target & 15u) == 8)
    row = retreat[(target - 0x219188) / 16];
  else if (escape && target >= 0x219278 && target <= 0x2192d8 && (target & 15u) == 8)
    row = retreat_tail[(target - 0x219278) / 16];
  else if (escape && (target == 0x21933c || target == 0x21934c))
    row = target == 0x21933c ? 0x2d54 : 0x228c;
  else
    return GH_ACTOR_MOTION_UNSUPPORTED;
  *out = (gh_enemy_walk_pair){row, row + 4};
  return GH_ACTOR_MOTION_OK;
}
#endif
