/* Decode the actual initializer's LUI/ORI/ADDIU/MTC1/SWC1 writes.
 * This independently distinguishes hand vector4 from the adjacent deck vector
 * instead of testing a second copied C table or manufacturing game resources. */
#include "game_poker_layout.h"
static int r007_original_poker_layout_regression(const uint8_t *elf, size_t size)
{
#define LAYOUT_CHECK(x)                                                                                    \
  do {                                                                                                     \
    if (!(x))                                                                                              \
      return __LINE__;                                                                                     \
  } while (0)
  const uint8_t *code = gh_elf_file_span(elf, size, 0x1dcf00, 0x140);
  LAYOUT_CHECK(code);
  uint32_t reg[32] = {0}, fp[32] = {0}, hand[5] = {0}, deck = 0;
  unsigned seen = 0, deck_seen = 0;
  for (unsigned at = 0; at < 0x140; at += 4) {
    uint32_t word = gh_elf_le32(code + at);
    unsigned op = word >> 26, rs = (word >> 21) & 31, rt = (word >> 16) & 31, rd = (word >> 11) & 31;
    uint32_t immediate = word & 0xffffu;
    int32_t signed_immediate = immediate < 0x8000 ? (int32_t)immediate : (int32_t)immediate - 0x10000;
    if (op == 15)
      reg[rt] = immediate << 16;
    else if (op == 13)
      reg[rt] = reg[rs] | immediate;
    else if (op == 9)
      reg[rt] = reg[rs] + (uint32_t)signed_immediate;
    else if (op == 17 && rs == 4)
      fp[rd] = reg[rt];
    else if (op == 57) {
      uint32_t address = reg[rs] + (uint32_t)signed_immediate;
      if (address >= 0x568170 && address <= 0x5681b0 && !(address & 15u)) {
        unsigned i = (address - 0x568170) / 16;
        hand[i] = fp[rt];
        seen |= 1u << i;
      }
      if (address == 0x568160) {
        deck = fp[rt];
        deck_seen++;
      }
    }
    reg[0] = 0;
  }
  LAYOUT_CHECK(seen == 31 && deck_seen == 1);
  for (unsigned i = 0; i < 5; i++)
    LAYOUT_CHECK(gh_poker_hand_x_bits_001dcef0(i) == hand[i]);
  LAYOUT_CHECK(hand[4] == 0x3e8e5604 && deck == 0x3e73b646 && hand[4] != deck);
  LAYOUT_CHECK(hand[4] == (hand[0] ^ 0x80000000u) && hand[3] == (hand[1] ^ 0x80000000u) && !hand[2]);
  float x[5], deck_x;
  for (unsigned i = 0; i < 5; i++)
    memcpy(x + i, hand + i, 4);
  memcpy(&deck_x, &deck, 4);
  for (unsigned i = 1; i < 5; i++)
    LAYOUT_CHECK(x[i] > x[i - 1]);
  LAYOUT_CHECK(deck_x > x[3] && deck_x < x[4]);
  // Exact endpoint of every main-hand slide/reset now selects the same hand
  // vector. Deck initialization and double-up's independent vectors are not
  // reclassified or shifted by this fix.
  LAYOUT_CHECK(gh_poker_hand_x_bits_001dcef0(4) != deck);
#undef LAYOUT_CHECK
  return 0;
}
