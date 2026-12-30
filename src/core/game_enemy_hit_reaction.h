#ifndef GH_GAME_ENEMY_HIT_REACTION_H
#define GH_GAME_ENEMY_HIT_REACTION_H
#include "../assets/elf_file_span.h"
#include "game_init.h"
#include <math.h>
#include <string.h>

static inline float gh_enemy_hit_float(const uint8_t *p)
{
  uint32_t bits = gh_elf_le32(p);
  float value;
  memcpy(&value, &bits, sizeof(value));
  return value;
}

/* Original CAC8 reads17BC; selector1 consumes its first draw before any
 * Heat, player-power, stagger or Give-kind gate. This function only chooses:
 * CCC8 writes00004600 and returns1, without refunding HP or cooldown.
 * The caller owns the supplied MT (including draws on rejected paths). */
static inline int gh_enemy_hit_roll_0020cac8(const void *elf, size_t elf_bytes, const uint8_t *actor,
                                             unsigned effect, unsigned rank, unsigned force, int heat,
                                             int player_power, gh_game_mt *mt, unsigned *mode,
                                             uint32_t *frontier)
{
  if (mode)
    *mode = 0;
  if (frontier)
    *frontier = 0x20cac8;
  if (!actor || !mt || !mode || !frontier)
    return 0;
  *frontier = 0;
  const unsigned selector = actor[0x17bc];
  if (selector != 1 && selector != 2)
    return 1;
  uint32_t draw;
  if (selector == 1) {
    if (gh_game_mt_next_0030f348(mt, &draw)) {
      *frontier = 0x31cfe0;
      return 0;
    }
    if (draw & 1u)
      return 1;
  }
  if (heat || player_power)
    return 1;
  const float stagger = gh_enemy_hit_float(actor + 0x17cc);
  if (!isfinite(stagger)) {
    *frontier = 0x26f1d8;
    return 0;
  }
  if (stagger > 0)
    return 1;
  const unsigned flags = gh_elf_le16(actor + 0x3ac);
  if ((flags & 0x100u) || (int32_t)gh_elf_le32(actor + 0x17ac) <= 0)
    return 1;
  const float face = gh_enemy_hit_float(actor + 0x760);
  if (!isfinite(face)) {
    *frontier = 0x20cac8;
    return 0;
  }
  if (face > 2.35619449615478515625f)
    return 1;
  const float rate = gh_enemy_hit_float(actor + 0x5a8);
  if (!isfinite(rate)) {
    *frontier = 0x20cac8;
    return 0;
  }
  if (rate < 1.0f)
    return 1;
  const float block = gh_enemy_hit_float(actor + 0x1740);
  if (!isfinite(block)) {
    *frontier = 0x20cac8;
    return 0;
  }
  if (block > 0 || (flags & 0x2cu))
    return 1;
  if (effect != 0x17 && effect != 0x18 && effect != 0x1b)
    return 1;
  uint32_t target = 0x20cc5c;
  if (rank - 1u < 5u) {
    const uint8_t *table = gh_elf_file_span(elf, elf_bytes, 0x431e90, 5 * sizeof(uint32_t));
    if (!table) {
      *frontier = 0x20cc34;
      return 0;
    }
    target = gh_elf_le32(table + 4 * (rank - 1u));
  }
  unsigned divisor;
  switch (target) {
  case 0x20cc5c:
    divisor = 8;
    break;
  case 0x20cc70:
    divisor = 6;
    break;
  case 0x20cc80:
    divisor = 4;
    break;
  case 0x20cc94:
    divisor = 3;
    break;
  default:
    *frontier = 0x20cc34;
    return 0;
  }
  if (gh_game_mt_next_0030f348(mt, &draw)) {
    *frontier = 0x31cfe0;
    return 0;
  }
  if (draw % divisor == 0 || force == 1)
    *mode = 0x46;
  return 1;
}

/* 28FB88 saturates each debit at zero. A later wall hit keeps the
 * first hit's saved HP and raw power. Subtract in order so the sum
 * of two untrusted amounts cannot wrap. */
static inline int gh_enemy_paid_hit_with_extra(const uint8_t *p, unsigned power, unsigned extra)
{
  const unsigned before = gh_elf_le32(p + 0x17ac);
  const unsigned after = before > power ? before - power : 0u;
  return before && before <= gh_elf_le16(p + 0x548) && power && gh_elf_le32(p + 0x17b4) == power &&
         gh_elf_le16(p + 0x54a) == (after > extra ? after - extra : 0u);
}

static inline int gh_enemy_paid_hit(const uint8_t *p, unsigned power)
{
  return gh_enemy_paid_hit_with_extra(p, power, 0);
}

/* PL00 common Give records. Use the same amounts at the Take,
 * when rechecking a retained landing and after an interrupted launch. */
static inline unsigned gh_enemy_unarmed_base_power(unsigned effect)
{
  switch (effect) {
  case 0x2d:
    return 2;
  case 0x19:
    return 10;
  case 8:
    return 6;
  case 0xf:
    return 25;
  default:
    return 0;
  }
}

static inline int gh_enemy_unarmed_ground_power(unsigned power)
{
  return power == gh_enemy_unarmed_base_power(0x19) || power == gh_enemy_unarmed_base_power(0x2d) ||
         power == gh_enemy_unarmed_base_power(8);
}

static inline int gh_enemy_unarmed_launch_power(unsigned power)
{
  const unsigned hit = gh_enemy_unarmed_base_power(0x19);
  return power == gh_enemy_unarmed_base_power(0xf) || power == hit || power == 2 * hit;
}

/* 20BB40 and 20C288 share 24F638. The outgoing Take proves why
 * the flight began. After C1 binds, its own call proves the motion.
 * The retained amount must still explain the balance. */
static inline int gh_enemy_unarmed_launch_paid(const uint8_t *p)
{
  const unsigned power = gh_elf_le32(p + 0x17b4);
  return gh_enemy_unarmed_launch_power(power) && gh_enemy_paid_hit(p, power);
}

/* Original switch tables contain labels, not callable functions. A missing
 * segment differs from an out-of-range selector taking the default arm. */
static inline uint32_t gh_enemy_switch_target(const void *elf, size_t size, uint32_t table, unsigned count,
                                              unsigned index, uint32_t fallback)
{
  if (index >= count)
    return fallback;
  const uint8_t *rows = gh_elf_file_span(elf, size, table, count * sizeof(uint32_t));
  return rows ? gh_elf_le32(rows + 4 * index) : 0;
}

/* 20D140..20D31C. Both ordinary and retained callers pay the same
 * pressure draws before dispatching a selected counter to 274238.
 * D2C8 stores the low byte before clamping. D30C draws even from behind. */
static inline uint32_t gh_enemy_pressure_0020d140(const void *elf, size_t size, uint8_t *p,
                                                  const uint8_t *player, unsigned heat, unsigned effect,
                                                  unsigned rank, gh_game_mt *mt, unsigned *threshold,
                                                  int *selected)
{
  *threshold = 0;
  *selected = 0;
  if (gh_elf_le32(player + 0x5fc) || gh_enemy_hit_float(p + 0x1740) > 0)
    return 0;
  const unsigned flags = gh_elf_le16(p + 0x3ac);
  if (flags & 0x2cu)
    return 0;
  const uint32_t take = gh_enemy_switch_target(elf, size, 0x432140, 0x55, effect - 1u, 0x20d380);
  if (take == 0x20d380)
    return 0;
  if (take != 0x20d1dc)
    return 0x20d1ac;
  if (p[0x17bb] != 1 || heat || gh_enemy_hit_float(p + 0x17cc) > 0 || (flags & 0x100u) ||
      (int32_t)gh_elf_le32(p + 0x17ac) <= 0)
    return 0;
  unsigned base;
  switch (gh_enemy_switch_target(elf, size, 0x4322a0, 5, rank - 1u, 0x20d25c)) {
  case 0x20d25c:
    base = 5;
    break;
  case 0x20d270:
    base = 4;
    break;
  case 0x20d284:
    base = 3;
    break;
  case 0x20d298:
    base = 2;
    break;
  default:
    return 0x20d250;
  }
  uint32_t draw;
  if (gh_game_mt_next_0030f348(mt, &draw))
    return 0x31cfe0;
  *threshold = base + (draw & 3u) - (p[0x17c1] ? 2u : 0u);
  const uint8_t count = (uint8_t)(p[0x17bf] + 1u);
  p[0x17bf] = count > 100 ? 100 : count;
  if (p[0x17bf] < *threshold)
    return 0;
  const int rear = gh_enemy_hit_float(p + 0x760) > 1.5707964f;
  if (gh_game_mt_next_0030f348(mt, &draw))
    return 0x31cfe0;
  *selected = !rear && !(draw & 3u);
  return 0;
}

/* 20CE04 dispatches by Give effect twice. The exchanged actor's
 * live dependency can bypass the second switch. A zero divisor means
 * no MT draw. Only CF04 and CFF0 apply the second-form override. */
typedef struct {
  unsigned divisor, target, mode, force;
} gh_enemy_counter_roll;

static inline int gh_enemy_counter_roll_0020ce04(const void *elf, size_t size, unsigned effect,
                                                 uint32_t dependency, unsigned selector, unsigned rank,
                                                 gh_enemy_counter_roll *roll)
{
  if (!roll)
    return 0;
  roll->divisor = roll->target = roll->mode = roll->force = 0;
  const uint32_t gate = gh_enemy_switch_target(elf, size, 0x431eb0, 0x55, effect - 1u, 0x20d11c);
  if (gate == 0x20d11c)
    return 1;
  if (gate != 0x20ce34)
    return 0;
  if (dependency - 0x220u < 3u) {
    roll->divisor = 8;
    roll->target = 3;
    roll->mode = 0x12;
    return 1;
  }
  const uint32_t arm = gh_enemy_switch_target(elf, size, 0x432010, 0x4a, effect - 0xcu, 0x20ce78);
  if (arm == 0x20d070)
    return 1;
  if (arm != 0x20ce78 && arm != 0x20cf04 && arm != 0x20cff0)
    return 0;
  roll->force = arm != 0x20ce78;
  if (selector - 1u >= 3u || (selector == 1 && rank < 2)) {
    if (roll->force)
      roll->mode = 0xa;
    return 1;
  }
  roll->mode = 0xa;
  if (arm == 0x20cff0) {
    roll->divisor = selector == 1 ? 8 : 4;
  } else if (arm == 0x20cf04 && selector == 3) {
    roll->divisor = rank >= 2 ? 3 : 8;
    roll->target = rank >= 2 ? 2 : 3;
  } else {
    roll->divisor = selector >= 2 && rank >= 2 ? 16 : 32;
    roll->target = 3;
  }
  return 1;
}

/* 20A3F8, 20A548 and 20A70C look up the published Give kind in
 * independent tables. A zero Heat award skips 20A4CC but still reaches
 * the power switch at 20A538. The multiplier does not depend on rank. */
typedef struct {
  float heat;
  unsigned power_shift;
  uint32_t cooldown;
} gh_enemy_take_terms;

/* Group the common leaves of 430890, 4309F0 and 430BD0 here.
 * Damage processing also runs in isolation before angle/scene bindings
 * are available. The native fixture checks every leaf against the ELF. */
static inline gh_enemy_take_terms gh_enemy_take_terms_0020a3f8(unsigned effect)
{
  gh_enemy_take_terms terms = {0, 1, 0x40400000u};
  if (effect == 7 || effect == 0xe)
    terms.heat = 0.8f;
  else if (effect == 0x2c)
    terms.heat = 0.6f;
  else if (effect == 0x2b)
    terms.heat = 0.4f;
  else if (effect == 2 || effect == 5 || effect == 6)
    terms.heat = 1.5f;
  else if (effect == 8 || effect == 0xa || effect == 0xb ||
           (effect >= 0x10 && effect <= 0x1b && effect != 0x14))
    terms.heat = 2.0f;
  else if ((effect >= 1 && effect <= 0x1d) || effect == 0x27)
    terms.heat = 3.0f;

  if ((effect >= 0x1c && effect <= 0x27) || effect == 0x29 || effect == 0x2a ||
      (effect >= 0x2e && effect <= 0x31) || effect == 0x52 || effect == 0x55)
    terms.power_shift = 0;
  if (effect == 0xd || effect == 0xf || effect == 0x1a || effect == 0x1b)
    terms.cooldown = 0x41200000u;
  else if (effect == 0x1c || effect == 0x1d || effect == 0x27 || (effect >= 0x2e && effect <= 0x30) ||
           effect == 0x52 || effect == 0x55)
    terms.cooldown = 0x41700000u;
  return terms;
}

/* 20A674 schedules the attached voice by the live dependency. */
static inline int gh_enemy_queues_take_voice(unsigned dep)
{
  return (dep >= 0x20a && dep < 0x20f) || dep == 0x218 || (dep >= 0x245 && dep < 0x248) ||
         (dep >= 0x24f && dep < 0x252) || dep == 0x260 || (dep >= 0x278 && dep < 0x27a);
}

static inline uint32_t gh_enemy_live_target(const void *elf, size_t size, unsigned effect)
{
  return gh_enemy_switch_target(elf, size, 0x431780, 0x55, effect - 1u, 0x20bd6c);
}

/* 2508D8. Each face and recovery stage has a separate switch at
 * 43F110 + 200*face + 400*recovery. Index the current dependency, not
 * the placement or the model originally requested. The result identifies
 * a contiguous motion/sequence pair. Special candidates fail closed. */
static inline unsigned gh_enemy_wall_row(const void *elf, size_t bytes, const uint8_t *p, unsigned room,
                                         unsigned recovery)
{
  static const uint32_t fallback[2][2] = {{0x2511fc, 0x2513f4}, {0x251718, 0x251898}};
  const unsigned face = p[0x2f7];
  if (face > 1 || recovery > 1)
    return 0;
  const unsigned table = 0x43f110 + 0x200 * face + 0x400 * recovery;
  const unsigned index = gh_elf_le32(p + 0x564) - 0x202u;
  const unsigned target = gh_enemy_switch_target(elf, bytes, table, 0x7d, index, fallback[recovery][face]);
  switch (target) {
  case 0x2511fc:
  case 0x2513f4:
  case 0x251370:
  case 0x251510:
    /* 801 and 806 use the alternate sequence at +8. */
    if (room == 0x801 || room == 0x806)
      return 0;
    return face ? 0x59c : 0x578;
  case 0x2512a8:
  case 0x25142c:
  case 0x25174c:
  case 0x2518a8:
  case 0x251718:
  case 0x251898:
  case 0x25183c:
  case 0x251990:
    return (face ? 0x59c : 0x578) + 12 * recovery;
  case 0x2512c8:
  case 0x25144c:
  case 0x25176c:
  case 0x2518c8:
    return (face ? 0xa50 : 0xa30) + 8 * recovery;
  case 0x2512b8:
  case 0x25143c:
  case 0x25175c:
  case 0x2518b8:
    return (face ? 0xe94 : 0xe74) + 8 * recovery;
  case 0x2513b8:
  case 0x251558:
  case 0x25185c:
  case 0x2519b0:
    return (face ? 0x12c0 : 0x12a0) + 8 * recovery;
  case 0x251350:
  case 0x2514f0:
  case 0x25181c:
  case 0x251970:
  case 0x251360:
  case 0x251500:
  case 0x25182c:
  case 0x251980:
    return (face ? 0x16f8 : 0x16d8) + 8 * recovery;
  case 0x2512d8:
    return 0x20ac;
  case 0x25177c:
    return (int16_t)gh_elf_le16(p + 0x54a) > 0 ? 0x20b4 : 0x20bc;
  default:
    return 0;
  }
}

/* 24BF40 dispatches by dependency before accessing any scene geometry. */
static inline int gh_enemy_needs_wall_ray(const void *elf, size_t size, unsigned dependency)
{
  switch (gh_enemy_switch_target(elf, size, 0x43d870, 0x77, dependency - 0x208u, 0x24bf6c)) {
  case 0x24c028:
    return 0;
  case 0x24bf6c:
    return 1;
  default:
    return -1;
  }
}

/* 20B798/20B7D0 and the air, lethal and standing fall branches
 * preserve the entire action word when the current 0701 still has SEQ4. */
static inline int gh_enemy_continues_fall(uint32_t prior, unsigned sequence)
{
  return (prior & 0xffffu) == 0x701 && (sequence & 4u);
}

/* 20BD7C and 20BEF0 run after 24BF20 declines the collision. The same
 * exceptional families branch differently for the two sets of hits. */
static inline uint32_t gh_enemy_standing_action(uint32_t target, unsigned effect, unsigned dependency,
                                                uint32_t prior, unsigned sequence, int stunned)
{
  const int strong = stunned || (sequence & 0x100u);
  const int exceptional = dependency == 0x226 || dependency - 0x20fu < 3u || dependency - 0x270u < 5u;
  /* 431824 -> 20C8D8 shares the dependency split. */
  if (target == 0x20c8d8 && effect == 0x2a)
    return exceptional ? 0x301u : 0x101u;
  /* 20C288 calls 26F1D8 before testing SEQ100. The two inputs
   * affect the motion independently of the earlier power calculation.
   * For Give19 both 431950 arms select 20C484, and 431940 selects
   * 20C398 for the three alternate receivers. */
  if (target == 0x20c288 && effect == 0x19) {
    if (dependency == 0x260 || dependency - 0x264u < 2u)
      return strong ? 0x101u : 1u;
    return strong || exceptional ? 0x301u : 0x101u;
  }
  if (target == 0x20bd6c) {
    if (exceptional)
      return 0x04000801u;
    return strong || effect - 2u < 4u ? 0x101u : 1u;
  }
  if (target != 0x20bee0)
    return 0;
  if (dependency == 0x260 || dependency - 0x264u < 2u)
    return 1u;
  if (strong || exceptional) {
    if (gh_enemy_continues_fall(prior, sequence))
      return prior;
    return effect == 0x11 || effect == 0x16 ? 0x01000701u : 0x701u;
  }
  if (effect == 0x15 || effect == 0x16)
    return effect == 0x16 ? 0x01000201u : 0x201u;
  return 0x101u;
}

/* 20B748. A declined recovery can keep the current clip, change it,
 * or fall through to 20B8C0. Only Give08/0A consult the second table. */
typedef enum {
  GH_GROUND_INVALID,
  GH_GROUND_CONTINUE,
  GH_GROUND_RECOIL,
  GH_GROUND_KEEP,
  GH_GROUND_ACTION,
  GH_GROUND_LETHAL
} gh_enemy_ground_result;

static inline gh_enemy_ground_result gh_enemy_ground_action(const void *elf, size_t size, unsigned effect,
                                                            unsigned dependency, unsigned hp,
                                                            uint32_t prior, unsigned sequence,
                                                            uint32_t *action)
{
  uint32_t target = gh_enemy_switch_target(elf, size, 0x4311a0, 0x55, effect - 1u, 0x20b8c0);
  if (target == 0x20b870) {
    target = gh_enemy_switch_target(elf, size, 0x431300, 0x70, dependency - 0x20au, 0x20b8c0);
    if (target == 0x20b89c)
      target = 0x20b778;
    else if (target != 0x20b8c0)
      return GH_GROUND_INVALID;
  }
  switch (target) {
  case 0x20b8c0:
    return GH_GROUND_CONTINUE;
  case 0x20b778:
    if (hp && hp < 0x8000u)
      return GH_GROUND_RECOIL;
    /* fall through */
  case 0x20b78c:
  case 0x20b864:
    *action = 0x1301;
    break;
  case 0x20b798:
  case 0x20b7d0:
    if (gh_enemy_continues_fall(prior, sequence))
      return GH_GROUND_KEEP;
    *action = target == 0x20b798 ? 0x701 : 0x01000701;
    break;
  case 0x20b81c:
  case 0x20b848:
    *action = target == 0x20b81c ? 0xa01 : 0x01000a01;
    break;
  case 0x20b828:
    *action = 0x01001301;
    return GH_GROUND_LETHAL;
  default:
    return GH_GROUND_INVALID;
  }
  return GH_GROUND_ACTION;
}

/* 20B9C0 and 20BB54 share the final action writes. The caller has
 * already handled the collision, HP debit and any recovery draws. Read
 * selector data from the original tables. Never invoke a guest address. */
static inline uint32_t gh_enemy_hit_action(const uint8_t *elf, size_t elf_size, unsigned effect,
                                            const uint8_t *p, int airborne)
{
  if (!p)
    return 0;
  const uint32_t target = gh_enemy_switch_target(elf, elf_size, airborne ? 0x4314c0 : 0x431620, 0x55,
                                                 effect - 1u, airborne ? 0x20b9f0 : 0x20bc2c);
  /* Reject a corrupt row pointing into the other dispatch. */
  if (target != 0x20ca88 && (target < 0x20bb40) != !!airborne)
    return 0;

  unsigned action, variant = 0;
  switch (target) {
  case 0x20bb80:
    return (gh_elf_le16(p + 0x3ac) & 8) ? 0x102u : 2u;
  case 0x20b9f0:
    action = 8;
    variant = 1;
    break;
  case 0x20ba0c:
  case 0x20bbb0:
  case 0x20ba44:
  case 0x20bbe4:
    /* A continuing 0701 with SEQ4 keeps its phase and side. */
    if (gh_enemy_continues_fall(gh_elf_le32(p + 0x2f4), gh_elf_le16(p + 0x3ac)))
      return gh_elf_le32(p + 0x2f4);
    action = 7;
    variant = (target == 0x20ba44 || target == 0x20bbe4);
    break;
  case 0x20ba90:
  case 0x20bc38:
    action = 8;
    break;
  case 0x20ba9c:
  case 0x20bc60:
  case 0x20bab8:
  case 0x20bc44:
    action = 8;
    variant = (target == 0x20ba9c || target == 0x20bc60) ? 3 : 2;
    break;
  case 0x20bad4:
  case 0x20bc2c:
  case 0x20bc7c:
  case 0x20bb24:
  case 0x20bccc:
    action = 3;
    variant = (target == 0x20bb24 || target == 0x20bccc) ? 2 : 0;
    break;
  case 0x20bae0:
  case 0x20bc88:
  case 0x20bb08:
  case 0x20bcb0:
    action = 10;
    variant = (target == 0x20bb08 || target == 0x20bcb0);
    break;
  case 0x20baec:
  case 0x20bc94:
    action = 0x13;
    break;
  case 0x20ca88:
    action = 4;
    break;
  default:
    return 0;
  }
  return 1u | (action << 8) | (variant << 24);
}

static inline int gh_enemy_hit_reaction(const uint8_t *elf, size_t size, unsigned effect, uint8_t *p,
                                        int airborne)
{
  const uint32_t state = gh_enemy_hit_action(elf, size, effect, p, airborne);
  if (!state)
    return 0;
  if (state == 0x1301u)
    p[0x54a] = p[0x54b] = 0;
  for (unsigned i = 0; i < 4; ++i)
    p[0x2f4 + i] = (uint8_t)(state >> (8 * i));
  return 1;
}

static inline int gh_enemy_air_reaction(const uint8_t *elf, size_t size, unsigned effect, uint8_t *p)
{
  return gh_enemy_hit_reaction(elf, size, effect, p, 1);
}

static inline int gh_enemy_depleted_reaction(const uint8_t *elf, size_t size, unsigned effect, uint8_t *p)
{
  return gh_enemy_hit_reaction(elf, size, effect, p, 0);
}
#endif
