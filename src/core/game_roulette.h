#ifndef GH_GAME_ROULETTE_H
#define GH_GAME_ROULETTE_H
#include "game_init.h"

/* 569B70 points at the same save for pickup, subscreen and PL00.
 * An acquired reel need not be one of the ten currently equipped reels. */
enum { GH_REEL_SLOTS = 10, GH_REEL_EMPTY = 31 };

static inline unsigned gh_reel_at_001fc198(gh_core_save_view save, uint8_t slot)
{
  if (!save.bytes || save.size < 0xa2 || slot >= GH_REEL_SLOTS)
    return GH_REEL_EMPTY;
  return save.bytes[0x98 + slot];
}

static inline void gh_reel_set_001fc170(gh_core_save_view save, uint8_t slot, uint8_t id)
{
  if (save.bytes && save.size >= 0xa2 && slot < GH_REEL_SLOTS)
    save.bytes[0x98 + slot] = id;
}

static inline int gh_reel_equipped(gh_core_save_view save, unsigned id)
{
  for (unsigned i = 0; i < GH_REEL_SLOTS; ++i)
    if (gh_reel_at_001fc198(save, i) == id)
      return 1;
  return 0;
}

static inline int gh_reel_owned_001fb928(gh_core_save_view save, const gh_boot_work *work, unsigned id)
{
  if (!save.bytes || save.size < 0x134 || id >= GH_REEL_EMPTY)
    return 0;
  /* 747A34 is Work+594, independent of the adjacent flag word at +598. */
  if (work && (((const uint8_t *)work)[0x594] & 2u))
    return 1;
  return !!(save.bytes[0x130 + id / 8] & (1u << (id % 8)));
}

static inline void gh_reel_acquire_001fb8b8(gh_core_save_view save, unsigned id)
{
  if (!save.bytes || save.size < 0x134 || id >= GH_REEL_EMPTY)
    return;
  save.bytes[0x130 + id / 8] |= (uint8_t)(1u << (id % 8));
  /* 1FC210 returns -1 on a full loadout. Ownership is still recorded. */
  for (unsigned i = 0; i < GH_REEL_SLOTS; ++i) {
    if (gh_reel_at_001fc198(save, i) == GH_REEL_EMPTY) {
      gh_reel_set_001fc170(save, i, id);
      break;
    }
  }
}
#endif
