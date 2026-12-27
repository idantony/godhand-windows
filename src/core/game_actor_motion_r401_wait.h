#ifndef GH_GAME_ACTOR_MOTION_R401_WAIT_H
#define GH_GAME_ACTOR_MOTION_R401_WAIT_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_late_boss.h"
#include <string.h>
static inline uint32_t gh_r401_wait_word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
static inline int gh_r401_wait_binding(const gh_actor_motion_bindings *b)
{
 const gh_actor_model *m=b?b->model:NULL;const gh_enemy_entry *e=m?m->enemy_entry:NULL;
 if(!e||!b->work||b->work!=e->b.work||b->work->room!=0x401||
    !gh_late_boss_placement(&e->request,0x401)||e->request.object_kind!=0x275||
    m!=&e->initialize.model.model||m->root.bytes!=e->object.view.bytes||m->root.size<0x186c||
    e->initialize.model.occurrence||!gh_enemy_entry_model_has_registered_resource(m)||
    b->resource!=e->resource.bytes||!e->resource.file_extent_known||b->resource_bytes!=e->resource.file_extent||
    b->resource_bytes<0x2400||b->resource_bytes>e->resource.size||
    b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
    b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=m->root.bytes;
 return gh_r401_wait_word(p+0x214)==0x4479c8&&(gh_r401_wait_word(p+0x2fc)>>16)==0x275&&
  gh_r401_wait_word(p+0x564)==0x275&&gh_r401_wait_word(p+0x1648)==0x275&&
  gh_r401_wait_word(p+0x1644)==e->request.flags&&!gh_r401_wait_word(p+0x164c)&&
  p[0x640]==2&&!p[0x641]&&p[0x1650]==1&&p[0x1651]==2;
}
static inline int gh_r401_em75_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work->room != 0x401 || m->work != b->work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x186c ||
      e->initialize.model.occurrence || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes != 2764480 ||
      b->resource_bytes > e->resource.size || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, 0x401);
  const uint8_t *p = m->root.bytes;
  return profile && profile->dependency == 0x275 && !profile->stamp && !profile->appearance &&
         gh_r401_wait_word(p + 0x214) == 0x4479c8 && (gh_r401_wait_word(p + 0x2fc) >> 16) == 0x275 &&
         gh_r401_wait_word(p + 0x564) == 0x275 && gh_r401_wait_word(p + 0x1648) == 0x275 &&
         gh_r401_wait_word(p + 0x1644) == profile->flags && !gh_r401_wait_word(p + 0x164c) &&
         gh_r401_wait_word(p + 0x118) == profile->scale && !p[0x640] && !p[0x641] && !p[0x1650] &&
         !p[0x1651];
}
/* 247854..24786C supplies own23F8/23FC, start0/blend0/mirror2. */
static inline int gh_r401_wait_parameters(const gh_actor_motion_bindings *b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r401_wait_binding(b)||start||blend)return 0;
 const uint8_t *p=b->model->root.bytes;
 return (gh_r401_wait_word(p+0x2f4)&0xff00ffffu)==0x9600u&&p[0x2f6]<=1&&p[0x17c3]<=1&&
  flags==2u*p[0x17c3]&&motion==gh_r401_wait_word(b->resource+0x23f8)&&seq==gh_r401_wait_word(b->resource+0x23fc);
}
static inline int gh_actor_motion_bound_r401_wait(const gh_actor_motion *m)
{
 if(!m||!gh_r401_wait_binding(&m->b)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
    m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
    !gh_r401_wait_parameters(&m->b,m->motion.offset,m->sequence_offset,m->start_frame_bits,m->blend_frames,m->flags))return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
  c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&
  c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&!c->blend_frames&&c->flags==m->flags;
}
#endif
