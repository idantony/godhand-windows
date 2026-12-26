#include "game_actor_motion_r801_wait.h"
#include "game_actor_motion_r801_arm_recoil.h"
/* 43AC50[26A-202]=23C244. Never use the default five-way rows or
 * generic turning: original23C360 explicitly skips264/265/26A. */
static int r801_wait_selected_clip(const gh_enemy202_move *s,const gh_actor_motion *m)
{
 const size_t row=s->reaction_resource_offset;
 return (row==0x3d54||row==0x3d5c)&&gh_actor_motion_bound_r801_wait(m)&&
  m->motion.offset==word(m->b.resource+row)&&m->sequence_offset==word(m->b.resource+row+4);
}
int gh_enemy_r801_wait_sound_request(const gh_actor_model *model,const gh_motion_sound_request *q)
{
 const gh_enemy_entry *e=model?model->enemy_entry:NULL;const gh_enemy202_move *s=e?e->reaction_move:NULL;
 if(!s||!q||s->runtime.entry!=e||s->runtime.motion!=model->motion_owner||(s->pending_ai_pc!=0x23b968&&s->pending_ai_pc!=0x23c620)||
    s->substate67_stage!=117||q!=&s->reaction_sound||s->reaction_resource_offset!=0x3d5c||!r801_wait_selected_clip(s,model->motion_owner))return 0;
 const uint8_t *p=e->object.view.bytes;const unsigned base=word(p+0x424);
 return q->model==model&&q->actor==&e->object.view&&!q->other_actor&&!q->part&&q->bank==1&&
  !q->argument7&&!q->argument8&&!q->sequence_owner&&!word(p+0x5f0)&&(half(p+0x3ac)&3u)&&
  (q->program==(int16_t)(base+0xa)||q->program==(int16_t)(base+0xb)||q->program==(int16_t)(base+0xe));
}
static gh_actor_motion_status advance_r801_wait_0023b968(gh_enemy202_move *s,uint8_t *p)
{
 enum{SELECT=110,BIND,SAMPLE,CHOOSE,ROTATE,TRANSLATE,CUE,CUE_SOUND};
 gh_enemy_actor *e=s->enemy;gh_actor_motion *m=e?&e->motion.motion:NULL;uint32_t pc=0;
 if(!m||s->runtime.entry!=&e->entry||s->runtime.motion!=m||!e->b.canonical_rate||!gh_r801_wait_binding(&m->b)||
    m->b.model->root.bytes!=p||p[0x17c3]>1||word(p+0x6ec))return stop(s,0x23b968,GH_ACTOR_MOTION_UNSUPPORTED);
 const int after=(s->substate67_stage>=ROTATE&&s->substate67_stage<=CUE_SOUND)||(s->substate67_stage>=5&&s->substate67_stage<SELECT);
 if(after&&!r801_wait_selected_clip(s,m))return stop(s,0x23b968,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!after&&((word(p+0x2f4)&0xff00ffffu)!=(s->pending_ai_pc==0x23c620?0x6c00u:0x6b00u)||p[0x2f6]>1))return stop(s,0x23b968,GH_ACTOR_MOTION_UNSUPPORTED);
 /* Move's continuation is new each frame. Recover the already issued own
  * pair from its completed C1, never draw/select it a second time. */
 if(!s->substate67_stage&&p[0x2f6]==1&&!s->reaction_resource_offset&&gh_actor_motion_bound_r801_wait(m))
  s->reaction_resource_offset=(uint16_t)(m->motion.offset==word(m->b.resource+0x3d54)?0x3d54:0x3d5c);
 put(p+0x16d0,word(p+0x16d0)|0x400u);
 if(!s->substate67_stage){if(!p[0x2f6])p[0x1864]=0;s->substate67_stage=p[0x2f6]?SAMPLE:SELECT;}
 if(s->substate67_stage==SELECT){uint32_t random;
  if(gh_game_mt_next_0030f348(&e->entry.b.init->random,&random))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->reaction_resource_offset=(uint16_t)(0x3d54+8u*(random&1u));s->substate67_stage=BIND;
 }
 if(s->substate67_stage==BIND){
  /* Optional real children have their own mode setters. Do not substitute
   * a raw guest pointer or invent them when the original pointer is NULL. */
  gh_actor_motion_call *c=&s->substate67_motion;
  if(!c->active){
   if(word(p+0x748))return stop(s,0x281278,GH_ACTOR_MOTION_UNSUPPORTED);
   if(word(p+0x74c)||word(p+0x750))return stop(s,0x283188,GH_ACTOR_MOTION_UNSUPPORTED);
   const size_t row=s->reaction_resource_offset;
   if(row!=0x3d54&&row!=0x3d5c)return stop(s,0x23c244,GH_ACTOR_MOTION_UNSUPPORTED);
   gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
    word(m->b.resource+row),word(m->b.resource+row+4),0,10,(uint16_t)(2u*p[0x17c3]),1);
   if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);}
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(c);if(x)return stop(s,c->frontier?c->frontier:0x2a8578,x);
  put(p+0x5f0,1);++p[0x2f6];s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){
  if(!r801_wait_selected_clip(s,m))return stop(s,0x23b968,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*e->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=ended?CHOOSE:ROTATE;
 }
 if(s->substate67_stage==CHOOSE){gh_actor_motion_status x=choose_after_substate_002705d8(s,p);if(x)return x;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_scaled_0014f9f0(&e->entry.object.view,e->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=CUE;}
 if(s->substate67_stage==CUE){if((half(p+0x3ac)&3u)&&word(p+0x5f0)){put(p+0x5f0,0);s->substate67_stage=CUE_SOUND;}else s->substate67_stage=5;}
 if(s->substate67_stage==CUE_SOUND){
  gh_motion_sound_request *q=&s->reaction_sound;
  if(!q->model){uint32_t random;if(gh_game_mt_next_0030f348(&e->entry.b.init->random,&random))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
   static const uint8_t cues[]={0xa,0xb,0xe};const uint16_t program=(uint16_t)(word(p+0x424)+cues[random%3u]);
   *q=(gh_motion_sound_request){.model=m->b.model,.actor=&e->entry.object.view,.bank=1};memcpy(&q->program,&program,2);}
  if(!m->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
  if(e->entry.reaction_move)return stop(s,0x2cba48,GH_ACTOR_MOTION_BUSY);e->entry.reaction_move=s;
  uint32_t handle;gh_actor_motion_status x=m->b.sound(m->b.sound_context,q,&handle,&pc);e->entry.reaction_move=NULL;
  if(x)return stop(s,pc?pc:0x2cba48,x);s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

/* Original270628 ->270654/270644 ->270C5C. Both wait clips end here;
 * EM6A does not evaluate the ordinary escape/hazard/target-angle branches. */
static inline gh_actor_motion_status r801_choose_002705d8(gh_enemy202_move *s,uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 const int wait = (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) &&
                  s->substate67_stage == 113 &&
                  word(p + 0x2f4) == (s->pending_ai_pc == 0x23c620 ? 0x16c00u : 0x16b00u) &&
                  r801_wait_selected_clip(s, m);
 const int arm = s->pending_ai_pc == 0x25b6e8 && s->state1_phase == 65 && word(p + 0x2f4) == 0x11b01u &&
                 gh_actor_motion_bound_r801_arm_recoil(m);
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||
    s->runtime.entry->object.view.bytes!=p||(!wait&&!arm)||(int16_t)half(p+0x54a)<=0||
    !m->motion.frames||!p[0x436]||m->step_stage||
    m->sequence_stage||m->sequence_pending||m->sequence_time!=(float)(m->motion.frames-1))
  return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
 p[0x2f4]=0;p[0x2f5]=(word(p+0x16d0)&0x01000000u)?0xa5:0xa1;
 p[0x2f6]=0;p[0x2f7]=0;
 return GH_ACTOR_MOTION_OK;
}
