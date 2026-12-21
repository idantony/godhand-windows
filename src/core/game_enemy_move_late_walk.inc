/*435500: 256->2137C4;260->213880;264->213890.
 * EM56 chooses25EC/25F4 from route04000000 only at the original bind. */
static size_t late_boss_approach_row(const gh_enemy202_move*s,const uint8_t*p)
{
 (void)s;return word(p+0x564)==0x256?(word(p+0x16d4)&0x04000000u?0x25f4:0x25ec):
  word(p+0x564)==0x260?0x3050:0x3274;
}
static int late_boss_approach_call(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!late_boss_choice_family(s,p)||!completed_registered_motion_call(s,0,10,0))return 0;
 return word(p+0x564)==0x256?(bound_recovery_row(s,0x25ec)||bound_recovery_row(s,0x25f4)):
  bound_recovery_row(s,late_boss_approach_row(s,p));
}
static int late_boss_approach_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_late_boss*b=late_boss_choice_family(s,p);
 if(!b||s->pending_ai_pc!=0x213710||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(half(p+0x2f4)==0x600&&!p[0x2f6]){
  if(c->active&&!c->complete)return s->substate67_stage==72&&
    gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,
      late_boss_approach_row(s,p),late_boss_approach_row(s,p)+4,0,10,0,1);
  return completed_registered_motion_call(s,0,10,0)&&
    (bound_recovery_row(s,b->first)||bound_recovery_row(s,b->dependency==0x256?0x25dc:b->first+8));
 }
 return ((half(p+0x2f4)==0x600&&p[0x2f6]==1)||
   (s->substate67_stage>=78&&s->substate67_stage<=81))&&late_boss_approach_call(s,p);
}
static int late_boss_approach_choice(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x213710&&s->substate67_stage==79&&late_boss_approach_owner(s,p);
}
static int late_boss_approach_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x213710&&s->substate67_stage==78&&
  half(p+0x2f4)==0x600&&p[0x2f6]==1&&!p[0x2f7]&&late_boss_approach_call(s,p);
}
