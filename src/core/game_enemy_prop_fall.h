#ifndef GH_GAME_ENEMY_PROP_FALL_H
#define GH_GAME_ENEMY_PROP_FALL_H
#include "../assets/elf_file_span.h"
#include "game_init.h"

/* Original255EB0 directories, not model numbers or placed-enemy identities.
 * The PCs retain extra sound/speed/rank work for the caller to implement. */
typedef struct {
  uint32_t first, second, speed_pc, landing_pc, first_pc, second_pc;
} gh_enemy_prop_fall;

static inline int gh_enemy_prop_fall_target(const void *elf, size_t elf_bytes, uint32_t base,
                                            uint32_t index, uint32_t count, uint32_t fallback, uint32_t *pc)
{
  if (index >= count) {
    *pc = fallback;
    return 1;
  }
  const uint8_t *word = gh_elf_file_span(elf, elf_bytes, base + 4u * index, 4);
  if (!word)
    return 0;
  *pc = gh_elf_le32(word);
  return 1;
}

/* Each unsigned index has its own original bound. An out-of-range branch
 * does not access that table, including in a partial ELF fixture. Unknown
 * targets fail without publishing any part of the output. Actor/resource
 * ownership and each special PC's side effects remain caller obligations. */
static inline int gh_enemy_prop_fall_plan(const void *elf, size_t elf_bytes, uint32_t dependency,
                                          gh_enemy_prop_fall *out)
{
  if (!out)
    return 0;
  gh_enemy_prop_fall plan = {0};
  const uint32_t motion_index = dependency - 0x205u;
  const uint32_t behavior_index = dependency - 0x20au;
  if (!gh_enemy_prop_fall_target(elf, elf_bytes, 0x441840u, motion_index, 0x75u, 0x256010u,
                                 &plan.first_pc) ||
      !gh_enemy_prop_fall_target(elf, elf_bytes, 0x441be0u, motion_index, 0x75u, 0x25648cu,
                                 &plan.second_pc) ||
      !gh_enemy_prop_fall_target(elf, elf_bytes, 0x441a20u, behavior_index, 0x70u, 0x256454u,
                                 &plan.speed_pc) ||
      !gh_enemy_prop_fall_target(elf, elf_bytes, 0x441dc0u, behavior_index, 0x70u, 0x256838u,
                                 &plan.landing_pc))
    return 0;

  switch (plan.first_pc) {
  case 0x256010u:
  case 0x25610cu:
    plan.first = 0x628u;
    break;
  case 0x256024u:
    plan.first = 0xf74u;
    break;
  case 0x256038u:
  case 0x25604cu: /* Extra bank1/(s16)(actor424+23) before the first bind. */
  case 0x2560a8u:
    plan.first = 0xb4cu;
    break;
  case 0x2560bcu:
    plan.first = 0x326cu;
    break;
  case 0x2560d0u:
    plan.first = 0x3818u;
    break;
  case 0x2560e4u:
  case 0x2560f8u:
    plan.first = 0x17c0u;
    break;
  case 0x256120u:
    plan.first = 0x2e34u;
    break;
  case 0x256134u:
    plan.first = 0x13a0u;
    break;
  default:
    return 0;
  }
  switch (plan.second_pc) {
  case 0x25648cu:
  case 0x25650cu:
    plan.second = 0x630u;
    break;
  case 0x25649cu:
    plan.second = 0xf7cu;
    break;
  case 0x2564acu:
  case 0x2564bcu:
    plan.second = 0xb54u;
    break;
  case 0x2564ccu:
    plan.second = 0x326cu;
    break;
  case 0x2564dcu:
    plan.second = 0x3818u;
    break;
  case 0x2564ecu:
  case 0x2564fcu:
    plan.second = 0x17c8u;
    break;
  case 0x25651cu:
    plan.second = 0x2ea4u;
    break;
  case 0x25652cu:
    plan.second = 0x13a8u;
    break;
  default:
    return 0;
  }
  switch (plan.speed_pc) {
  case 0x256454u: /* Unmodified second-stage speed. */
  case 0x256428u: /* Multiply by0.8 only when Heat is inactive. */
  case 0x2563ccu: /* Multiply by1.1. */
  case 0x2563e0u: /* Conditional input override, then the Heat/0.8 arm. */
    break;
  default:
    return 0;
  }
  switch (plan.landing_pc) {
  case 0x256838u: /* No rank selection. */
  case 0x256708u: /* Original rank/MT/HP/26F1D8 selection remains due. */
    break;
  default:
    return 0;
  }
  *out = plan;
  return 1;
}
/* 2566E4 dispatch has already selected a landing PC. The default arm
 * neither queries rank nor touches MT. At256748 ranks2..4 draw BEFORE HP
 * and26F1D8; rank5 bypasses the draw. No actor state is written here.
 * Match26F1D8's actual ordered comparison, including NaN/Inf behavior;
 * any caller numeric-policy guard remains outside this original predicate. */
static inline int gh_enemy_prop_landing_phase(uint32_t landing_pc, unsigned rank, int hp, float timer,
                                              gh_game_mt *rng, unsigned *phase)
{
  if (!phase)
    return 0;
  if (landing_pc == 0x256838u) {
    *phase = 2;
    return 1;
  }
  if (landing_pc != 0x256708u)
    return 0;
  unsigned selected = 2;
  if (rank >= 2 && rank <= 5) {
    if (rank < 5) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(rng, &draw))
        return 0;
      if (draw % 3u) {
        *phase = selected;
        return 1;
      }
    }
    if (hp > 0 && !(timer > 0))
      selected = 4;
  }
  *phase = selected;
  return 1;
}

/* The second clip continues through the landing handoff. Sampling
 * and a fresh Take must agree on the same MOT and SEQ pair. */
static inline int gh_enemy_prop_bound_pair(const gh_enemy_prop_fall *plan, int second, const uint8_t *bytes,
                                           size_t size, uint32_t motion, uint32_t sequence)
{
  if (!plan || !bytes)
    return 0;
  const size_t row = second ? plan->second : plan->first;
  return row && row <= size && size - row >= 8 && motion == gh_elf_le32(bytes + row) &&
         sequence == gh_elf_le32(bytes + row + 4);
}

#endif
