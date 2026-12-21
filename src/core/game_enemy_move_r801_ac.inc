#include "game_actor_motion_r801_ac.h"
#include "game_enemy_r801_ac_summon.h"
/* Original43D830 eight-way table. Each invocation retains the selected leaf
 * across native callee yields; no completed MT/root/SEQ work is repeated. */
static gh_actor_motion_status advance_r801_ac_0024b660(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=220,CHILDREN,SETUP,STEP,ROTATE,TRANSLATE,AFTER,DRAW,SUMMON,COUNT,DONE};
 gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,0x24b660,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if(p[0x2f4]||p[0x2f5]!=0xac||p[0x2f7]||p[0x2f6]>7)return stop(s,0x24b660,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);put(p+0x16e4,0x4528c000u);
  s->substate67_phase=p[0x2f6];s->substate67_stage=(p[0x2f6]&1)?STEP:BIND;
 }
 const unsigned phase=s->substate67_phase,row=0x3e14+8*(phase/2);
 if(s->substate67_stage==BIND){
  p[0x1864]=0;gh_actor_motion_status x=r801_a29_bind(s,row);if(x)return x;s->substate67_stage=CHILDREN;
 }
 if(s->substate67_stage==CHILDREN){
  /* Original2813F0/2832F8 receive mode=phase/2. Null child is genuine.
   * Typed positive-child ownership is independent of this own-motion body. */
  if(word(p+0x748))return stop(s,0x2813f0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x2832f8,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=SETUP;
 }
 if(s->substate67_stage==SETUP){
  if(phase==0)put(p+0x5f0,1);
  if(phase==2){
   const unsigned rank=heat_category(s);if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
   static const uint32_t timer[]={0,0x44160000u,0x43960000u,0x43520000u,0x43520000u,0x43160000u};
   put(p+0x600,timer[rank]);
  }
  ++p[0x2f6];s->substate67_stage=STEP;
 }
 if(s->substate67_stage==STEP){
  if(gh_r801_ac_row(m)!=row)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  if(phase<2)put(p+0x16d0,word(p+0x16d0)|0x800000u);
  if(phase==2||phase==3||phase==6||phase==7)p[0x617]=1;
  int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);
  if(phase<2&&ended)++p[0x2f6];
  else if((phase==4||phase==5)&&ended)enemy_decision(p,0,0xa1,0);
  else if((phase==6||phase==7)&&ended)p[0x2f6]=2;
  s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=AFTER;}
 if(s->substate67_stage==AFTER){
  if(phase<2&&(half(p+0x3ac)&1u)&&word(p+0x5f0)){
   put(p+0x5f0,0);s->substate67_stage=DRAW;
  }else if(phase==2||phase==3){
   const unsigned rank=heat_category(s);if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
   if(rank>=2){
    const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
    if(!isfinite(timer)||!isfinite(rate))return stop(s,0x24b944,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24b950,GH_ACTOR_MOTION_CALLEE);
    const float next=sub(timer,rate);if(fesetenv(&env)||!isfinite(next))return stop(s,0x24b950,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x600,bits(next));if(next<=0)p[0x2f6]=6;
   }
   s->r801_ac_count_index=0;s->r801_ac_count_total=0;s->substate67_stage=COUNT;
  }else s->substate67_stage=DONE;
 }
 if(s->substate67_stage==DRAW){
  if(!s->r801_ac_drawn){uint32_t draw;if(gh_game_mt_next_0030f348(&s->runtime.entry->b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_CALLEE);s->r801_ac_draw_bit=(uint8_t)(draw&1u);s->r801_ac_drawn=1;}
  s->r801_ac_calls_left=1;
  if(s->r801_ac_draw_bit){const unsigned rank=heat_category(s);if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);if(rank>=2)s->r801_ac_calls_left=2;}
  s->substate67_stage=SUMMON;
 }
 if(s->substate67_stage==SUMMON){
  while(s->r801_ac_calls_left){gh_actor_motion_status x=gh_enemy_r801_ac_summon_00260278(s);if(x)return x;--s->r801_ac_calls_left;}
  s->substate67_stage=DONE;
 }
 if(s->substate67_stage==COUNT){
  while(s->r801_ac_count_index<3){
   uint32_t count=0;gh_init_status x=gh_enemy_manager_count_dependency_002919c0(s->runtime.entry->b.init,0x220u+s->r801_ac_count_index,&count);
   if(x)return stop(s,0x2919c0,GH_ACTOR_MOTION_UNSUPPORTED);
   s->r801_ac_count_total+=count;++s->r801_ac_count_index;
  }
  /* This test is after the timeout write, so a zero population wins. */
  if(!s->r801_ac_count_total)p[0x2f6]=4;s->substate67_stage=DONE;
 }
 if(s->substate67_stage==DONE)s->substate67_stage=5;
 return advance_state0_tail(s,p);
}
