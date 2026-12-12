/* Private shared capability for218C48/23F970 and26AB20; no guest state. */
#ifndef GH_REGISTERED_EXCHANGED_PICKUP_H
#define GH_REGISTERED_EXCHANGED_PICKUP_H
#include "game_enemy_entry.h"
#include "game_actor_motion.h"
#include <string.h>
static inline uint32_t gh_pickup_word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
static inline int gh_registered_exchanged_owner_mode(const gh_enemy_entry *e,const gh_actor_motion *m,unsigned mode)
{
 if(!e||!m||!e->object.view.bytes)return 0;
 const uint8_t *p=e->object.view.bytes;
 return e->object.view.size>0x17c3&&gh_pickup_word(p+0x564)==0x227&&(mode==6||mode==8)&&gh_pickup_word(p+0x16c4)==mode&&
  m->b.model==&e->initialize.model.model&&m->b.work==e->b.work&&m->b.resource==e->resource.bytes&&
  e->request.object_kind==0x202&&e->request.dependency_kind==0x200&&e->request.dependency_flags==1&&
  e->initialize.model.occurrence==0&&p[0x1650]==e->request.appearance&&gh_pickup_word(p+0x1644)==e->request.flags&&
  gh_enemy_entry_model_has_registered_resource(m->b.model)&&m->b.resource_bytes==e->resource.file_extent&&
  e->resource.file_extent>=0x490;
}
static inline int gh_registered_exchanged_pickup_owner(const gh_enemy_entry *e,const gh_actor_motion *m)
{
 return gh_registered_exchanged_owner_mode(e,m,8);
}
static inline int gh_registered_exchanged_pickup_clip(const gh_enemy_entry *e,const gh_actor_motion *m)
{
 if(!gh_registered_exchanged_pickup_owner(e,m))return 0;
 const uint8_t *p=e->object.view.bytes;const gh_actor_motion_invocation *c=&m->original_call;
 return gh_pickup_word(p+0x2f4)==0x00017300&&m->bound&&m->complete&&m->sequence_valid&&
  m->b.model->motion_owner==m&&m->motion.bytes==e->resource.bytes&&m->motion.size==e->resource.file_extent&&
  m->motion.offset==gh_pickup_word(e->resource.bytes+0x488)&&m->sequence_offset==gh_pickup_word(e->resource.bytes+0x48c)&&
  !m->start_frame_bits&&m->blend_frames==3&&m->flags==(p[0x17c3]?2u:0u)&&
  c->complete&&c->release_previous&&c->model==m->b.model&&c->work==e->b.work&&
  c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
  c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
  !c->start_frame_bits&&c->blend_frames==3&&c->flags==m->flags;
}
#endif
