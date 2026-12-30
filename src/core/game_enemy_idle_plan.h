#ifndef GH_GAME_ENEMY_IDLE_PLAN_H
#define GH_GAME_ENEMY_IDLE_PLAN_H
#include "../assets/elf_file_span.h"
#include "game_actor_motion.h"

typedef enum {
  GH_ENEMY_IDLE_SERVICE_NONE,
  GH_ENEMY_IDLE_SERVICE_279,
  GH_ENEMY_IDLE_SERVICE_265_IDLE,
  GH_ENEMY_IDLE_SERVICE_265_TURN
} gh_enemy_idle_service;

typedef struct {
  unsigned motion, sequence;
  gh_enemy_idle_service service;
} gh_enemy_idle_plan;

/* Directory offsets, not resolved resource addresses. No effects or MT draws.
 * 279 is conditional on the live dependency at the shared 278/279 leaf.
 * 265 idle returns the bit-one pair; the zero-draw pair is eight bytes later.
 * 211DAC selects its alternate directory from the live route bit00100000.
 * Leaf services precede the caller's right-hand override. */
static inline gh_actor_motion_status gh_enemy_idle_plan_00211c08(const void *elf, size_t bytes,
                                                                 unsigned dependency, int turning,
                                                                 int negative, uint32_t route,
                                                                 gh_enemy_idle_plan *out)
{
  if (!out || (turning != 0 && turning != 1) || (negative != 0 && negative != 1))
    return GH_ACTOR_MOTION_ARGUMENT;
  const unsigned index = dependency - 0x202u;
  unsigned target = turning ? 0x21224c : 0x211cbc;
  if (index < 125) {
    const unsigned base = turning ? (negative ? 0x434e70 : 0x435070) : 0x434c70;
    const uint8_t *table = gh_elf_file_span(elf, bytes, base, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  gh_enemy_idle_plan plan = {0};
  switch (target) {
  case 0x211cbc:
    plan.motion = 0x98;
    break;
  case 0x211ccc:
    plan.motion = 0x648;
    break;
  case 0x211cdc:
    plan.motion = 0x35cc;
    break;
  case 0x211cec:
    plan.motion = 0x25ac;
    break;
  case 0x211cfc:
    plan.motion = 0x10a8;
    break;
  case 0x211d0c:
    plan.motion = 0x3c88;
    break;
  case 0x211d1c:
    plan.motion = 0x24ec;
    break;
  case 0x211d2c:
    plan.motion = 0x828;
    break;
  case 0x211d3c:
    plan.motion = 0x1fb0;
    plan.service = GH_ENEMY_IDLE_SERVICE_279;
    break;
  case 0x211d6c:
    plan.motion = 0x1eac;
    break;
  case 0x211d7c:
    plan.motion = 0x1560;
    break;
  case 0x211d8c:
    plan.motion = 0x3a00;
    break;
  case 0x211d9c:
    plan.motion = 0x3418;
    break;
  case 0x211dac:
    plan.motion = (route & 0x00100000u) ? 0x350c : 0x3418;
    break;
  case 0x211de4:
    plan.motion = 0x18f0;
    break;
  case 0x211df4:
    plan.motion = 0x3038;
    break;
  case 0x211e04:
    plan.motion = 0x326c;
    break;
  case 0x211e14:
    plan.motion = 0x3724;
    plan.service = GH_ENEMY_IDLE_SERVICE_265_IDLE;
    break;
  case 0x211e80:
  case 0x21233c:
  case 0x2124c4:
    plan.motion = 0x3d34;
    break;
  case 0x211e90:
    plan.motion = 0xcf8;
    break;
  case 0x211ea0:
    plan.motion = 0x244c;
    break;
  case 0x211eb0:
    plan.motion = 0x1bc0;
    break;
  case 0x211ec0:
    plan.motion = 0x2d38;
    break;
  case 0x211ed0:
    plan.motion = 0x2274;
    break;
  case 0x21224c:
  case 0x2123a4:
    plan.motion = 0xb0;
    break;
  case 0x21225c:
  case 0x2123b4:
    plan.motion = 0x650;
    break;
  case 0x21226c:
  case 0x2123c4:
    plan.motion = 0x35d4;
    break;
  case 0x21227c:
  case 0x2123d4:
    plan.motion = 0x25dc;
    break;
  case 0x21228c:
  case 0x2123e4:
    plan.motion = 0x10b0;
    break;
  case 0x21229c:
  case 0x2123f4:
    plan.motion = 0x3c90;
    break;
  case 0x2122ac:
  case 0x212404:
    plan.motion = 0x830;
    break;
  case 0x2122bc:
  case 0x212414:
    plan.motion = 0x1fb8;
    break;
  case 0x2122cc:
  case 0x212424:
    plan.motion = 0x1eb4;
    break;
  case 0x2122dc:
  case 0x212434:
    plan.motion = 0x1568;
    break;
  case 0x2122ec:
  case 0x212444:
    plan.motion = 0x3a08;
    break;
  case 0x2122fc:
  case 0x212454:
    plan.motion = 0x3420;
    break;
  case 0x21230c:
  case 0x212464:
    plan.motion = 0x18f8;
    break;
  case 0x21231c:
  case 0x212474:
    plan.motion = 0x3040;
    break;
  case 0x21232c:
  case 0x212484:
    plan.motion = 0x3274;
    break;
  case 0x21234c:
    plan.motion = 0xd18;
    break;
  case 0x21235c:
  case 0x2124e4:
    plan.motion = 0x1bc8;
    break;
  case 0x21236c:
  case 0x2124f4:
    plan.motion = 0x2d48;
    break;
  case 0x212494:
    plan.motion = 0x3734;
    plan.service = GH_ENEMY_IDLE_SERVICE_265_TURN;
    break;
  case 0x2124d4:
    plan.motion = 0xd20;
    break;
  case 0x212504:
    plan.motion = 0x227c;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  plan.sequence = plan.motion + 4;
  *out = plan;
  return GH_ACTOR_MOTION_OK;
}
#endif
