#ifndef GH_GAME_ACTOR_MOTION_R801_WAIT_H
#define GH_GAME_ACTOR_MOTION_R801_WAIT_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_late_boss.h"
#include <string.h>
static inline uint32_t gh_r801_wait_word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
static inline int gh_r801_wait_binding(const gh_actor_motion_bindings *b)
{
 const gh_actor_model *m=b?b->model:NULL;const gh_enemy_entry *e=m?m->enemy_entry:NULL;
 if(!e||!b->work||b->work!=e->b.work||b->work->room!=0x801||!gh_late_boss_placement(&e->request,0x801)||
    e->request.object_kind!=0x26a||m!=&e->initialize.model.model||m->root.bytes!=e->object.view.bytes||
    m->root.size<0x186c||e->initialize.model.occurrence||!gh_enemy_entry_model_has_registered_resource(m)||
    b->resource!=e->resource.bytes||!e->resource.file_extent_known||b->resource_bytes!=e->resource.file_extent||
    b->resource_bytes<0x3d64||b->resource_bytes>e->resource.size||b->borrowed_resource_owner||b->borrowed_resource_entry||
    b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=m->root.bytes;
 return gh_r801_wait_word(p+0x214)==0x4479c8&&(gh_r801_wait_word(p+0x2fc)>>16)==0x26a&&
  gh_r801_wait_word(p+0x564)==0x26a&&gh_r801_wait_word(p+0x1648)==0x26a&&
  !gh_r801_wait_word(p+0x1644)&&!gh_r801_wait_word(p+0x164c)&&!p[0x640]&&!p[0x641]&&!p[0x1650]&&!p[0x1651];
}
static inline int gh_r801_wait_pair(const gh_actor_motion_bindings *b,size_t motion,size_t seq)
{
 return (motion==gh_r801_wait_word(b->resource+0x3d54)&&seq==gh_r801_wait_word(b->resource+0x3d58))||
  (motion==gh_r801_wait_word(b->resource+0x3d5c)&&seq==gh_r801_wait_word(b->resource+0x3d60));
}
static inline int gh_r801_wait_parameters(const gh_actor_motion_bindings *b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r801_wait_binding(b)||start)return 0;const uint8_t *p=b->model->root.bytes;
 const uint32_t state=gh_r801_wait_word(p+0x2f4)&0xff00ffffu;
 if((state!=0x6b00u&&state!=0x6c00u)||p[0x2f6]>1||p[0x17c3]>1)return 0;
 /* Preserve2036B0's direct first-pose bind before its C2:0C attachment. */
 if(state==0x6b00u&&!blend&&!flags&&!p[0x2f6]&&motion==gh_r801_wait_word(b->resource+0x3d34)&&seq==gh_r801_wait_word(b->resource+0x3d38))return 1;
 return blend==10&&flags==2u*p[0x17c3]&&gh_r801_wait_pair(b,motion,seq);
}
/* The issued own clip remains valid through the enclosing2705D8 return. */
static inline int gh_actor_motion_bound_r801_wait(const gh_actor_motion *m)
{
 if(!m||!gh_r801_wait_binding(&m->b)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
    m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=10||
    m->b.model->root.bytes[0x17c3]>1||m->flags!=2u*m->b.model->root.bytes[0x17c3]||!gh_r801_wait_pair(&m->b,m->motion.offset,m->sequence_offset))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&c->resource==m->b.resource&&
  c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
  !c->start_frame_bits&&c->blend_frames==10&&c->flags==m->flags;
}
#endif
