#include "game_actor_motion_r801_a1.h"
/* 276618's original static constructor writes5850B0=(0,0,0,1).
 * Only its own readers2495E0/249770/2498A8 and the26A chooser use it. */
static gh_actor_motion_status r801_ring_002495e0(gh_enemy202_move*s,uint8_t*p,float offset,unsigned direct)
{
 float origin[3],angle,sine,cosine;uint32_t pc=0;
 const float rate=number(word(p+0x5a8)),yaw=number(word(p+0x104));
 if(!position(&s->runtime.entry->object.view,origin)||!isfinite(rate)||rate<0||!isfinite(yaw))return stop(s,0x2495e0,GH_ACTOR_MOTION_BOUNDS);
 if(!isfinite(offset))return stop(s,0x2495e0,GH_ACTOR_MOTION_BOUNDS);
 if(direct==2)angle=offset;
 else{if(gh_game_angle_001f8180(origin[0],origin[2],&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t e;if(!set_round(&e,FE_TOWARDZERO))return stop(s,0x2495e0,GH_ACTOR_MOTION_CALLEE);angle=add(angle,offset);if(fesetenv(&e))return stop(s,0x2495e0,GH_ACTOR_MOTION_CALLEE);}
 if(gh_id_angle_reference_001f7d48(angle,&angle)||gh_sdk_rotation_sincos_reference_0030a5d0(angle,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x2495e0,GH_ACTOR_MOTION_UNSUPPORTED);
 fenv_t env;if(!set_round(&env,FE_TONEAREST))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
 const float desired_x=mul(sine,26),desired_z=mul(cosine,26);
 if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
 if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2495e0,GH_ACTOR_MOTION_CALLEE);
 const float keep=sub(1,mul(rate,number(0x3dcccccdu))),take=sub(1,keep);
 const float next_x=direct?desired_x:add(mul(origin[0],keep),mul(desired_x,take));
 const float next_z=direct?desired_z:add(mul(origin[2],keep),mul(desired_z,take));
 float inward=add(angle,number(0x40490fdb));
 if(fesetenv(&env)||gh_id_angle_reference_001f7d48(inward,&inward))return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
 float delta=sub(inward,yaw);const float pi=number(0x40490fdb),tau=number(0x40c90fdb),limit=mul(rate,number(0x3c490fdb));
 if(delta>pi)delta=sub(delta,tau);if(delta<-pi)delta=add(delta,tau);
 if(delta>limit)delta=limit;if(delta<-limit)delta=-limit;float next_yaw=direct==2?inward:add(yaw,delta);
 if(fesetenv(&env)||gh_id_angle_reference_001f7d48(next_yaw,&next_yaw)||!isfinite(next_x)||!isfinite(next_z))return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
 memcpy(s->runtime.entry->object.view.alias_f0,&next_x,4);memcpy(s->runtime.entry->object.view.alias_f0+8,&next_z,4);put(p+0x104,bits(next_yaw));
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r801_orbit_002495e0(gh_enemy202_move*s,uint8_t*p){return r801_ring_002495e0(s,p,0,0);}
/* 2DDDF8 scans754C58, counts300..4FF only when1B8030 identifies
 * cOmItem3C0..3FF. No HP/state/visibility test is present in the original. */
static gh_actor_motion_status scene_item_count_002dddf8(gh_enemy202_move*s,unsigned*out)
{
 const gh_player_target_bindings*b=&s->targets;const gh_room_vector*registry=NULL;
 if(b->pools!=s->runtime.entry->b.pools||b->actors!=s->enemy->b.actors||b->player!=s->player||!b->resolve||
    gh_room_registry_view(b->pools,0x754c58,&registry)||registry->count>registry->capacity||
    (registry->count&&!registry->allocation.pointer))return stop(s,0x2dddf8,GH_ACTOR_MOTION_UNSUPPORTED);
 unsigned count=0;for(uint32_t i=0;i<registry->count;i++){
  const uint32_t handle=word((const uint8_t*)registry->allocation.pointer+4*i);gh_title_player_view view={0};uint32_t pc=0;
  if(b->resolve(b->context,handle,&view,&pc))return stop(s,pc?pc:0x2dddf8,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!view.bytes||view.size<0x300)return stop(s,0x2dddf8,GH_ACTOR_MOTION_BOUNDS);
  const unsigned kind=half(view.bytes+0x2fe);if(kind>=0x3c0&&kind<0x400)count++;
 }*out=count;return GH_ACTOR_MOTION_OK;
}
/* 262AA8's26A branch:268068 exits immediately;444330[26A-208]
 * skips player-angle171C logic;444770[26A-200] selects2660DC. */
static gh_actor_motion_status r801_choice_00262aa8(gh_enemy202_move*s,uint8_t*p)
{
 gh_game_init_state*init=s->runtime.entry->b.init;const uint8_t*manager=init->enemies,*work=(const uint8_t*)s->runtime.entry->b.work;
 const float home=number(word(p+0x16c0)),override=number(word(p+0x1734)),drain=number(word(p+0x770));
 const float distance=number(word(p+0x618)),timer=number(word(p+0x16e4)),stun=number(word(p+0x17cc));
 if(!isfinite(home)||!isfinite(override)||!isfinite(drain)||!isfinite(distance)||distance<0||!isfinite(timer)||!isfinite(stun))return stop(s,0x262aa8,GH_ACTOR_MOTION_BOUNDS);
 if(home>0){enemy_decision(p,0,0x13,0);return GH_ACTOR_MOTION_OK;}
 if(override>0){enemy_decision(p,0,0x89,0);return GH_ACTOR_MOTION_OK;}
 if((int32_t)word(manager+0x530)>0)return stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
 /*274F50 is21C/R403-only;26E458 isR204-only;26E588's26A
  * table entry is26E698;26E6B0 isR501-only. All return0 here. */
 if(drain>0){enemy_decision(p,0,0x36,0);return GH_ACTOR_MOTION_OK;}
 if((int16_t)half(s->player->bytes+0x54a)<=0||(word(work+0x5e4)&0x01000000u)||manager[0x5b5]||manager[0x53d]||manager[0x53c])return GH_ACTOR_MOTION_OK;
 if(stun>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
 /*268408 and272588 have no26A case.268068 also returns0 before RNG. */
 if((word(p+0x16d0)&2u)&&distance<49&&manager[0x53b]){enemy_decision(p,0,0x6c,0);return GH_ACTOR_MOTION_OK;}
 if(p[0x1864]||word(p+0x16dc)||(int32_t)word(manager+0x514)>0||
    (!word(p+0x16ec)&&(int32_t)word(manager+0x510)>0)||!(word(p+0x16d0)&0x200000u))return GH_ACTOR_MOTION_OK;
 if(word(p+0x6ec))return stop(s,0x263698,GH_ACTOR_MOTION_UNSUPPORTED);
 if(word(p+0x748))return stop(s,0x2815c0,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_game_mt random=init->random;uint32_t draw=0;
 /* Even a NULL optional child does not suppress the original first draw. */
 if(distance>36&&gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(timer<=0){unsigned count=0;gh_actor_motion_status status=scene_item_count_002dddf8(s,&count);if(status)return status;
  if(count<5){uint32_t peers=0;for(unsigned dep=0x220;dep<=0x222;dep++){uint32_t n=0;if(gh_enemy_manager_count_dependency_002919c0(init,dep,&n))return stop(s,0x2919c0,GH_ACTOR_MOTION_UNSUPPORTED);peers+=n;}
   if(peers<2){init->random=random;put(p+0x16e4,0x45a8c000u);enemy_decision(p,0,0xac,0);return GH_ACTOR_MOTION_OK;}
  }
 }
 float player[3];if(!position(s->player,player))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);fenv_t env;
 if(!set_round(&env,FE_TONEAREST))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
 const float center_range=add(add(mul(player[0],player[0]),mul(player[1],player[1])),mul(player[2],player[2]));
 if(fesetenv(&env)||!isfinite(center_range))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
 if((int32_t)word(p+0x16e0)<=0&&center_range>64){
  if(distance>100){if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);if(draw&1u){init->random=random;enemy_decision(p,0,0xa2,0);return GH_ACTOR_MOTION_OK;}}
  init->random=random;put(p+0x16e0,600);enemy_decision(p,0,0xa9,0);return GH_ACTOR_MOTION_OK;
 }
 if(distance<36){
  if(gh_game_mt_next_0030f348(&random,&draw)||gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  static const uint8_t next[]={0xa3,0xa3,0xa4,0xaa,0xaa};init->random=random;enemy_decision(p,0,next[draw%5u],0);return GH_ACTOR_MOTION_OK;
 }
 if(distance>100){if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned next=half(p+0x54a)<=half(p+0x548)/2?draw%3u:draw&1u;
  init->random=random;enemy_decision(p,0,next==1?0xab:next==2?0xa8:0xa6,0);return GH_ACTOR_MOTION_OK;
 }
 init->random=random;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r801_a1_00249960(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=120,ORBIT,SAMPLE,ROTATE,TRANSLATE,CHOOSE};gh_enemy_actor*enemy=s->enemy;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!enemy||s->runtime.entry!=&enemy->entry||m!=&enemy->motion.motion||s->runtime.timers!=&enemy->timers||
    !enemy->b.canonical_rate||!gh_r801_wait_binding(&m->b)||s->runtime.entry->object.view.bytes!=p||
    (int16_t)half(p+0x54a)<=0||p[0x17c3]>1||word(p+0x6ec)||enemy->timers.held||enemy->timers.room_weapon_factory||enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage)
  return stop(s,0x249960,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){if(word(p+0x2f4)!=0xa100u&&word(p+0x2f4)!=0x1a100u)return stop(s,0x249960,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);if(!p[0x2f6]){p[0x1864]=0;s->substate67_stage=BIND;}else s->substate67_stage=ORBIT;
 }
 if(s->substate67_stage==BIND){gh_actor_motion_call*c=&s->substate67_motion;if(!c->active){
  gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(m->b.resource+0x3d34),word(m->b.resource+0x3d38),0,10,(uint16_t)(2u*p[0x17c3]),1);if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);}
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(c);if(status)return stop(s,c->frontier?c->frontier:0x2a8578,status);
  if(word(p+0x748))return stop(s,0x281260,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x283170,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)&0xfcffffffu);++p[0x2f6];s->substate67_stage=ORBIT;
 }
 if(s->substate67_stage>=ORBIT&&s->substate67_stage<=CHOOSE&&!gh_actor_motion_bound_r801_a1(m))return stop(s,0x249960,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->substate67_stage==ORBIT){gh_actor_motion_status status=r801_orbit_002495e0(s,p);if(status)return status;s->substate67_stage=SAMPLE;}
 if(s->substate67_stage==SAMPLE){int ended=0;gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(status)return stop(s,pc?pc:0x157c18,status);s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_scaled_0014f9f0(&enemy->entry.object.view,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&enemy->entry.object.view,enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=CHOOSE;}
 if(s->substate67_stage==CHOOSE){if(!enemy->entry.b.init->heat[0x10]){gh_actor_motion_status status=r801_choice_00262aa8(s,p);if(status)return status;}s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
