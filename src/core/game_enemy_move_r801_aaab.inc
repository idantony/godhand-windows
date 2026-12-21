#include "game_actor_motion_r801_aaab.h"
static gh_actor_motion_status r801_aaab_ground(gh_enemy202_move*s,unsigned second)
{
 gh_enemy_entry*e=s->runtime.entry;gh_actor_motion*m=s->runtime.motion;gh_om_factory*f=s->projectile_factory;
 const unsigned row=gh_r801_aaab_row(m);const int aa=row==0x3da4;const unsigned kind=aa?38:37;
 if(!f||!row||!gh_r801_aaab_source(e)||e->reaction_move!=s||s->substate67_stage!=(second?210:209)||
   (aa?(second||s->pending_ai_pc!=0x24b218):s->pending_ai_pc!=0x24b3d0)||
   !(half(e->object.view.bytes+0x3ac)&(second?2u:1u)))return stop(s,0x26db00,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om_runtime_create*c=&s->projectile_create[0];
 if(!s->r801_projectile_stage){
  gh_om_object*object=NULL;if(gh_om_factory_create_r801_3be(f,c,e,&object))return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!object){*c=(gh_om_runtime_create){0};return GH_ACTOR_MOTION_OK;}s->r801_projectile_stage=1;
 }
 gh_om_object*o=c->object;if(!o||o->runtime_kind!=0x3be)return stop(s,0x30fa98,GH_ACTOR_MOTION_ARGUMENT);
 if(s->r801_projectile_stage==1){
  float origin[4]={0},player[3];if(!position(&e->object.view,origin)||!position(s->player,player))return stop(s,0x26db58,GH_ACTOR_MOTION_ARGUMENT);
  if(aa){if(word(e->object.view.bytes+0x74c))return stop(s,0x26dea4,GH_ACTOR_MOTION_UNSUPPORTED);}
  else{
   const gh_actor_part*part=NULL;const unsigned index=second?28:22;
   if(gh_actor_model_part_at(m->b.model,index,&part)||!part||!part->bytes)return stop(s,second?0x26dd28:0x26ddb8,GH_ACTOR_MOTION_UNSUPPORTED);
   /* Original30A2B0 transforms local(0,.3,-.4) by the real hand part+80. */
   if(gh_scene_at_apply_world_001508d8((const float*)(const void*)(part->bytes+0x80),
     (const float[3]){0,number(0x3e99999a),number(0xbecccccd)},origin))return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
  }
  origin[1]=player[1];origin[3]=0;memcpy(s->r801_projectile_origin,origin,16);s->r801_projectile_yaw=word(e->object.view.bytes+0x104);
  memset(s->r801_projectile_sound,0,sizeof(s->r801_projectile_sound));s->r801_projectile_stage=aa?4:2;
 }
 while(s->r801_projectile_stage==2||s->r801_projectile_stage==3){
  if(m->b.sound!=gh_actor_attached_sound_motion)return stop(s,0x2cb968,GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned i=s->r801_projectile_stage-2;uint32_t pc=0;
  gh_actor_motion_status x=gh_actor_attached_sound_r801_positioned(m->b.sound_context,m->b.model,i?0x123:0x11c,
    s->r801_projectile_origin,s->r801_projectile_sound+i,&pc);
  if(x)return stop(s,pc?pc:0x2cb968,x);++s->r801_projectile_stage;
 }
 if(s->r801_projectile_stage==4){if(gh_om_factory_initialize_runtime_3be(f,o))return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);s->r801_projectile_stage=5;}
 gh_om3be_state*state=(gh_om3be_state*)o->initialization;const unsigned heat=heat_category(s);
 if(!state||!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 if(gh_om3be_launch_r801_001bb548(state,e,s->r801_projectile_origin,(const float[3]){0},heat,kind,&s->impact_bindings))
  return stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED);
 put(o->view.bytes+0x104,s->r801_projectile_yaw);*c=(gh_om_runtime_create){0};s->r801_projectile_stage=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r801_aaab(gh_enemy202_move*s,uint8_t*p)
{
 enum{SELECT=200,CHILDREN,BIND,FACE,STEP,END,CHOOSE,ROTATE,TRANSLATE,GROUND0,GROUND1,DONE};
 const int aa=s->pending_ai_pc==0x24b218;const unsigned row=aa?0x3da4:0x3db0;
 gh_enemy_entry*e=s->runtime.entry;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if((word(p+0x2f4)&0xff00ffffu)!=(aa?0xaa00u:0xab00u)||p[0x2f6]>1)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);s->substate67_stage=p[0x2f6]?(aa?STEP:FACE):SELECT;
 }
 if(s->substate67_stage==SELECT){p[0x1864]=0;const unsigned rank=heat_category(s);if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);s->reaction_resource_offset=(uint16_t)(row+(rank==5?8:4));s->substate67_stage=CHILDREN;}
 if(s->substate67_stage==CHILDREN){
  if(word(p+0x748))return stop(s,aa?0x2813c0:0x2813d8,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c))return stop(s,aa?0x283270:0x283288,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x750))return stop(s,aa?0x283170:0x283288,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=BIND;
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;
  if(s->reaction_resource_offset!=row+4&&s->reaction_resource_offset!=row+8)return stop(s,0x2a8578,GH_ACTOR_MOTION_ARGUMENT);
  if(!c->active){gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,word(m->b.resource+row),word(m->b.resource+s->reaction_resource_offset),0,10,2*p[0x17c3],1);if(x)return stop(s,0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  ++p[0x2f6];if(!aa)put(p+0x600,0x41f00000u);s->substate67_stage=aa?STEP:FACE;
 }
 if(s->substate67_stage==FACE){
  const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
  if(!isfinite(timer)||!isfinite(rate))return stop(s,0x24b518,GH_ACTOR_MOTION_UNSUPPORTED);
  if(timer>0){
   float origin[3],target[3],turn;const float wr=number(word((const uint8_t*)e->b.work+0x55c)),yaw=number(word(p+0x104));fenv_t env;
   if(!position(&e->object.view,origin)||!position(s->player,target)||!isfinite(wr)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
   const float next=sub(timer,rate),cap=mul(mul(rate,number(0x3c490fdb)),wr);
   gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,cap,&turn,&pc);
   float result=status?yaw:add(yaw,turn);
   if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(result,&result))return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
   put(p+0x600,bits(next));put(p+0x104,bits(result));
  }
  s->substate67_stage=STEP;
 }
 if(s->substate67_stage==STEP){
  if(gh_r801_aaab_row(m)!=row)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended=0;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(x)return stop(s,pc?pc:0x157c18,x);
  s->substate67_stage=ended?END:ROTATE;
 }
 if(s->substate67_stage==END){
  if(aa){enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;}
  else{const unsigned rank=heat_category(s);if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);if(rank<3)s->substate67_stage=CHOOSE;else{enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;}}
 }
 if(s->substate67_stage==CHOOSE){
  if(!s->r801_a6_choice_drawn){uint32_t draw;if(gh_game_mt_next_0030f348(&e->b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_CALLEE);s->r801_a6_choice_bit=(uint8_t)(draw&1u);s->r801_a6_choice_drawn=1;}
  const float d=number(word(p+0x618));if(!isfinite(d))return stop(s,0x24b59c,GH_ACTOR_MOTION_UNSUPPORTED);
  if(s->r801_a6_choice_bit&&d>64){enemy_decision(p,0,0x6c,0);s->substate67_stage=GROUND0;}
  else{enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;}
 }
 if(s->substate67_stage==ROTATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=GROUND0;}
 if(s->substate67_stage==GROUND0||s->substate67_stage==GROUND1){
  while(s->substate67_stage<=GROUND1){const unsigned second=s->substate67_stage==GROUND1;
   if((!second||!aa)&&(half(p+0x3ac)&(second?2u:1u))){
    if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x26db00,GH_ACTOR_MOTION_BUSY);
    e->reaction_move=s;gh_actor_motion_status x=r801_aaab_ground(s,second);e->reaction_move=NULL;if(x)return x;
   }
   ++s->substate67_stage;
  }
 }
 if(s->substate67_stage==DONE)s->substate67_stage=5;
 return advance_state0_tail(s,p);
}
