#include "game_actor_motion_r801_projectile.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_actor_attached_sound.h"
#include "game_actor_motion_r801_a45.h"
int gh_enemy_r801_projectile_sound_source(const gh_actor_model*m,const float*origin,int16_t program)
{
 const gh_enemy_entry*e=m?m->enemy_entry:NULL;const gh_enemy202_move*s=e?e->reaction_move:NULL;
 return s&&e&&s->runtime.entry==e&&s->runtime.motion==m->motion_owner&&s->enemy&&
    s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
    ((s->pending_ai_pc==0x24ae50&&s->substate67_stage==190&&gh_r801_projectile_source(e))||
     (s->pending_ai_pc==0x24b3d0&&(s->substate67_stage==209||s->substate67_stage==210)&&gh_r801_aaab_source(e))||
     (s->pending_ai_pc==0x24a0b0&&s->substate67_stage==227&&gh_r801_a4_source(e)&&program==0x11c))&&
    origin==s->r801_projectile_origin&&s->projectile_create[0].complete&&s->projectile_create[0].object&&
    ((s->r801_projectile_stage==2&&program==0x11c)||(s->r801_projectile_stage==3&&program==0x123));
}
static gh_actor_motion_status launch_r801_projectile_0026db00(gh_enemy202_move*s,uint8_t*p)
{
 gh_enemy_entry*e=s->runtime.entry;gh_actor_motion*m=s->runtime.motion;gh_om_factory*f=s->projectile_factory;
 if(!f||!gh_r801_projectile_source(e))return stop(s,0x26db00,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om_runtime_create*c=&s->projectile_create[0];
 if(!s->r801_projectile_stage){
  gh_om_object*object=NULL;gh_scene_placement_status made=gh_om_factory_create_r801_3be(f,c,e,&object);
  if(made)return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!object){*c=(gh_om_runtime_create){0};return GH_ACTOR_MOTION_OK;}
  s->r801_projectile_stage=1;
 }
 gh_om_object*object=c->object;if(!object||object->runtime_kind!=0x3be)return stop(s,0x30fa98,GH_ACTOR_MOTION_ARGUMENT);
 if(s->r801_projectile_stage==1){
  const gh_actor_model*model=&e->initialize.model.model;const gh_actor_part *a=NULL,*b=NULL;float player[3];
  if(gh_actor_model_part_at(model,9,&a)||gh_actor_model_part_at(model,14,&b)||!a||!b||
     !a->alias_f0||!b->alias_f0||!position(s->player,player))return stop(s,0x26e044,GH_ACTOR_MOTION_ARGUMENT);
  /* Original26E0C0..26E160 halves each part vector before adding it. */
  fenv_t env;if(!set_round(&env,FE_TONEAREST))return stop(s,0x30a468,GH_ACTOR_MOTION_CALLEE);
  float origin[4];int valid=1;
  for(unsigned i=0;i<3;i++){
   const float av=number(word(a->alias_f0+4*i)),bv=number(word(b->alias_f0+4*i));
   if(!isfinite(av)||!isfinite(bv)){valid=0;break;}
   origin[i]=add(mul(av,.5f),mul(bv,.5f));if(!isfinite(origin[i])){valid=0;break;}
  }
  if(fesetenv(&env)||!valid)return stop(s,0x30a468,GH_ACTOR_MOTION_UNSUPPORTED);
  origin[1]=player[1];origin[3]=0;memcpy(s->r801_projectile_origin,origin,16);
  s->r801_projectile_yaw=word(p+0x104);s->r801_projectile_stage=2;
 }
 while(s->r801_projectile_stage==2||s->r801_projectile_stage==3){
  if(m->b.sound!=gh_actor_attached_sound_motion)return stop(s,0x2cb968,GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned index=s->r801_projectile_stage-2;uint32_t pc=0;
  if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x2cb968,GH_ACTOR_MOTION_BUSY);
  e->reaction_move=s;
  const gh_actor_motion_status sound=gh_actor_attached_sound_r801_positioned(m->b.sound_context,m->b.model,
    index?0x123:0x11c,s->r801_projectile_origin,s->r801_projectile_sound+index,&pc);
  e->reaction_move=NULL;
  if(sound)return stop(s,pc?pc:0x2cb968,sound);
  ++s->r801_projectile_stage;
 }
 if(s->r801_projectile_stage==4){
  gh_scene_placement_status made=gh_om_factory_initialize_runtime_3be(f,object);
  if(made)return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->r801_projectile_stage=5;
 }
 if(s->r801_projectile_stage==5){
  const unsigned heat=heat_category(s);gh_om3be_state*state=(gh_om3be_state*)object->initialization;
  if(!heat||!state)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_scene_placement_status made=gh_om3be_launch_r801_001bb548(state,e,s->r801_projectile_origin,(const float[3]){0},heat,40,&s->impact_bindings);
  if(made)return stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED);
  put(object->view.bytes+0x104,s->r801_projectile_yaw);
  *c=(gh_om_runtime_create){0};s->r801_projectile_stage=0;
 }
 return GH_ACTOR_MOTION_OK;
}
