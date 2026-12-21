/* 231300's actual EM1C43 wait. The first two pairs and withdrawal
 * are complete. The close counter at phase4 retains its precise231658
 * boundary until original2609A8 profile1C is restored. */
static int r203_shield_guard_pair(const gh_enemy202_move*s,unsigned group)
{
 const gh_actor_motion*m=s->runtime.motion;const uint8_t*p=s->runtime.entry->object.view.bytes;
 const size_t row=group==0?0x1218:group==2?0x1220:group==10?0x1228:0;
 return row&&bound_recovery_row(s,row)&&gh_actor_motion_matches_enemy_call(s->runtime.entry,m,2,1,0)&&
   m->blend_frames==(group==10?3u:10u)&&m->flags==2u*p[0x17c3];
}
static int r203_shield_guard_return(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x231300&&s->substate67_phase==10&&s->substate67_stage==237&&
   word(p+0x2f4)==0x0b4300u&&r203_held_shield(s,p)&&r203_shield_guard_pair(s,10)&&
   s->runtime.motion->motion.frames&&card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0);
}
/* 44D430[21C-205]=2DD148 sets the actual shield prompt1A,
 * callback2DD6C0. Retain the completed original43 C1 across tail32. */
static int r203_shield_guard_stun(const gh_enemy202_move*s,const uint8_t*p)
{
 return s->pending_ai_pc==0x231300&&s->substate67_stage==32&&
   (word(p+0x16d0)&0x40000u)&&r203_held_shield(s,p)&&positive_hp(p)&&
   (r203_shield_guard_pair(s,0)||r203_shield_guard_pair(s,2)||r203_shield_guard_pair(s,10));
}
static gh_actor_motion_status advance_r203_shield_guard_00231300(gh_enemy202_move*s,uint8_t*p)
{
 enum{PREPARE=230,BIND,FACE,SAMPLE,ROTATE,TRANSLATE,WAIT_CHECK,GOTO,GIVE};
 gh_enemy_actor*e=s->enemy;gh_actor_motion*m=s->runtime.motion;uint32_t pc=0;
 if(!e||s->runtime.entry!=&e->entry||!r203_held_shield(s,p)||!positive_hp(p)||
    !registered_motion(&s->runtime)||invalid_registered_motion_witness(s)||!registered_own_motion_resource(s)||
    p[0x2f7]||(half(p+0x2f4)!=0x4300&&s->substate67_stage<ROTATE))return stop(s,0x231300,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  const unsigned phase=p[0x2f6];if(phase==4||phase==5)return stop(s,0x231658,GH_ACTOR_MOTION_UNSUPPORTED);
  if(phase!=0&&phase!=1&&phase!=2&&phase!=3&&phase!=10&&phase!=11)return stop(s,0x231300,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_phase=(uint8_t)(phase&~1u);
  if((phase&1u)&&!r203_shield_guard_pair(s,s->substate67_phase))return stop(s,0x231300,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!(phase&1u)&&!gh_actor_motion_matches_enemy_call(&e->entry,m,2,1,0))return stop(s,0x231300,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=PREPARE;
 }
 const unsigned group=s->substate67_phase;
 if(s->substate67_stage==PREPARE){
  if(group!=10)put(p+0x16d0,word(p+0x16d0)|0x40400u);
  s->substate67_stage=(p[0x2f6]&1u)?(group==0?FACE:SAMPLE):BIND;
 }
 if(s->substate67_stage==BIND){
  const size_t row=group==0?0x1218:group==2?0x1220:0x1228;const gh_object_view*r=&e->entry.resource;
  gh_actor_motion_call*c=&s->substate67_motion;
  if(!c->active){const gh_actor_motion_status z=gh_actor_motion_call_open_parameters_002a8578(c,m,&m->b,
    word(r->bytes+row),word(r->bytes+row+4),0,group==10?3:10,2u*p[0x17c3],1);
   if(z)return stop(s,c->frontier?c->frontier:0x2a8578,z);}
  const gh_actor_motion_status z=gh_actor_motion_call_step_002a8578(c);if(z)return stop(s,c->frontier?c->frontier:0x2a8578,z);
  p[0x2f6]=(uint8_t)(group+1);if(group==0)p[0x2f7]=0;if(group==2)put(p+0x600,0x43960000u);
  s->substate67_stage=group==0?FACE:SAMPLE;
 }
 if(s->substate67_stage==FACE){float from[3],to[3];if(!position(&e->entry.object.view,from)||!position(s->player,to))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_actor_motion_status z=turn_pi16_002a7498(s,p,from,to);if(z)return z;s->substate67_stage=SAMPLE;}
 if(s->substate67_stage==SAMPLE){if(!e->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);int ended=0;
  const gh_actor_motion_status z=gh_actor_motion_step_00157c18(m,*e->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(z)return stop(s,pc?pc:0x157c18,z);
  if(group==0&&ended)p[0x2f6]=2;
  s->substate67_stage=group==10&&ended?GOTO:ROTATE;
 }
 if(s->substate67_stage==GOTO){const gh_actor_motion_status z=choose_after_substate_002705d8(s,p);if(z)return z;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&e->entry.object.view,e->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=group==2?WAIT_CHECK:GIVE;}
 if(s->substate67_stage==WAIT_CHECK){
  const float distance=number(word(p+0x618)),rate=number(word(p+0x5a8)),timer=number(word(p+0x600));fenv_t env;
  if(!isfinite(distance)||!isfinite(rate)||!isfinite(timer)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x23161c,GH_ACTOR_MOTION_UNSUPPORTED);
  const float next=sub(timer,rate);const int restored=fesetenv(&env);
  if(!isfinite(next)||restored)return stop(s,0x23162c,GH_ACTOR_MOTION_UNSUPPORTED);
  if(distance<2.25f)p[0x2f6]=4;if(distance>225.0f)p[0x2f6]=10;
  put(p+0x600,bits(next));if(next<=0||(int32_t)word(p+0x16ec)>0)p[0x2f6]=10;s->substate67_stage=GIVE;
 }
 if(s->substate67_stage==GIVE){const gh_actor_motion_status z=gh_enemy_attack_area_00260b30(s);if(z)return z;s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
