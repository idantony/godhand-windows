#ifndef GH_GAME_SLOT2_STOP_H
#define GH_GAME_SLOT2_STOP_H
#include "game_slot2_wager.h"
#include "game_random_range.h"

/* Slot2 1E5448. The four independent checks short-circuit on the first
 * hit. Only the fourth case draws a random symbol. An unforced result
 * consumes no line draw and leaves the previous line byte alone. */
static inline int gh_slot2_draw_001e5490(gh_slot2_native *slot, gh_game_mt *mt)
{
  uint8_t *p = slot->bytes;
  if (!mt || mt->index > 625)
    return 0;
  uint32_t limit[4];
  for (unsigned i = 0; i < 4; i++) {
    limit[i] = gh_slot2_word(p + 0x384 + 4 * i);
    if (!limit[i] || limit[i] > 0x1000000u)
      return 0;
  }
  static const uint8_t symbols[7] = {0, 8, 1, 2, 3, 4, 5};
  uint32_t result = 9;
  for (unsigned i = 0; i < 4; i++) {
    float draw;
    if (gh_game_random_range_0031d050(mt, 0, (float)limit[i], &draw))
      return 0;
    if ((int32_t)draw != 0)
      continue;
    unsigned j = i;
    uint32_t word;
    if (i == 3) {
      if (gh_game_mt_next_0030f348(mt, &word))
        return 0;
      j += word & 3u;
    }
    result = symbols[j];
    if (gh_game_mt_next_0030f348(mt, &word))
      return 0;
    p[0x3d8] = (uint8_t)(word % 5);
    break;
  }
  gh_casino_hall_word(p + 0x3d4, result);
  return 1;
}

/* In a forced game the five lines select middle/top/bottom and the two
 * diagonals. Otherwise the last reel avoids all three middle-reel symbols.
 * The already running reel controller performs the actual deceleration. */
static inline void gh_slot2_request_stop(gh_slot2_native *slot, unsigned index)
{
  static const uint8_t lane[3][5] = {{1, 0, 2, 0, 2}, {1, 0, 2, 1, 1}, {1, 0, 2, 2, 0}};
  uint8_t *p = slot->bytes, *raw = p + 0x58 + 0xe8 * index;
  gh_slot_reel_move *r = slot->reels + index;
  uint32_t symbol = gh_slot2_word(p + 0x3d4);
  if (symbol != 9 && p[0x3d8] < 5) {
    r->requests[0][0] = symbol;
    r->extra_c8 = lane[index][p[0x3d8]];
    gh_casino_hall_word(raw + 0xc4, symbol);
    raw[0xc8] = r->extra_c8;
  } else if (symbol == 9 && index == 2) {
    const gh_slot_reel_move *middle = &slot->reels[1];
    r->requests[0][2] = middle->requests[1][2];
    r->requests[1][0] = middle->requests[2][0];
    r->requests[1][1] = middle->extra_e0;
    gh_casino_hall_word(raw + 0xcc, r->requests[0][2]);
    gh_casino_hall_word(raw + 0xd0, r->requests[1][0]);
    gh_casino_hall_word(raw + 0xd4, r->requests[1][1]);
  }
  if (r->flags & 2u) {
    r->phase = 4;
    r->subphase = 0;
    r->subcounter = 0;
    gh_casino_hall_word(raw + 4, 4);
    gh_casino_hall_word(raw + 8, 0);
    gh_casino_hall_word(raw + 12, 0);
  }
}

typedef int (*gh_slot2_stop_loop)(void *, uint32_t);
static inline int gh_slot2_stop_001e5448(gh_slot2_native *slot, gh_game_mt *mt, gh_slot2_stop_loop stop,
                                         void *context, uint32_t *pc)
{
  if (!pc)
    return 0;
  *pc = 0x1e5448;
  if (!slot || !slot->constructed || !slot->bound || !slot->bytes || slot->size != 0xa90)
    return 0;
  uint8_t *p = slot->bytes;
  if (gh_slot2_word(p + 4) != 2)
    return 0;
  unsigned sub = gh_slot2_word(p + 8);
  if (!sub) {
    if (!gh_slot2_draw_001e5490(slot, mt)) {
      *pc = 0x31d050;
      return 0;
    }
    gh_casino_hall_word(p + 0x10, 60);
    gh_casino_hall_word(p + 8, ++sub);
  }
  if (sub <= 3) {
    uint32_t t = gh_slot2_word(p + 0x10);
    if (t)
      gh_casino_hall_word(p + 0x10, t - 1);
    else {
      gh_slot2_request_stop(slot, sub - 1);
      if (sub != 3)
        gh_casino_hall_word(p + 0x10, 60);
      gh_casino_hall_word(p + 8, sub + 1);
    }
  } else if (sub == 4) {
    if (slot->reels[0].flags & slot->reels[1].flags & slot->reels[2].flags & 4u) {
      if (!stop || !stop(context, gh_slot2_word(p + 0x3ec))) {
        *pc = 0x2cbba0;
        return 0;
      }
      gh_casino_hall_word(p + 8, 5);
    }
  } else if (sub == 5) {
    gh_casino_hall_word(p + 4, 3);
    gh_casino_hall_word(p + 8, 0);
    gh_casino_hall_word(p + 12, 0);
  } else
    return 0;
  *pc = 0;
  return 1;
}
#endif
