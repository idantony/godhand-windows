#ifndef GH_GAME_ENEMY_STUN_CHOICE_H
#define GH_GAME_ENEMY_STUN_CHOICE_H
#include "game_enemy_hit_reaction.h"

typedef struct {
  uint16_t row;
  unsigned companion;
} gh_enemy_stun_choice;

/* The actual +564 dependency may have changed since factory registration.
 * 2581D0 and 258840 index different tables. Each straight-line group has
 * one 16-byte block per pair of motion/sequence loads. No guest execution. */
static inline int gh_enemy_stun_choice_002581d0(const void *elf, size_t bytes, uint32_t dependency,
                                                unsigned phase, gh_enemy_stun_choice *out)
{
  if (!out || (phase != 0 && phase != 8))
    return 0;
  const uint32_t pc =
      phase ? gh_enemy_switch_target(elf, bytes, 0x442860, 125, dependency - 0x202u, 0x25886c)
            : gh_enemy_switch_target(elf, bytes, 0x442670, 122, dependency - 0x205u, 0x2581fc);
  static const uint16_t enter[] = {0x5f0, 0x2908, 0xadc, 0x1770, 0x1770, 0xf1c, 0x5f0, 0x1348, 0x38a8};
  static const uint16_t rise[] = {0x98,   0x648,  0x35cc, 0x25ac, 0x10a8, 0x3c88, 0x24ec, 0x828,
                                  0x1fb0, 0x1eac, 0x1560, 0x3a00, 0x3418, 0x18f0, 0x3038, 0x326c};
  static const uint16_t tail[] = {0xcf8, 0x244c, 0x1bc0, 0x2d38, 0x2274};
  gh_enemy_stun_choice result = {0};
  if ((pc & 15u) != 12u)
    return 0;
  if (!phase && pc >= 0x2581fc && pc <= 0x25827c)
    result.row = enter[(pc - 0x2581fc) / 16];
  else if (phase && pc >= 0x25886c && pc <= 0x25895c)
    result.row = rise[(pc - 0x25886c) / 16];
  else if (phase && pc == 0x25896c) {
    result.row = 0x3724;
    result.companion = 1;
  } else if (phase && pc >= 0x25899c && pc <= 0x2589dc)
    result.row = tail[(pc - 0x25899c) / 16];
  else
    return 0;
  *out = result;
  return 1;
}
#endif
