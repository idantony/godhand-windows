#ifndef GH_GAME_ENEMY_MD2_ATTACKS_H
#define GH_GAME_ENEMY_MD2_ATTACKS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Original 21CD78 short attacks. One selected row controls the hit,
 * interrupted sample, C1 and both columns of the CORE 58 trail. */
typedef struct {
  uint16_t row, frames, intervals;
  uint8_t power, shape, hit_kind, cue;
  uint8_t member[2], frame, flags;
} gh_md2_attack_track;

enum { GH_MD2_ANGLE = 6, GH_MD2_TIMED = 7, GH_MD2_ATTACK_COUNT = 8 };
extern const gh_md2_attack_track gh_md2_attacks[GH_MD2_ATTACK_COUNT];
const gh_md2_attack_track *gh_md2_attack_pair(const uint8_t *resource, size_t size, size_t motion,
                                              size_t sequence);

/* The two far choices that share the same strike consume separate
 * outcomes of one draw. Do not reroll or collapse their probability. */
static inline const gh_md2_attack_track *gh_md2_distance_choice(float distance, uint32_t draw)
{
  static const uint8_t far_choices[4] = {3, 3, 4, 5};
  const unsigned variant = draw & 3u;
  return &gh_md2_attacks[distance < 2.89f ? variant : far_choices[variant]];
}

#ifdef __cplusplus
}
#endif
#endif
