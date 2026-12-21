#ifndef GH_GAME_ACTOR_MOTION_R801_AC_H
#define GH_GAME_ACTOR_MOTION_R801_AC_H
#include "game_actor_motion_r801_wait.h"
static inline int gh_r801_ac_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||b->resource_bytes<0x3e34||start||blend!=10)return 0;
 const uint8_t*p=b->model->root.bytes;const unsigned phase=p[0x2f6];
 if(p[0x2f4]||p[0x2f5]!=0xac||p[0x2f7]||phase>6||(phase&1)||p[0x17c3]>1||flags!=2u*p[0x17c3])return 0;
 const unsigned row=0x3e14+4*phase;
 return motion==gh_r801_wait_word(b->resource+row)&&sequence==gh_r801_wait_word(b->resource+row+4);
}
/* Birth-authenticated own C1 remains valid when a completed Move changes state. */
static inline unsigned gh_r801_ac_row(const gh_actor_motion*m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||m->b.resource_bytes<0x3e34||!m->bound||!m->complete||!m->sequence_valid||
    m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
    m->start_frame_bits||m->blend_frames!=10||m->b.model->root.bytes[0x17c3]>1||
    m->flags!=2u*m->b.model->root.bytes[0x17c3]||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,m->flags,1,0))return 0;
 static const unsigned frames[]={130,111,60,111};
 for(unsigned i=0;i<4;i++){
  const unsigned row=0x3e14+8*i;
  if(m->motion.offset==gh_r801_wait_word(m->b.resource+row)&&m->sequence_offset==gh_r801_wait_word(m->b.resource+row+4)&&m->motion.frames==frames[i])return row;
 }
 return 0;
}
#endif
