#include "game_actor_motion_r203_shield_hold.h"
/* Actual57/0 ->237E90. Both actors retain their own71-frame clips. */
static gh_actor_motion_status advance_r203_shield_catch_00237e90(gh_enemy202_move*s,uint8_t*p)
{
 enum{PREPARE=250,BIND,SHIELD,SAMPLE,ROTATE,TRANSLATE};
 gh_enemy_actor*e=s->enemy;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!e||s->runtime.entry!=&e->entry||m!=&e->motion.motion||!gh_r203_shield_hold_owner(e)||
    p[0x2f7]||p[0x2f6]>1||
    (half(p+0x2f4)!=0x5700&&!(half(p+0x2f4)==0x6c00&&s->substate67_stage>=ROTATE)))
  return stop(s,0x237e90,GH_ACTOR_MOTION_UNSUPPORTED);
 const gh_object_view*r=&e->entry.resource;gh_title_player_view*a=&e->entry.object.view;
 const int completed=gh_actor_motion_matches_enemy_call(&e->entry,m,0,1,0)&&!m->blend_frames&&
   m->motion.offset==word(r->bytes+0x1550)&&m->sequence_offset==word(r->bytes+0x1554);
 if((p[0x2f6]||half(p+0x2f4)==0x6c00)&&!completed)
  return stop(s,0x237e90,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if((!p[0x2f6]&&!gh_r203_shield_catch(e))||(p[0x2f6]&&!completed))
   return stop(s,0x237e90,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=PREPARE;
 }
 if(s->substate67_stage==PREPARE){
  if(!e->b.solids||gh_collision_solid_set_enabled_001351d8(e->b.solids,a,0,&pc))
   return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x20000u);put(p+0x54c,0x40400000);
  s->substate67_stage=p[0x2f6]?SAMPLE:BIND;
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;
  if(!c->active){
   p[0x1864]=0;
   gh_actor_motion_status z=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
     word(r->bytes+0x1550),word(r->bytes+0x1554),0,0,0,1);
   if(z)return stop(s,c->frontier?c->frontier:0x2a8578,z);
  }
  const gh_actor_motion_status z=gh_actor_motion_call_step_002a8578(c);
  if(z)return stop(s,c->frontier?c->frontier:0x2a8578,z);
  s->substate67_stage=SHIELD;
 }
 if(s->substate67_stage==SHIELD){
  const gh_enemy_weapon_init*left=gh_enemy_timers_held_weapon(&e->timers);
  /* Typed left6F0 companion; original1D0580 writes0/6/10/0. */
  if(!left||!gh_registered_equipment_owner(&e->entry,left,0x366))return stop(s,0x1d0580,GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(left->weapon->object.view.bytes+0x2f4,(const uint8_t[4]){0,6,10,0},4);
  p[0x2f6]=1;s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){
  if(!e->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
  int ended=0;const gh_actor_motion_status z=gh_actor_motion_step_00157c18(m,*e->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(z)return stop(s,pc?pc:0x157c18,z);
  if(ended)enemy_decision(p,0,0x6c,0);
  s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){
  if(gh_player_root_rotation_0014f9f0(a,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=TRANSLATE;
 }
 if(s->substate67_stage==TRANSLATE){
  if(gh_player_root_translation_0014f928(a,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}
