#include "game_scene_at_damage.h"
#include <string.h>

gh_scene_at_status gh_scene_at_damage_region_002c2490(gh_scene_at_manager *s, const float point[3],
                                                      uint32_t output[3], int *hit, uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (!s || !s->ready || !point || !hit)
    return GH_AT_ARGUMENT;
  *hit = 0;
  gh_at_native_unit unit;
  gh_scene_at_status e = gh_scene_at_find_region(s, point, 11, &unit, pc);
  if (e || !unit.bytes)
    return e;
  if (output)
    memcpy(output, unit.bytes + 0x5c, 12);
  *hit = 1;
  return GH_AT_OK;
}
