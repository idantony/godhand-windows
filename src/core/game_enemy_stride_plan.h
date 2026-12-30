#ifndef GH_GAME_ENEMY_STRIDE_PLAN_H
#define GH_GAME_ENEMY_STRIDE_PLAN_H
#include "../assets/elf_file_span.h"
#include "game_actor_motion.h"
#include <math.h>

typedef enum {
  GH_ENEMY_STRIDE_SERVICE_NONE,
  GH_ENEMY_STRIDE_SERVICE_LINKED_265,
  GH_ENEMY_STRIDE_SERVICE_VOICE
} gh_enemy_stride_service;
typedef struct {
  unsigned motion, sequence;
  gh_enemy_stride_service service;
  unsigned choose_variant, linked_selector, cue_offset;
} gh_enemy_stride_plan;

/* Decode 4352E0 using the live post-exchange dependency. These are directory
 * offsets in the actor resource. Distance is the original actor+618 value.
 * No MT draw, linked-object operation, voice or equipment mutation occurs.
 * LINKED_265: draw one bit only when choose_variant is set; use 0 for the near branch.
 * A nonzero +744 requires the linked actor and 27EA50 before binding.
 * VOICE: call 1595F0(actor), then 2CBA48 bank 1/program(return+cue_offset).
 * Both services precede 213398: a real right hand then overrides the final
 * pair with 454/458. Left-hand equipment alone does not select that branch.
 * The later 2133D8 timer draw is independent of this plan. */
static inline gh_actor_motion_status gh_enemy_stride_plan_002130c8(const void *elf, size_t bytes,
                                                                   unsigned dependency, float distance,
                                                                   gh_enemy_stride_plan *out)
{
  if (!out || !isfinite(distance) || distance < 0)
    return GH_ACTOR_MOTION_ARGUMENT;
  const unsigned index = dependency - 0x202u;
  unsigned target = 0x213198;
  if (index < 125) {
    const uint8_t *table = gh_elf_file_span(elf, bytes, 0x4352e0, 125 * 4);
    if (!table)
      return GH_ACTOR_MOTION_BOUNDS;
    target = gh_elf_le32(table + 4 * index);
  }
  gh_enemy_stride_plan plan = {0};
  switch (target) {
  case 0x213198:
    plan.motion = 0xb0;
    break;
  case 0x2131a8:
    plan.motion = 0x650;
    break;
  case 0x2131b8:
    plan.motion = 0x35d4;
    break;
  case 0x2131c8:
    plan.motion = 0x25dc;
    break;
  case 0x2131d8:
    plan.motion = 0x10b0;
    break;
  case 0x2131e8:
    plan.motion = 0x3c90;
    break;
  case 0x2131f8:
    plan.motion = 0x830;
    break;
  case 0x213208:
    plan.motion = 0x1fb8;
    break;
  case 0x213218:
    plan.motion = 0x1eb4;
    break;
  case 0x213228:
    plan.motion = 0x1568;
    break;
  case 0x213238:
    plan.motion = 0x3a08;
    break;
  case 0x213248:
    plan.motion = 0x3420;
    break;
  case 0x213258:
    plan.motion = 0x18f8;
    break;
  case 0x213268:
    plan.motion = 0x3040;
    break;
  case 0x213278:
    plan.motion = 0x3274;
    break;
  case 0x213288:
    plan.motion = 0x3734;
    plan.service = GH_ENEMY_STRIDE_SERVICE_LINKED_265;
    plan.choose_variant = distance > 64.0f;
    plan.linked_selector = 4;
    break;
  case 0x213300:
    plan.motion = 0x3d34;
    break;
  case 0x213310:
    plan.motion = 0xd00;
    break;
  case 0x213320:
    plan.motion = 0x1bc8;
    plan.service = GH_ENEMY_STRIDE_SERVICE_VOICE;
    plan.cue_offset = 10;
    break;
  case 0x213374:
    plan.motion = 0x2d48;
    break;
  case 0x213384:
    plan.motion = 0x227c;
    break;
  default:
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  plan.sequence = plan.motion + 4;
  *out = plan;
  return GH_ACTOR_MOTION_OK;
}

/* Apply an already selected bit. The caller draws once and retains its
 * choice across pauses. A fresh decoded plan is the input on every retry. */
static inline gh_actor_motion_status gh_enemy_stride_plan_select_002130c8(const gh_enemy_stride_plan *base,
                                                                          unsigned variant,
                                                                          gh_enemy_stride_plan *out)
{
  if (!base || !out || variant > 1)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_enemy_stride_plan plan = *base;
  if (plan.service == GH_ENEMY_STRIDE_SERVICE_LINKED_265) {
    if (plan.motion != 0x3734 || plan.sequence != 0x3738 || plan.linked_selector != 4 ||
        plan.choose_variant > 1 || (!plan.choose_variant && variant))
      return GH_ACTOR_MOTION_ARGUMENT;
    plan.sequence += 4 * variant;
    plan.linked_selector += variant;
  } else if (variant)
    return GH_ACTOR_MOTION_ARGUMENT;
  *out = plan;
  return GH_ACTOR_MOTION_OK;
}
/* 2130F4..213144: the caller ORs this mask into actor+16D0.
 * These dependency arms deliberately leave bit 0x400 unchanged. */
static inline unsigned gh_enemy_stride_marks(unsigned dep)
{
  return dep == 0x226 || dep - 0x20fu < 3u || dep - 0x270u < 5u ? 0u : 0x400u;
}

/* 21345C skips the near check on SEQ20. The caller applies that test.
 * 4354E0 defaults to the rank-zero arm outside heat 1..5. EM65 starts
 * with f21 = 1. Every other actor starts with 16. EM64's final 213574 load
 * replaces all earlier choices with 64, including its facing-dependent 9.
 * The caller compares distance strictly below the returned squared limit. */
static inline float gh_enemy_stride_limit(unsigned dep, unsigned rank, unsigned heat)
{
  if (dep == 0x264)
    return 64.0f;
  if (rank >= 6)
    return 121.0f;
  if (rank >= 3)
    return 49.0f;
  const unsigned near_rank = heat == 2 ? 2u : heat >= 3 && heat <= 5 ? 3u : 1u;
  if (rank < near_rank)
    return 2.25f;
  return dep == 0x265 ? 1.0f : 16.0f;
}

/* 213678 reaches this decision only when signed actor+16EC is positive.
 * 213690 tests 64 < distance. Equality retains 6. */
static inline unsigned gh_enemy_stride_escape(unsigned dep, float distance)
{
  return dep - 0x250u < 2u && distance > 64.0f ? 0xbu : 6u;
}

#endif
