#include "game_actor_motion_r801_a6.h"
#include "game_enemy_r801_a6_projectile.h"

/* 26D4C8 and 26DF14 use the same hands but round in different orders.
 * 24AA48 creates the area hit on every active frame, even between volleys.
 * A6 shots use the player's horizontal bearing. The last area hit keeps
 * the actor yaw, like 26E044, without A9's two positioned sounds. */
static gh_actor_motion_status r801_a6_launch(gh_enemy202_move *s,unsigned kind,unsigned variant)
{
 gh_enemy_entry *e=s?s->runtime.entry:NULL;
 gh_om_factory *f=s?s->projectile_factory:NULL;
 const int shot=kind==31;
 const uint32_t entry=shot?0x26bef0:0x26db00;
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;
 if(!e||!f||!s->enemy||e!=&s->enemy->entry||e->reaction_move!=s||
    s->runtime.motion!=&s->enemy->motion.motion||s->pending_ai_pc!=0x24a768||
    !gh_r801_a6_source(e)||
    (shot?(s->substate67_stage!=251||(s->r801_a6_shot_count!=2&&s->r801_a6_shot_count!=4)||
           s->r801_a6_shot_index>=s->r801_a6_shot_count||variant>=8||
           variant!=s->r801_a6_variants[s->r801_a6_shot_index]):
          (kind!=39||s->substate67_stage!=252)))
  return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om_runtime_create *c=&s->projectile_create[0];
 if(!s->r801_projectile_stage){
  gh_om_object *object=NULL;
  if(gh_om_factory_create_r801_3be(f,c,e,&object))
   return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!object){*c=(gh_om_runtime_create){0};return GH_ACTOR_MOTION_OK;}
  s->r801_projectile_stage=1;
 }
 gh_om_object *o=c->object;
 if(!o||o->runtime_kind!=0x3be)return stop(s,0x30fa98,GH_ACTOR_MOTION_ARGUMENT);
 const unsigned heat=heat_category(s);
 if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->r801_projectile_stage==1){
  const gh_actor_model *model=&e->initialize.model.model;
  const gh_actor_part *a=NULL,*b=NULL;
  float player[3],origin[3],velocity[3]={0};
  if(gh_actor_model_part_at(model,9,&a)||gh_actor_model_part_at(model,14,&b)||
     !a||!a->alias_f0||!b||!b->alias_f0||!position(s->player,player))
   return stop(s,shot?0x26d504:0x26df14,GH_ACTOR_MOTION_ARGUMENT);
  fenv_t env;
  if(!set_round(&env,FE_TONEAREST))return stop(s,entry,GH_ACTOR_MOTION_CALLEE);
  for(unsigned i=0;i<3;i++){
   const float x=number(word(a->alias_f0+4*i)),z=number(word(b->alias_f0+4*i));
   origin[i]=shot?mul(add(x,z),.5f):add(mul(x,.5f),mul(z,.5f));
  }
  float dx=sub(player[0],origin[0]),dz=sub(player[2],origin[2]);
  int failed=fesetround(FE_TOWARDZERO);
  origin[1]=shot?add(player[1],number(0x3e99999a)):player[1];
  if(fesetenv(&env)||failed||!isfinite(origin[0])||!isfinite(origin[1])||!isfinite(origin[2]))
   return stop(s,entry,GH_ACTOR_MOTION_UNSUPPORTED);
  if(shot){
   static const uint32_t spread[8]={0,0x3db2b8c2,0x3e32b8c2,0x3e860a92,0,0xbdb2b8c2,0xbe32b8c2,0xbe860a92};
   float yaw,sine,cosine;
   uint32_t pc=0;
   if(gh_game_angle_001f8180(dx,dz,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
    return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
   if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26d688,GH_ACTOR_MOTION_CALLEE);
   yaw=add(yaw,number(spread[variant]));
   if(fesetenv(&env))return stop(s,0x26d718,GH_ACTOR_MOTION_CALLEE);
   if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
    return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
   const float speed=heat==5?1.5f:number(0x3f99999a);
   if(!set_round(&env,FE_TONEAREST))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
   velocity[0]=mul(sine,speed);velocity[2]=mul(cosine,speed);
   if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
  }
  memcpy(s->r801_projectile_origin,origin,12);
  memcpy(s->r801_a6_velocity,velocity,12);
  s->r801_projectile_yaw=word(e->object.view.bytes+0x104);
  s->r801_projectile_stage=4;
 }
 if(s->r801_projectile_stage==4){
  if(gh_om_factory_initialize_runtime_3be(f,o))
   return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->r801_projectile_stage=5;
 }
 gh_om3be_state *state=(gh_om3be_state *)o->initialization;
 if(s->r801_projectile_stage!=5||!state)return stop(s,entry,GH_ACTOR_MOTION_ARGUMENT);
 if(gh_om3be_launch_r801_001bb548(state,e,s->r801_projectile_origin,s->r801_a6_velocity,heat,kind,&s->impact_bindings))
  return stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!shot)put(o->view.bytes+0x104,s->r801_projectile_yaw);
 *c=(gh_om_runtime_create){0};s->r801_projectile_stage=0;
 return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_r801_a6_shot_0026bef0(gh_enemy202_move *s,unsigned variant)
{
 return r801_a6_launch(s,31,variant);
}
gh_actor_motion_status gh_enemy_r801_a6_ground_0026db00(gh_enemy202_move *s)
{
 return r801_a6_launch(s,39,0);
}
