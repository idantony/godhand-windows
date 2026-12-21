#include "game_actor_motion_r806_phase8d.h"
static int r806_phase8d_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s&&s->enemy&&s->runtime.entry==&s->enemy->entry&&s->pending_ai_pc==0x2461f0&&
  s->substate67_stage==236&&half(p+0x2f4)==0x8d00&&p[0x2f6]==1&&
  gh_actor_motion_bound_r806_phase8d(s->runtime.motion);
}
/* 2461F0 preserves timer -> player turn -> sample -> chooser -> root order. */
static gh_actor_motion_status advance_r806_phase8d_002461f0(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=232,TIMER,TURN,SAMPLE,CHOOSE,ROTATE,TRANSLATE};
 gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||
  s->runtime.timers!=&s->enemy->timers||invalid_registered_motion_witness(s)||
  !registered_own_motion_resource(s)||!gh_r406_ranged_binding(&m->b)||m->b.work->room!=0x806||
  !positive_hp(p)||!s->enemy->b.canonical_rate||p[0x17c3]>1)return stop(s,0x2461f0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if(half(p+0x2f4)!=0x8d00||p[0x2f6]>1||p[0x2f7])return stop(s,0x2461f0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!p[0x2f6]){p[0x1864]=0;put(p+0x600,0x42340000u);s->substate67_stage=BIND;}
  else{s->substate67_stage=TIMER;if(!gh_actor_motion_bound_r806_phase8d(m))return stop(s,0x2461f0,GH_ACTOR_MOTION_UNSUPPORTED);}
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;
  if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(m->b.resource+0x2b7c),word(m->b.resource+0x2b80),0,10,(uint16_t)(2u*p[0x17c3]),1);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  p[0x2f6]=1;s->substate67_stage=TIMER;
 }
 if(s->substate67_stage==TIMER){
  const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
  if(!isfinite(timer)||!isfinite(rate))return stop(s,0x2462b0,GH_ACTOR_MOTION_BOUNDS);
  if(timer>0){fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2462c8,GH_ACTOR_MOTION_CALLEE);const float next=sub(timer,rate);if(fesetenv(&env))return stop(s,0x2462c8,GH_ACTOR_MOTION_CALLEE);put(p+0x16d0,word(p+0x16d0)|0x800000u);put(p+0x600,bits(next));}
  s->substate67_stage=TURN;
 }
 if(s->substate67_stage==TURN){float target[3];if(!position(s->player,target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);gh_actor_motion_status x=turn_toward_point_002a7498(s,p,target,number(0x3e490fdb));if(x)return x;s->substate67_stage=SAMPLE;}
 if(s->substate67_stage==SAMPLE){int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=(ended||(half(p+0x3ac)&0x10u))?CHOOSE:ROTATE;}
 if(s->substate67_stage==CHOOSE){gh_actor_motion_status x=choose_after_substate_002705d8(s,p);if(x)return x;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&s->runtime.entry->object.view,s->runtime.entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&s->runtime.entry->object.view,s->runtime.entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
