#ifndef GH_GAME_ENEMY_EVADE_PLAN_H
#define GH_GAME_ENEMY_EVADE_PLAN_H
#include "../assets/elf_file_span.h"
#include "game_actor_motion.h"
#include <math.h>

typedef enum {
  GH_ENEMY_EVADE_DIRECT,
  GH_ENEMY_EVADE_VARIANT,
  GH_ENEMY_EVADE_GUARD,
  GH_ENEMY_EVADE_LINKED
} gh_enemy_evade_service;

typedef struct {
  unsigned motion, sequence;
  float duration, scale;
  gh_enemy_evade_service service;
} gh_enemy_evade_plan;

/* 214E70 reads the post-exchange dependency. Resolve resource directory
 * offsets only. The caller owns the draw, guard setup and 26B1E8, and
 * retains an already issued call across a suspended release. */
static inline gh_actor_motion_status gh_enemy_evade_plan_00214de0(const void *elf, size_t bytes,
                                                                  unsigned dependency, unsigned odd,
                                                                  unsigned hot, gh_enemy_evade_plan *out)
{
  if (!out || odd > 1 || hot > 1)
    return GH_ACTOR_MOTION_ARGUMENT;
  const unsigned index = dependency - 0x205u;
  unsigned target = 0x214eac;
  if (index < 122) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x436120, 122 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  gh_enemy_evade_plan plan = {.scale = 1.0f};
  switch (target) {
  case 0x214eac:
    plan.motion = 0xec;
    plan.duration = 5;
    plan.scale = 0.6f;
    break;
  case 0x214edc:
    plan.motion = 0x2f1c;
    plan.duration = 8;
    break;
  case 0x214ef8:
    plan.motion = 0x35fc;
    plan.duration = 7;
    plan.scale = 0.6f;
    break;
  case 0x214f14:
    plan.motion = 0x10dc;
    plan.duration = 3;
    break;
  case 0x214f30:
    plan.service = GH_ENEMY_EVADE_VARIANT;
    plan.motion = odd ? 0x10dc : 0x10f4;
    plan.duration = 3;
    plan.scale = 1.2f;
    break;
  case 0x214f88:
  case 0x214ff0:
    plan.service = GH_ENEMY_EVADE_GUARD;
    plan.motion = odd ? 0x2b8c : 0x25d4;
    plan.duration = odd ? 1 : 2;
    plan.scale = 1.3f;
    if (odd && (hot || target == 0x214ff0))
      plan.sequence = 0x2b94;
    break;
  case 0x215070:
    plan.motion = 0xd08;
    plan.duration = 6;
    break;
  case 0x21508c:
    plan.motion = 0x22b4;
    break;
  case 0x2150a0:
    plan.motion = 0x86c;
    plan.scale = 1.5f;
    break;
  case 0x2150c0:
    plan.motion = 0x2004;
    plan.duration = 5;
    if (dependency == 0x279)
      plan.service = GH_ENEMY_EVADE_LINKED;
    break;
  case 0x2150f8:
    plan.motion = 0x1ebc;
    plan.duration = 7;
    plan.scale = 1.5f;
    break;
  case 0x215124:
  case 0x215140:
    plan.motion = 0x15a4;
    plan.duration = 4;
    break;
  case 0x21515c:
    plan.motion = 0x194c;
    plan.duration = 7;
    break;
  case 0x215178:
    plan.motion = 0x3078;
    plan.duration = 7;
    break;
  case 0x215194:
    plan.motion = 0x326c;
    break;
  case 0x2151a8:
    plan.motion = 0x3724;
    break;
  case 0x2151bc:
    plan.motion = 0x2d6c;
    plan.duration = 7;
    plan.scale = 1.5f;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (!plan.sequence)
    plan.sequence = plan.motion + 4;
  *out = plan;
  return GH_ACTOR_MOTION_OK;
}

/* 215300 re-reads the dependency when the sampled animation exits.
 * 215B6C can publish its own next action; only the near path calls
 * 2705D8. Keep these outcomes distinct before consuming any random bits. */
typedef enum {
  GH_EVADE_PARITY,
  GH_EVADE_DISTANCE,
  GH_EVADE_ROUTE,
  GH_EVADE_ESCORT,
  GH_EVADE_OBJECT,
  GH_EVADE_RESET,
  GH_EVADE_PAIRED,
  GH_EVADE_SHIELD,
  GH_EVADE_GUARD,
  GH_EVADE_DIRECT_DRAW
} gh_enemy_evade_exit;

static inline gh_actor_motion_status gh_enemy_evade_exit_00215300(const void *elf, size_t bytes,
                                                                  unsigned dependency, float distance,
                                                                  gh_enemy_evade_exit *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  const unsigned index = dependency - 0x200u;
  unsigned target = 0x215780;
  if (index < 127) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x436310, 127 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  switch (target) {
  case 0x215330:
    *out = dependency == 0x228 ? GH_EVADE_DISTANCE : GH_EVADE_PARITY;
    break;
  case 0x215390:
    *out = GH_EVADE_ROUTE;
    break;
  case 0x215460:
    *out = GH_EVADE_ESCORT;
    break;
  case 0x215564:
    *out = GH_EVADE_OBJECT;
    break;
  case 0x215780:
    *out = GH_EVADE_RESET;
    break;
  case 0x215790:
    *out = GH_EVADE_PAIRED;
    break;
  case 0x215800:
    *out = GH_EVADE_SHIELD;
    break;
  case 0x2159f8:
    *out = GH_EVADE_GUARD;
    break;
  case 0x215b6c:
    if (!isfinite(distance))
      return GH_ACTOR_MOTION_BOUNDS;
    *out = distance > 9.0f ? GH_EVADE_DIRECT_DRAW : GH_EVADE_RESET;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  return GH_ACTOR_MOTION_OK;
}
#endif
