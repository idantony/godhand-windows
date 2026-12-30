#ifndef GH_GAME_ENEMY_SIDESTEP_H
#define GH_GAME_ENEMY_SIDESTEP_H

#include "game_enemy_unarmed_motion.h"
#include "game_enemy_home_rows.h"
#include "../assets/elf_file_span.h"

/* Check both words of one 435D60 row together. Selector 2 is sampled
 * exactly once by Move. Validation consumes no random numbers. After
 * 2705D8 replaces the selector the completed call retains its side. */
static inline unsigned gh_bound_sidestep_row(const gh_actor_motion_bindings *b, size_t motion,
                                             size_t sequence, int after_choice)
{
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_unarmed_word(p + 0x564);
  const unsigned variant = after_choice ? 2u : p[0x2f7];
  for (unsigned side = 0; side < 2; ++side) {
    if (variant != 2 && (variant ^ p[0x17c3]) != side)
      continue;
    const unsigned row = gh_enemy_sidestep_row(dep, (int)side, 0);
    if (row + 8 <= b->resource_bytes && motion == gh_unarmed_word(b->resource + row) &&
        sequence == gh_unarmed_word(b->resource + row + 4))
      return row;
  }
  return 0;
}
/* 214C68 loads one of three continuations from 435F60. The unsigned
 * bounds check in 214C70 also sends dependencies below 214 to 214C94. */
typedef enum { GH_STEP_INVALID, GH_STEP_ATTACK, GH_STEP_RETURN, GH_STEP_TIMED } gh_sidestep_exit;

static inline gh_sidestep_exit gh_sidestep_after_root(const void *elf, size_t bytes, uint32_t dependency)
{
  const uint32_t index = dependency - 0x214u;
  if (index >= 0x66u)
    return GH_STEP_ATTACK;
  const uint8_t *target = gh_elf_file_span(elf, bytes, 0x435f60u + index * 4u, 4);
  if (!target)
    return GH_STEP_INVALID;
  switch (gh_elf_le32(target)) {
  case 0x214c94:
    return GH_STEP_ATTACK;
  case 0x214dc0:
    return GH_STEP_RETURN;
  case 0x214d20:
    return GH_STEP_TIMED;
  default:
    return GH_STEP_INVALID;
  }
}

/* 436100 uses a nonzero test at rank one and unsigned SLTIU limits
 * for the four other Heat categories. */
static inline int gh_sidestep_attack_open(unsigned heat, uint32_t counter)
{
  if (heat < 2 || heat > 5)
    return counter == 0;
  return counter < (heat == 2 ? 2u : heat == 5 ? 100u : 3u);
}
#endif
