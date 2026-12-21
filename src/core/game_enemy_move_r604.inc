/* R604225/204: real registered unarmed owner and its own file/epoch.
 * Original204 uses the common positive16C0 branch270668 and C0/C4 walk.
 * No combat, borrowed weapon or generic room admission is inferred. */
static int r604_active_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_enemy_entry*e=s->runtime.entry;const gh_actor_motion*m=s->runtime.motion;
 return e&&m&&s->enemy&&e==&s->enemy->entry&&m==&s->enemy->motion.motion&&
  gh_enemy225_is_r604_entry(&e->request,e->b.work->room)&&
  e->object.view.bytes==p&&word(p+0x564)==0x204&&!p[0x1650]&&!p[0x17c3]&&positive_hp(p)&&
  registered_motion(&s->runtime)&&m->b.model==&e->initialize.model.model&&
  gh_enemy_entry_model_has_registered_resource(m->b.model)&&
  m->b.resource==e->resource.bytes&&m->b.resource_bytes==e->resource.file_extent&&
  !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_snapshot_known&&
  !gh_enemy_timers_weapon_kind(&s->enemy->timers)&&!s->enemy->timers.held&&
  !s->enemy->timers.room_weapon_factory&&!s->enemy->timers.room_weapon_handle&&
  !s->enemy->timers.room_weapon_stage&&!word(p+0x6ec);
}
/* 210998..210A48 already consumed the single entry irand. Its old98/9C
 * invocation remains current when270668 selects13 for a positive timer. */
static int r604_entry_goto_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const float timer=number(word(p+0x16c0));
 return s->pending_ai_pc==0x20fbb8&&s->substate67_stage==93&&word(p+0x2f4)==0x20100u&&
  word(p+0x16c4)==2&&isfinite(timer)&&timer>0&&timer<=number(0x497423feu)&&
  (word(p+0x16d4)&0x1000u)&&r604_active_owner(s,p)&&
  completed_registered_motion_call(s,0,0,0)&&bound_recovery_row(s,0x98);
}
/* Original436690[2]->218D04,4366E0[204-202]->218D30: C0/C4.
 * The shared walk gate below retains phase and issued-call validation. */
static int r604_mode2_walk_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 return word(p+0x16c4)==2&&(word(p+0x16d4)&0x1000u)&&r604_active_owner(s,p);
}
/* 24BB68 has no archetype exclusion after the true attr20 hit. Recover
 * its shared75 choice only from this issued C0/C4 R604 mode2 walk. */
static int r604_walk_wall_jump(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x218c48&&s->substate67_stage==100&&word(p+0x2f4)==0x11300u&&
  r604_mode2_walk_owner(s,p)&&number(word(p+0x16c0))>0&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
}
/* Original2405DC subtracts205;204 takes default240604:104/108,
 * then the default landing at240974:10C/110, both start0/mix3/flags0. */
static int r604_jump75_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x240548||half(p+0x2f4)!=0x7500||p[0x2f6]>3||p[0x2f7]||
    !r604_mode2_walk_owner(s,p))return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(c->active&&((!p[0x2f6]&&s->substate67_stage==60&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x104,0x108,0,3,0,1))||
    (p[0x2f6]==2&&s->substate67_stage==67&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0x10c,0x110,0,3,0,1))))return 1;
 if(!p[0x2f6])return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
 return completed_registered_motion_call(s,0,3,0)&&
  bound_recovery_row(s,p[0x2f6]==3?0x10c:0x104);
}
/* Each landing emits a single 58:02, part 0, mode -1. R202's
 * 196C issues it on frame one, the others on frame zero.
 * Authenticate both its authored record and the exact queue being consumed. */
static int jump75_landing_root(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->substate67_stage!=9||word(p+0x2f4)!=0x37500u||
    (!r604_jump75_owner(s,p)&&!r203_jump75_owner(s,p)&&!r202_jump75_owner(s,p))||half(p+0x3ae)!=1)return 0;
 const gh_actor_motion*m=s->runtime.motion;const uint8_t*r=m->b.resource;
 const size_t seq=m->sequence_offset,n=m->b.resource_bytes;
 const unsigned frame=r202_jump75_owner(s,p)?1:0;
 if(m->sequence_time!=frame||seq>n||n-seq<0x20||memcmp(r+seq,"SEQ",4)||
    r[seq+0x1c]!=1||half(r+seq+0x16)!=1)return 0;
 const size_t at=half(r+seq+0x14);if(at>n-seq||n-seq-at<12)return 0;
 const uint8_t*record=r+seq+at,*queued=p+0x3b0;
 return word(record)==UINT32_MAX&&half(record+4)==frame&&!record[6]&&record[7]==0x58&&
  record[8]==2&&!record[9]&&record[10]==1&&!record[11]&&
  queued[0]==0x58&&queued[1]==2&&word(queued+4)==UINT32_MAX&&!queued[8]&&queued[9]==1;
}
/* Original240A9C..240AD0 draws landing delay once before2705D8.
 * The still-positive scripted timer uses the same270668 state13 branch. */
static int r604_jump_goto_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const gh_actor_motion*m=s->runtime.motion;const float timer=number(word(p+0x16c0));
 const float delay=number(word(p+0x16e4));
 return s->substate67_stage==70&&word(p+0x2f4)==0x37500u&&r604_jump75_owner(s,p)&&
  bound_recovery_row(s,0x10c)&&m->motion.frames&&card_attack_ended(m,p,m->motion.frames,0)&&
  isfinite(timer)&&timer>0&&timer<=number(0x497423feu)&&isfinite(delay)&&delay>=150&&delay<300;
}

/*219EC0..219F30: the real near-player mask7 ray cleared16C0 before
 * reaching2705D8. Retain the issued ownC0/C4, not a generic state permit. */
static int r604_near_return(const gh_enemy202_move*s,const uint8_t*p)
{
 const float distance=number(word(p+0x618));
 return s->pending_ai_pc==0x218c48&&s->substate67_stage==102&&word(p+0x2f4)==0x11300u&&
  r604_mode2_walk_owner(s,p)&&!word(p+0x16c0)&&(word(p+0x16d0)&2u)&&
  (word(p+0x16d4)&1u)&&isfinite(distance)&&distance>=0&&distance<25&&
  completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xc0);
}
/*434C78/434E78/435078 select98/9C andB0/B4 for204. Validate
 * both complete and paused C1 operations on the canonical resource. */
static int r604_idle_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x211c08||!r604_mode2_walk_owner(s,p)||word(p+0x16c0))return 0;
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0));
 if(half(p+0x2f4)||p[0x2f6]>3||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 const size_t row=p[0x2f6]>=2?0xb0:0x98;
 if(c->active&&((p[0x2f6]==0&&s->substate67_stage==40)||(p[0x2f6]==2&&s->substate67_stage==47))&&
    gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,row,row+4,0,10,0,1))return 1;
 if(!p[0x2f6]&&completed_registered_motion_call(s,0,5,0)&&
    (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4))&&s->runtime.motion->motion.frames&&
    card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0))return 1;
 if(!completed_registered_motion_call(s,0,10,0))return 0;
 if(p[0x2f6]&1)return bound_recovery_row(s,row);
 return bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0)||(!p[0x2f6]&&bound_recovery_row(s,0xc0));
}
/*213198 selectsB0/B4 for204's slow approach. Reuse the existing
 * unarmed bind/timer/turn/root/near-range implementation. */
static int r604_creep_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x2130c8||!r604_mode2_walk_owner(s,p)||word(p+0x16c0))return 0;
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xb0);
 if(half(p+0x2f4)!=0x500||p[0x2f6]>1||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(!p[0x2f6]){
  if(s->substate67_stage==180&&c->active&&gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xb0,0xb4,0,10,0,1))return 1;
  return completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0));
 }
 return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0xb0);
}

/*435950/435B50 selectE4/E8 orDC/E0 for204;2146C0 issues
 * start0/blend5/flags0/release1. Keep the real chooser and ended return. */
static int r604_turn_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x214298||!r604_mode2_walk_owner(s,p)||word(p+0x16c0)||p[0x2f7]>1)return 0;
 const int turn=bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4);
 if(s->substate67_stage>=5&&s->substate67_stage<=32)
  return completed_registered_motion_call(s,0,5,0)&&turn;
 if(half(p+0x2f4)==0x800&&!p[0x2f6]){
  const gh_actor_motion_call*c=&s->substate67_motion;
  if(s->substate67_stage==54&&c->active&&
     (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xdc,0xe0,0,5,0,1)||
      gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,0xe4,0xe8,0,5,0,1)))return 1;
  return (completed_registered_motion_call(s,0,10,0)&&(bound_recovery_row(s,0x98)||bound_recovery_row(s,0xb0)))||
   (completed_registered_motion_call(s,0,5,0)&&turn);
 }
 return ((half(p+0x2f4)==0x800&&p[0x2f6]==1)||
  (!word(p+0x2f4)&&s->substate67_stage>=57&&s->substate67_stage<=59))&&
  completed_registered_motion_call(s,0,5,0)&&turn;
}
static int r604_turn_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->substate67_stage==60&&half(p+0x2f4)==0x800&&p[0x2f6]==1&&
  r604_turn_owner(s,p)&&s->runtime.motion->motion.frames&&
  card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0);
}

/* Original219E94..219F30 reaches2705D8 after the actual scripted
 * destination is within1unit inXZ andY. The real C0/C4 remains bound. */
static int r604_arrival_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->pending_ai_pc!=0x218c48||s->substate67_stage!=104||word(p+0x2f4)!=0x11300u||
    !r604_mode2_walk_owner(s,p)||word(p+0x16c0)||!(word(p+0x16d4)&1u)||
    !completed_registered_motion_call(s,0,10,0)||!bound_recovery_row(s,0xc0))return 0;
 float actor[3],home[3];if(!position(&s->runtime.entry->object.view,actor))return 0;
 memcpy(home,p+0x16b0,12);for(unsigned i=0;i<3;i++)if(!isfinite(home[i]))return 0;
 fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return 0;
 const int arrived=distance_xz(home,actor)<1.0f&&ordered_abs(sub(home[1],actor[1]))<1.0f;
 if(fesetenv(&env))return 0;return arrived;
}
