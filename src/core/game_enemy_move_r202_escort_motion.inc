/* Original4352EC->213228 and43550C->213840:205's slow/normal
 * MD2 approach rows1568/1578. Keep issuance and tail ownership separate. */
static int em05_locomotion_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  /*4352F8[208] ->213228 shares1568/156C with205. The
   * normal walk and chase likewise use1578/157C and1570/1574. */
  return r202_escort_owner(s, p) || r206_landed_em05(s, p) || r203_em08_shared_owner(s,p);
}
static int r202_escort_locomotion_owner(const gh_enemy202_move*s,const uint8_t*p,uint16_t mode)
{
 if(!em05_locomotion_owner(s,p)||p[0x2f7]||p[0x2f6]>1||s->pending_ai_pc!=(mode==0x500?0x2130c8u:0x213710u)){
  if(!em05_locomotion_owner(s,p)||s->substate67_stage<5||s->substate67_stage>32||
     s->pending_ai_pc!=(mode==0x500?0x2130c8u:0x213710u))return 0;
 }else if(half(p+0x2f4)!=mode&&!(s->substate67_stage>=5&&s->substate67_stage<=32)&&
  !(mode==0x600&&!word(p+0x2f4)&&s->substate67_stage>=79&&s->substate67_stage<=81))return 0;
 const size_t row=mode==0x500?0x1568:0x1578;
 const gh_actor_motion_call*call=&s->substate67_motion;
 if(call->active&&!call->complete)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,call,s->runtime.motion,row,row+4,0,10,0,1);
 if(!completed_registered_motion_call(s,0,10,0))return 0;
 if(!p[0x2f6]&&(!s->substate67_stage||s->substate67_stage==(mode==0x500?180:72)))
  return bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)||bound_recovery_row(s,0x1578);
 return bound_recovery_row(s,row);
}
/* 213EA8 selects 1570/1574 for MD2. The near check follows the
 * completion callback, which may already have reset the action byte. */
static int r202_escort_chase(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x213ea8||!em05_locomotion_owner(s,p)||
    !completed_registered_motion_call(s,0,10,0)||!bound_recovery_row(s,0x1570))return 0;
 return (half(p+0x2f4)==0x700&&p[0x2f6]==1&&p[0x2f7]<=1)||
    (s->substate67_stage>=207&&!word(p+0x2f4));
}
static int r202_escort_locomotion_choice(const gh_enemy202_move*s,const uint8_t*p)
{
 return (s->substate67_stage==209&&r202_escort_chase(s,p))||
  (s->pending_ai_pc==0x2130c8&&s->substate67_stage==188&&r202_escort_locomotion_owner(s,p,0x500))||
  (s->pending_ai_pc==0x213710&&s->substate67_stage==79&&r202_escort_locomotion_owner(s,p,0x600));
}
static int r202_escort_locomotion_end(const gh_enemy202_move*s,const uint8_t*p)
{
 return ((s->substate67_stage==203||s->substate67_stage==207)&&r202_escort_chase(s,p))||
  (s->pending_ai_pc==0x2130c8&&s->substate67_stage==190&&r202_escort_locomotion_owner(s,p,0x500))||
  (s->pending_ai_pc==0x213710&&(s->substate67_stage==78||s->substate67_stage==79)&&r202_escort_locomotion_owner(s,p,0x600));
}
/* 435954/435B54 select159C/1594;435D6C selects1584/158C. */
static int r202_escort_turn_row(const gh_enemy202_move*s,unsigned mode)
{
 return mode==0x800?(bound_recovery_row(s,0x1594)||bound_recovery_row(s,0x159c)):
  (bound_recovery_row(s,0x1584)||bound_recovery_row(s,0x158c));
}
static int r202_escort_turn_owner(const gh_enemy202_move*s,const uint8_t*p,unsigned mode)
{
  /* 435D78[208] ->2149E4 shares the 1584/158C sidestep with205.
  * Retain the same native EM08 owner through pending bind, end-choice,
  * root motion,262AA8 and the common Move tail, as for its1594/159C turn. */
  if ((!em05_locomotion_owner(s, p) &&
       !((mode == 0x800 || mode == 0x900) && r203_em08_shared_owner(s, p))) ||
      s->pending_ai_pc != (mode == 0x800 ? 0x214298u : 0x2147d0u))
    return 0;
  const int tail = s->substate67_stage >= 5 && s->substate67_stage <= 32;
  const int after =
      !word(p + 0x2f4) && ((mode == 0x800 && s->substate67_stage >= 57 && s->substate67_stage <= 61) ||
                           (mode == 0x900 && s->substate67_stage >= 107 && s->substate67_stage <= 109));
  if (!tail && !after && (half(p + 0x2f4) != mode || p[0x2f6] > 1 || p[0x2f7] > (mode == 0x800 ? 1 : 2)))
    return 0;
  const unsigned blend = mode == 0x800 ? 5 : 10;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (call->active && !call->complete) {
    const size_t first = mode == 0x800 ? 0x1594 : 0x1584;
    for (size_t row = first; row <= first + 8; row += 8)
      if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, s->runtime.motion, row,
                                                     row + 4, 0, blend, 0, 1))
        return 1;
    return 0;
  }
 if(!p[0x2f6]&&!s->substate67_stage)return
  (r206_landed_em05(s,p)&&completed_registered_motion_call(s,0,3,0)&&bound_recovery_row(s,0x15c4))||
  (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)||bound_recovery_row(s,0x1578)||r202_escort_turn_row(s,0x900)))||
  (completed_registered_motion_call(s,0,5,0)&&r202_escort_turn_row(s,0x800));
 return completed_registered_motion_call(s,0,blend,0)&&r202_escort_turn_row(s,mode);
}
static int r202_escort_turn_choice(const gh_enemy202_move*s,const uint8_t*p)
{
 return (s->pending_ai_pc==0x214298&&(s->substate67_stage==52||s->substate67_stage==56||s->substate67_stage==59||s->substate67_stage==61)&&r202_escort_turn_owner(s,p,0x800))||
  (s->pending_ai_pc==0x2147d0&&s->substate67_stage==109&&r202_escort_turn_owner(s,p,0x900));
}

/* Original26E258's default goal7 uses436AE0[205-202]->219278.
 * Keep the same registered MD2 across its first replacement and later steps. */
static int r202_escort_escape_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->pending_ai_pc!=0x218c48||!r202_escort_owner(s,p)||word(p+0x16c4)!=7||p[0x2f7]>1||
    !isfinite(number(word(p+0x16c0)))||number(word(p+0x16c0))<0||number(word(p+0x16c0))>60)return 0;
 const gh_actor_motion *m=s->runtime.motion;const gh_actor_motion_call *call=&s->substate67_motion;
 const int tail=s->substate67_stage>=5&&s->substate67_stage<=32;
 if(!tail&&(half(p+0x2f4)!=0x1300||p[0x2f6]>1))return 0;
 if(call->active&&!call->complete)return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,call,m,0x1578,0x157c,0,10,0,1);
 if(m->step_stage||m->sequence_stage||m->sequence_pending)return 0;
 if(!p[0x2f6]&&!s->substate67_stage)return !m->start_frame_bits&&!m->flags&&
    completed_registered_motion_call(s,0,m->blend_frames,0);
 return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x1578);
}
static int r202_escort_escape_end(const gh_enemy202_move *s,const uint8_t *p)
{return s->substate67_stage==104&&r202_escort_escape_owner(s,p);}
static int r202_escort_turn_end(const gh_enemy202_move*s,const uint8_t*p)
{
 return (s->pending_ai_pc==0x214298&&s->substate67_stage==60&&r202_escort_turn_owner(s,p,0x800))||
  (s->pending_ai_pc==0x2147d0&&s->substate67_stage==106&&r202_escort_turn_owner(s,p,0x900));
}
