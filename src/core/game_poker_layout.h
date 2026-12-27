#ifndef GH_GAME_POKER_LAYOUT_H
#define GH_GAME_POKER_LAYOUT_H
#include <stdint.h>
/* Original1DCEF0 stores five hand vectors at568170..5681B0.
 * 568160 is the distinct deck source (.238), not hand vector4 (.278). */
static inline uint32_t gh_poker_hand_x_bits_001dcef0(unsigned index)
{
  static const uint32_t bits[5] = {0xbe8e5604, 0xbe0e5604, 0, 0x3e0e5604, 0x3e8e5604};
  return index < 5 ? bits[index] : 0;
}
#endif
