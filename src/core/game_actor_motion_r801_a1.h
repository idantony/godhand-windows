#ifndef GH_GAME_ACTOR_MOTION_R801_A1_H
#define GH_GAME_ACTOR_MOTION_R801_A1_H
#include "game_actor_motion_r801_wait.h"
static inline int gh_r801_a1_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t sequence,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||start||blend!=10)return 0;const uint8_t*p=b->model->root.bytes;
 return (gh_r801_wait_word(p+0x2f4)&0xff00ffffu)==0xa100u&&p[0x2f6]<=1&&p[0x17c3]<=1&&
  flags==2u*p[0x17c3]&&motion==gh_r801_wait_word(b->resource+0x3d34)&&sequence==gh_r801_wait_word(b->resource+0x3d38);
}
static inline int gh_actor_motion_bound_r801_a1(const gh_actor_motion*m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
    m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=10||
    m->b.model->root.bytes[0x17c3]>1||m->flags!=2u*m->b.model->root.bytes[0x17c3]||
    m->motion.offset!=gh_r801_wait_word(m->b.resource+0x3d34)||m->sequence_offset!=gh_r801_wait_word(m->b.resource+0x3d38))return 0;
 const gh_actor_motion_invocation*c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&c->resource==m->b.resource&&
  c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
  !c->start_frame_bits&&c->blend_frames==10&&c->flags==m->flags;
}
#endif
