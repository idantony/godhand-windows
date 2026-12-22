#ifndef GH_GAME_ACTOR_MOTION_LATE_TAKE_H
#define GH_GAME_ACTOR_MOTION_LATE_TAKE_H
#include "game_enemy_late_boss.h"
#include "game_enemy_actor.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_r806_melee.h"
#include <math.h>
#include <string.h>
static inline uint32_t gh_late_take_word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static inline uint16_t gh_late_take_half(const uint8_t*p){uint16_t n;memcpy(&n,p,2);return n;}
static inline const gh_late_boss*gh_late_take_profile(const gh_actor_model*m)
{
 if(!m||m->native_identity!=m||!m->enemy_entry||!m->work||!gh_enemy_entry_model_has_registered_resource(m))return NULL;
 const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=m->root.bytes;
 const gh_late_boss*b=gh_late_boss_placement(&e->request,m->work->room);
 const int em56=b&&b->kind==0x256&&b->dependency==0x256&&m->work->room==0x806;
 const int em6a=b&&b->kind==0x26a&&b->dependency==0x26a&&m->work->room==0x801;
 if(!b||(!em6a&&!em56&&((b->kind!=0x260&&b->kind!=0x264)||(b->dependency!=0x260&&b->dependency!=0x250&&b->dependency!=0x264)))||
  m!=&e->initialize.model.model||m->root.bytes!=e->object.view.bytes||m->root.size<0x1944||
  e->initialize.model.occurrence!=(b->dependency==0x250)||m->work!=e->b.work||m->pools!=e->b.pools||
  gh_late_take_word(p+0x214)!=0x4479c8||e->object.view.original_vtable214!=0x4479c8||gh_late_take_half(p+0x2fe)!=b->kind||
  gh_late_take_word(p+0x564)!=b->dependency||gh_late_take_word(p+0x1644)!=b->flags||
  gh_late_take_word(p+0x1648)!=b->dependency||gh_late_take_word(p+0x164c)||
  gh_late_take_half(p+0x640)!=b->stamp||p[0x1650]!=b->appearance||p[0x1651]!=b->stamp||
  gh_late_take_word(p+0x118)!=b->scale||p[0x17c3]||memcmp(p+0x17b8,b->selectors,6)||
  gh_late_take_word(p+0x6ec)||gh_late_take_word(p+0x6f0))return NULL;
 return b;
}
/* Both wait selectors use the EM60 23BFB0 quartet or the EM64
 * 23C018 fixed pair, or the EM6A landing and wait clips. Validate the live clip and sequence together. */
static inline unsigned gh_late_wait_pair(const gh_actor_motion *m,unsigned dep)
{
 const uint8_t *r=m->b.resource;
 if(!r||(dep!=0x260&&dep!=0x264&&dep!=0x26a))return 0;
 const unsigned first=dep==0x26a?0x3d54:dep==0x264?0x33b8:0x31c4;
 const unsigned end=dep==0x26a?0x3d64:dep==0x264?0x33c0:0x31e4;
 if(m->b.resource_bytes<end)return 0;
 for(unsigned i=first;i<end;i+=8)
  if(m->motion.offset==gh_late_take_word(r+i)&&m->sequence_offset==gh_late_take_word(r+i+4))return i;
 return 0;
}
/* The unchanged own C1 remains the impact/death producer after Take writes0200. */
/* 26EE40 commits the attack or grab on the last idle update. Until
 * Move issues the new clip, a contact still belongs to the 25AC pair. */
static inline int gh_em56_square_state(uint32_t state, int melee_clip)
{
  if (melee_clip)
    return state == 0x11500u;
  return state == 0x10000u || state == 0x1500u || state == 0x1600u || state == 0x4b00u;
}
static inline int gh_late_square_call(const gh_actor_motion*m)
{
 if(!m)return 0;const gh_late_boss*b=gh_late_take_profile(m->b.model);if(!b)return 0;
 const uint8_t*p=m->b.model->root.bytes,*r=m->b.resource;const size_t n=m->b.resource_bytes;
 unsigned row=b->dependency==0x26a?0x3d3c:b->dependency==0x256?0x25ac:b->dependency==0x250?0x1a48:b->dependency==0x264?0x326c:0x3048;
 const unsigned blend=b->dependency==0x250?0:10;
 unsigned sequence_delta=4;
 /* A hit can interrupt EM56 after 21EEEC has issued either sequence. */
 if(b->dependency==0x256&&n>=0x2af0){
  for(unsigned i=0;i<GH_EM56_MELEE_COUNT;i++)for(unsigned delta=4;delta<=8;delta+=4)
   if(m->motion.offset==gh_late_take_word(r+gh_em56_melee_rows[i])&&m->sequence_offset==gh_late_take_word(r+gh_em56_melee_rows[i]+delta)){
    row=gh_em56_melee_rows[i];sequence_delta=delta;
   }
 }
 const unsigned wait=gh_late_wait_pair(m,b->dependency);
 if(wait){row=wait;sequence_delta=4;}
 if(row+sequence_delta+4>n||m->blend_frames!=blend||!gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0)||
  m->motion.offset!=gh_late_take_word(r+row)||m->sequence_offset!=gh_late_take_word(r+row+sequence_delta)||
  m->step_stage||m->sequence_stage||m->sequence_pending||gh_late_take_half(p+0x3ac)||
  !isfinite(m->sequence_time)||m->sequence_time<0||m->sequence_time>=m->motion.frames||
  !isfinite(m->sequence_window)||m->sequence_window<0)return 0;
 const size_t seq=m->sequence_offset;if(seq>n||n-seq<32||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1c]!=1)return 0;
 const unsigned off=gh_late_take_half(r+seq+0x10),count=gh_late_take_half(r+seq+0x12);
 return off>=32&&off<=n-seq&&count<=(n-seq-off)/8&&
  !gh_actor_sequence_interval_mask(r+seq+off,count,m->sequence_time,m->sequence_window);
}
static inline int gh_late_square_post(const gh_actor_motion*m)
{
 if(!gh_late_square_call(m))return 0;const uint8_t*p=m->b.model->root.bytes;
 const unsigned before=gh_late_take_word(p+0x17ac),hp=gh_late_take_half(p+0x54a);
 return before&&before<=gh_late_take_half(p+0x548)&&gh_late_take_word(p+0x17b4)==3&&
  hp==(before>3?before-3:0)&&gh_late_take_word(p+0x2f4)==(hp?1u:gh_late_take_word(p+0x564)==0x26a?0x1a01u:2u);
}
#endif
