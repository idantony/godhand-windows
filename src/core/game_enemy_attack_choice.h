#ifndef GH_GAME_ENEMY_ATTACK_CHOICE_H
#define GH_GAME_ENEMY_ATTACK_CHOICE_H

#include "game_enemy_hit_reaction.h"

/* The first table selects the facing gate. 214/215 also reach 2638B4
 * but use a different gate and a separate team timer before the peer test. */
typedef struct {
  unsigned dependency;
  int second_draw, far_step;
} gh_enemy_attack_2638b4;

static inline int gh_enemy_attack_family_002638b4(const void *elf, size_t size, unsigned dep,
                                                  gh_enemy_attack_2638b4 *plan)
{
  if (gh_enemy_switch_target(elf, size, 0x444330, 0x77, dep - 0x208u, 0x263584) != 0x263584 ||
      gh_enemy_switch_target(elf, size, 0x444770, 0x7f, dep - 0x200u, 0x265ab0) != 0x2638b4)
    return 0;
  const unsigned near_choice = gh_enemy_switch_target(elf, size, 0x4449b0, 0x47, dep - 0x204u, 0x263ec8);
  const unsigned far_choice = gh_enemy_switch_target(elf, size, 0x444bd0, 0x7a, dep - 0x205u, 0x268034);
  if ((near_choice != 0x263eb4 && near_choice != 0x263ec8) ||
      (far_choice != 0x266450 && far_choice != 0x268034))
    return 0;
  if (plan)
    *plan = (gh_enemy_attack_2638b4){dep, near_choice == 0x263eb4, far_choice == 0x266450};
  return 1;
}

typedef struct {
  uint32_t action, delay;
} gh_enemy_attack_result;

/* 263C64 follows the shared peer query. 268018 and 267C9C store a
 * delay directly. Only a near attack takes 267C4C's 26EE40 call. */
static inline uint32_t gh_enemy_attack_after_peer_00263c64(const gh_enemy_attack_2638b4 *plan,
                                                           unsigned heat, float distance, float height,
                                                           float heading, uint32_t route, unsigned delay,
                                                           gh_game_mt *random, gh_enemy_attack_result *out)
{
  if (!heat || heat > 5)
    return 0x1fa010;
  *out = (gh_enemy_attack_result){0};
  const unsigned dep = plan->dependency;
  uint32_t draw;
  if (heat > 1 && (dep == 0x22b || dep == 0x23a || dep == 0x24a || dep == 0x228)) {
    if (!isfinite(heading))
      return 0x263cf4;
    const float limit = heat == 2 ? 0.785398185f : heat < 5 ? 1.04719758f : 1.57079637f;
    if (heading < limit) {
      int allowed = 1;
      if (dep == 0x228) {
        allowed = 0;
        if (!delay) {
          if (gh_game_mt_next_0030f348(random, &draw))
            return 0x31cfe0;
          allowed = draw & 1u;
          if (!allowed)
            out->delay = delay = 30;
        }
      }
      if (allowed && (dep == 0x24a ? distance > 16 && distance < 25 : distance > 9 && distance < 16)) {
        *out = (gh_enemy_attack_result){0x17, 300};
        return 0;
      }
    }
  }
  if (distance < (heat < 2 ? 4.0f : 6.25f)) {
    if (gh_game_mt_next_0030f348(random, &draw))
      return 0x31cfe0;
    out->action = 0x15;
    if (!(draw & 7u) && height <= 0.1f)
      out->action = 0x4b;
    else if (plan->second_draw) {
      if (gh_game_mt_next_0030f348(random, &draw))
        return 0x31cfe0;
      if (draw & 1u)
        out->action = 0x16;
    }
  } else if (!delay && plan->far_step && distance > 12.25f) {
    *out = (gh_enemy_attack_result){(route & 8u) ? 0x10u : 0x0fu, 300};
  }
  return 0;
}

/* 2725B4 reads the current dependency, including exchanges. Only
 * 2725E0 scans for a weapon. A bad table must not look like a miss. */
static inline unsigned gh_enemy_pickup_target(const void *elf, size_t bytes, unsigned dep)
{
  return gh_enemy_switch_target(elf, bytes, 0x4463a0, 0x4c, dep - 0x200u, 0x272670);
}

#endif
