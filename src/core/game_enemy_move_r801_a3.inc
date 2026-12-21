#include "game_actor_motion_r801_a3.h"
static gh_actor_motion_status r801_a3_ground_0026db00(gh_enemy202_move*s);
/* 445790[2]=26DCB8: no positioned sound; 428FF0[36]=1BB96C. */
static gh_actor_motion_status r801_a3_ground_0026db00(gh_enemy202_move*s)
{
 gh_enemy_entry*e=s?s->runtime.entry:NULL;gh_om_factory*f=s?s->projectile_factory:NULL;
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;
 if(!e||!f||!s->enemy||e!=&s->enemy->entry||e->reaction_move!=s||
   s->runtime.motion!=&s->enemy->motion.motion||s->pending_ai_pc!=0x249ef8||
   s->substate67_stage!=236||!gh_r801_a3_source(e))return stop(s,0x26db00,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om_runtime_create*c=&s->projectile_create[0];
 if(!s->r801_projectile_stage){
  gh_om_object*object=NULL;
  if(gh_om_factory_create_r801_3be(f,c,e,&object))return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!object){*c=(gh_om_runtime_create){0};return GH_ACTOR_MOTION_OK;}
  s->r801_projectile_stage=1;
 }
 gh_om_object*o=c->object;if(!o||o->runtime_kind!=0x3be)return stop(s,0x30fa98,GH_ACTOR_MOTION_ARGUMENT);
 const unsigned heat=heat_category(s);if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->r801_projectile_stage==1){
  /* child74C, when present, supplies part14. A positive raw relation awaits typed EM6B support. */
  if(word(e->object.view.bytes+0x74c))return stop(s,0x26dcb8,GH_ACTOR_MOTION_UNSUPPORTED);
  float player[3],origin[3];
  if(!position(&e->object.view,origin)||!position(s->player,player))return stop(s,0x26db58,GH_ACTOR_MOTION_ARGUMENT);
  origin[1]=player[1];memcpy(s->r801_projectile_origin,origin,12);
  s->r801_projectile_yaw=word(e->object.view.bytes+0x104);s->r801_projectile_stage=4;
 }
 if(s->r801_projectile_stage==4){
  if(gh_om_factory_initialize_runtime_3be(f,o))return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->r801_projectile_stage=5;
 }
 gh_om3be_state*state=(gh_om3be_state*)o->initialization;
 if(s->r801_projectile_stage!=5||!state)return stop(s,0x26db00,GH_ACTOR_MOTION_ARGUMENT);
 if(gh_om3be_launch_r801_001bb548(state,e,s->r801_projectile_origin,(const float[3]){0},heat,36,&s->impact_bindings))
  return stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED);
 put(o->view.bytes+0x104,s->r801_projectile_yaw);*c=(gh_om_runtime_create){0};s->r801_projectile_stage=0;
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r801_a3_00249ef8(gh_enemy202_move*s,uint8_t*p)
{
 enum{SELECT=230,CHILDREN,BIND,STEP,ROTATE,TRANSLATE,GROUND,DONE};
 gh_enemy_entry*e=s->runtime.entry;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,0x249ef8,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if((word(p+0x2f4)&0xff00ffffu)!=0xa300u||p[0x2f6]>1)return stop(s,0x249ef8,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);s->substate67_stage=p[0x2f6]?STEP:SELECT;
 }
 if(s->substate67_stage==SELECT){
  p[0x1864]=0;const unsigned rank=heat_category(s);
  if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
  s->reaction_resource_offset=rank==5?0x3d6c:0x3d68;s->substate67_stage=CHILDREN;
 }
 if(s->substate67_stage==CHILDREN){
  /* Original child748/74C/750 calls precede the own C1. A raw token is not a native model. */
  if(word(p+0x748))return stop(s,0x281290,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c))return stop(s,0x2831b0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x750))return stop(s,0x283170,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=BIND;
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;
  if(s->reaction_resource_offset!=0x3d68&&s->reaction_resource_offset!=0x3d6c)return stop(s,0x2a8578,GH_ACTOR_MOTION_ARGUMENT);
  if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
    word(m->b.resource+0x3d64),word(m->b.resource+s->reaction_resource_offset),0,10,2*p[0x17c3],1);
   if(x)return stop(s,0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  ++p[0x2f6];s->substate67_stage=STEP;
 }
 if(s->substate67_stage==STEP){
  if(!gh_r801_a3_row(m))return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);
  if(ended)enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=GROUND;}
 if(s->substate67_stage==GROUND){
  if(half(p+0x3ac)&1u){
   if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x26db00,GH_ACTOR_MOTION_BUSY);
   e->reaction_move=s;gh_actor_motion_status x=r801_a3_ground_0026db00(s);e->reaction_move=NULL;if(x)return x;
  }
  s->substate67_stage=DONE;
 }
 if(s->substate67_stage==DONE)s->substate67_stage=5;
 return advance_state0_tail(s,p);
}
