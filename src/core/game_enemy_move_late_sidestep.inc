/*2147D0/435D60: EM60 selects3058/3060; EM64 both sides326C. */
static int late_boss_sidestep_call(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_late_boss*b=late_boss_choice_family(s,p);
 return b&&(b->dependency==0x260||b->dependency==0x264)&&
  completed_registered_motion_call(s,0,10,0)&&
  (bound_recovery_row(s,gh_enemy_sidestep_row(b->dependency,0,0))||
   bound_recovery_row(s,gh_enemy_sidestep_row(b->dependency,1,0)));
}
static int late_boss_sidestep_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_late_boss*b=late_boss_choice_family(s,p);
 if(!b||(b->dependency!=0x260&&b->dependency!=0x264)||s->pending_ai_pc!=0x2147d0||p[0x2f7]>2)return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(half(p+0x2f4)==0x900&&!p[0x2f6]){
  if(c->active&&!c->complete)return s->substate67_stage==103&&
   gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,
    s->reaction_resource_offset,s->reaction_resource_offset+4,0,10,0,1)&&
   (s->reaction_resource_offset==gh_enemy_sidestep_row(b->dependency,0,0)||
    s->reaction_resource_offset==gh_enemy_sidestep_row(b->dependency,1,0));
  return late_boss_approach_call(s,p)||(completed_registered_motion_call(s,0,10,0)&&
   (bound_recovery_row(s,b->first)||bound_recovery_row(s,b->first+8)));
 }
 return ((half(p+0x2f4)==0x900&&p[0x2f6]==1)||
   (s->substate67_stage>=106&&s->substate67_stage<=109))&&late_boss_sidestep_call(s,p);
}
static int late_boss_sidestep_choice(const gh_enemy202_move*s,const uint8_t*p)
{return s->substate67_stage==109&&late_boss_sidestep_owner(s,p);}
static int late_boss_sidestep_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x2147d0&&s->substate67_stage==106&&
  half(p+0x2f4)==0x900&&p[0x2f6]==1&&p[0x2f7]<2&&late_boss_sidestep_call(s,p);
}
