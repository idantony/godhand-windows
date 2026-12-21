#ifndef GH_GAME_ACTOR_MOTION_R801_A29_H
#define GH_GAME_ACTOR_MOTION_R801_A29_H
#include "game_actor_motion_r801_a1.h"
static inline int gh_r801_a29_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||start||blend!=10)return 0;const uint8_t*p=b->model->root.bytes;
 if(p[0x17c3]>1||flags!=2u*p[0x17c3]||p[0x2f4]||p[0x2f7])return 0;
 const unsigned phase=p[0x2f6];
 if(p[0x2f5]==0xa2&&(phase==0||phase==2))return motion==gh_r801_wait_word(b->resource+0x3d34)&&sequence==gh_r801_wait_word(b->resource+0x3d38);
 if(p[0x2f5]!=0xa9)return 0;
 if(!phase)return motion==gh_r801_wait_word(b->resource+0x3d3c)&&sequence==gh_r801_wait_word(b->resource+0x3d40);
 if(phase==2)for(unsigned row=0x3d44;row<=0x3d4c;row+=8)if(motion==gh_r801_wait_word(b->resource+row)&&sequence==gh_r801_wait_word(b->resource+row+4))return 1;
 return 0;
}
/* The same own C1 is retained by root/FX consumers after the action changes. */
static inline unsigned gh_r801_a29_row(const gh_actor_motion*m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
    m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=10||
    m->b.model->root.bytes[0x17c3]>1||m->flags!=2u*m->b.model->root.bytes[0x17c3]||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,m->flags,1,0))return 0;
 static const unsigned frames[]={111,57,136,32};
 for(unsigned i=0;i<4;i++){const unsigned row=0x3d34+8*i;if(m->motion.offset==gh_r801_wait_word(m->b.resource+row)&&m->sequence_offset==gh_r801_wait_word(m->b.resource+row+4)&&m->motion.frames==frames[i])return row;}
 return 0;
}
static inline int gh_actor_motion_bound_r801_a29(const gh_actor_motion*m){return gh_r801_a29_row(m)!=0;}
#endif
