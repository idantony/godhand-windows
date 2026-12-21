#include "game_enemy_r400_wake.h"
/* R400's authored seven EM10 actors. Init's texture exchange changes
 * runtime emNo without lending a different DAT or MD occurrence. */
static int registered_r400_wake_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
  s->runtime.timers!=&s->enemy->timers||!registered_motion(&s->runtime)||invalid_registered_motion_witness(s)||
  !registered_own_motion_resource(s))return 0;
 const gh_enemy_entry*e=s->runtime.entry;const gh_actor_model*m=&e->initialize.model.model;
 if(!e->b.work||e->b.work->room!=0x400||e->request.object_kind!=0x210||
  !gh_enemy_stage4_is_cem00_entry(&e->request,0x400)||e->object.view.bytes!=p||
  m->native_identity!=m||!m->ready||!m->parts_ready||!m->part_count||m->part_count!=m->parts_allocated||
  m->root.bytes!=p||m->root.size<0x1898||!gh_enemy_entry_model_has_registered_resource(m))return 0;
 static const uint16_t runtime[]={0x248,0x24c,0x21d,0x22c,0x24c,0x248,0x21d};
 static const uint8_t model[]={1,1,2,0,1,1,2};const unsigned stamp=e->request.entry_number;
 if(stamp>=7||word(p+0x564)!=runtime[stamp]||e->initialize.model.occurrence!=model[stamp]||
  half(p+0x640)!=stamp||p[0x1650]||p[0x1651]!=stamp||p[0x17c3]>1||!positive_hp(p)||
  word(p+0x1644)!=e->request.flags||word(p+0x1648)!=e->request.dependency_kind||
  word(p+0x164c)!=e->request.dependency_flags||word(p+0x6ec)||word(p+0x6f0))return 0;
 const gh_enemy_timers*t=&s->enemy->timers;
 if(t->loose||t->room_weapon_handle||t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_drop_stage)return 0;
 return stamp==2||stamp==3?gh_registered_equipment_owner(e,gh_enemy_timers_held_weapon(t),0x366):!t->held;
}
static int r400_wake_pair(const gh_enemy202_move*s,size_t row,unsigned blend)
{return bound_recovery_row(s,row)&&completed_registered_motion_call(s,0,blend,2u*s->runtime.entry->object.view.bytes[0x17c3]);}
static int registered_r400_wait(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p)||p[0x2f7]||
  (s->pending_ai_pc!=0x23b968&&s->pending_ai_pc!=0x23c620))return 0;
 const unsigned stage=s->substate67_stage;
 if(s->substate67_phase==(s->pending_ai_pc==0x23b968?0x6b:0x6c)&&
  ((stage>=106&&stage<=109)||(stage>=5&&stage<=32)))
  return r400_wake_pair(s,0x13e8,10)||r400_wake_pair(s,0x13f0,10);
 if(half(p+0x2f4)!=(s->pending_ai_pc==0x23b968?0x6b00:0x6c00)||p[0x2f6]>1)return 0;
 if(p[0x2f6])return r400_wake_pair(s,0x13e8,10)||r400_wake_pair(s,0x13f0,10);
 if(s->substate67_motion.active)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,&s->substate67_motion,
  s->runtime.motion,s->reaction_resource_offset,s->reaction_resource_offset+4,0,10,2u*p[0x17c3],1)&&
  (s->reaction_resource_offset==0x13e8||s->reaction_resource_offset==0x13f0);
 return r400_wake_pair(s,0x10a8,0)||r400_wake_pair(s,0x10a8,10)||r400_wake_pair(s,0x10b0,10)||r400_wake_pair(s,0x10c0,10);
}
static int registered_r400_approach(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p)||s->pending_ai_pc!=0x213710||p[0x2f7])return 0;
 if(s->substate67_stage>=78&&s->substate67_stage<=81)return r400_wake_pair(s,0x10c0,10);
 if(half(p+0x2f4)!=0x600||p[0x2f6]>1)return 0;
 if(p[0x2f6])return r400_wake_pair(s,0x10c0,10);
 if(s->substate67_motion.active)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,&s->substate67_motion,
  s->runtime.motion,0x10c0,0x10c4,0,10,2u*p[0x17c3],1);
 return r400_wake_pair(s,0x10a8,10)||r400_wake_pair(s,0x10b0,10)||r400_wake_pair(s,0x13e8,10)||r400_wake_pair(s,0x13f0,10);
}
static int registered_r400_choice(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p))return 0;
 if(s->pending_ai_pc==0x211c08&&s->substate67_stage==46&&half(p+0x2f4)==0&&p[0x2f6]<=3&&!p[0x2f7])
  return r400_wake_pair(s,p[0x2f6]==1||p[0x2f6]==2?0x10a8:0x10b0,10);
 if(s->pending_ai_pc==0x213710&&s->substate67_stage==79)return registered_r400_approach(s,p);
 return s->pending_ai_pc==0x214298&&(s->substate67_stage==56||s->substate67_stage==59||s->substate67_stage==61)&&
  (r400_wake_pair(s,0x10cc,5)||r400_wake_pair(s,0x10d4,5));
}
static int registered_r400_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!registered_r400_wake_owner(s,p))return 0;
 if(s->pending_ai_pc==0x213710&&(s->substate67_stage==78||s->substate67_stage==79))return registered_r400_approach(s,p);
 if(s->pending_ai_pc==0x214298&&s->substate67_stage==60)return r400_wake_pair(s,0x10cc,5)||r400_wake_pair(s,0x10d4,5);
 return (s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)&&s->substate67_stage==105&&p[0x436]&&
  registered_r400_wait(s,p)&&((r400_wake_pair(s,0x13e8,10)&&completed_interval_sample(s->runtime.motion,p,1))||
   (r400_wake_pair(s,0x13f0,10)&&completed_interval_sample(s->runtime.motion,p,0)));
}
/* All four near slots enter2653CC; all far slots enter267818.
 * Their >=25 branch returns zero without a draw (including left366).
 * Preserve the exact unported close frontier rather than using EM0B's
 * different265380/266F70 attacks. */
static gh_actor_motion_status r400_wake_attack_choice(gh_enemy202_move*s,uint8_t*p,float d,unsigned heat,int*chosen)
{
 if(!registered_r400_choice(s,p))return stop(s,0x26368c,GH_ACTOR_MOTION_UNSUPPORTED);
 *chosen=0;
 if(d>=(heat<2?4.0f:6.25f)&&(word(p+0x16e0)||d>=25.0f))return GH_ACTOR_MOTION_OK;
 return stop(s,d<(heat<2?4.0f:6.25f)?0x2653cc:0x267818,GH_ACTOR_MOTION_UNSUPPORTED);
}

/* Original23C5F4 ->2744E0 follows the interval1 cue on13E8.
 * Bind this exact native request only while its shared callback is active. */
int gh_enemy_r400_recovery_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 if(!m||!q||m->native_identity!=m||!m->enemy_entry||!m->enemy_entry->reaction_move)return 0;
 const gh_enemy202_move*s=m->enemy_entry->reaction_move;const uint8_t*p=m->root.bytes;
 return s->runtime.entry==m->enemy_entry&&s->runtime.motion==m->motion_owner&&registered_r400_wait(s,p)&&
  r400_wake_pair(s,0x13e8,10)&&s->substate67_stage==109&&q==&s->reaction_sound&&q->model==m&&
  q->actor==&m->enemy_entry->object.view&&q->bank==1&&!q->other_actor&&!q->part&&!q->argument7&&!q->argument8&&
  !q->sequence_owner&&!q->sequence_record_index&&!q->sequence_surface&&!memcmp(q->sequence_record,(const uint8_t[12]){0},12)&&
  !word(p+0x424)&&(q->program==10||q->program==11);
}
