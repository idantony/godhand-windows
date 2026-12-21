#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT29_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT29_H
#include "game_actor_motion_r202_escort.h"
/* 228340/228348 select MD2's fixed15F0/15F4 pair. */
static inline int gh_r202_escort29_clip(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_r202_escort_model(m,a))return 0;
 const gh_enemy_entry*e=m->enemy_entry;const gh_actor_motion*t=m->motion_owner;const uint8_t*p=a->bytes;
 return !p[0x17c3]&&!gh_r202_entry_word(p+0x6ec)&&!gh_r202_entry_word(p+0x6f0)&&
  gh_actor_motion_matches_enemy_call(e,t,0,1,0)&&t->blend_frames==10&&t->b.resource_bytes>=0x15f8&&
  t->motion.offset==gh_r202_entry_word(e->resource.bytes+0x15f0)&&t->sequence_offset==gh_r202_entry_word(e->resource.bytes+0x15f4);
}
#endif
