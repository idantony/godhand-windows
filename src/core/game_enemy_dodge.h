#ifndef GH_GAME_ENEMY_DODGE_H
#define GH_GAME_ENEMY_DODGE_H

#include "frame_state.h"
#include "game_enemy_hit_reaction.h"
#include <math.h>
#include <string.h>

/* 20D610, 20D64C and 20D9A8 all clamp the original signed HP snapshot.
 * 20D8E8, 20D940 and 20D98C change the action without this refund. */
static inline void gh_enemy_refund_counter_hp(uint8_t *actor)
{
  const int32_t saved = (int32_t)gh_elf_le32(actor + 0x17ac);
  const int16_t limit = (int16_t)gh_elf_le16(actor + 0x548);
  const uint16_t hp = (uint16_t)(saved < limit ? saved : limit);
  memcpy(actor + 0x54a, &hp, sizeof(hp));
}

static inline void gh_enemy_counter_mode(uint8_t *actor, unsigned mode, int cooldown)
{
  gh_enemy_refund_counter_hp(actor);
  if (cooldown) {
    const float delay = 2.0f;
    memcpy(actor + 0x54c, &delay, sizeof(delay));
  }
  memset(actor + 0x17c4, 0xff, 4);
  memset(actor + 0x17c8, 0, 2);
  actor[0x2f5] = (uint8_t)mode;
  actor[0x2f4] = actor[0x2f6] = actor[0x2f7] = 0;
}

static inline float gh_enemy_dodge_float(const uint8_t *p)
{
  float v;
  memcpy(&v, p, sizeof(v));
  return v;
}

/* 20D548. Decide with a local stream. Only successful probes commit the
 * random draws, including the draws of a declined response. */
static inline uint32_t gh_enemy_dodge_roll(unsigned selector, unsigned counter, unsigned effect,
                                           unsigned rank, uint32_t status, gh_game_mt *stream, int *retreat,
                                           int *refund)
{
  uint32_t draw;
  *retreat = *refund = 0;
  if (selector != 3 && rank < 2)
    return 0;
  if (selector == 3) {
    /* D8C4 sets s1 before the floating-point comparison. A later failed
     * integer roll does not clear it. D920 does the same for Give 2D. */
    if (status & 0x04000000u) {
      if (gh_game_mt_next_0030f348(stream, &draw))
        return 0x31d000;
      if (gh_frame_unit_bits_0030f518_word(draw) < 0x3e19999au) {
        *retreat = 1;
        return 0;
      }
      *refund = 1;
    }
    if (gh_game_mt_next_0030f348(stream, &draw))
      return 0x31cfe0;
    *refund |= (draw & 3u) == 0;
    if (effect == 0x2d) {
      if (gh_game_mt_next_0030f348(stream, &draw))
        return 0x31d000;
      *retreat = gh_frame_unit_bits_0030f518_word(draw) < 0x3e800000u;
      *refund = !*retreat;
      if (*retreat)
        return 0;
    }
    if (status & 0x40000u) {
      if (gh_game_mt_next_0030f348(stream, &draw))
        return 0x31d000;
      *retreat = gh_frame_unit_bits_0030f518_word(draw) < 0x3dcccccdu;
      *refund = !*retreat;
    }
    return 0;
  }

  if (selector == 1 || selector == 2) {
    if (gh_game_mt_next_0030f348(stream, &draw))
      return 0x31cfe0;
    *refund = (draw & 3u) == 0;
    if (effect != 0x2d)
      return 0;
    if (gh_game_mt_next_0030f348(stream, &draw))
      return 0x31d000;
    if (gh_frame_unit_bits_0030f518_word(draw) < 0x3e4ccccdu && counter - 1u < 3u) {
      *retreat = *refund = 1;
    } else if (selector == 2) {
      *refund = 1;
    } else {
      if (gh_game_mt_next_0030f348(stream, &draw))
        return 0x31cfe0;
      *refund |= (draw & 3u) == 0;
    }
    return 0;
  }

  if (counter >= 2) {
    /* D5A8 retries once at D5D0 only when the first 2D draw misses. */
    const unsigned count = effect == 0x2d ? 2 : 1;
    for (unsigned i = 0; i < count; i++) {
      if (gh_game_mt_next_0030f348(stream, &draw))
        return 0x31d000;
      if (gh_frame_unit_bits_0030f518_word(draw) < 0x3e4ccccdu) {
        *retreat = *refund = 1;
        break;
      }
    }
  }
  return 0;
}

/* 20D398 takes a published body effect. Callers own the actor through
 * +17CF, PL00 through +5FF and the GameInit random stream. */
static inline uint32_t gh_enemy_dodge_0020d398(const void *elf, size_t size, uint8_t *p,
                                               const uint8_t *player, unsigned heat, unsigned effect,
                                               unsigned rank, gh_game_mt *mt, int *selected)
{
  if (!p || !player || !mt || !selected)
    return 0x20d398;
  *selected = 0;
  const float block = gh_enemy_dodge_float(p + 0x1740);
  if (!isfinite(block))
    return 0x20d398;
  if (block > 0 || gh_elf_le32(player + 0x5fc))
    return 0;
  const uint32_t status = gh_elf_le32(p + 0x16d4);
  const unsigned flags = gh_elf_le16(p + 0x3ac);
  const uint32_t dep = gh_elf_le32(p + 0x564);
  if (!(status & 0x40000u)) {
    if ((dep == 0x256 || dep == 0x27e) && gh_elf_le16(p + 0x2f4) == 0x7000)
      return 0;
    const float face = gh_enemy_dodge_float(p + 0x760);
    if (!isfinite(face))
      return 0x20d398;
    if (face > 1.5707964f || (flags & 0x100u))
      return 0;
  }
  const float stun = gh_enemy_dodge_float(p + 0x17cc);
  if (!isfinite(stun))
    return 0x26f1d8;
  if (stun > 0 || (int32_t)gh_elf_le32(p + 0x17ac) <= 0 || (flags & 0x2cu) ||
      (gh_elf_le32(p + 0x16d0) & 0x800000u))
    return 0;
  const unsigned selector = p[0x17ba];
  const uint32_t gate = gh_enemy_switch_target(elf, size, 0x4322c0, 0x55, effect - 1u, 0x20d3ec);
  if (gate == 0x20d3ec || (gate == 0x20d4f4 && selector < 2) || (gate == 0x20d50c && selector != 3))
    return 0;
  if (gate != 0x20d4f4 && gate != 0x20d50c && gate != 0x20d51c)
    return 0x20d4c4;
  if (heat && !(status & 0x04000000u))
    return 0;

  int retreat, refund;
  gh_game_mt pending = *mt;
  const uint32_t pc =
      gh_enemy_dodge_roll(selector, p[0x17b9], effect, rank, status, &pending, &retreat, &refund);
  if (pc)
    return pc;
  *mt = pending;
  if (retreat && !refund) {
    p[0x2f4] = p[0x2f6] = p[0x2f7] = 0;
    p[0x2f5] = 0xa;
  } else if (refund) {
    const int transformed = retreat && dep - 0x220u < 3u;
    gh_enemy_counter_mode(p, retreat ? (transformed ? 0x12 : 0xa) : 0x70, !retreat);
    p[0x2f7] = retreat ? transformed : gate == 0x20d50c;
  }
  *selected = retreat || refund;
  return 0;
}
#endif
