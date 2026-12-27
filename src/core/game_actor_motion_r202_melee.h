#ifndef GH_GAME_ACTOR_MOTION_R202_MELEE_H
#define GH_GAME_ACTOR_MOTION_R202_MELEE_H
#include "game_actor_motion_r202_entry.h"
#include <math.h>
#include "game_actor_motion_arena_boss.h"
#include "game_actor_sequence.h"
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
/* Stun, impact and local 2A playback see the same pre-reaction C1.
 * The attack can only be interrupted at the original ordinary intervals. */
static inline int gh_r202_interruptible_melee(const gh_actor_motion *m,const uint8_t *p)
{
 if(!m||!m->b.model||m->b.model->root.bytes!=p||!gh_actor_motion_bound_r202_melee(m,0x15))return 0;
 const unsigned interval=gh_r202_entry_word(p+0x3ac)&0xffffu;
 return !m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&
    isfinite(m->sequence_time)&&m->sequence_time>=0&&m->sequence_time<(float)m->motion.frames-1&&
    (interval==0||interval==0x800);
}
/*2264D4's own19AC charge can receive ordinary Square in its actual
 *SEQ0 window. Preserve this same complete C1 after20BB9C publishes02. */
static inline int gh_r202_interruptible_charge22(const gh_actor_motion *m, const uint8_t *p)
{
  if (!m || !p || !gh_actor_motion_r202_entry_owner(&m->b) || m->b.model->root.bytes != p || !m->bound ||
      !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      m->motion.frames != 157 || m->motion.offset != gh_r202_entry_word(m->b.resource + 0x19ac) ||
      m->sequence_offset != gh_r202_entry_word(m->b.resource + 0x19b0) || m->start_frame_bits ||
      m->blend_frames != 10 || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->step_stage ||
      m->sequence_stage || m->sequence_pending || !isfinite(m->sequence_time) || m->sequence_time < 0 ||
      m->sequence_time >= 156 || !isfinite(m->sequence_window) || m->sequence_window < 0 ||
      (gh_r202_entry_word(p + 0x3ac) & 0xffffu))
    return 0;
  uint16_t count, observed;
  const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return records && count == 2 && !observed &&
         !gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window);
}
static inline int gh_r202_square_result(const gh_actor_motion *m,const uint8_t *p)
{
 return ((gh_r202_idle_call(m,p)&&!(gh_r202_entry_word(p+0x3ac)&0xffffu))||
    gh_r202_interruptible_melee(m,p)||gh_r202_interruptible_charge22(m,p))&&gh_r202_square_debit(p);
}
/* 235044 selects 1A58 with the regular or rank-five sequence. */
static inline int gh_actor_motion_bound_r202_grab(const gh_actor_motion *m)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||m->b.resource_bytes<0x1a64||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t *p=m->b.model->root.bytes,*r=m->b.resource;
 return p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&m->motion.offset==gh_r202_entry_word(r+0x1a58)&&
    (m->sequence_offset==gh_r202_entry_word(r+0x1a5c)||m->sequence_offset==gh_r202_entry_word(r+0x1a60));
}
/* 235DB8 starts a new pair on entry, failed escape or successful escape.
 * Each completed C1 remains valid until the next bind, even after a phase change. */
static inline int gh_actor_motion_bound_r202_hold(const gh_actor_motion *m,unsigned phase)
{
 if(!m||(phase!=1&&phase!=3&&phase!=5)||!gh_actor_motion_r202_entry_owner(&m->b)||
    m->b.resource_bytes<0x1a7c||!gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,0,1,0)||
    m->blend_frames!=(phase==1?0u:3u))return 0;
 const uint8_t *row=m->b.resource+0x1a64+4u*(phase-1);
 return m->motion.offset==gh_r202_entry_word(row)&&m->sequence_offset==gh_r202_entry_word(row+4);
}
/* 226AE0 selects the short or long ranged pair by variant, independent
 * of rank. 226F00 releases the previous sequence. */
static inline int gh_actor_motion_bound_r202_ranged(const gh_actor_motion *m,unsigned variant)
{
 if(!m||variant>1||!gh_actor_motion_r202_entry_owner(&m->b)||m->b.resource_bytes<0x19d0||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t *p=m->b.model->root.bytes,*row=m->b.resource+(variant?0x19a4:0x19c8);
 return p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&m->motion.offset==gh_r202_entry_word(row)&&
    m->sequence_offset==gh_r202_entry_word(row+4);
}
/* 2264D4 uses the same EM50 brace row in R104 and R202.
 * 2264F4 and 22684C clear t1, so 2A85B8 releases the old SEQ. */
static inline int gh_r202_em50_row(const gh_actor_motion *m,size_t offset)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t *p=m->b.model->root.bytes,*r=m->b.resource;
 return p[0x17c3]<=1&&m->flags==2u*p[0x17c3]&&(offset==0x19ac||offset==0x19b4)&&
    m->motion.offset==gh_r202_entry_word(r+offset)&&m->sequence_offset==gh_r202_entry_word(r+offset+4);
}
static inline int gh_actor_motion_bound_r202_brace(const gh_actor_motion *m)
{
 return gh_r202_em50_row(m,0x19b4);
}
/* 43AD8C/43B01C share EM50's original one-draw recovery.
 * Keep the completed C1 as the source after the action byte changes. */
static inline int gh_actor_motion_bound_r202_recovery(const gh_actor_motion *m)
{
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||
    !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t *p=m->b.model->root.bytes,*r=m->b.resource;
 if(p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 for(size_t off=0x1a30;off<=0x1a40;off+=8)
  if(m->motion.offset==gh_r202_entry_word(r+off)&&m->sequence_offset==gh_r202_entry_word(r+off+4))return 1;
 return 0;
}
#endif
