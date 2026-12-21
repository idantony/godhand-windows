#ifndef GH_GAME_ACTOR_MOTION_R202_MELEE_H
#define GH_GAME_ACTOR_MOTION_R202_MELEE_H
#include "game_actor_motion_r202_entry.h"
static inline int gh_r202_melee_pair_words(const gh_actor_motion_bindings *b,unsigned action,size_t motion,size_t sequence)
{
 if(!gh_actor_motion_r202_entry_owner(b))return 0;
 const uint8_t *r=b->resource;
 if(action==0x16)return motion==gh_r202_entry_word(r+0x19bc)&&
  (sequence==gh_r202_entry_word(r+0x19c0)||sequence==gh_r202_entry_word(r+0x19c4));
 if(action!=0x15)return 0;
 return (motion==gh_r202_entry_word(r+0x1974)&&(sequence==gh_r202_entry_word(r+0x197c)||sequence==gh_r202_entry_word(r+0x1980)))||
  (motion==gh_r202_entry_word(r+0x19d0)&&(sequence==gh_r202_entry_word(r+0x19d4)||sequence==gh_r202_entry_word(r+0x19dc)))||
  (motion==gh_r202_entry_word(r+0x19e0)&&sequence==gh_r202_entry_word(r+0x19e4))||
  (motion==gh_r202_entry_word(r+0x924)&&sequence==gh_r202_entry_word(r+0x928));
}
static inline int gh_actor_motion_r202_melee_parameters(const gh_actor_motion_bindings *b,size_t motion,size_t sequence,
 uint32_t start,uint32_t blend,uint16_t flags)
{
 if(!gh_actor_motion_r202_entry_owner(b)||start||blend!=10)return 0;
 const uint8_t *p=b->model->root.bytes;uint16_t hp;memcpy(&hp,p+0x54a,2);
 const unsigned mode=(gh_r202_entry_word(p+0x2f4)&0xffffu)>>8;
 return !p[0x2f4]&&(mode==0x15||mode==0x16)&&p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]<=1&&
  hp&&hp<0x8000u&&!gh_r202_entry_word(p+0x6ec)&&flags==2u*p[0x17c3]&&
  gh_r202_melee_pair_words(b,mode,motion,sequence);
}
static inline int gh_actor_motion_bound_r202_melee(const gh_actor_motion *m,unsigned action)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||!m->bound||!m->complete||!m->sequence_valid||
  m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
  m->b.model->root.bytes[0x17c3]>1||m->flags!=2u*m->b.model->root.bytes[0x17c3]||m->blend_frames!=10||m->start_frame_bits)return 0;
 return gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)&&
  gh_r202_melee_pair_words(&m->b,action,m->motion.offset,m->sequence_offset);
}
/* 43AD8C/43B01C share EM50's original one-draw recovery.
 * Keep the completed C1 as the source after the action byte changes. */
static inline int gh_actor_motion_bound_r202_recovery(const gh_actor_motion *m)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,0,0)||m->blend_frames!=10)return 0;
 const uint8_t *p=m->b.model->root.bytes,*r=m->b.resource;
 if(p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 for(size_t off=0x1a30;off<=0x1a40;off+=8)
  if(m->motion.offset==gh_r202_entry_word(r+off)&&m->sequence_offset==gh_r202_entry_word(r+off+4))return 1;
 return 0;
}
#endif
