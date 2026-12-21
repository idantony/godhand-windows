#ifndef GH_GAME_ACTOR_MOTION_R202_ENTRY_H
#define GH_GAME_ACTOR_MOTION_R202_ENTRY_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r202_entry_word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static inline int gh_actor_motion_r202_entry_owner(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;const uint8_t *p=e->object.view.bytes;
 const gh_object_view *r=&e->resource;
 return gh_enemy203_is_r202_entry(&e->request,b->work->room)&&!e->request.entry_number&&
  b->work==e->b.work&&b->model==&e->initialize.model.model&&b->model->root.bytes==p&&
  e->initialize.model.occurrence==1&&e->object.view.size>=0x186c&&e->object.view.original_vtable214==0x4479c8&&
  gh_r202_entry_word(p+0x214)==0x4479c8&&(gh_r202_entry_word(p+0x2fc)>>16)==0x203&&
  gh_r202_entry_word(p+0x564)==0x251&&gh_r202_entry_word(p+0x1648)==0x251&&
  !gh_r202_entry_word(p+0x1644)&&!gh_r202_entry_word(p+0x164c)&&p[0x1650]==11&&!p[0x1651]&&
  r->kind==0x203&&r->file_extent_known&&r->file_extent>=0x1a58&&r->file_extent<=r->size&&
  b->resource==r->bytes&&b->resource_bytes==r->file_extent&&
  !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&!b->borrowed_resource_handle&&
  !b->borrowed_resource_snapshot_known;
}
/* Give07 against the issued idle clip. Check the command again before
 * queuing the impact, since Take has already changed the state bytes. */
static inline int gh_r202_idle_call(const gh_actor_motion *m,const uint8_t *p)
{
 if(!m||!p||!gh_actor_motion_r202_entry_owner(&m->b)||m->b.model->root.bytes!=p||
    p[0x17c3]>1||m->flags!=2u*p[0x17c3]||m->blend_frames!=10||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0))return 0;
 return m->motion.offset==gh_r202_entry_word(m->b.resource+0x18f0)&&
    m->sequence_offset==gh_r202_entry_word(m->b.resource+0x18f4);
}
static inline int gh_r202_square_result(const gh_actor_motion *m,const uint8_t *p)
{
 if(!gh_r202_idle_call(m,p))return 0;
 const uint32_t before=gh_r202_entry_word(p+0x17ac),life=gh_r202_entry_word(p+0x548);
 const uint32_t hp=life>>16;
 return before&&before<=(life&0xffffu)&&gh_r202_entry_word(p+0x17b4)==3&&
    hp==(before>3?before-3:0)&&gh_r202_entry_word(p+0x2f4)==(hp?1u:2u);
}
/* Original2412A8 opens1A50 at0/blend3; phase2 opens18F0 at10/blend0. */
static inline int gh_actor_motion_bound_r202_entry(const gh_actor_motion *m)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||!m->bound||!m->complete||!m->sequence_valid||
  m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes)return 0;
 const uint8_t *p=m->b.model->root.bytes;
 if((gh_r202_entry_word(p+0x2f4)&0xff00ffffu)!=0x7700u)return 0;
 const unsigned phase=p[0x2f6];if(phase!=1&&phase!=2&&phase!=3)return 0;
 const size_t row=phase==3?0x18f0:0x1a50;const uint32_t start=phase==3?0x41200000u:0;
 const unsigned blend=phase==3?0:3;const gh_actor_motion_invocation *c=&m->original_call;
 return m->motion.offset==gh_r202_entry_word(m->b.resource+row)&&m->sequence_offset==gh_r202_entry_word(m->b.resource+row+4)&&
  m->start_frame_bits==start&&m->blend_frames==blend&&!m->flags&&c->complete&&c->release_previous&&
  c->model==m->b.model&&c->work==m->b.work&&c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
  c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
  c->start_frame_bits==start&&c->blend_frames==blend&&!c->flags;
}
#endif
