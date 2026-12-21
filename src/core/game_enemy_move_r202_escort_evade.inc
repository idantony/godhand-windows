/* 436120->215124 uses15A4/15A8, four ticks and unit root scale.
 * Keep the issued call when215460 changes the destination before2705D8. */
static int r202_escort_evade_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!r202_escort_owner(s,p)||s->pending_ai_pc!=0x214de0)return 0;
 const unsigned stage=s->substate67_stage;const gh_actor_motion_call*c=&s->substate67_motion;
 const int counter=half(p+0x2f4)==0xa00&&!p[0x2f7];
 if(c->active&&!c->complete)return half(p+0x2f4)==0xa00&&!p[0x2f6]&&p[0x2f7]<=1&&
  gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x15a4,0x15a8,counter?0x40800000u:0,3,0x40,1);
 /* 20CEE8 restores the saved HP and selects variant zero. 2151E8
  * enters the same clip at frame four. Keep that offset across exit. */
 const uint32_t start=s->runtime.motion->start_frame_bits;
 if((!start||start==0x40800000u)&&completed_registered_motion_call(s,start,3,0x40)&&bound_recovery_row(s,0x15a4))return
  (stage>=5&&stage<=32)||(stage>=240&&stage<=253)||(half(p+0x2f4)==0xa00&&p[0x2f6]==1&&p[0x2f7]<=1&&start==(counter?0x40800000u:0u));
 if(counter)return (!stage||stage==240)&&!p[0x2f6]&&completed_registered_motion_call(s,0,10,0)&&
   bound_recovery_row(s,0x17f8)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==3;
 if((stage&&stage!=240)||half(p+0x2f4)!=0xa00||p[0x2f6]||p[0x2f7]!=1)return 0;
 return (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)||bound_recovery_row(s,0x1578)||r202_escort_turn_row(s,0x900)))||
  (completed_registered_motion_call(s,0,5,0)&&r202_escort_turn_row(s,0x800));
}
static int r202_escort_evade_choice(const gh_enemy202_move*s,const uint8_t*p)
{ return s->substate67_stage==252&&r202_escort_evade_owner(s,p); }
static int r202_escort_evade_end(const gh_enemy202_move*s,const uint8_t*p)
{ return (s->substate67_stage==245||s->substate67_stage==253)&&r202_escort_evade_owner(s,p); }
