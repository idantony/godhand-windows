#ifndef GH_GAME_ENEMY_LATE_DEATH_H
#define GH_GAME_ENEMY_LATE_DEATH_H
#include "game_actor_motion_late_take.h"
/* Original25E908/25EB7C direct requests, published only during their callback. */
int gh_enemy_late_death_sound_request(const gh_actor_model*,const gh_motion_sound_request*);
static inline int gh_late_bound_death(const gh_actor_motion*m)
{
 if(!m)return 0;const gh_late_boss*b=gh_late_take_profile(m->b.model);if(!b)return 0;
 const uint8_t*p=m->b.model->root.bytes,*r=m->b.resource;const unsigned mode=gh_late_take_half(p+0x2f4);
 if((mode!=2&&mode!=0x202)||gh_late_take_half(p+0x54a)||p[0x2f7]||
  !gh_late_take_word(p+0x17ac)||gh_late_take_word(p+0x17ac)>3||gh_late_take_word(p+0x17b4)!=3||
  m->blend_frames!=5||!gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0))return 0;
 if(b->dependency==0x256){
  if(m->b.resource_bytes<0x348)return 0;
  for(unsigned i=0x338;i<=0x340;i+=8)
   if(m->motion.offset==gh_late_take_word(r+i)&&m->sequence_offset==gh_late_take_word(r+i+4))return 1;
  return 0;
 }
 const unsigned row=b->dependency==0x260?0x31a4:b->dependency==0x264?
  ((gh_late_take_word(p+0x16d4)&0x10000000u)?0x33a8:0x33b0):0;
 if(row)return row+8<=m->b.resource_bytes&&m->motion.offset==gh_late_take_word(r+row)&&m->sequence_offset==gh_late_take_word(r+row+4);
 return m->b.resource_bytes>=0xadc&&((m->motion.offset==gh_late_take_word(r+0xacc)&&m->sequence_offset==gh_late_take_word(r+0xad0))||
  (m->motion.offset==gh_late_take_word(r+0xad4)&&m->sequence_offset==gh_late_take_word(r+0xad8)));
}
#endif
