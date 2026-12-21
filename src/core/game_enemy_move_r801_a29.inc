#include "game_actor_motion_r801_a29.h"
static int r801_a29_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_actor*e=s->enemy;
 return e&&s->runtime.entry==&e->entry&&s->runtime.motion==&e->motion.motion&&s->runtime.timers==&e->timers&&
  e->b.canonical_rate&&s->runtime.entry->object.view.bytes==p&&gh_r801_wait_binding(&s->runtime.motion->b)&&
  (int16_t)half(p+0x54a)>0&&p[0x17c3]<=1&&!word(p+0x6ec)&&!e->timers.held&&
  !e->timers.room_weapon_factory&&!e->timers.room_weapon_handle&&!e->timers.room_weapon_stage;
}
static gh_actor_motion_status r801_a29_bind(gh_enemy202_move*s,unsigned row)
{
 gh_actor_motion_call*c=&s->substate67_motion;gh_actor_motion*m=s->runtime.motion;const uint8_t*p=s->runtime.entry->object.view.bytes;
 if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(m->b.resource+row),word(m->b.resource+row+4),0,10,(uint16_t)(2u*p[0x17c3]),1);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);}
 gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);return x?stop(s,c->frontier?c->frontier:0x2a8578,x):GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r801_a29_root(gh_enemy202_move*s,uint8_t*p,int translate)
{
 uint32_t pc=0;gh_player_delta_status x=translate?gh_player_root_translation_0014f928(&s->runtime.entry->object.view,s->runtime.entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc):gh_player_root_rotation_scaled_0014f9f0(&s->runtime.entry->object.view,s->runtime.entry->b.work,1,GH_STATIC_BINARY32_REFERENCE,&pc);
 (void)p;return x?stop(s,pc?pc:translate?0x14f928:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}
/* 249AB0:30-frame settle,60+unit*60 orbit, then original signed
 * .05-degree acceleration/deceleration. No new clip or chooser during orbit. */
static gh_actor_motion_status advance_r801_a2_00249ab0(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=160,INIT,ACCEL,ORBIT,SAMPLE,ROTATE,TRANSLATE,FINISH};gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,0x249ab0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){if(p[0x2f4]||p[0x2f5]!=0xa2||p[0x2f7])return stop(s,0x249ab0,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);s->substate67_phase=p[0x2f6];
  if(p[0x2f6]>=6){s->substate67_stage=5;return advance_state0_tail(s,p);}
  if(p[0x2f6]==0||p[0x2f6]==2){p[0x1864]=0;s->substate67_stage=BIND;}
  else{if(p[0x2f6]==4){p[0x1864]=0;++p[0x2f6];s->substate67_phase=5;}s->substate67_stage=p[0x2f6]==1?ORBIT:ACCEL;}
 }
 if(s->substate67_stage==BIND){gh_actor_motion_status x=r801_a29_bind(s,0x3d34);if(x)return x;
  put(p+0x600,s->substate67_phase?0x42700000u:0x41f00000u);
  if(word(p+0x748))return stop(s,0x281260,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x283170,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)&0xfcffffffu);s->substate67_stage=INIT;
 }
 if(s->substate67_stage==INIT){
  if(s->substate67_phase==2){const float side=number(word(p+0x75c));if(!isfinite(side))return stop(s,0x249cdc,GH_ACTOR_MOTION_BOUNDS);
   gh_game_mt random=s->runtime.entry->b.init->random;uint32_t draw;if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
   fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x249d10,GH_ACTOR_MOTION_CALLEE);const float timer=add(mul(number(gh_frame_unit_bits_0030f518_word(draw)),60),60);if(fesetenv(&env)||!isfinite(timer))return stop(s,0x249d10,GH_ACTOR_MOTION_CALLEE);
   put_half(p+0x568,side>0?0:1);put(p+0x604,0);put(p+0x600,bits(timer));s->runtime.entry->b.init->random=random;
  }
  ++p[0x2f6];s->substate67_phase=p[0x2f6];s->substate67_stage=p[0x2f6]==1?ORBIT:ACCEL;
 }
 if(s->substate67_stage>=ACCEL&&s->substate67_stage<=FINISH&&gh_r801_a29_row(m)!=0x3d34)return stop(s,0x249ab0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->substate67_stage==ACCEL){
  const float rate=number(word(p+0x5a8)),old=number(word(p+0x604));if(!isfinite(rate)||rate<0||!isfinite(old))return stop(s,0x249d24,GH_ACTOR_MOTION_BOUNDS);
  fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x249d24,GH_ACTOR_MOTION_CALLEE);
  const float step=mul(rate,number(0x3a64c388u));float speed;
  const int clockwise=half(p+0x568)&1u;int done=0;
  if(s->substate67_phase==3){speed=clockwise?add(old,step):sub(old,step);const float limit=number(0x3c8efa35u);if(speed>limit)speed=limit;if(speed<-limit)speed=-limit;}
  else{speed=clockwise?sub(old,step):add(old,step);done=clockwise?speed<0:speed>0;if(done)speed=0;}
  if(fesetenv(&env)||!isfinite(speed))return stop(s,0x249d24,GH_ACTOR_MOTION_CALLEE);
  put(p+0x604,bits(speed));if(done)enemy_decision(p,0,0xa1,0);s->substate67_stage=ORBIT;
 }
 if(s->substate67_stage==ORBIT){
  gh_actor_motion_status x;if(s->substate67_phase==1)x=r801_orbit_002495e0(s,p);
  else{fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x249770,GH_ACTOR_MOTION_CALLEE);const float angle=mul(number(word(p+0x604)),number(word(p+0x5a8)));if(fesetenv(&env))return stop(s,0x249770,GH_ACTOR_MOTION_CALLEE);x=r801_ring_002495e0(s,p,angle,1);}
  if(x)return x;s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=FINISH;}
 if(s->substate67_stage==FINISH){const unsigned phase=s->substate67_phase;
  if(phase==1&&s->runtime.entry->b.init->heat[0x10])enemy_decision(p,0,0x6b,0);
  else if(phase==1||phase==3){const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));if(!isfinite(timer)||!isfinite(rate))return stop(s,0x249c10,GH_ACTOR_MOTION_BOUNDS);
   fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x249c10,GH_ACTOR_MOTION_CALLEE);const float next=sub(timer,rate);if(fesetenv(&env))return stop(s,0x249c10,GH_ACTOR_MOTION_CALLEE);put(p+0x600,bits(next));
   if(phase==1){if(next<=0)++p[0x2f6];}else if(s->runtime.entry->b.init->heat[0x10]||next<=0)p[0x2f6]=4;
  }s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}
/* 24AE50 retains the original C2:A and sound/26DB00 boundaries.
 * It never suppresses a missing queued effect or fabricates a child mode. */
static gh_actor_motion_status advance_r801_a9_0024ae50(gh_enemy202_move*s,uint8_t*p)
{
 enum{POSITION=180,BIND,SAMPLE,ROTATE,TRANSLATE,FOOT};gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,0x24ae50,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){if(p[0x2f4]||p[0x2f5]!=0xa9||p[0x2f7]||p[0x2f6]>3)return stop(s,0x24ae50,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);s->substate67_phase=p[0x2f6];
  if(!p[0x2f6]){p[0x1864]=0;s->reaction_resource_offset=0x3d3c;s->substate67_stage=BIND;}
  else if(p[0x2f6]==2)s->substate67_stage=POSITION;else s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==POSITION){float player[3],angle;if(!position(s->player,player)||gh_game_angle_001f8180(player[0],player[2],&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;if(!set_round(&env,FE_TONEAREST))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);const float range=add(add(mul(player[0],player[0]),mul(player[1],player[1])),mul(player[2],player[2]));if(fesetenv(&env)||!isfinite(range))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
  gh_game_mt random=s->runtime.entry->b.init->random;
  if(range<64){uint32_t draw;if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31d020,GH_ACTOR_MOTION_UNSUPPORTED);if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24b044,GH_ACTOR_MOTION_CALLEE);angle=mul(number(gh_frame_jitter_bits_0031d020_word(draw)),number(0x40490fdb));if(fesetenv(&env))return stop(s,0x24b044,GH_ACTOR_MOTION_CALLEE);}
  gh_actor_motion_status x=r801_ring_002495e0(s,p,angle,2);if(x)return x;
  s->runtime.entry->b.init->random=random;p[0x1864]=0;s->reaction_resource_offset=(uint16_t)(range>100?0x3d44:0x3d4c);s->substate67_stage=BIND;
 }
 if(s->substate67_stage==BIND){const unsigned row=s->reaction_resource_offset;
  if(row!=0x3d3c&&row!=0x3d44&&row!=0x3d4c)return stop(s,0x24ae50,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_status x=r801_a29_bind(s,row);if(x)return x;
  if(word(p+0x748))return stop(s,0x281368,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x2832a0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(row!=0x3d3c)put(p+0x600,row==0x3d44?0x420c0000u:0x41700000u);
  ++p[0x2f6];s->substate67_phase=p[0x2f6];s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage>=SAMPLE&&s->substate67_stage<=FOOT){const unsigned row=gh_r801_a29_row(m);if(row!=0x3d3c&&row!=0x3d44&&row!=0x3d4c)return stop(s,0x24ae50,GH_ACTOR_MOTION_UNSUPPORTED);}
 if(s->substate67_stage==SAMPLE){
  if(s->substate67_phase==1)p[0x617]=1;
  else{const float timer=number(word(p+0x600));if(!isfinite(timer))return stop(s,0x24b174,GH_ACTOR_MOTION_BOUNDS);if(timer>0){fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24b174,GH_ACTOR_MOTION_CALLEE);const float next=sub(timer,number(word(p+0x5a8)));if(fesetenv(&env))return stop(s,0x24b174,GH_ACTOR_MOTION_CALLEE);p[0x617]=1;put(p+0x600,bits(next));}}
  /* The timer write is not repeated when a synchronous SEQ consumer yields. */
  s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(x)return stop(s,pc?pc:0x157c18,x);if(ended){if(s->substate67_phase==1)p[0x2f6]=2;else enemy_decision(p,0,0xa1,0);}s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=FOOT;}
 if(s->substate67_stage==FOOT){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=190;}
 if(s->substate67_stage==190){if(half(p+0x3ac)&1u){gh_actor_motion_status x=launch_r801_projectile_0026db00(s,p);if(x)return x;}s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
