#ifndef GH_GAME_ITEM_LOTTERY_H
#define GH_GAME_ITEM_LOTTERY_H
#include "game_init.h"
#include "frame_state.h"
#include <string.h>
#include <fenv.h>

/* Shared part of 2923E8. The caller owns the drop position, a possible
 * suspension at 291010 and the 30FA98 factory. Neither call may reroll. */
typedef enum { GH_DROP_SCENERY = 0, GH_DROP_ENEMY = 1 } gh_drop_source;

/* 292498. Both callers use the same single-precision threshold and
 * consecutive miss counter. A miss may still take the caller's currency
 * path, so its second draw stays with the caller. */
static inline uint32_t gh_drop_pity_00292498(gh_game_init_state *init, unsigned rank, unsigned difficulty,
                                             int *success)
{
  uint32_t misses;
  memcpy(&misses, init->enemies + 0x534, 4);
  if (!rank || rank > 5 || misses > INT32_MAX / 10u || init->random.index > 624)
    return 0x292498;
  static const float scale[] = {0, 1, .9f, .8f, .8f, .65f};
  const unsigned modulus =
      difficulty != 2 && (!difficulty || (uint16_t)init->continue_count >= 4) ? 40 : 50;
  fenv_t saved;
  if (fegetenv(&saved) || fesetround(FE_TOWARDZERO))
    return 0x292498;
  volatile float threshold = (float)(misses * 10u) * scale[rank];
  if (fesetenv(&saved) || threshold >= 2147483648.0f)
    return 0x292498;
  uint32_t draw;
  if (gh_game_mt_next_0030f348(&init->random, &draw))
    return 0x31cfe0;
  *success = (uint32_t)threshold >= draw % modulus;
  misses = *success ? 0 : misses + 1;
  memcpy(init->enemies + 0x534, &misses, 4);
  return 0;
}

static inline uint32_t gh_drop_unit(gh_game_mt *rng, float *unit)
{
  uint32_t draw;
  if (gh_game_mt_next_0030f348(rng, &draw))
    return 0x31d000;
  uint32_t bits = gh_frame_unit_bits_0030f518_word(draw);
  memcpy(unit, &bits, sizeof bits);
  return 0;
}

static inline uint16_t gh_drop_recovery_kind(float probability)
{
  return probability >= .95f ? 0x3d0 : probability >= .85f ? 0x3d1 : probability >= .55f ? 0x3c8 : 0x3c1;
}

/* Return 3DF for a nearby-enemy query. The caller commits this choice
 * before making the query and resolves an empty result at 2927EC. */
static inline uint32_t gh_drop_choice_00292650(gh_game_mt *rng, unsigned rank, uint16_t *kind)
{
  float value;
  uint32_t pc = gh_drop_unit(rng, &value);
  if (pc)
    return pc;
  if (value >= .85f) {
    *kind = value >= .9f ? 0x3df : 0x3e2;
    return 0;
  }
  const int recovery = value < .5f;
  if ((pc = gh_drop_unit(rng, &value)))
    return pc;
  if (!recovery) {
    *kind = value >= .95f ? 0x3de : value >= .75f ? 0x3e1 : 0x3e0;
    return 0;
  }
  uint16_t item = gh_drop_recovery_kind(value);
  if (item == 0x3d0 && rank >= 3) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(rng, &draw))
      return 0x31cfe0;
    if (draw & 1u)
      item = 0x3d1;
  }
  *kind = item;
  return 0;
}

static inline uint32_t gh_drop_alternate(gh_game_mt *rng, uint16_t odd, uint16_t *kind)
{
  uint32_t draw;
  if (gh_game_mt_next_0030f348(rng, &draw))
    return 0x31cfe0;
  *kind = (draw & 1u) ? odd : 0x3c8;
  return 0;
}

/* 292804 uses a3 (source) and the normalized 292048 result separately.
 * Four continues override both ordinary paths except on difficulty 2. */
static inline uint32_t gh_drop_finish_00292804(gh_game_mt *rng, gh_drop_source source, uint32_t original,
                                               uint16_t continues, unsigned difficulty, uint32_t previous,
                                               uint16_t *kind)
{
  float value;
  uint32_t pc = gh_drop_unit(rng, &value);
  if (pc)
    return pc;
  uint16_t item = *kind;
  if (continues >= 4 && difficulty != 2) {
    if (value >= .8f) {
      if ((pc = gh_drop_unit(rng, &value)))
        return pc;
      item = gh_drop_recovery_kind(value);
    }
  } else if (source == GH_DROP_ENEMY) {
    if (value >= .75f)
      item = original == 0x9c1 ? 0x3c3 : 0x3c4;
  } else if (value >= .8f) {
    item = value >= .95f ? 0x3d8 : 0x3d7;
  }
  if (previous == item)
    return gh_drop_alternate(rng, 0x3c1, kind);
  *kind = item;
  return 0;
}
#endif
