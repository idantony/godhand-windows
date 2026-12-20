#ifndef GH_GAME_ACTOR_MOTION_ARENA_BOSS_H
#define GH_GAME_ACTOR_MOTION_ARENA_BOSS_H
#include "game_actor_motion.h"
#include "game_enemy_recovery_rows.h"
#include <string.h>
#include <fenv.h>

/* Includes the direct cues before 2557F8 publishes phase one. */
int gh_actor_motion_bound_boss_air(const gh_actor_motion *motion);
int gh_actor_motion_bound_twin_radial(const gh_actor_motion *motion);
int gh_actor_motion_bound_twin_wall(const gh_actor_motion *motion);

/* Give1C stores a single 90-point hit, unlike the wall's two contacts. */
static inline int gh_twin_radial_damage(const uint8_t *p)
{
 uint16_t hp,max;uint32_t prior,power;
 memcpy(&max,p+0x548,2);memcpy(&hp,p+0x54a,2);
 memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return hp&&hp<0x8000&&prior<=max&&power==90&&prior==hp+90u;
}

/* The projectile's 80 stays in 17B4. The subsequent wall contact
 * adds ten to the loss before the first 578 sample. */
static inline int gh_twin_wall_damage(const uint8_t *p)
{
 uint16_t hp,max;uint32_t prior,power;
 memcpy(&max,p+0x548,2);memcpy(&hp,p+0x54a,2);
 memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return hp&&hp<0x8000&&prior<=max&&power==80&&prior==hp+90u;
}

/* 258D80 and its local voice retain the incoming body damage after
 * the sender has already moved on to another clip. */
static inline int gh_twin_body_damage(const uint8_t *p)
{
 uint16_t hp,max;uint32_t prior,power;
 memcpy(&max,p+0x548,2);memcpy(&hp,p+0x54a,2);
 memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return hp&&hp<0x8000&&prior<=max&&(power==1||power==10)&&prior==hp+power;
}

/* 20A608 commits 12 or its doubled power to 17B4. 28FCB0 also
 * scales HP loss by 1.5 for mode one during Heat. Retain this ledger
 * after the attack is released, even if Heat expires during the fall. */
static inline int gh_twin_heat_fall_damage(const uint8_t *p)
{
 uint16_t hp,max;uint32_t prior,power;
 memcpy(&max,p+0x548,2);memcpy(&hp,p+0x54a,2);
 memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return p[0x622]==1&&hp&&hp<0x8000&&prior<=max&&
    ((power==24&&prior==hp+36u)||(power==12&&prior==hp+18u));
}

/* The mirror selects the motion. A live 0701, its local voice and the
 * following recovery all retain the same hit. */
static inline int gh_twin_live_fall_damage(const uint8_t *p)
{
 uint16_t hp;uint32_t prior,power;
 memcpy(&hp,p+0x54a,2);memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return (hp&&hp<0x8000&&(power==12||power==24)&&prior==hp+power)||gh_twin_heat_fall_damage(p);
}

/* 4311B8 and 431244 retain the get-up after a live Give07 or Give2A.
 * The new power replaces the preceding knockdown's Give12. */
static inline int gh_twin_rise_damage(const uint8_t *p,unsigned expected)
{
 uint16_t hp,max;uint32_t prior,power;
 memcpy(&hp,p+0x54a,2);memcpy(&max,p+0x548,2);
 memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 return hp&&hp<0x8000&&prior<=max&&(power==4||power==5)&&
    (!expected||power==expected)&&prior==hp+power;
}

static inline int gh_twin_getup_damage(const uint8_t *p)
{
 return gh_twin_live_fall_damage(p)||gh_twin_rise_damage(p,0);
}

/* Give12 can consume fewer than twelve remaining HP. The original
 * Take keeps the pre-hit HP and the full power even after clamping. */
static inline int gh_twin_lethal_fall_damage(const uint8_t *p)
{
 uint16_t hp;uint32_t prior,power;
 memcpy(&hp,p+0x54a,2);memcpy(&prior,p+0x17ac,4);memcpy(&power,p+0x17b4,4);
 /* 20A2F4 permits a follow-up once the three-tick wait expires.
  * That Take records HP zero and 20DA18 preserves the issued fall.
  * 20B798 can also restart 0701 at zero. Move requires the preceding
  * death C1 at entry, then both consumers require the new fall C1. */
 uint32_t state;memcpy(&state,p+0x2f4,4);
 return !hp&&power==12&&prior<=power&&(prior||state==0x00010701u||state==0x0701u);
}

/* Read only completed format-1 SEQ samples. Contact needs the end byte
 * at +436; an attack only needs the sampled time through +41F. */
static inline const uint8_t *gh_twin_sample_intervals(const gh_actor_motion *m,
 const uint8_t *p,int contact,uint16_t *count,uint16_t *flags)
{
 if(!m||!p||!m->b.model||m->b.model->root.bytes!=p||m->b.model->root.size<(contact?0x437:0x420)||
    !m->bound||!m->complete||!m->sequence_valid||m->step_stage||m->sequence_stage||
    m->sequence_pending||memcmp(p+0x41c,&m->sequence_time,4))return NULL;
 const uint8_t *r=m->b.resource;
 const size_t n=m->b.resource_bytes,o=m->sequence_offset;
 if(!r||m->motion.bytes!=r||m->motion.size!=n||m->motion.offset>=n||
    o>n||n-o<0x20||memcmp(r+o,"SEQ\0",4)||r[o+0x1b]!=1)return NULL;
 uint16_t table[2];memcpy(table,r+o+0x10,sizeof(table));
 if(table[0]<0x20||table[0]>n-o||table[1]>(n-o-table[0])/8)return NULL;
 *count=table[1];memcpy(flags,p+0x3ac,2);
 return r+o+table[0];
}

/* 230CE0 binds the adjacent SEQ for either short sweep. A player's
 * rank can change before 26ECD0 and 23E6B0 read the retained sample.
 * The two flags overlap for exactly the first frame of the Give. */
static inline size_t gh_twin_sweep_row(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!interval||count!=2||m->blend_frames!=3||p[0x436]||
    m->b.resource_bytes<0x1b40||m->b.model->root.size<=0x17c3||
    p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 const int fast=m->motion.frames==60;
 if((!fast&&m->motion.frames!=64)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1))return 0;
 const size_t row=fast?0x1b30:0x1b38;
 uint32_t pair[2];memcpy(pair,m->b.resource+row,sizeof(pair));
 const uint16_t first=fast?24:28,last=fast?29:34;
 const uint16_t expected[]={first,last,1,0,0,first,0x10,0};
 if(m->motion.offset!=pair[0]||m->sequence_offset!=pair[1]||memcmp(interval,expected,sizeof(expected)))return 0;
 const unsigned mask=(m->sequence_time<=first?0x10u:0u)|
     (m->sequence_time>=first&&m->sequence_time<=last?1u:0u);
 return flags==mask?row:0;
}

/* A reciprocal hit can lower the player's rank after an attack was
 * issued. Verify the completed sample against the issued speed record. */
static inline int gh_twin_fast_span(const gh_actor_motion *m,unsigned end)
{
 const size_t o=m->sequence_offset,n=m->b.resource_bytes;
 if(!m->b.resource||o>n||n-o<40)return 0;
 const uint8_t *seq=m->b.resource+o;
 uint16_t speed[4];
 memcpy(speed,seq+8,4);
 memcpy(speed+2,seq+32,4);
 return speed[0]==32&&speed[1]==1&&!speed[2]&&speed[3]==end&&end<=m->motion.frames&&
    m->sequence_time>=0&&m->sequence_time<end&&
    m->step_dt>1.0f&&m->step_dt<2.0f&&!memcmp(&m->step_dt,seq+36,4);
}

static inline int gh_twin_fast_sample(const gh_actor_motion *m)
{
 return gh_twin_fast_span(m,m->motion.frames);
}

/* 157C18 adds the sampled delta in round-to-nearest mode, including
 * when the caller is running Move with truncation enabled. Return the
 * cursor before any end clamp or loop wrap. */
static inline int gh_twin_next_cursor(const gh_actor_motion *m,float *out)
{
 if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
      m->step_dt>0&&m->step_dt<=m->motion.frames))return 0;
 fenv_t env;
 if(feholdexcept(&env))return 0;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return 0;}
 volatile float cursor=m->sequence_time+m->step_dt;
 *out=m->step_dt==1?(float)(int)(cursor+0.0001f):cursor;
 return !fesetenv(&env);
}

/* In a completed 2C7FD0 sample the SEQ cue window used the previous
 * rate, then +440 was copied into +3A8 for the following update. Both
 * a unit first window and an already accelerated window occur. Check
 * only a non-wrapping fast span. The caller verifies the row and C0/C1. */
static inline int gh_actor_motion_fast_cursor(const gh_actor_motion *m,const uint8_t *p,unsigned stop)
{
 float next;
 const float unit=1;
 return m&&p&&m->b.model&&m->b.model->root.bytes==p&&m->b.model->root.size>=0x448&&
    gh_twin_fast_span(m,stop)&&(m->sequence_window==1||m->sequence_window==m->step_dt)&&
    m->sequence_rate_bits==0x3f800000u&&!memcmp(p+0x444,&unit,4)&&
    !memcmp(p+0x440,&m->step_dt,4)&&!memcmp(p+0x3a8,&m->step_dt,4)&&
    gh_twin_next_cursor(m,&next)&&next<=m->motion.frames-1&&!memcmp(p+0x430,&next,4);
}

/* 23566C binds 1B50 or 1B54. Both open Give at frame 26 and
 * release the miss at 55. Validate the actual intervals even when
 * neither is active in the completed sample. */
static inline int gh_twin_grab_intervals(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *gates=gh_twin_sample_intervals(m,p,1,&count,&flags);
 static const uint16_t grab[]={26,30,1,0,55,66,0x10,0};
 return gates&&count==2&&!flags&&!memcmp(gates,grab,sizeof(grab))&&
    m->motion.frames==66&&!p[0x436];
}

/* 215C60 issues the rear evade with flag 40. The zero-start EC/F0
 * survives both the pressure cues and the 20D398 change to action 70. */
static inline int gh_twin_rear_evade_sample(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags,span[3];
 const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!interval||count!=1||flags||p[0x436]||m->b.resource_bytes<0xf4||
    m->b.model->root.size<=0x17c3||p[0x17c3]>1||m->flags!=(0x40u|2u*p[0x17c3])||
    m->blend_frames!=3||m->motion.frames!=21||!(m->sequence_time>=0&&m->sequence_time<16)||
    !(m->step_dt>0&&m->step_dt<=20-m->sequence_time))return 0;
 uint32_t pair[2];memcpy(pair,m->b.resource+0xec,sizeof(pair));
 memcpy(span,interval,sizeof(span));
 float next;
 if(!gh_twin_next_cursor(m,&next))return 0;
 return span[0]==16&&span[1]==21&&span[2]==0x10&&m->motion.offset==pair[0]&&
    m->sequence_offset==pair[1]&&!memcmp(p+0x430,&next,4);
}

/* 236190 samples the hold before testing the escape input. The following
 * cursor can already be outside the inclusive SEQ interval. */
static inline int gh_em27_hold_sample(const gh_actor_motion *motion,const uint8_t *a)
{
 uint16_t count,flags,record[3];
 const uint8_t *interval=gh_twin_sample_intervals(motion,a,1,&count,&flags);
 if(!interval||count!=1||flags!=0x10||
    a[0x2f4]!=1||a[0x2f5]!=0x1d||a[0x2f6]||a[0x2f7]!=1)return 0;
 memcpy(record,interval,sizeof(record));
 return record[2]==flags&&motion->sequence_time>=record[0]&&motion->sequence_time<=record[1]&&
    motion->sequence_time<motion->motion.frames;
}

/* 25EDF4 chooses one of two MOT/SEQ pairs with one MT draw. The
 * issued pair, not the current MT position, identifies that choice.
 * Both carry SEQ208 until Step ends and leaves 0102p1. */
static inline int gh_actor_motion_twin_death_sample(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||count!=1||flags!=0x208||p[0x436]||m->b.resource_bytes<0x390||
    m->b.model->root.size<=0x17c3||m->blend_frames!=5||p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 uint32_t pairs[4];memcpy(pairs,m->b.resource+0x380,sizeof(pairs));
 unsigned frames;
 if(m->motion.offset==pairs[0]&&m->sequence_offset==pairs[1])frames=51;
 else if(m->motion.offset==pairs[2]&&m->sequence_offset==pairs[3])frames=61;
 else return 0;
 uint16_t span[4];float next;
 memcpy(span,records,sizeof(span));memcpy(&next,p+0x430,4);
 return m->motion.frames==frames&&!span[0]&&span[1]==frames&&span[2]==flags&&!span[3]&&
    m->sequence_time>=0&&m->sequence_time<frames-1&&next==m->sequence_time+1.0f;
}

/* 22D73C samples 1AE0 before 22D87C changes the phase at a wall.
 * Both queued effects still come from frame zero of that invocation. */
static inline int gh_twin_blocked_lunge(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *spans=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!spans||count!=1||flags!=0x21||m->b.resource_bytes<0x1ae8||m->flags||m->blend_frames||
    m->motion.frames!=11||m->sequence_time!=0||p[0x436])return 0;
 uint16_t interval[4];memcpy(interval,spans,8);
 if(interval[0]||interval[1]!=11||interval[2]!=flags||interval[3]||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known)return 0;
 uint32_t pair[2],next,state;
 memcpy(pair,m->b.resource+0x1ae0,8);memcpy(&next,p+0x430,4);memcpy(&state,p+0x2f4,4);
 const gh_actor_motion_invocation *c=&m->original_call;
 return state==0x103c00u&&next==0x3f800000u&&pair[0]==m->motion.offset&&pair[1]==m->sequence_offset&&
    m->b.model->motion_owner==m&&!m->start_frame_bits&&c->complete&&!c->release_previous&&
    !c->flags&&!c->blend_frames&&!c->start_frame_bits&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
    c->motion_offset==pair[0]&&c->candidate_offset==pair[1];
}

/* 22D88C..22D8B8 starts the last flank motion before the action
 * advances to phase 17. 22D8F4 tests the sampled SEQ20. A hit at
 * frame 12 still belongs to this branch with the cursor already at 13. */
static inline int gh_twin_flank_exit_air(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags,span[4];uint32_t pair[2];float next;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||count!=1||flags!=0x20||m->b.resource_bytes<0x1af0||
    m->flags||m->blend_frames!=3||m->motion.frames!=31||p[0x436])return 0;
 memcpy(pair,m->b.resource+0x1ae8,8);memcpy(span,records,8);memcpy(&next,p+0x430,4);
 return pair[0]==m->motion.offset&&pair[1]==m->sequence_offset&&
    !span[0]&&span[1]==12&&span[2]==flags&&!span[3]&&
    m->sequence_time>=0&&m->sequence_time<=12&&next==m->sequence_time+1;
}

/* 22D4D8 and 22D4E4 bind the flank's 1AD8 recovery. Its two
 * authored Give records remain on the actor after a 20DA18 decision.
 * Callers separately check the issued C1, EMS registration and Take. */
static inline int gh_actor_motion_twin_flank_sample(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||count!=3||m->b.model->root.size<0x1898||m->b.resource_bytes<0x1ae0||
    m->flags||m->blend_frames||p[0x17c3]>1||p[0x1864]||m->motion.frames!=11)return 0;
 /* 22D6B0 advances the phase before 22D6D4 reads the final Give.
  * The next 1AE0 invocation has not run yet. After Take, the same
  * sample may still be bound when the fall or recovery starts. */
 uint32_t state;float next;memcpy(&state,p+0x2f4,4);memcpy(&next,p+0x430,4);
 const int finished=p[0x436]==1&&m->sequence_time==10&&next==10;
 if((p[0x436]&&!finished)||(state==0xe3c00u&&!finished)||
    (state==0xd3c00u&&finished))return 0;
 /* 22D4E4 binds 1AD8 with zero flags. The retained mirror is
  * consumed independently when 253EB8 chooses the next fall. */
 uint32_t pair[2];memcpy(pair,m->b.resource+0x1ad8,8);
 if(pair[0]!=m->motion.offset||pair[1]!=m->sequence_offset)return 0;
 for(unsigned off=0x1870;off<=0x1884;off+=0x14){
    uint32_t give[4];uint16_t cue;
    memcpy(give,p+off,16);memcpy(&cue,p+off+16,2);
    if(give[0]||give[1]!=40||give[2]!=0x3e||give[3]!=UINT32_MAX||cue)return 0;
 }
 /* 20B968 tests 20, not just 04. The movement interval at 5
  * overlaps the active attack and air intervals through sample 10. */
 uint16_t row[12];memcpy(row,records,sizeof(row));
 return !row[0]&&row[1]==10&&row[2]==0x20&&row[4]==5&&row[5]==10&&row[6]==0x10&&
    !row[8]&&row[9]==10&&row[10]==1&&m->sequence_time>=0&&m->sequence_time<=10&&
    flags==(m->sequence_time>=5?0x31:0x21);
}

/* 230FEC binds 1B8 before 231000 starts tracking. The marker at 5
 * releases the partner. Tracking expires before SEQ100 opens at 22.
 * The outgoing Give is active from 25 through 30 inclusive. */
static inline int gh_actor_motion_twin_formation_sample(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||count!=6||m->motion.frames!=61||m->b.model->root.size<=0x186a||
    m->b.resource_bytes<0x1c0||m->blend_frames!=5||p[0x17c3]>1||m->flags!=2u*p[0x17c3]||
    p[0x436]||p[0x1864]||p[0x186a]!=2||!(m->sequence_time>=10&&m->sequence_time<=31))return 0;
 const unsigned frame=(unsigned)m->sequence_time;
 const unsigned expected=0x820u|(frame>=22?0x100u:0u)|(frame>=25&&frame<=30?1u:0u);
 if(flags!=expected)return 0;
 float next;memcpy(&next,p+0x430,4);
 if(next!=m->sequence_time+1.0f)return 0;
 uint32_t pair[2],tracking[4],peer;
 memcpy(pair,m->b.resource+0x1b8,8);memcpy(tracking,p+0x5f0,16);memcpy(&peer,p+0x17a0,4);
 if(pair[0]!=m->motion.offset||pair[1]!=m->sequence_offset||peer||tracking[0]!=(frame<21?21u-frame:0)||
    tracking[1]!=1||tracking[2]!=(tracking[0]>7?tracking[0]-7:0)||tracking[3]!=1)return 0;
 static const uint16_t intervals[][4]={
    {5,6,2,0},{25,30,1,0},{0,31,0x20,0},{22,32,0x100,0},{49,61,0x10,0},{10,31,0x800,0}
 };
 return !memcmp(records,intervals,sizeof(intervals));
}

/* The twins use six of the MD0 short attacks. Keep hit processing
 * and the following movement on the same issued MOT/SEQ pair. */
static inline const gh_em27_short_attack *gh_twin_short_pair(const gh_actor_motion *m,unsigned *variant)
{
 const gh_em27_short_attack *r=gh_em27_short_pair(m->b.resource,m->b.resource_bytes,
     m->motion.offset,m->sequence_offset,variant);
 return r&&r->row!=0x21c&&m->motion.frames==r->frames?r:NULL;
}

/* 21A7F0 gives only EM14 a seventh short attack. 21A84C selects
 * its fast sequence at rank five. The interrupted call survives both
 * 26ECD0 pressure sounds and the following 23E6B0 counter. */
static inline const gh_em27_short_attack *gh_twin_interrupted_strike(
 const gh_actor_motion *m,const uint8_t *p,unsigned *variant)
{
 const gh_em27_short_attack *r=gh_twin_short_pair(m,variant);
 if(r)return r;
 static const gh_em27_short_attack special={0x1b18,56,2,0,{0,0}};
 if(!m->b.resource||m->b.resource_bytes<0x1b24||m->motion.frames!=special.frames||
    !m->b.model||m->b.model->root.bytes!=p||m->b.model->root.size<0x642)return NULL;
 uint32_t dependency,pair[3];uint16_t stamp;
 memcpy(&dependency,p+0x564,4);memcpy(&stamp,p+0x640,2);
 memcpy(pair,m->b.resource+special.row,sizeof(pair));
 if(dependency!=0x214||stamp||m->motion.offset!=pair[0])return NULL;
 if(m->sequence_offset!=pair[1]&&m->sequence_offset!=pair[2])return NULL;
 if(variant)*variant=m->sequence_offset==pair[2];
 return &special;
}

/* The pincer flank uses 1AC8 without releasing the preceding C1.
 * An interrupted pair selects 0301 variant 1. 250210 picks one of
 * the two landing motions, both of which expose the grounded SEQ8. */
static inline int gh_twin_pincer_sample(const gh_actor_motion *m,const uint8_t *p,int landing)
{
 uint16_t count,flags;
 const uint8_t *spans=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!spans||m->b.resource_bytes<(landing?0x570u:0x1ad0u)||
    m->b.model->root.size<=0x17c3||p[0x17c3]>1||m->blend_frames!=(landing?5:0)||
    m->flags!=(landing?2*p[0x17c3]:0)||m->sequence_time<0||
    m->sequence_time>=m->motion.frames)return 0;
 unsigned row=landing?(m->motion.frames==42?0x560:0x568):0x1ac8;
 uint32_t pair[2];memcpy(pair,m->b.resource+row,8);
 if(pair[0]!=m->motion.offset||pair[1]!=m->sequence_offset||
    m->motion.frames!=(landing?(row==0x560?42:40):18)||
    count!=(landing?(row==0x560?3:2):1))return 0;
 unsigned active=0;
 for(unsigned i=0;i<count;i++){
    uint16_t interval[3];memcpy(interval,spans+i*8,6);
    if(m->sequence_time>=interval[0]&&m->sequence_time<=interval[1])active|=interval[2];
 }
 return active==flags&&(landing?(flags&8u)!=0:flags==0x21);
}

/* 4379D0/D4 dispatch to 220388 and 21FF40. The +8 SEQ can advance
 * past a contact before Take, so read +41C even on the last active frame.
 * Once 0701 replaces the action, the retained C1 still owns the SEQ. */
static inline int gh_twin_combo_sample(const gh_actor_motion *m,const uint8_t *p,
 unsigned stamp,int cleared_amplification)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 const size_t row=stamp?0x138:0x1b24;
 if(!records||stamp>1||m->b.resource_bytes<row+12||m->motion.frames!=(stamp?96:78)||
    count!=(stamp?8:6)||m->blend_frames!=10||p[0x436]||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1))return 0;
 if(cleared_amplification){
    if(flags&0x100u)return 0;
    flags|=0x100u;
 }
 uint32_t pair[3];memcpy(pair,m->b.resource+row,12);
 if(pair[0]!=m->motion.offset||(pair[1]!=m->sequence_offset&&pair[2]!=m->sequence_offset))return 0;
 unsigned active=0;
 for(unsigned i=0;i<count;i++){
    uint16_t interval[3];memcpy(interval,records+8*i,6);
    if(interval[0]>interval[1])return 0;
    if(m->sequence_time>=interval[0]&&m->sequence_time<=interval[1])active|=interval[2];
 }
 return active==flags;
}

/* After gh_twin_sample_intervals, check the sampled time and the
 * distinct clamped cursor. The final fast step can cross the end
 * without sampling the last integral frame. */
static inline int gh_twin_terminal_sample(const gh_actor_motion *m,const uint8_t *p,int fast)
{
 const float last=(float)m->motion.frames-1;
 float cursor;memcpy(&cursor,p+0x430,4);
 if((m->motion.flags&1u)||p[0x436]!=1||cursor!=last||
    !(m->sequence_time>=0&&m->sequence_time<=last))return 0;
 float next;
 return (fast?gh_twin_fast_sample(m):(m->step_dt==1&&m->sequence_time==last))&&
    gh_twin_next_cursor(m,&next)&&next>last;
}

/* 221758 steps the combo before 2705D8 changes the action. EM15
 * can be idle at Take with its 138 motion still bound. +41C retains
 * the actual sample while +430 is clamped to the final frame. */
static inline int gh_twin_combo_end(const gh_actor_motion *m,const uint8_t *p,unsigned stamp)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||stamp!=1||count!=8||flags||m->b.resource_bytes<0x144||
    m->motion.frames!=96||m->blend_frames!=10||
    m->b.model->root.size<=0x17c3||p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 uint32_t pair[3];memcpy(pair,m->b.resource+0x138,sizeof(pair));
 const int fast=m->sequence_offset==pair[2];
 if(pair[0]!=m->motion.offset||(!fast&&m->sequence_offset!=pair[1])||
    !gh_twin_terminal_sample(m,p,fast))return 0;
 for(unsigned i=0;i<count;i++){
    uint16_t v[2];memcpy(v,records+8*i,4);
    if(v[0]>v[1]||v[1]>=m->sequence_time)return 0;
 }
 return 1;
}

static inline int gh_twin_amplified_combo(const gh_actor_motion *m,const uint8_t *p,unsigned stamp)
{
 return gh_twin_combo_sample(m,p,stamp,0)&&(p[0x3ad]&1u)&&
    m->sequence_time>=13&&m->sequence_time<=(stamp?60:45);
}

/* 21FD50's fast 1B24 SEQ runs at its authored rate on [9,78).
 * After 223418 latches the first Give, 223434 clears status400.
 * A Heat kick between punches retains SEQ900 and this same C1 through
 * the critical impact. Callers check EMS ownership, C1 and the HP ledger. */
static inline int gh_twin_heat_combo_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(!m||!p||!m->b.model||m->b.model->root.bytes!=p||m->b.model->root.size<=0x17c3||
    !m->b.resource||m->b.resource_bytes<0x1b30||p[0x622]!=1||p[0x17c3]>1||
    m->flags!=2u*p[0x17c3])return 0;
 uint32_t dependency,latch,seq;uint16_t stamp,flags;
 memcpy(&dependency,p+0x564,4);memcpy(&stamp,p+0x640,2);memcpy(&latch,p+0x5fc,4);
 memcpy(&flags,p+0x3ac,2);memcpy(&seq,m->b.resource+0x1b2c,4);
 if(dependency!=0x214||stamp||latch!=1||flags!=0x900||m->sequence_offset!=seq||
    !gh_twin_amplified_combo(m,p,0))return 0;
 const size_t n=m->b.resource_bytes;
 if(seq>n||n-seq<40)return 0;
 uint16_t speed[4];memcpy(speed,m->b.resource+seq+8,4);
 memcpy(speed+2,m->b.resource+seq+32,4);
 float next;
 return speed[0]==32&&speed[1]==1&&speed[2]==9&&speed[3]==78&&
    m->step_dt>1&&m->step_dt<2&&!memcmp(&m->step_dt,m->b.resource+seq+36,4)&&
    !memcmp(p+0x440,&m->step_dt,4)&&gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
}

/* The 21A654 attack and its distance overrides share the 21F658 C1.
 * Rebuild the overlapping SEQ intervals at the last completed sample.
 * EM04 row 144 publishes 940 before the attack and 941 on frame 22.
 * Callers authenticate the EMS owner, C1 and hit packet. */
static inline int gh_actor_motion_twin_attack_window(const gh_actor_motion *m,const uint8_t *p,
 int high_rank,int amplified)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,0,&count,&flags);
 if(!records)return 0;
 unsigned variant;
 const gh_em27_short_attack *r=gh_twin_short_pair(m,&variant);
 if(!r||variant!=(unsigned)high_rank||count!=r->intervals)return 0;
 /* 150 closes SEQ800 after inclusive frame 19, even on a fractional
  * fast sample. SEQ100 remains set before the
  * outgoing Give at 22. Check the actual overlap again below. */
 /* The fast 144 jab has an additional overlap. After 22 the
  * reach bit 800 drops before 100 and Give1 expire at 23. */
 const int late=amplified&&((r->row==0x150&&flags==0x180&&
    m->sequence_time>19&&m->sequence_time<22)||
    (r->row==0x144&&variant&&flags==0x141&&m->sequence_time>22&&m->sequence_time<=23));
 if(!late&&(flags&0x900u)!=(amplified?0x900u:0x800u))return 0;
 unsigned active=0,first_amplified=UINT16_MAX;
 for(unsigned i=0;i<count;++i){
    uint16_t interval[3];memcpy(interval,records+i*8,sizeof(interval));
    if((interval[2]&0x100u)&&interval[0]<first_amplified)first_amplified=interval[0];
    if(m->sequence_time>=interval[0]&&m->sequence_time<=interval[1])active|=interval[2];
 }
 return active==flags&&first_amplified!=UINT16_MAX&&(amplified||m->sequence_time<first_amplified);
}

static inline int gh_actor_motion_twin_attack_sample(const gh_actor_motion *m,const uint8_t *p)
{
 return gh_actor_motion_twin_attack_window(m,p,0,1);
}

/* 230CF8 uses 1B40/1B44 below rank five and 1B48 at rank five.
 * 20A4CC observes the
 * completed SEQ100 interval, including the shared edge with SEQ1.
 * The same interrupted C1 stays attached after 20C8D8 changes state. */
static inline int gh_twin_amplified_thrust(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *records=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!records||m->b.model->root.size<=0x17c3||m->b.resource_bytes<0x1b48||count!=4||
    m->blend_frames!=3||p[0x436]||p[0x17c3]>1||m->flags!=2u*p[0x17c3])return 0;
 uint32_t pair[2];memcpy(pair,m->b.resource+0x1b40,8);
 if(pair[0]!=m->motion.offset)return 0;
 if(pair[1]!=m->sequence_offset){
    uint32_t alternate;
    if(m->b.resource_bytes<0x1b4c)return 0;
    memcpy(&alternate,m->b.resource+0x1b48,4);
    if(alternate!=m->sequence_offset)return 0;
 }
 unsigned active=0;
 for(unsigned i=0;i<count;i++){
    uint16_t span[3];memcpy(span,records+8*i,sizeof(span));
    if(m->sequence_time>=span[0]&&m->sequence_time<=span[1])active|=span[2];
 }
 return (active==0x900||active==0x901)&&flags==active;
}

/* 230CC4's fast 1B48 retains its own [0,61) speed after Heat
 * activation. Take reads +41C; +430 may already cross the Give edge23. */
static inline int gh_twin_fast_thrust_sample(const gh_actor_motion *m,const uint8_t *p)
{
 if(!gh_twin_amplified_thrust(m,p)||m->b.resource_bytes<0x1b4c||
    m->motion.frames!=61||!gh_twin_fast_sample(m))return 0;
 uint32_t seq;float next;memcpy(&seq,m->b.resource+0x1b48,4);
 return m->sequence_offset==seq&&!memcmp(p+0x440,&m->step_dt,4)&&
    gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
}

/* Before 253DE8 binds the fall, 271810 and both direct cues still
 * see the interrupted 21F658 C1. Require its own completed attack. */
static inline int gh_twin_heat_impact(const gh_actor_motion *m,const uint8_t *p)
{
 if(!p||!m||!m->b.model||m->b.model->root.size<=0x17c3||m->b.model->root.bytes!=p||
    !gh_twin_heat_fall_damage(p)||p[0x17c3]>1)return 0;
 uint32_t power;memcpy(&power,p+0x17b4,4);
 if(power!=24)return 0;
 const int thrust=m->blend_frames==3;
 if(thrust?!gh_twin_amplified_thrust(m,p):
    (!gh_actor_motion_twin_attack_sample(m,p)&&!gh_actor_motion_twin_attack_window(m,p,1,1)&&
     !gh_twin_heat_combo_sample(m,p)))return 0;
 uint32_t state;memcpy(&state,p+0x2f4,4);
 const gh_actor_motion_invocation *c=&m->original_call;
 return state==0x0701&&c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&!m->start_frame_bits&&c->blend_frames==m->blend_frames&&(thrust||m->blend_frames==10)&&
    c->flags==m->flags&&m->flags==2*p[0x17c3]&&!m->b.borrowed_resource_owner&&
    !m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}

/* A Take reads the previous completed SEQ sample (+41C), not the next
 * cursor (+430). At the shared 5E0 boundary the next mask is ORed in.
 * Callers separately authenticate EMS ownership and the issued C1. */
static inline int gh_actor_motion_twin_contact_sample(const gh_actor_motion *m,
 const uint8_t *p,size_t row,int landed)
{
 const int rise=row==0x358||row==0x368;
 if(!m||!p||(row!=0x5e0&&row!=0x5e8&&!rise)||m->b.resource_bytes<row+8)return 0;
 uint16_t count,flags;
 const uint8_t *intervals=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!intervals||count!=(rise?2:3))return 0;
 uint32_t pair[2];memcpy(pair,m->b.resource+row,sizeof(pair));
 if(pair[0]!=m->motion.offset||pair[1]!=m->sequence_offset)return 0;
 uint16_t records[12];memcpy(records,intervals,count*8u);
 if(rise&&(landed||p[0x436]||m->motion.frames!=(row==0x358?71:46)||
    records[0]||records[1]!=(row==0x358?43:25)))return 0;
 if(!landed)return flags==(rise?0x208:4)&&records[2]==flags&&
    m->sequence_time>=records[0]&&m->sequence_time<=records[1]&&m->sequence_time<records[4];
 /* Both 48-frame falls overlap 208 and 10 from sample 34. Step
  * clamps the final cursor to 47 and increments 436 before 274FE8. */
 return !rise&&m->motion.frames==48&&flags==0x218&&
    records[4]==13&&records[5]==48&&records[6]==0x208&&
    records[8]==34&&records[9]==48&&records[10]==0x10&&
    m->sequence_time>=records[8]&&m->sequence_time<=47&&p[0x436]==(m->sequence_time==47);
}

static inline int gh_actor_motion_twin_retake_sample(const gh_actor_motion *m,
 const uint8_t *p,size_t row)
{
 return gh_actor_motion_twin_contact_sample(m,p,row,0);
}

static inline int gh_twin_recovery_flags(const gh_actor_motion *m,const uint8_t *p,
 uint32_t behavior,uint32_t expected)
{
 /* The timer set by 26ECD0 outlives the fall and the get-up. Match
  * bit 800 only while the reset pressure and countdown agree. */
 if(behavior&0x800u){
    uint32_t pressure[2];
    if(!m||!m->b.model||!p||m->b.model->root.bytes!=p||m->b.model->root.size<0x16f0)return 0;
    memcpy(pressure,p+0x16e8,8);
    if(pressure[0]||!pressure[1]||pressure[1]>300)return 0;
    behavior&=~0x800u;
 }
 return behavior==expected;
}

/* 257D74 binds 358 with a positive stagger timer, otherwise 368.
 * Use the issued invocation because the timer can subsequently expire.
 * The 46-frame rise can retain or clear the stagger flag at contact. */
/* The 2579C0 recovery from a radial launch uses the 59-frame 360
 * motion. Only SEQ8 is present before 35, unlike 358 and 368. */
static inline int gh_twin_radial_rise_sample(const gh_actor_motion *m,const uint8_t *p)
{
 uint16_t count,flags;
 const uint8_t *gates=gh_twin_sample_intervals(m,p,1,&count,&flags);
 if(!gates||count!=2||flags!=8||p[0x436]||m->b.resource_bytes<0x368||
    m->motion.frames!=59||m->blend_frames!=10||m->step_dt!=1||
    !(m->sequence_time>=0&&m->sequence_time<=34))return 0;
 uint32_t pair[2];uint16_t intervals[8];
 memcpy(pair,m->b.resource+0x360,sizeof(pair));memcpy(intervals,gates,sizeof(intervals));
 const float next=m->sequence_time+1;
 return pair[0]==m->motion.offset&&pair[1]==m->sequence_offset&&!memcmp(p+0x430,&next,4)&&
    !intervals[0]&&intervals[1]==34&&intervals[2]==8&&!intervals[3]&&
    intervals[4]==42&&intervals[5]==59&&intervals[6]==16&&!intervals[7];
}

static inline int gh_twin_rise_contact(const gh_actor_motion *m,const uint8_t *p,uint32_t behavior)
{
 if(!gh_twin_recovery_flags(m,p,behavior&~0x80u,0x04200002u))return 0;
 return ((behavior&0x80u)&&gh_actor_motion_twin_contact_sample(m,p,0x358,0))||
    gh_actor_motion_twin_contact_sample(m,p,0x368,0);
}

/* 26F120 sets +17CC to 150. A lethal Take may arrive before
 * 268508 releases the actor's stun effect. */
static inline int gh_twin_lethal_stun(const gh_actor_motion *m,const uint8_t *p,uint32_t behavior)
{
 if(behavior==0x04200002u)return 1;
 if(behavior!=0x04200082u||!p||!m||!m->b.model||m->b.model->root.bytes!=p||
    m->b.model->root.size<0x17d0)return 0;
 float timer;
 memcpy(&timer,p+0x17cc,4);
 return timer>0&&timer<=150;
}

/* 20B798 replaces the action after a declined recovery. The previous
 * 368 still owns the 208 sample when 253DE8 binds the fall. */
static inline int gh_twin_lethal_rise_sample(const gh_actor_motion *m,const uint8_t *p,uint32_t behavior)
{
 float next;
 /* 257D74 can issue 368 while the earlier stun is counting down.
  * 20B630 still reads the same SEQ8 ground interval. */
 return gh_twin_lethal_stun(m,p,behavior)&&m->blend_frames==10&&m->step_dt==1&&
    gh_actor_motion_twin_contact_sample(m,p,0x368,0)&&!p[0x436]&&
    gh_twin_next_cursor(m,&next)&&!memcmp(p+0x430,&next,4);
}
#endif
