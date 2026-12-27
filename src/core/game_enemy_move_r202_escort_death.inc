/* 443AC0[205] selects MD2 1760/1768 before ordinary25F1F0. */
static int r202_escort_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_actor *a=s->enemy;const gh_actor_motion *m=s->runtime.motion;
 if(!a||s->runtime.entry!=&a->entry||m!=&a->motion.motion||s->runtime.timers!=&a->timers||p!=a->entry.object.view.bytes||
  !gh_r202_escort_death_ledger(m)||a->timers.held||a->timers.loose||a->timers.room_weapon_factory||a->timers.room_weapon_handle||
  a->timers.room_weapon_stage||a->timers.room_weapon_drop_stage)return 0;
 const unsigned mode=half(p+0x2f4);
 if(mode!=2&&mode!=0x202)return 0;
 if(mode==2&&p[0x2f6]>1)return 0;
 if(mode==0x202&&p[0x2f6]>4)return 0;
 if(s->death_phase==2&&s->substate67_motion.active){
  const unsigned row=s->reaction_resource_offset;
  return mode==2&&!p[0x2f6]&&(row==0x1760||row==0x1768)&&
   gh_actor_motion_matches_pending_enemy_call(&a->entry,&s->substate67_motion,m,row,row+4,0,5,0,1);
 }
 if(gh_r202_escort_bound_death(m)){
  if(mode==2)return completed_registered_motion_call(s,0,5,0);
  if(!p[0x436])return 0;
  if(completed_registered_motion_call(s,0,5,0))return 1;
  /* 2A84A8 has cleared only its invocation proof. The actual C1 pair and
   * end sample remain while25F1F0 fades and releases the actor. */
  return p[0x2f6]&&(word(p+0x16d4)&2u)&&p[0x531]==0xff&&(half(p+0x62c)&4u)&&
    half(p+0x570)==0xffff&&word(p+0x574)==2&&!m->original_call.complete;
 }
 return mode==2&&!p[0x2f6]&&(s->death_phase==0||s->death_phase==1)&&
  ((gh_r201_operator206_resource(&m->b)&&completed_registered_motion_call(s,0,5,0)&&
    (bound_recovery_row(s,0x1594)||bound_recovery_row(s,0x159c)))||
   (gh_r201_pair205_death_model(m->b.model)&&
    completed_registered_motion_call(s,0,0,0)&&bound_recovery_row(s,0x1560))||
   gh_r202_native_guard_square_sample(m)||
   (completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x17f8))||
   gh_r202_escort_attack_clip(m->b.model,&a->entry.object.view,1))&&
  !m->step_stage&&!m->sequence_stage&&!m->sequence_pending;
}
