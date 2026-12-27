#ifndef GH_GAME_CORE_GOLD_H
#define GH_GAME_CORE_GOLD_H

#include "game_init.h"
#include <string.h>

/* cCoreSave stores the balance and up to sixteen queued HUD gains separately.
 * A wager debits the balance without queuing a gain. Pickup multipliers belong
 * to the item caller and must never be applied to table payouts. */
static inline int gh_core_save_gold_override(const gh_boot_work *work)
{
  uint32_t flags;
  memcpy(&flags, (const uint8_t *)work + 0x594, sizeof flags);
  return (flags & 0x02000000u) != 0;
}

static inline int32_t gh_core_save_get_gold_001fa710(gh_core_save_view save, const gh_boot_work *work)
{
  if (!work || !save.bytes || save.size < 0x24)
    return 0;
  int32_t gold;
  if (gh_core_save_gold_override(work)) {
    gold = 999999;
    memcpy(save.bytes + 0x20, &gold, sizeof gold);
  } else {
    memcpy(&gold, save.bytes + 0x20, sizeof gold);
  }
  return gold;
}

/* ADDU/SUBU first wrap to a 32-bit word, then clamp as signed. */
static inline void gh_core_save_gold_delta(gh_core_save_view save, const gh_boot_work *work, uint32_t delta)
{
  uint32_t value;
  memcpy(&value, save.bytes + 0x20, sizeof value);
  value += delta;
  if (value > INT32_MAX)
    value = 0;
  if (value > 999999u || gh_core_save_gold_override(work))
    value = 999999u;
  memcpy(save.bytes + 0x20, &value, sizeof value);
}

static inline int gh_core_save_add_gold_001fa750(gh_core_save_view save, const gh_boot_work *work,
                                                 uint32_t amount, int clear)
{
  if (!work || !save.bytes || save.size < 0x68)
    return 0;
  int32_t count;
  memcpy(&count, save.bytes + 0x24, sizeof count);
  if (count < 0)
    return 0;
  if (count < 16) {
    memcpy(save.bytes + 0x28 + 4 * (size_t)count, &amount, sizeof amount);
    ++count;
  }
  /* 1FA820 clears the count after writing the new row. */
  if (clear == 1)
    count = 0;
  memcpy(save.bytes + 0x24, &count, sizeof count);
  gh_core_save_gold_delta(save, work, amount);
  return 1;
}

static inline int gh_core_save_sub_gold_001fa870(gh_core_save_view save, const gh_boot_work *work,
                                                 uint32_t amount)
{
  if (!work || !save.bytes || save.size < 0x24)
    return 0;
  gh_core_save_gold_delta(save, work, 0u - amount);
  return 1;
}

#endif
