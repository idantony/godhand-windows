#ifndef GH_GAME_ENEMY_HIT_REACTION_H
#define GH_GAME_ENEMY_HIT_REACTION_H
#include "../assets/elf_file_span.h"

/* 20B9C0 and 20BB54 share the final action writes. The caller has
 * already handled the collision, HP debit and any recovery draws. Read
 * selector data from the original tables. Never invoke a guest address. */
static inline uint32_t gh_enemy_hit_action(const uint8_t *elf, size_t elf_size, unsigned effect,
                                            const uint8_t *p, int airborne)
{
  if (!p)
    return 0;
  uint32_t target = airborne ? 0x20b9f0 : 0x20bc2c;
  if (effect - 1u < 0x55u) {
    const uint8_t *rows = gh_elf_file_span(elf, elf_size, airborne ? 0x4314c0 : 0x431620, 0x55 * 4);
    if (!rows)
      return 0;
    target = gh_elf_le32(rows + 4 * (effect - 1u));
    /* Reject a corrupt row pointing into the other dispatch. */
    if (target != 0x20ca88 && (target < 0x20bb40) != !!airborne)
      return 0;
  }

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
    if (gh_elf_le16(p + 0x2f4) == 0x701 && (gh_elf_le16(p + 0x3ac) & 4))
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
