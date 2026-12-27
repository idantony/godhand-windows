#ifndef GH_GAME_SLOT2_RESULT_H
#define GH_GAME_SLOT2_RESULT_H
#include "game_slot2_wager.h"
#include "../assets/elf_file_span.h"
typedef struct {
  const uint8_t *patterns;
} gh_slot2_result_rules;
static inline int gh_slot2_result_rules_table(gh_slot2_result_rules *out, const void *table, size_t n)
{
  if (!out || !table || n != 108)
    return 0;
  const uint8_t *p = table;
  uint64_t h = UINT64_C(0xcbf29ce484222325);
  for (size_t i = 0; i < n; i++)
    h = (h ^ p[i]) * UINT64_C(0x100000001b3);
  if (h != UINT64_C(0x66ce1c7c9ac65e5c))
    return 0;
  out->patterns = p;
  return 1;
}
static inline int gh_slot2_result_rules_from_elf(gh_slot2_result_rules *out, const void *elf, size_t n)
{
  return gh_slot2_result_rules_table(out, gh_elf_file_span(elf, n, 0x42b9d8, 108), 108);
}
/* Original1E58F8 checks the visible outcome, never the requested RNG symbol.
 * Preserve authored diagonal/top/bottom/centre priority; no stake multiplier. */
static inline int gh_slot2_result_001e58f8(gh_slot2_native *slot, const gh_slot2_result_rules *rules,
                                           uint32_t *pc)
{
  if (!pc)
    return 0;
  *pc = 0x1e58f8;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || slot->size != 0xa90 || !rules ||
      !rules->patterns || gh_slot2_word(slot->bytes + 4) != 3 || gh_slot2_word(slot->bytes + 8))
    return 0;
  unsigned bet = gh_slot_machine_u16(slot->bytes + 0x3d2);
  if (bet < 1 || bet > 3)
    return 0;
  for (unsigned i = 0; i < 3; i++)
    if (!(slot->reels[i].flags & 4))
      return 0;
  static const uint16_t line[5][3] = {{0x100, 0x1ec, 0x2d8},
                                      {0x108, 0x1ec, 0x2d0},
                                      {0x100, 0x1e8, 0x2d0},
                                      {0x108, 0x1f0, 0x2d8},
                                      {0x104, 0x1ec, 0x2d4}};
  unsigned first = bet == 3 ? 0 : bet == 2 ? 2 : 4, sub = 5;
  for (unsigned l = first; l < 5; l++) {
    for (unsigned row = 0; row < 9; row++) {
      unsigned i = 0;
      for (; i < 3; i++)
        if (gh_slot2_word(slot->bytes + line[l][i]) != gh_slot2_word(rules->patterns + row * 12 + i * 4))
          break;
      if (i == 3) {
        sub = row < 3 ? row + 1 : 4;
        goto found;
      }
    }
  }
found:
  gh_casino_hall_word(slot->bytes + 8, sub);
  gh_casino_hall_word(slot->bytes + 0xc, 0);
  *pc = 0;
  return 1;
}
/* Native66C0: three actual frames (counter0->1->2->ready), no payout. */
static inline int gh_slot2_result_loss_001e66c0(gh_slot2_native *slot, uint32_t *pc)
{
  if (!pc)
    return 0;
  *pc = 0x1e66c0;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || gh_slot2_word(slot->bytes + 4) != 3 ||
      gh_slot2_word(slot->bytes + 8) != 5)
    return 0;
  uint32_t counter = gh_slot2_word(slot->bytes + 0xc);
  if (counter < 2)
    gh_casino_hall_word(slot->bytes + 0xc, counter + 1);
  else if (counter == 2) {
    gh_casino_hall_word(slot->bytes + 0xc, 0);
    gh_casino_hall_word(slot->bytes + 4, 0);
    gh_casino_hall_word(slot->bytes + 8, 0);
  }
  *pc = 0;
  return 1;
}
#endif
