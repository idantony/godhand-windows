#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT_H
#include "game_actor_motion_r202_entry.h"
#include <math.h>
/* Runtime205 retains the actual constructor203 MD2 resource. This stable
 * owner is independent of the later action; capture its resource at birth. */
static inline int gh_r202_escort_model(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_enemy_entry_model_has_registered_resource(m)||!a||a!=&m->enemy_entry->object.view)return 0;
 const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=a->bytes;
 return a->size>=0x1898&&m==&e->initialize.model.model&&m->root.bytes==p&&m->work==e->b.work&&
  gh_enemy203_is_r202_entry(&e->request,m->work->room)&&e->request.entry_number&&
  e->initialize.model.occurrence==2&&m->parts_ready&&m->part_count&&
  a->original_vtable214==0x4479c8&&gh_r202_entry_word(p+0x214)==0x4479c8&&
  (gh_r202_entry_word(p+0x2fc)>>16)==0x203&&gh_r202_entry_word(p+0x564)==0x205&&
  gh_r202_entry_word(p+0x1644)==0x04000000u&&gh_r202_entry_word(p+0x1648)==0x205&&
  !gh_r202_entry_word(p+0x164c)&&!p[0x1650]&&p[0x1651]==e->request.entry_number&&
  (uint16_t)gh_r202_entry_word(p+0x640)==e->request.entry_number;
}
/* MD2 uses the same local attack sound on the standing punch and the
 * close finish of 216760. Both publish an unsplit Take through PL00. */
static inline int gh_r202_escort_strike(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_r202_escort_model(m,a))return 0;
 const gh_enemy_entry*e=m->enemy_entry;
 const gh_actor_motion*t=m->motion_owner;
 const uint8_t*p=a->bytes;
 const uint32_t state=gh_r202_entry_word(p+0x2f4);
 const int punch=state==0x11500;
 const size_t row=punch?0x15dc:0x1658;
 const gh_object_view*r=&e->resource;
 return (punch||state==0x50d00)&&!p[0x17c3]&&!gh_r202_entry_word(p+0x6ec)&&
   t&&t->b.model==m&&t->b.work==m->work&&t->b.resource==r->bytes&&t->b.resource_bytes==r->file_extent&&
   r->file_extent>=row+8&&t->motion.offset==gh_r202_entry_word(r->bytes+row)&&
   t->sequence_offset==gh_r202_entry_word(r->bytes+row+4)&&!t->start_frame_bits&&
   t->blend_frames==(punch?10:3)&&gh_actor_motion_matches_enemy_call(e,t,0,1,0);
}
/* 2289B8 uses consecutive MD2 clips. The Heat-5 sequence lives in
 * the third column of each row. Both publish Give37 with no override. */
static inline int gh_r202_escort_combo(const gh_actor_model*m,const gh_title_player_view*a,int second)
{
 if(!gh_r202_escort_model(m,a))return 0;
 const gh_actor_motion*t=m->motion_owner;
 const gh_enemy_entry*e=m->enemy_entry;
 const size_t row=second?0x1604:0x15f8;
 const uint8_t*r=e->resource.bytes;
 return !a->bytes[0x17c3]&&!gh_r202_entry_word(a->bytes+0x6ec)&&
   gh_actor_motion_matches_enemy_call(e,t,0,1,0)&&t->blend_frames==(second?1:3)&&
   t->b.resource_bytes>=row+12&&t->motion.offset==gh_r202_entry_word(r+row)&&
   (t->sequence_offset==gh_r202_entry_word(r+row+4)||t->sequence_offset==gh_r202_entry_word(r+row+8));
}
/* Both calls attach CORE58:2 to part zero. 15A8 schedules the dust
 * at frame 19 and 15C8 starts it on the first recovery sample. */
static inline int gh_r202_escort_evade_root(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_r202_escort_model(m,a))return 0;
 const gh_actor_motion*t=m->motion_owner;const gh_enemy_entry*e=m->enemy_entry;const gh_object_view*r=&e->resource;const uint8_t*p=a->bytes;
 const uint32_t state=gh_r202_entry_word(p+0x2f4);
 const int recovery=state==0x70d00u;
 if(!recovery&&state!=0x01010a00u&&state!=0x10a00u)return 0;
 const size_t row=recovery?0x15c4:0x15a4;
 const unsigned flags=recovery?0u:0x40u;
 const float frame=recovery?0.0f:19.0f;
 if(!t||t->b.model!=m||t->b.work!=e->b.work||!t->bound||!t->complete||!t->sequence_valid||
  t->b.resource!=r->bytes||t->b.resource_bytes!=r->file_extent||t->motion.bytes!=r->bytes||t->motion.size!=r->file_extent||
  r->file_extent<row+8||t->motion.offset!=gh_r202_entry_word(r->bytes+row)||t->sequence_offset!=gh_r202_entry_word(r->bytes+row+4)||
  !gh_actor_motion_matches_enemy_call(e,t,0x40,1,state==0x10a00u?0x40800000u:0u)||t->blend_frames!=3||t->flags!=flags||
  p[0x17c3]||gh_r202_entry_word(p+0x6ec)||gh_r202_entry_word(p+0x6f0)||
  !(gh_r202_entry_word(p+0x548)>>16)||
  t->b.borrowed_resource_owner||t->b.borrowed_resource_entry||t->b.borrowed_resource_pools||t->b.borrowed_resource_handle||t->b.borrowed_resource_snapshot_known||
  t->sequence_offset>r->file_extent||r->file_extent-t->sequence_offset<0x20)return 0;
 const uint8_t*s=r->bytes+t->sequence_offset;uint16_t off,count;memcpy(&off,s+0x14,2);memcpy(&count,s+0x16,2);
 if(memcmp(s,"SEQ\0",4)||s[0x1c]!=1||count!=1||off<0x20||off>r->file_extent-t->sequence_offset||r->file_extent-t->sequence_offset-off<12)return 0;
 static const uint8_t record[]={255,255,255,255,19,0,0x80,0x58,2,0,1,0};
 static const uint8_t landing[]={255,255,255,255,0,0,0,0x58,2,0,1,0};
 return !memcmp(s+off,recovery?landing:record,12)&&!t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&
  (gh_r202_entry_word(p+0x3ac)>>16)==1&&gh_r202_entry_word(p+0x3b0)==0x258&&gh_r202_entry_word(p+0x3b4)==UINT32_MAX&&gh_r202_entry_word(p+0x3b8)==0x100&&
  !memcmp(p+0x41c,&t->sequence_time,4)&&isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&t->sequence_window>0&&t->sequence_time>=frame&&t->sequence_time<frame+t->sequence_window;
}
#endif
