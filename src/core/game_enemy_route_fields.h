#ifndef GH_GAME_ENEMY_ROUTE_FIELDS_H
#define GH_GAME_ENEMY_ROUTE_FIELDS_H
#include "game_title_player.h"
#include <stdint.h>
#include <string.h>

/* 26E988 publishes these fields together. The caller owns the +738
 * service. Mode 15 selects alpha at +1868, then sets both HP values. */
static inline void gh_enemy_route_fields_0026e988(const gh_title_player_view *view,
                                                  const float destination[3], uint32_t mode, int immediate,
                                                  uint32_t timer)
{
  uint8_t *p = view->bytes;
  memmove(p + 0x16b0, destination, 12);
  memcpy(p + 0x16c0, &timer, 4);
  memcpy(p + 0x16c4, &mode, 4);
  if (immediate)
    memcpy(p + 0x2f4, (const uint8_t[]){0, 0x13, 0, 0}, 4);
  if (mode == 0xf) {
    const uint16_t one = 1;
    p[0x1868] = 0;
    memcpy(p + 0x548, &one, 2);
    memcpy(p + 0x54a, &one, 2);
  }
}
#endif
