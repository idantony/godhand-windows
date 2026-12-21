/* 4352E0[252-202] ->2131D8, fixed10B0/10B4, original slow walk. */
static int r302_walk05_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x2130c8||!s->enemy||!registered_r302_em52_owner(&s->runtime)||p[0x2f7]||!positive_hp(p)||
  word(p+0x6ec)||word(p+0x6f0)||word(p+0x6e4)||word(p+0x6e8)||word(p+0x708)||s->runtime.timers->held||s->runtime.timers->loose||
  s->runtime.timers->room_weapon_handle||s->runtime.timers->room_weapon_factory||s->runtime.timers->room_weapon_stage||s->runtime.timers->room_weapon_drop_stage)return 0;
 const unsigned stage=s->substate67_stage;const int tail=stage>=5&&stage<=32;
 if(!tail&&stage!=190&&(half(p+0x2f4)!=0x500||p[0x2f6]>1))return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(c->active&&!c->complete)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x10b0,0x10b4,0,10,0,1);
 if(c->active||tail||stage==190||p[0x2f6])return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x10b0);
 return completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x24ec)||bound_recovery_row(s,0x10b0)||bound_recovery_row(s,0x10c0));
}
static int r302_walk05_return(const gh_enemy202_move*s,const uint8_t*p)
{return s->substate67_stage==190&&r302_walk05_owner(s,p);}
