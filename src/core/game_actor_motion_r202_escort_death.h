#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT_DEATH_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT_DEATH_H
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r201_wave456.h"
/* R201 appearance14 uses EM08's own MD2 death1760/1768, selected
 * by the same443AC0 native205 leaf25EA54. This is a resource certificate,
 * not an admission for unrelated208 actors or their logical variants. */
static inline int gh_r201_pair205_death_model(const gh_actor_model *m)
{
 if(m&&m->motion_owner&&gh_r201_operator206_resource(&m->motion_owner->b))return 1;
  if (!m || !m->enemy_entry || !m->work || m->work->room != 0x201 ||
      !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = e->object.view.bytes;
  return p && e->object.view.size >= 0x1898 && m == &e->initialize.model.model && m->work == e->b.work &&
         m->root.bytes == p && m->parts_ready && m->part_count &&
         gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) && e->request.object_kind == 0x208 &&
         e->request.dependency_kind == 0x205 && !e->request.dependency_flags &&
         e->request.entry_number >= 2 && e->request.entry_number <= 3 && e->request.appearance == 14 &&
         e->request.flags == 0x40020000u && e->initialize.model.occurrence == 2 &&
         e->resource.file_extent == 4093120u && (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x208 &&
         gh_r202_entry_word(p + 0x564) == 0x205 && gh_r202_entry_word(p + 0x1644) == e->request.flags &&
         gh_r202_entry_word(p + 0x1648) == 0x205 && !gh_r202_entry_word(p + 0x164c) && p[0x1650] == 14 &&
         p[0x1651] == e->request.entry_number &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number;
}
/* The two authored203/205 MD2 attendants use443AC0[0]->25EA54. */
static inline int gh_r202_escort_death_ledger(const gh_actor_motion *m)
{
 if(!m||!m->b.model||!m->b.model->enemy_entry)return 0;
 const gh_enemy_entry *e=m->b.model->enemy_entry;const uint8_t *p=e->object.view.bytes;const gh_object_view *r=&e->resource;
 return (gh_r202_escort_model(m->b.model,&e->object.view)||gh_r201_pair205_death_model(m->b.model))&&m->b.work==e->b.work&&
  m->b.resource==r->bytes&&r->file_extent_known&&r->file_extent<=r->size&&r->file_extent>=0x1800&&m->b.resource_bytes==r->file_extent&&
  !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&!m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known&&
  !(gh_r202_entry_word(p+0x548)>>16)&&gh_r202_entry_word(p+0x17ac)&&gh_r202_entry_word(p+0x17ac)<=gh_r202_entry_word(p+0x17b4)&&
  (gh_r202_entry_word(p+0x17b4)==3||(gh_r202_entry_word(p+0x17b4)==4&&gh_r201_pair205_death_model(m->b.model)))&&
  !p[0x17c3]&&!p[0x2f7]&&!gh_r202_entry_word(p+0x424)&&!gh_r202_entry_word(p+0x6ec)&&!gh_r202_entry_word(p+0x6f0)&&
  !(gh_r202_entry_word(p+0x16d4)&0x01101000u);
}
static inline int gh_r202_escort_bound_death(const gh_actor_motion *m)
{
 if(!gh_r202_escort_death_ledger(m)||!m->bound||!m->complete||!m->sequence_valid||m->b.model->motion_owner!=m||
  m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=5||m->flags)return 0;
 for(unsigned row=0x1760;row<=0x1768;row+=8)if(m->motion.offset==gh_r202_entry_word(m->b.resource+row)&&m->sequence_offset==gh_r202_entry_word(m->b.resource+row+4))return 1;
 return 0;
}
static inline int gh_r202_escort_death_root(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->enemy_entry||actor!=&model->enemy_entry->object.view)return 0;
 const gh_actor_motion *m=model->motion_owner;const uint8_t *p=actor->bytes;
 if(!gh_r202_escort_bound_death(m)||gh_r202_entry_word(p+0x2f4)!=0x10002u||
  !gh_actor_motion_matches_enemy_call(model->enemy_entry,m,0,1,0)||m->sequence_stage||!m->sequence_effect_gate||
  !(p[0x410]&0x80)||(gh_r202_entry_word(p+0x3ac)>>16)!=1||gh_r202_entry_word(p+0x3b0)!=0x258||
  gh_r202_entry_word(p+0x3b4)!=UINT32_MAX||gh_r202_entry_word(p+0x3b8)!=0x100)return 0;
 const unsigned first=m->sequence_offset==gh_r202_entry_word(m->b.resource+0x1764)?27u:23u;
 if(m->sequence_offset>m->b.resource_bytes||m->b.resource_bytes-m->sequence_offset<0x20)return 0;
 const uint8_t *seq=m->b.resource+m->sequence_offset;if(memcmp(seq,"SEQ\0",4)||seq[0x1c]!=1)return 0;
 uint16_t off,count;memcpy(&off,seq+0x14,2);memcpy(&count,seq+0x16,2);
 if(count!=1||off<0x20||off>m->b.resource_bytes-m->sequence_offset||m->b.resource_bytes-m->sequence_offset-off<12)return 0;
 const uint8_t record[]={255,255,255,255,(uint8_t)first,0,0x80,0x58,2,0,1,0};
 return !memcmp(seq+off,record,12)&&!memcmp(p+0x41c,&m->sequence_time,4)&&isfinite(m->sequence_time)&&isfinite(m->sequence_window)&&
  m->sequence_window>0&&m->sequence_time>=(float)first&&m->sequence_time<(float)first+m->sequence_window;
}
#endif
