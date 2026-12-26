#ifndef GH_GAME_ACTOR_MOTION_R406_RANGED_H
#define GH_GAME_ACTOR_MOTION_R406_RANGED_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_late_boss.h"
#include <string.h>
static inline uint32_t gh_r406_word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static inline size_t gh_r406_ranged_row(unsigned variant){return variant==6?0x28a8:variant==7?0x2910:variant==9?0x278c:0;}
static inline int gh_r406_ranged_binding(const gh_actor_motion_bindings*b)
{
 const gh_actor_model*m=b?b->model:NULL;const gh_enemy_entry*e=m?m->enemy_entry:NULL;
 const gh_late_boss*placement=e&&b->work?gh_late_boss_placement(&e->request,b->work->room):NULL;
 if(!e||!b->work||b->work!=e->b.work||!placement||
    (b->work->room!=0x406&&b->work->room!=0x806)||e->request.dependency_kind!=0x256||
    m!=&e->initialize.model.model||m->native_identity!=m||m->root.bytes!=e->object.view.bytes||m->root.size<0x186c||
    e->initialize.model.occurrence||!gh_enemy_entry_model_has_registered_resource(m)||
    b->resource!=e->resource.bytes||!e->resource.file_extent_known||b->resource_bytes!=e->resource.file_extent||
    b->resource_bytes<0x2918||b->resource_bytes>e->resource.size||b->borrowed_resource_owner||b->borrowed_resource_entry||
    b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t*p=m->root.bytes;
 return gh_r406_word(p+0x564)==0x256&&gh_r406_word(p+0x1648)==0x256&&
  gh_r406_word(p+0x1644)==placement->flags&&!gh_r406_word(p+0x164c)&&!p[0x640]&&!p[0x641]&&!p[0x1650]&&!p[0x1651]&&
  gh_r406_word(p+0x118)==0x3f8ccccd&&p[0x17c3]<=1&&!gh_r406_word(p+0x6ec);
}
/* 214F88/215040 use the literal EM56 rear-evade rows. */
static inline int gh_em56_rear_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r406_ranged_binding(b) || blend != 3 || b->resource_bytes < 0x2b98)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r406_word(p + 0x2f4) & 0xffffu) != 0xa00 || p[0x2f6] > 1 || p[0x2f7] > 1 ||
      flags != (0x40u | 2u * p[0x17c3]))
    return 0;
  const unsigned rows[2] = {0x2b8c, 0x25d4};
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = rows[i], delta = (!i && (gh_r406_word(p + 0x16d4) & 0x04000000u)) ? 8 : 4;
    if (mot == gh_r406_word(b->resource + row) && seq == gh_r406_word(b->resource + row + delta) &&
        start == (p[0x2f7] ? 0
                  : i      ? 0x40000000u
                           : 0x3f800000u))
      return 1;
  }
  return 0;
}
/* 226C70..226EF8: three actual EM56 pairs, t1=0 releases the prior clip. */
static inline int gh_r406_ranged_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t seq,uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_r406_ranged_binding(b)||start||blend!=10)return 0;
 const uint8_t*p=b->model->root.bytes;const size_t row=gh_r406_ranged_row(p[0x2f7]);
 return row&&(gh_r406_word(p+0x2f4)&0xffffu)==0x2300&&p[0x2f6]<=1&&flags==2u*p[0x17c3]&&
  motion==gh_r406_word(b->resource+row)&&seq==gh_r406_word(b->resource+row+4);
}
static inline int gh_actor_motion_bound_r406_ranged(const gh_actor_motion*m)
{
 if(!m||!gh_r406_ranged_binding(&m->b)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
    m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
    !gh_r406_ranged_parameters(&m->b,m->motion.offset,m->sequence_offset,m->start_frame_bits,m->blend_frames,m->flags))return 0;
 const gh_actor_motion_invocation*c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
  c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&c->motion_offset==m->motion.offset&&
  c->candidate_offset==m->sequence_offset&&!c->start_frame_bits&&c->blend_frames==10&&c->flags==m->flags;
}
#endif
