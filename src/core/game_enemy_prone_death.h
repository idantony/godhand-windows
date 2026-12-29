#ifndef GH_GAME_ENEMY_PRONE_DEATH_H
#define GH_GAME_ENEMY_PRONE_DEATH_H
#include "game_enemy_hit_reaction.h"
#include "game_init.h"

typedef struct {
  uint32_t row, required;
  unsigned draw, extra_voice;
} gh_enemy_prone_death;

/* 25EDCC reads the runtime dependency after texture exchange and the
 * previous clip's orientation. Only the default branch calls irand.
 * Validate the family extent before consuming that draw. */
static inline int gh_enemy_prone_death_plan(const void *elf, size_t bytes, uint32_t dependency,
                                            uint16_t previous, gh_enemy_prone_death *out)
{
  if (!out)
    return 0;
  const uint32_t pc = gh_enemy_switch_target(elf, bytes, 0x443ca0, 0x75, dependency - 0x205u, 0x25edf4);
  const uint32_t side = previous & 0x200u ? 8u : 0u;
  gh_enemy_prone_death plan = {0};
  switch (pc) {
  case 0x25edf4:
    plan.row = 0x370 + 2 * side;
    plan.required = 0x390;
    plan.draw = 1;
    break;
  case 0x25ee6c:
  case 0x25ee9c:
  case 0x25ef0c:
    plan.row = 0xb3c + side;
    plan.required = 0xb4c;
    plan.extra_voice = pc == 0x25ee9c;
    break;
  case 0x25ef3c:
    plan.row = 0x326c;
    plan.required = 0x3274;
    break;
  case 0x25ef6c:
    plan.row = 0x3818;
    plan.required = 0x3820;
    break;
  case 0x25ef9c:
  case 0x25efcc:
    plan.row = 0x17b0 + side;
    plan.required = 0x17c0;
    break;
  case 0x25effc:
    plan.row = 0xf64 + side;
    plan.required = 0xf74;
    break;
  case 0x25f02c:
    plan.row = 0x1390 + side;
    plan.required = 0x13a0;
    break;
  default:
    return 0;
  }
  *out = plan;
  return 1;
}

static inline int gh_enemy_prone_death_select(gh_enemy_prone_death *plan, gh_game_mt *rng)
{
  if (!plan)
    return 0;
  if (plan->draw) {
    uint32_t value;
    if (gh_game_mt_next_0030f348(rng, &value))
      return 0;
    if (!(value & 1u))
      plan->row += 8;
    plan->draw = 0;
  }
  return 1;
}
#endif
