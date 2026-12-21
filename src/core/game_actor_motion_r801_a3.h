#ifndef GH_GAME_ACTOR_MOTION_R801_A3_H
#define GH_GAME_ACTOR_MOTION_R801_A3_H
#include "game_actor_motion_r801_a29.h"
#include "game_actor_sequence.h"
#include <math.h>
static inline int gh_r801_a3_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||b->resource_bytes<0x3d70||start||blend!=10)return 0;
 const uint8_t*p=b->model->root.bytes;
 return gh_r801_wait_word(p+0x2f4)==0xa300u&&p[0x17c3]<=1&&flags==2u*p[0x17c3]&&
  motion==gh_r801_wait_word(b->resource+0x3d64)&&
  (sequence==gh_r801_wait_word(b->resource+0x3d68)||sequence==gh_r801_wait_word(b->resource+0x3d6c));
}
static inline unsigned gh_r801_a3_sequence_row(const gh_actor_motion*m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||m->b.resource_bytes<0x3d70||!m->bound||!m->complete||!m->sequence_valid||
   m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
   m->start_frame_bits||m->blend_frames!=10||m->motion.frames!=150||m->b.model->root.bytes[0x17c3]>1||
   m->flags!=2u*m->b.model->root.bytes[0x17c3]||
   !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,m->flags,1,0)||
   m->motion.offset!=gh_r801_wait_word(m->b.resource+0x3d64))return 0;
 if(m->sequence_offset==gh_r801_wait_word(m->b.resource+0x3d68))return 0x3d68;
 return m->sequence_offset==gh_r801_wait_word(m->b.resource+0x3d6c)?0x3d6c:0;
}
static inline unsigned gh_r801_a3_row(const gh_actor_motion*m)
{
 return gh_r801_a3_sequence_row(m)?0x3d64:0;
}
static inline int gh_r801_a3_source(const gh_enemy_entry*e)
{
 const gh_actor_motion*m=e?e->initialize.model.model.motion_owner:NULL;
 if(!gh_r801_a3_row(m)||gh_r801_wait_word(e->object.view.bytes+0x2f4)!=0x1a300u||
   !isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_window<=0)return 0;
 const size_t at=m->sequence_offset,n=m->b.resource_bytes;if(at>n||n-at<32)return 0;
 const uint8_t*q=m->b.resource+at;const unsigned off=q[0x10]|(unsigned)q[0x11]<<8,count=q[0x12]|(unsigned)q[0x13]<<8;
 if(memcmp(q,"SEQ",4)||q[0x1b]!=1||off<32||off>n-at||count>(n-at-off)/8)return 0;
 const unsigned mask=gh_actor_sequence_interval_mask(q+off,count,m->sequence_time,m->sequence_window);
 return (mask&1u)&&(gh_r801_wait_word(e->object.view.bytes+0x3ac)&0xffffu)==mask;
}
#endif
