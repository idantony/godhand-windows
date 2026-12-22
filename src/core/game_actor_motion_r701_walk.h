#ifndef GH_GAME_ACTOR_MOTION_R701_WALK_H
#define GH_GAME_ACTOR_MOTION_R701_WALK_H
#include "game_actor_motion_r701_native.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r805_arrival.h"
static inline int gh_r701_walk_binding(const gh_actor_motion_bindings *b)
{
  /* 20C and 24F also select paired rows at 213218 and 213830. */
  return gh_r701_em1d_binding(b) || gh_r701_em26_resource(b) || gh_r805_arrival_row(b);
}
static inline unsigned gh_r701_walk_row(uint32_t dep, unsigned state)
{
  /*4352E0/435500:216/22A ->2131A8/2137A4;224 ->213228/213840;
  *225/24D ->2131E8/213800. Reuse home/chase selectors for all pairs. */
  /*4352E0[226-202]->213310 uses D00.435500[226-202]
   *->213974 emits local6, then binds D38/D3C, not chase+8. */
  if(dep==0x226)return state==0x500?0xd00u:state==0x600?0xd38u:0;
  return state == 0x500   ? gh_enemy_home_row(dep, 1, 0, 0)
         : state == 0x600 ? (unsigned)gh_enemy_chase_motion_row_00213ea8(dep) + 8u
                          : 0;
}
static inline int gh_r701_walk_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq, unsigned row)
{
  return row && row + 8 <= b->resource_bytes && mot == gh_r701_word(b->resource + row) &&
         seq == gh_r701_word(b->resource + row + 4);
}
static inline int gh_r701_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r701_walk_binding(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u;
  return p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] &&
         gh_r701_walk_pair(b, mot, seq, gh_r701_walk_row(gh_r701_word(p + 0x564), state));
}
#endif
