#ifndef GH_GAME_ACTOR_MOTION_R202_CHARGE_H
#define GH_GAME_ACTOR_MOTION_R202_CHARGE_H
#include "game_actor_motion_r202_entry.h"
static inline int gh_r202_charge_model(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_enemy_entry_model_has_registered_resource(m)||!a||a!=&m->enemy_entry->object.view||a->size<0x1898)return 0;
 const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=a->bytes;
 return m==&e->initialize.model.model&&m->root.bytes==p&&m->work==e->b.work&&m->parts_ready&&m->part_count&&
  gh_enemy203_is_r202_entry(&e->request,m->work->room)&&!e->request.entry_number&&e->initialize.model.occurrence==1&&
  a->original_vtable214==0x4479c8&&gh_r202_entry_word(p+0x214)==0x4479c8&&(gh_r202_entry_word(p+0x2fc)>>16)==0x203&&
  gh_r202_entry_word(p+0x564)==0x251&&gh_r202_entry_word(p+0x1648)==0x251&&!gh_r202_entry_word(p+0x1644)&&
  !gh_r202_entry_word(p+0x164c)&&p[0x1650]==11&&!p[0x1651]&&e->resource.kind==0x203&&e->resource.file_extent>=0x974;
}
static inline int gh_r202_charge_row(const gh_actor_motion*m,size_t row,size_t sequence,unsigned blend)
{
 if(!m||!m->b.model||!m->b.model->enemy_entry)return 0;
 return gh_r202_charge_model(m->b.model,&m->b.model->enemy_entry->object.view)&&
  gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0)&&m->blend_frames==blend&&
  m->b.resource_bytes>=sequence+4&&m->motion.offset==gh_r202_entry_word(m->b.resource+row)&&m->sequence_offset==gh_r202_entry_word(m->b.resource+sequence);
}
#endif
