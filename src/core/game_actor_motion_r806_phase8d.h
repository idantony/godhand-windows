#ifndef GH_GAME_ACTOR_MOTION_R806_PHASE8D_H
#define GH_GAME_ACTOR_MOTION_R806_PHASE8D_H
#include "game_actor_motion_r406_ranged.h"
static inline int gh_r806_phase8d_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r406_ranged_binding(b)||b->work->room!=0x806||start||blend!=10||b->resource_bytes<0x2b84)return 0;
 const uint8_t*p=b->model->root.bytes;
 return (gh_r406_word(p+0x2f4)&0xffffu)==0x8d00&&p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]<=1&&
  flags==2u*p[0x17c3]&&motion==gh_r406_word(b->resource+0x2b7c)&&seq==gh_r406_word(b->resource+0x2b80);
}
static inline int gh_actor_motion_bound_r806_phase8d(const gh_actor_motion*m)
{
 if(!m||!gh_r406_ranged_binding(&m->b)||m->b.work->room!=0x806||!m->bound||!m->complete||!m->sequence_valid||
  m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
  m->motion.offset!=gh_r406_word(m->b.resource+0x2b7c)||m->sequence_offset!=gh_r406_word(m->b.resource+0x2b80)||
  m->start_frame_bits||m->blend_frames!=10||m->flags!=2u*m->b.model->root.bytes[0x17c3])return 0;
 const gh_actor_motion_invocation*c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
  c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&
  c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&c->blend_frames==10&&c->flags==m->flags;
}
#endif
