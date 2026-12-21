#ifndef GH_GAME_ACTOR_MOTION_R801_AAAB_H
#define GH_GAME_ACTOR_MOTION_R801_AAAB_H
#include "game_actor_motion_r801_a29.h"
#include "game_actor_sequence.h"
#include <math.h>
static inline int gh_r801_aaab_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||b->resource_bytes<0x3dbc||start||blend!=10)return 0;
 const uint8_t*p=b->model->root.bytes;const uint32_t state=gh_r801_wait_word(p+0x2f4);
 const unsigned row=state==0xaa00?0x3da4:state==0xab00?0x3db0:0;
 return row&&p[0x17c3]<=1&&flags==2u*p[0x17c3]&&motion==gh_r801_wait_word(b->resource+row)&&
  (sequence==gh_r801_wait_word(b->resource+row+4)||sequence==gh_r801_wait_word(b->resource+row+8));
}
static inline unsigned gh_r801_aaab_row(const gh_actor_motion*m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||m->b.resource_bytes<0x3dbc||!m->bound||!m->complete||!m->sequence_valid||
   m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
   m->start_frame_bits||m->blend_frames!=10||m->b.model->root.bytes[0x17c3]>1||
   m->flags!=2u*m->b.model->root.bytes[0x17c3]||
   !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,m->flags,1,0))return 0;
 for(unsigned row=0x3da4;row<=0x3db0;row+=12)
  if(m->motion.frames==(row==0x3da4?94u:119u)&&m->motion.offset==gh_r801_wait_word(m->b.resource+row)&&
    (m->sequence_offset==gh_r801_wait_word(m->b.resource+row+4)||m->sequence_offset==gh_r801_wait_word(m->b.resource+row+8)))return row;
 return 0;
}
static inline int gh_r801_aaab_source(const gh_enemy_entry*e)
{
 const gh_actor_motion*m=e?e->initialize.model.model.motion_owner:NULL;const unsigned row=gh_r801_aaab_row(m);
 if(!row||gh_r801_wait_word(e->object.view.bytes+0x2f4)!=(row==0x3da4?0x1aa00u:0x1ab00u)||
   !isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_window<=0)return 0;
 const size_t at=m->sequence_offset,n=m->b.resource_bytes;if(at>n||n-at<32)return 0;
 const uint8_t*q=m->b.resource+at;const unsigned off=q[0x10]|(unsigned)q[0x11]<<8,count=q[0x12]|(unsigned)q[0x13]<<8;
 if(memcmp(q,"SEQ",4)||q[0x1b]!=1||off<32||off>n-at||count>(n-at-off)/8)return 0;
 const unsigned mask=gh_actor_sequence_interval_mask(q+off,count,m->sequence_time,m->sequence_window);
 return (mask&(row==0x3da4?1u:3u))&&(gh_r801_wait_word(e->object.view.bytes+0x3ac)&0xffffu)==mask;
}
#endif
