#ifndef GH_GAME_ENEMY_STRIDE_H
#define GH_GAME_ENEMY_STRIDE_H
#include "game_enemy_home_rows.h"
#include "game_enemy_row2.h"

/* 2130C8 and 213710 select the stride from the actor after texture
 * exchange. An attached weapon can replace the pair at the call site. */
static inline unsigned gh_enemy_stride_row(uint32_t dep, unsigned state)
{
  /*4352E0/435500:216/22A ->2131A8/2137A4;224 ->213228/213840;
  *225/24D ->2131E8/213800. Reuse home/chase selectors for all pairs. */
  /*4352E0[226-202]->213310 uses D00.435500[226-202]
   *->213974 emits local6, then binds D38/D3C, not chase+8. */
  /*4352E0[211-202]->213310 selects EM11 D00 slow walk. */
  if (dep == 0x211)
    return state == 0x500 ? 0xd00u : 0;
  if (dep == 0x20f)
    return state == 0x500 ? 0xd00u : state == 0x600 ? 0xd10u : 0;
  if (dep == 0x226)
    return state == 0x500 ? 0xd00u : state == 0x600 ? 0xd38u : 0;
  return state == 0x500   ? gh_enemy_home_row(dep, 1, 0, 0)
         : state == 0x600 ? (unsigned)gh_enemy_chase_motion_row_00213ea8(dep) + 8u
                          : 0;
}
#endif
