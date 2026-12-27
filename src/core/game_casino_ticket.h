#ifndef GH_GAME_CASINO_TICKET_H
#define GH_GAME_CASINO_TICKET_H
#include "game_init.h"
#include <string.h>

/* CoreSave +B94 belongs to the current card's checkpoint. A missing
 * backing record behaves like the null pointer in the three EE calls.
 * The getter returns the stored signed word, even before normalization. */
static inline int32_t gh_core_save_get_casino_tickets_001fc3d0(gh_core_save_view save)
{
  int32_t count = 0;
  if (save.bytes && save.size >= 0xb98)
    memcpy(&count, save.bytes + 0xb94, sizeof count);
  return count;
}

static inline void gh_core_save_set_casino_tickets_001fc388(gh_core_save_view save, int32_t count)
{
  if (!save.bytes || save.size < 0xb98)
    return;
  const int32_t bounded = count < 0 ? 0 : count > 9 ? 9 : count;
  memcpy(save.bytes + 0xb94, &bounded, sizeof bounded);
}

static inline void gh_core_save_add_casino_tickets_001fc3e8(gh_core_save_view save, int32_t delta)
{
  /* ADDU wraps before the signed bounds checks at 1FC408 and 1FC424. */
  const uint32_t sum = (uint32_t)gh_core_save_get_casino_tickets_001fc3d0(save) + (uint32_t)delta;
  gh_core_save_set_casino_tickets_001fc388(save, sum > INT32_MAX ? 0 : (int32_t)sum);
}
#endif
