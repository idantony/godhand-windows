#ifndef GH_GAME_ACTOR_MOTION_R302_DEATH_H
#define GH_GAME_ACTOR_MOTION_R302_DEATH_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r302_death_word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
/* Real EMS0 EM52 occurrence0, independent of the later AI state. */
static inline int gh_r302_death_binding(const gh_actor_motion *m)
{
 if(!m||!m->b.model||!m->b.model->enemy_entry)return 0;
 const gh_enemy_entry *e=m->b.model->enemy_entry;const gh_object_view *r=&e->resource;const uint8_t *p=e->object.view.bytes;
 return gh_enemy_entry_model_has_registered_resource(m->b.model)&&m->b.model==&e->initialize.model.model&&
  e->b.work&&gh_enemy252_is_r302_entry(&e->request,e->b.work->room)&&!e->initialize.model.occurrence&&
  e->object.view.size>=0x186c&&m->b.model->root.bytes==p&&m->b.work==e->b.work&&m->b.model->work==e->b.work&&
  r->file_extent_known&&r->file_extent<=r->size&&r->file_extent>=0x24fc&&m->b.resource==r->bytes&&m->b.resource_bytes==r->file_extent&&
  !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_handle&&
  !m->b.borrowed_resource_pools&&!m->b.borrowed_resource_snapshot_known&&
  gh_r302_death_word(p+0x1644)==e->request.flags&&gh_r302_death_word(p+0x1648)==0x252&&!gh_r302_death_word(p+0x164c)&&
  !p[0x1650]&&!p[0x1651]&&!p[0x17c3]&&gh_r302_death_word(p+0x564)==0x252&&
  !(gh_r302_death_word(p+0x640)&65535u);
}
static inline int gh_r302_death_ledger(const gh_actor_motion *m)
{
 if(!gh_r302_death_binding(m))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 return !(gh_r302_death_word(p+0x548)>>16)&&gh_r302_death_word(p+0x17ac)&&gh_r302_death_word(p+0x17ac)<=3&&
  gh_r302_death_word(p+0x17b4)==3&&!gh_r302_death_word(p+0x424)&&!p[0x2f7]&&
  !gh_r302_death_word(p+0x6ec)&&!gh_r302_death_word(p+0x6f0)&&
  (gh_r302_death_word(p+0x16d4)&0x10101000u)==0x1000u;
}
static inline int gh_r302_bound_death(const gh_actor_motion *m)
{
 if(!gh_r302_death_ledger(m)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
  m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=5||m->flags)return 0;
 for(unsigned row=0x1338;row<=0x1340;row+=8)if(m->motion.offset==gh_r302_death_word(m->b.resource+row)&&
  m->sequence_offset==gh_r302_death_word(m->b.resource+row+4))return 1;
 return 0;
}
#endif
