#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT11_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT11_H
#include "game_actor_motion_r202_escort.h"
static inline int gh_r202_escort11_clip(const gh_actor_model*m,const gh_title_player_view*a,unsigned phase)
{
 if(!gh_r202_escort_model(m,a)||a->bytes[0x17c3]||gh_r202_entry_word(a->bytes+0x6ec)||gh_r202_entry_word(a->bytes+0x6f0))return 0;
 const gh_actor_motion*t=m->motion_owner;const gh_enemy_entry*e=m->enemy_entry;
 if(!gh_actor_motion_matches_enemy_call(e,t,0,1,0)||t->blend_frames!=3||t->b.resource_bytes<0x1678)return 0;
 const uint8_t*r=e->resource.bytes;
 return phase==3?(t->motion.offset==gh_r202_entry_word(r+0x1668)&&t->sequence_offset==gh_r202_entry_word(r+0x166c)):
  ((t->motion.offset==gh_r202_entry_word(r+0x1660)&&t->sequence_offset==gh_r202_entry_word(r+0x1664))||
   (t->motion.offset==gh_r202_entry_word(r+0x1670)&&t->sequence_offset==gh_r202_entry_word(r+0x1674)));
}
#endif
