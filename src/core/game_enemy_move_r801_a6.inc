#include "game_actor_motion_r801_a6.h"
#include "game_enemy_r801_a6_projectile.h"
int gh_enemy_r801_a6_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 const gh_enemy_entry*e=m?m->enemy_entry:NULL;const gh_enemy202_move*s=e?e->reaction_move:NULL;
 return s&&s->runtime.entry==e&&s->runtime.motion==m->motion_owner&&s->enemy&&
  e==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&s->pending_ai_pc==0x24a768&&
  s->substate67_stage==249&&q==&s->hit_sound&&q->model==m&&q->actor==&e->object.view&&!q->part&&
  q->bank==1&&q->program==30&&!q->argument7&&!q->argument8&&gh_r801_a6_source(e);
}
static gh_actor_motion_status advance_r801_a6_0024a768(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=240,CHILDREN,SETUP,STEP,END,CHOOSE,ROTATE,TRANSLATE,AFTER,CUE,DRAW,SHOT,GROUND,DONE};
 gh_enemy_entry*e=s->runtime.entry;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!r801_a29_owner(s,p))return stop(s,0x24a768,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  if((word(p+0x2f4)&0xff00ffffu)!=0xa600u||p[0x2f6]>1)return stop(s,0x24a768,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30400u);s->substate67_stage=p[0x2f6]?STEP:BIND;
 }
 if(s->substate67_stage==BIND){p[0x1864]=0;gh_actor_motion_status x=r801_a29_bind(s,0x3d8c);if(x)return x;s->substate67_stage=CHILDREN;}
 if(s->substate67_stage==CHILDREN){
  if(word(p+0x748))return stop(s,0x281320,GH_ACTOR_MOTION_UNSUPPORTED);
  if(word(p+0x74c)||word(p+0x750))return stop(s,0x283240,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=SETUP;
 }
 if(s->substate67_stage==SETUP){
  /* Exact2609A8(actor,50,3B,3E,-1,0), both original Give parameter rows. */
  for(unsigned at=0x1870;at<=0x1884;at+=0x14){put(p+at,0x3b);put(p+at+4,50);put(p+at+8,0x3e);put(p+at+12,UINT32_MAX);put_half(p+at+16,0);}
  put(p+0x600,0);put_half(p+0x568,0);++p[0x2f6];s->substate67_stage=STEP;
 }
 if(s->substate67_stage==STEP){
  if(gh_r801_a6_row(m)!=0x3d8c)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x800000u);int ended=0;
  gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*s->enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=ended?END:ROTATE;
 }
 if(s->substate67_stage==END){
  const unsigned rank=heat_category(s);if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
  if(rank<3)s->substate67_stage=CHOOSE;else{enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;}
 }
 if(s->substate67_stage==CHOOSE){
  if(!s->r801_a6_choice_drawn){uint32_t draw;if(gh_game_mt_next_0030f348(&e->b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_CALLEE);s->r801_a6_choice_bit=(uint8_t)(draw&1u);s->r801_a6_choice_drawn=1;}
  const float distance=number(word(p+0x618));
  if(!isfinite(distance))return stop(s,0x24a8a0,GH_ACTOR_MOTION_UNSUPPORTED);
  if(s->r801_a6_choice_bit&&distance>64){enemy_decision(p,0,0x6c,0);s->substate67_stage=AFTER;}
  else{enemy_decision(p,0,0xa1,0);s->substate67_stage=ROTATE;}
 }
 if(s->substate67_stage==ROTATE){gh_actor_motion_status x=r801_a29_root(s,p,0);if(x)return x;s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){gh_actor_motion_status x=r801_a29_root(s,p,1);if(x)return x;s->substate67_stage=AFTER;}
 if(s->substate67_stage==AFTER){
  if(!(half(p+0x3ac)&1u))s->substate67_stage=DONE;
  else{
   const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
   if(!isfinite(timer)||!isfinite(rate))return stop(s,0x24a918,GH_ACTOR_MOTION_UNSUPPORTED);
   fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24a924,GH_ACTOR_MOTION_CALLEE);
   const float next=sub(timer,rate);if(fesetenv(&env)||!isfinite(next))return stop(s,0x24a924,GH_ACTOR_MOTION_UNSUPPORTED);
   put(p+0x600,bits(next));if(next<=0){put(p+0x600,0x420c0000u);s->substate67_stage=CUE;}else s->substate67_stage=GROUND;
  }
 }
 if(s->substate67_stage==CUE){
  if(!m->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!s->hit_sound.model)s->hit_sound=(gh_motion_sound_request){.model=m->b.model,.actor=&e->object.view,.bank=1,.program=30};
  if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x2cba48,GH_ACTOR_MOTION_BUSY);
  uint32_t handle=0;e->reaction_move=s;gh_actor_motion_status x=m->b.sound(m->b.sound_context,&s->hit_sound,&handle,&pc);e->reaction_move=NULL;
  if(x)return stop(s,pc?pc:0x2cba48,x);s->substate67_stage=DRAW;
 }
 if(s->substate67_stage==DRAW){
  uint32_t draw;if(gh_game_mt_next_0030f348(&e->b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_CALLEE);
  const uint8_t first=(draw&1u)?0:4;
  s->r801_a6_variants[0]=first;s->r801_a6_variants[1]=(uint8_t)(first+2);
  s->r801_a6_variants[2]=(uint8_t)(first+1);s->r801_a6_variants[3]=(uint8_t)(first+3);
  s->r801_a6_shot_index=0;s->r801_a6_shot_count=2;s->r801_a6_rank_checked=0;s->substate67_stage=SHOT;
 }
 if(s->substate67_stage==SHOT){
  for(;;){
   while(s->r801_a6_shot_index<s->r801_a6_shot_count){
    if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x26bef0,GH_ACTOR_MOTION_BUSY);
    e->reaction_move=s;gh_actor_motion_status x=gh_enemy_r801_a6_shot_0026bef0(s,s->r801_a6_variants[s->r801_a6_shot_index]);e->reaction_move=NULL;
    if(x)return x;++s->r801_a6_shot_index;
   }
   if(s->r801_a6_rank_checked)break;
   const unsigned rank=heat_category(s);if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
   s->r801_a6_rank_checked=1;if(rank>=3)s->r801_a6_shot_count=4;else break;
  }
  put_half(p+0x568,s->r801_a6_variants[0]?0:1);s->substate67_stage=GROUND;
 }
 if(s->substate67_stage==GROUND){
  if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x26db00,GH_ACTOR_MOTION_BUSY);
  e->reaction_move=s;gh_actor_motion_status x=gh_enemy_r801_a6_ground_0026db00(s);e->reaction_move=NULL;
  if(x)return x;s->substate67_stage=DONE;
 }
 if(s->substate67_stage==DONE)s->substate67_stage=5;
 return advance_state0_tail(s,p);
}
