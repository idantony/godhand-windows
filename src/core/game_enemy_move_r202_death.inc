/* Original443BF0->25E908: R202251's first real Give07 death retains
 * its own MD1 ledger/C1. This is independent of the later room outro. */
static int r202_death_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_actor*a=s->enemy;const gh_actor_motion*m=s->runtime.motion;
 if(!a||s->runtime.entry!=&a->entry||m!=&a->motion.motion||a->entry.object.view.bytes!=p||
    !gh_actor_motion_r202_entry_owner(&m->b)||
    word(p+0x424)||half(p+0x54a)||!word(p+0x17ac)||word(p+0x17ac)>3||word(p+0x17b4)!=3||p[0x17c3]||p[0x2f7]||
    !(word(p+0x16d4)&0x1000u)||word(p+0x16c4)||
    word(p+0x6ec)||word(p+0x6f0)||a->timers.held||a->timers.loose||a->timers.room_weapon_factory||
    a->timers.room_weapon_handle||a->timers.room_weapon_stage||a->timers.room_weapon_drop_stage)return 0;
 const uint16_t mode=half(p+0x2f4);
 if(mode!=2&&mode!=0x202)return 0;
 if(mode==0x202&&(p[0x2f6]!=0&&p[0x2f6]!=5&&p[0x2f6]!=6))return 0;
 if(mode==2&&p[0x2f6]>1)return 0;
 if(s->death_phase==2&&s->substate67_motion.active){
  const unsigned row=s->reaction_resource_offset;
  return (row==0xacc||row==0xad4)&&gh_actor_motion_matches_pending_enemy_call(&a->entry,
    &s->substate67_motion,m,row,row+4,0,5,0,1);
 }
 if(m->b.model->motion_owner!=m)return 0;
 if(completed_registered_motion_call(s,0,5,0)&&(bound_recovery_row(s,0xacc)||bound_recovery_row(s,0xad4)))
  return mode==2||p[0x436];
 return mode==2&&!p[0x2f6]&&(s->death_phase==0||s->death_phase==1||s->death_phase==12)&&
  completed_registered_motion_call(s,0,10,0)&&gh_r202_square_result(m,p);
}
int gh_enemy_r202_reaction_sound_request(const gh_actor_model*model,const gh_motion_sound_request*q)
{
 if(!model||!model->enemy_entry)return 0;
 const gh_enemy202_move*s=model->enemy_entry->reaction_move;
 const gh_enemy_actor*a=s?s->enemy:NULL;
 if(!a||model->enemy_entry!=&a->entry||s->runtime.entry!=&a->entry||!s->runtime.motion||
    s->runtime.motion!=model->motion_owner||
    model!=&a->entry.initialize.model.model||!q||
    (q!=&s->reaction_sound&&q!=&s->dagger[0].sound&&q!=&s->dagger[1].sound)||
    q->model!=model||q->actor!=&a->entry.object.view||q->other_actor||q->part||q->sequence_owner||q->bank!=1||
    q->argument7||q->argument8)return 0;
 const uint8_t*p=model->root.bytes;const gh_actor_motion*m=s->runtime.motion;
 /*2166CC/216718 ->26B240: each live marker owns its hand transaction. */
 if (gh_r700_em24_0c_owner(&m->b)) {
  if(q==&s->reaction_sound||q->program!=0x1e||m->b.model!=model||
     (s->pending_ai_pc!=0x216078&&s->pending_ai_pc!=0x217560))return 0;
   const unsigned i = q == &s->dagger[1].sound;
   const gh_om_r202_dagger_call *shot = &s->dagger[i];
   if (s->pending_ai_pc == 0x217560)
     return word(p + 0x2f4) == 0x31100 && p[0x1864] == 1 && (half(p + 0x3ac) & 3u) && shot->stage == 3 &&
            shot->object && shot->source == &a->entry && shot->part == (i ? 16u : 10u) &&
            completed_registered_motion_call(s, 0, 3, (uint16_t)(2u * p[0x17c3])) &&
            bound_recovery_row(s, 0x1668);
   if (word(p + 0x2f4) != 0x70c00)
     return 0;
   return shot->stage == 3 && shot->object && shot->source == &a->entry && shot->part == (i ? 16u : 10u) &&
          (half(p + 0x3ac) & (1u << i)) && !word(p + 0x5f8 + 4 * i) &&
          completed_registered_motion_call(s, 0, 3, (uint16_t)(2u * p[0x17c3])) &&
          bound_recovery_row(s, 0x1634);
 }

 if (gh_r201_wave_death_bound(m))
   return q == &s->reaction_sound && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 &&
          s->death_phase == 4 && q->program == 8 && r201_wave_death_owner(s, p);
 if (gh_r201_pair205_death_model(model))
   return q == &s->reaction_sound && s->dispatch_pc == 0x25e600 && s->pending_ai_pc == 0x25e790 &&
          s->death_phase == 4 && q->program == 8 && gh_r202_escort_bound_death(m) &&
          r202_escort_death_owner(s, p);
 if(a->entry.request.entry_number){
  if(!gh_r202_escort_model(model,&a->entry.object.view)||m->b.model!=model)return 0;
  if(q==&s->reaction_sound){
   if(s->dispatch_pc==0x25e600&&s->pending_ai_pc==0x25e790&&s->death_phase==4&&q->program==8&&r202_escort_death_owner(s,p))return 1;
   const uint32_t mode=word(p+0x2f4);
   if(!q->program&&s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x24c3c8&&s->state1_phase==8)
    return mode==1&&!word(p+0x424)&&r202_square_reaction(s,p);
   return ((s->pending_ai_pc==0x23b968&&mode==0x16b00)||(s->pending_ai_pc==0x23c620&&mode==0x16c00))&&
     s->substate67_stage==109&&(half(p+0x3ac)&3u)&&!word(p+0x5f0)&&!word(p+0x424)&&
     (q->program==10||q->program==11)&&completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x17f8);
  }
  const unsigned i=q==&s->dagger[1].sound;
  const gh_om_r202_dagger_call *shot=&s->dagger[i];
  if(s->pending_ai_pc==0x217560&&word(p+0x2f4)==0x31100&&q->program==0x1e)
   return shot->stage==3&&shot->object&&shot->source==&a->entry&&shot->part==(i?16u:10u)&&
    (half(p+0x3ac)&3u)&&p[0x1864]==1&&completed_registered_motion_call(s,0,3,0)&&bound_recovery_row(s,0x1668);
  return s->pending_ai_pc==0x216078&&word(p+0x2f4)==0x70c00&&q->program==0x1e&&
    shot->stage==3&&shot->object&&shot->source==&a->entry&&shot->part==(i?16u:10u)&&
    (half(p+0x3ac)&(1u<<i))&&!word(p+0x5f8+4*i)&&
    completed_registered_motion_call(s,0,3,0)&&bound_recovery_row(s,0x1634);
 }
 if(q!=&s->reaction_sound)return 0;
 if(s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x24c3c8&&gh_actor_motion_r202_entry_owner(&m->b)&&
    m==&a->motion.motion&&m->b.model==model&&model->motion_owner==m&&word(p+0x2f4)==1&&
    half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+3u&&word(p+0x17ac)<=half(p+0x548)&&
    word(p+0x17b4)==3&&!word(p+0x424)&&!p[0x17c3]){
  if(s->state1_phase==29)return q->program==0x23&&completed_registered_motion_call(s,0,10,0)&&gh_r202_square_result(m,p);
  if(s->state1_phase==8)return !q->program&&completed_registered_motion_call(s,0,2,0)&&
    (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0));
  return 0;
 }
 if(s->dispatch_pc!=0x25e600||s->pending_ai_pc!=0x25e790||!r202_death_owner(s,p))return 0;
 const unsigned cue=s->death_phase==12?0x23:s->death_phase==4?8:UINT_MAX;
 return cue!=UINT_MAX&&q->program==(int16_t)(half(model->root.bytes+0x424)+cue);
}
#include "game_actor_motion_r103_twin_death.h"
static gh_actor_motion_status registered_death_sound(gh_enemy202_move*s,uint8_t*p,unsigned cue)
{
 gh_actor_motion*m=s->runtime.motion;gh_enemy_actor*a=s->enemy;
 const int r104=(cue==0x23||cue==8)&&gh_actor_motion_r104_wall_resource(&m->b)&&
   !half(p+0x54a)&&(word(p+0x17b4)==3||word(p+0x17b4)==6)&&
   word(p+0x17ac)>0&&word(p+0x17ac)<=word(p+0x17b4);
 const int em65 = cue == 8 && s->runtime.entry && s->pending_ai_pc == 0x25e790 &&
     s->death_phase == 4 && gh_r704_hold_death_binding(&m->b) && gh_r704_hold_bound(m, 0x3988);
 const unsigned twin_row = cue == 8 && s->pending_ai_pc == 0x25e790 && s->death_phase == 4
                              ? gh_r103_twin_dead_bound(m) : 0;
    if (twin_row != 0x338 && twin_row != 0x340 && !em65 && !(cue == 8 && r400_death_owner(s, p)) && !r104 && !r202_death_owner(s, p) &&
     !((cue == 8 || cue == 0x23) && late_death_owner(s, p)) &&
     !(cue == 8 && (r804_weak_square_death_owner(s,p) || r201_wave_death_owner(s,p) || r202_escort_death_owner(s, p) || r302_death_owner(s, p))))
   return stop(s, 0x25e908, GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->reaction_sound.actor)s->reaction_sound=(gh_motion_sound_request){.model=m->b.model,
   .actor=&a->entry.object.view,.bank=1,.program=(int16_t)(half(p+0x424)+cue)};
 if(!m->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
 if(a->entry.reaction_move)return stop(s,0x2cba48,GH_ACTOR_MOTION_BUSY);
 uint32_t handle,pc=0;a->entry.reaction_move=s;
 gh_actor_motion_status status=m->b.sound(m->b.sound_context,&s->reaction_sound,&handle,&pc);
 a->entry.reaction_move=NULL;
 if(status)return stop(s,pc?pc:0x2cba48,status);
 s->reaction_sound=(gh_motion_sound_request){0};return GH_ACTOR_MOTION_OK;
}
