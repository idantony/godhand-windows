#ifndef GH_GAME_ENEMY_HIGH_ATTACK_H
#define GH_GAME_ENEMY_HIGH_ATTACK_H

#include "game_enemy_recovery_rows.h"

/* 437150 -> 21BA1C. The unshielded first choice is followed by
 * three timed strikes. Physical model numbers vary across EM packs. */
static const uint16_t gh_high_attack_rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
enum { GH_HIGH_ATTACK_COUNT = sizeof(gh_high_attack_rows) / sizeof(gh_high_attack_rows[0]) };

/* Match both words of the issued pair. A different caller may narrow
 * the set before matching (e.g. by frame count or attack variant). */
static inline unsigned gh_high_attack_row(const uint8_t *data, size_t bytes, size_t motion, size_t seq)
{
  for (unsigned i = 0; i < GH_HIGH_ATTACK_COUNT; ++i)
    if (gh_attack_pair_at(data, bytes, motion, seq, gh_high_attack_rows[i], 0))
      return gh_high_attack_rows[i];
  return 0;
}
#endif
