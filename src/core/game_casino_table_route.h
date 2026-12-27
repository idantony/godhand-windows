#ifndef GH_GAME_CASINO_TABLE_ROUTE_H
#define GH_GAME_CASINO_TABLE_ROUTE_H
#include "game_card_table.h"
#include <math.h>
#include <string.h>
/* R001 A30/AF8 destination projection only. The caller must own the
 * actual native action and publish BC8's source before requesting a jump. */
static inline int gh_r001_table_destination(gh_card_table_entry entry, float position[3])
{
  if (!position || entry.type > 3 || (entry.game != GH_CARD_POKER && entry.game != GH_CARD_BLACKJACK))
    return 0;
  position[0] = entry.game == GH_CARD_POKER ? 5.0f + 10.0f * entry.type : -10.0f;
  position[1] = 0.0f;
  position[2] = entry.game == GH_CARD_POKER ? 0.0f : 5.0f + 10.0f * entry.type;
  return 1;
}
/* R007 684..738 reads Scenario's BC8 source, not Door.backup.
 * This helper grants no Poker/BlackJack Release/completion permission. */
static inline int gh_r007_table_return_pose(const uint8_t *scenario, size_t bytes, uint16_t *room,
                                            float position[3], float *yaw)
{
  if (!scenario || bytes < 0x18 || !room || !position || !yaw || scenario[0x16] != 1 || scenario[0x17])
    return 0;
  float p[3], a;
  memcpy(p, scenario, sizeof(p));
  memcpy(&a, scenario + 0x10, sizeof(a));
  if (!isfinite(p[0]) || !isfinite(p[1]) || !isfinite(p[2]) || !isfinite(a))
    return 0;
  memcpy(position, p, sizeof(p));
  *yaw = a;
  *room = 1;
  return 1;
}
#endif
