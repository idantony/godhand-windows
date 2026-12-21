/* 443AC0[252-205]->25EAF0: one MT selects1338/1340.
 * 16D4.1000 retains this registered boss for the R302 outro. */
static int r302_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_actor *a=s->enemy;const gh_actor_motion *m=s->runtime.motion;
 if(!a||s->runtime.entry!=&a->entry||m!=&a->motion.motion||s->runtime.timers!=&a->timers||
  p!=a->entry.object.view.bytes||!registered_r302_em52_owner(&s->runtime)||!gh_r302_death_ledger(m)||
  a->timers.held||a->timers.loose||a->timers.room_weapon_factory||a->timers.room_weapon_handle||
  a->timers.room_weapon_stage||a->timers.room_weapon_drop_stage)return 0;
 const unsigned mode=half(p+0x2f4);
 if(mode!=2&&mode!=0x202)return 0;
 if(mode==2&&p[0x2f6]>1)return 0;
 if(mode==0x202&&p[0x2f6]!=0&&p[0x2f6]!=5&&p[0x2f6]!=6)return 0;
 if(s->death_phase==2&&s->substate67_motion.active){
  const unsigned row=s->reaction_resource_offset;
  return mode==2&&!p[0x2f6]&&(row==0x1338||row==0x1340)&&
   gh_actor_motion_matches_pending_enemy_call(&a->entry,&s->substate67_motion,m,row,row+4,0,5,0,1);
 }
 if(gh_r302_bound_death(m))return completed_registered_motion_call(s,0,5,0)&&(mode==2||p[0x436]);
 /* QA11771 retains24F4 wait at sample26 when Give07 kills it. */
 return mode==2&&!p[0x2f6]&&(s->death_phase==0||s->death_phase==1)&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x24f4)&&
  !m->step_stage&&!m->sequence_stage&&!m->sequence_pending;
}
