#include "game_actor_motion_late_take.h"
#include "game_enemy_late_death.h"
/* 443AC0[dep-205]:250->25E908,256->25E8A0,260->25E97C,264->25E9B0. */
static int late_death_row(const gh_enemy202_move*s,const uint8_t*p)
{
 const unsigned dep=word(p+0x564),r=(unsigned)s->reaction_resource_offset;
 return dep==0x256?(r==0x338||r==0x340):dep==0x250?(r==0xacc||r==0xad4):dep==0x260?r==0x31a4:
  dep==0x264?r==((word(p+0x16d4)&0x10000000u)?0x33a8u:0x33b0u):0;
}
static int late_death_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_actor*a=s->enemy;const gh_actor_motion*m=s->runtime.motion;
 if(!a||s->runtime.entry!=&a->entry||m!=&a->motion.motion||m->b.model!=&a->entry.initialize.model.model||
  a->entry.object.view.bytes!=p||!gh_late_take_profile(m->b.model)||half(p+0x54a)||
  !(word(p+0x564)==0x256?gh_em56_lethal_debit(p):
    (word(p+0x17ac)>0&&word(p+0x17ac)<=3&&word(p+0x17b4)==3))||word(p+0x424)||p[0x2f7]||
  !(word(p+0x16d4)&0x1000u)||a->timers.held||a->timers.loose||a->timers.room_weapon_factory||
  a->timers.room_weapon_handle||a->timers.room_weapon_stage||a->timers.room_weapon_drop_stage)return 0;
 const unsigned mode=half(p+0x2f4);
 if(mode!=2&&mode!=0x202)return 0;
 if(mode==2&&p[0x2f6]>1)return 0;
 if(mode==0x202&&p[0x2f6]!=0&&p[0x2f6]!=5&&p[0x2f6]!=6)return 0;
 if(s->death_phase==2&&s->substate67_motion.active&&late_death_row(s,p)){
  const unsigned row=(unsigned)s->reaction_resource_offset;
  return gh_actor_motion_matches_pending_enemy_call(&a->entry,&s->substate67_motion,m,row,row+4,0,5,word(p+0x564)==0x256?2u*p[0x17c3]:0,1);
 }
 /* A fresh Move packet has no cached reaction offset. Validate the
  * continuing C1 against the registered actor and live MD/SEQ pair.
  * This path must never redraw the initial death row or replay the cue. */
 if(!s->reaction_resource_offset&&gh_late_bound_death(m)&&
    (mode==2?p[0x2f6]==1:p[0x436]!=0))return 1;
 if(late_death_row(s,p)&&completed_registered_motion_call(s,0,5,word(p+0x564)==0x256?2u*p[0x17c3]:0)&&
  bound_recovery_row(s,s->reaction_resource_offset))return mode==2||p[0x436];
 return mode==2&&!p[0x2f6]&&(s->death_phase==0||s->death_phase==1||s->death_phase==12||s->death_phase==2)&&gh_late_square_post(m);
}
int gh_enemy_late_death_sound_request(const gh_actor_model*model,const gh_motion_sound_request*q)
{
 if(!model||!model->enemy_entry||!q)return 0;
 const gh_enemy202_move*s=model->enemy_entry->reaction_move;const gh_enemy_actor*a=s?s->enemy:NULL;
 if(!a||model->enemy_entry!=&a->entry||model!=&a->entry.initialize.model.model||
  q!=&s->reaction_sound||q->model!=model||q->actor!=&a->entry.object.view||q->other_actor||q->part||
  q->sequence_owner||q->sequence_record_index||q->sequence_surface||q->bank!=1||q->argument7||q->argument8||
  s->dispatch_pc!=0x25e600||s->pending_ai_pc!=0x25e790||!late_death_owner(s,model->root.bytes))return 0;
 return s->death_phase==12?(word(model->root.bytes+0x564)==0x250&&q->program==0x23):
  s->death_phase==4&&q->program==8;
}
