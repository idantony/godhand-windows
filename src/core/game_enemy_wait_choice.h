#ifndef GH_GAME_ENEMY_WAIT_CHOICE_H
#define GH_GAME_ENEMY_WAIT_CHOICE_H
#include "game_enemy_hit_reaction.h"
#include "game_init.h"

#include "game_enemy_recovery_rows.h"

/* The frame generator is distinct from the gameplay MT. A forced row
 * still consumes the draw made before the variant/hand check. */
static inline uint32_t gh_enemy_wait_target(const void *elf, size_t bytes, uint32_t dep, int six_c)
{
  return gh_enemy_switch_target(elf, bytes, six_c ? 0x43aee0 : 0x43ac50, 125, dep - 0x202u,
                                six_c ? 0x23c6a4 : 0x23b9ec);
}

static inline int gh_enemy_wait_layout(uint32_t pc, int six_c, unsigned variant,
                                       uint32_t flags, gh_enemy_wait_plan *out)
{
  if (!out)
    return 0;
  gh_enemy_wait_plan p = {.count = 1, .seq_delta = 4};
  switch (pc) {
  case 0x23ba7c:
  case 0x23c778:
  case 0x23b9ec:
  case 0x23c6a4:
    p = gh_default_wait_plan(six_c);
    p.gate = pc == 0x23ba7c || pc == 0x23c778;
    if (pc == 0x23c6a4 && variant)
      p.override_row = 0x3e4;
    break;
  case 0x23bb2c:
  case 0x23c838:
    p.base = 0x2fac;
    p.count = 2;
    p.last = 0x2fa4;
    break;
  case 0x23bb58:
  case 0x23c864:
    p.base = 0x23e8;
    break;
  case 0x23bb68:
  case 0x23c874:
    p.base = 0x36b8;
    break;
  case 0x23bb78:
  case 0x23c884:
    p.base = 0x36b8;
    p.seq_delta = 8;
    break;
  case 0x23bb88:
  case 0x23c92c:
    /* The alternate calls 1595F0/2CBA48 with a null sequence. */
    if (variant)
      return 0;
    p.base = 0x1a98;
    break;
  case 0x23bbf4:
  case 0x23c998:
    p = gh_reverse_wait_plan();
    if (six_c && variant)
      p.override_row = 0x13f0;
    break;
  case 0x23bc20:
  case 0x23c9e8:
    p.base = 0x24f4;
    break;
  case 0x23bc30:
  case 0x23c9f8:
    p.base = 0xb84;
    p.count = six_c ? 6 : 9;
    if (six_c && variant)
      p.override_row = 0xb8c;
    break;
  case 0x23bd00:
  case 0x23cacc:
    p.base = 0x3bbc;
    p.count = 2;
    break;
  case 0x23bd38:
  case 0x23cb04:
  case 0x23cb98:
    p.base = 0x2084;
    p.count = 4;
    if (pc == 0x23cb04 && variant)
      p.override_row = 0x2084;
    break;
  case 0x23bda0:
  case 0x23cc00:
    p.base = 0x1e4c;
    p.count = 2;
    break;
  case 0x23bdd8:
  case 0x23cc38:
    p.base = 0x1f98;
    p.count = 2;
    break;
  case 0x23be10:
  case 0x23cc70:
    p.base = 0x2fbc;
    p.count = 3;
    break;
  case 0x23be70:
  case 0x23ccd0:
    p.base = 0x17f8;
    break;
  case 0x23be80:
  case 0x23cce0:
    p.base = 0x18e4;
    p.count = 2;
    p.last = 0x18dc;
    break;
  case 0x23beac:
  case 0x23cd0c:
    p.base = 0x3b24;
    p.count = 2;
    p.last = 0x3b1c;
    break;
  case 0x23bed8:
  case 0x23cd38:
    p.base = 0x1890;
    break;
  case 0x23bee8:
  case 0x23cd48:
    p.base = 0x1ea0;
    break;
  case 0x23bef8:
  case 0x23cd58:
    p.base = 0x34fc;
    p.count = 2;
    p.last = 0x34f4;
    break;
  case 0x23bf24:
  case 0x23cd84:
    p.base = 0x34fc;
    p.count = 2;
    p.last = 0x35c0;
    break;
  case 0x23bf50:
  case 0x23cdb0:
    p.base = 0x1a30;
    p.count = 3;
    if (six_c && variant)
      p.override_row = 0x1a38;
    break;
  case 0x23bfb0:
  case 0x23ce38:
    p.base = 0x31c4;
    p.count = 4;
    if (six_c && variant)
      p.override_row = 0x31cc;
    break;
  case 0x23c018:
  case 0x23ced4:
    p.base = 0x33b8;
    p.child_slot = 0x740;
    break;
  case 0x23c044:
  case 0x23cf00:
    if (flags & 0x20000000u)
      p.base = 0x3770;
    else {
      p.child_slot = 0x744;
      p.base = 0x372c;
      if (six_c) {
        p.base = 0x3768;
        p.last = 0x372c;
        p.count = 2;
        p.frame_byte = 1;
      }
    }
    break;
  case 0x23c090:
  case 0x23cf90:
    p.base = 0xf94;
    break;
  case 0x23c0a0:
  case 0x23c0c8:
  case 0x23c0f0:
  case 0x23c118:
  case 0x23c140:
  case 0x23cfa0:
  case 0x23cfb0:
  case 0x23cfc0:
  case 0x23cfd0:
  case 0x23cfe0: {
    static const uint16_t fixed[] = {0x2224, 0x2248, 0x2230, 0x2254, 0x223c};
    const unsigned index = pc < 0x23cfa0 ? (pc - 0x23c0a0) / 40 : (pc - 0x23cfa0) / 16;
    p.base = fixed[index];
    if (!six_c && variant)
      p.seq_delta = 8;
    break;
  }
  case 0x23c168:
  case 0x23cff0:
    p.base = 0x1d70;
    p.count = 2;
    p.last = 0x1d68;
    break;
  case 0x23c194:
  case 0x23d01c:
    p.base = 0x2d38;
    break;
  case 0x23c1a4:
    p.base = (flags & 0x20u) ? 0x24ac : 0xf94;
    break;
  case 0x23c1cc:
  case 0x23c894:
    p.base = 0x2afc;
    p.count = six_c ? 3 : 2;
    if (six_c)
      p.last = 0x2be4;
    break;
  case 0x23c204:
  case 0x23c8f4:
    p.base = 0x2c40;
    p.count = 2;
    break;
  case 0x23c244:
  case 0x23d034:
    p.base = 0x3d54;
    p.count = 2;
    p.child_slot = 0x748;
    break;
  default:
    return 0;
  }
  *out = p;
  return 1;
}

static inline int gh_enemy_wait_plan_for(const void *elf, size_t bytes, uint32_t dep, int six_c,
                                         unsigned variant, uint32_t flags, gh_enemy_wait_plan *out)
{
  return gh_enemy_wait_layout(gh_enemy_wait_target(elf, bytes, dep, six_c), six_c, variant, flags, out);
}

/* Direct pair loads, including a reversed last pair, a low-bit gate
 * and the constant +8 sequence column. Keep children, flag-dependent
 * directories and alternate 6B sequence columns on their own paths.
 * When the caller has already changed state, variant zero describes
 * the full issuing directory, including every forced 6C row. */
static inline int gh_enemy_unarmed_wait_plan(const void *elf, size_t bytes, uint32_t dep, int six_c,
                                             unsigned variant, gh_enemy_wait_plan *plan)
{
  const uint32_t pc = gh_enemy_wait_target(elf, bytes, dep, six_c);
  if (pc == 0x23c044 || pc == 0x23cf00 || pc == 0x23c1a4 || (!six_c && pc >= 0x23c0a0 && pc <= 0x23c140))
    return 0;
  return gh_enemy_wait_layout(pc, six_c, variant, 0, plan) && !plan->child_slot && !plan->frame_byte;
}

static inline unsigned gh_enemy_wait_pick(const gh_enemy_wait_plan *p, uint32_t first, uint32_t second)
{
  if (p->gate && !(first & 1u))
    return 0x2b4;
  if (p->override_row)
    return p->override_row;
  const unsigned i = (p->gate ? second : first) % p->count;
  return gh_enemy_wait_row_at(p, i);
}

/* Check every reachable load before consuming any random state. */
static inline unsigned gh_enemy_wait_extent(const gh_enemy_wait_plan *p)
{
  unsigned end = p->base + 8 * (p->count - 1 - (p->last != 0));
  if (p->last > end)
    end = p->last;
  return end + p->seq_delta + 4;
}
/* Direct recovery voice, 23C5F4 / 23D3E4 -> 2744E0. Keep the reachable
 * offsets and their draw order in one place. The mixer can authenticate
 * the request during the synchronous callback without consuming MT. */
typedef struct {
  const uint8_t *offsets;
  unsigned count;
  int conditional;
} gh_enemy_wait_lines;

static inline gh_enemy_wait_lines gh_enemy_wait_line_set(const void *elf, size_t bytes, uint32_t dep,
                                                         unsigned flags)
{
  static const uint8_t lines[] = {10, 11, 14, 15, 16, 17};
  static const uint8_t reverse[] = {11, 10};
  static const uint8_t two[] = {15, 10};
  static const uint8_t three[] = {15, 11, 14};
  unsigned count;
  switch (gh_enemy_switch_target(elf, bytes, 0x447380, 125, dep - 0x202u, 0x274520)) {
  case 0x274520:
  case 0x2748a8:
    return (gh_enemy_wait_lines){reverse, 2, 0};
  case 0x2745d8:
    return flags & 2u ? (gh_enemy_wait_lines){two, 2, 1} : (gh_enemy_wait_lines){three, 3, 1};
  case 0x274b90:
    count = 2;
    break;
  case 0x274960:
  case 0x2749d0:
  case 0x274a40:
  case 0x274ab0:
  case 0x274b20:
    count = 3;
    break;
  case 0x27455c:
  case 0x2748e4:
    count = 4;
    break;
  case 0x274bd4:
    return (gh_enemy_wait_lines){lines + 1, (flags & 2u) ? 1u : 5u, 0};
  /* 2747F8 divides by five. The sixth target of 4475C0 is unreachable. */
  case 0x274750:
  case 0x2747f0:
    count = 5;
    break;
  case 0x274698:
    count = 6;
    break;
  default:
    return (gh_enemy_wait_lines){0};
  }
  return (gh_enemy_wait_lines){lines, count, 0};
}

static inline uint32_t gh_enemy_wait_cue_002744e0(const void *elf, size_t bytes, uint32_t dep,
                                                  unsigned flags, gh_game_mt *mt, unsigned *out)
{
  if (!out || !mt)
    return 0x2744e0;
  const gh_enemy_wait_lines set = gh_enemy_wait_line_set(elf, bytes, dep, flags);
  if (!set.count)
    return 0x2744e0;
  if (set.count == 1) {
    *out = set.offsets[0];
    return 0;
  }
  uint32_t first;
  if (gh_game_mt_next_0030f348(mt, &first))
    return 0x31cfe0;
  unsigned index = first % set.count;
  if (set.conditional) {
    index = !(first & 1u);
    if (index && set.count == 3) {
      uint32_t second;
      if (gh_game_mt_next_0030f348(mt, &second))
        return 0x31cfe0;
      index += second & 1u;
    }
  }
  *out = set.offsets[index];
  return 0;
}
#endif
