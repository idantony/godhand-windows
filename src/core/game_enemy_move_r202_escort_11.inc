/* 217560: angle-selected side step, then the fixed dual-knife throw. */
static int escort11_return(const gh_enemy202_move*s,const uint8_t*p)
{
  return s->pending_ai_pc == 0x217560 && s->substate67_stage == 233 &&
         (r202_escort_owner(s, p) || gh_r700_em24_0c_owner(&s->runtime.motion->b)) &&
         gh_r202_escort11_clip(s->runtime.motion->b.model, &s->runtime.entry->object.view,
                               s->substate67_phase);
}
static gh_actor_motion_status escort11_player_angle(gh_enemy202_move*s,float*out)
{
 float player[3],actor[3];uint32_t pc=0;
 if(!position(s->player,player)||!position(&s->runtime.entry->object.view,actor)||!isfinite(number(word(s->player->bytes+0x104)))||
  gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,actor,number(word(s->player->bytes+0x104)),number(0x40490fdb),out,&pc))return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
 return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_escort_00217560(gh_enemy202_move*s,uint8_t*p)
{
 enum { BIND=230,TURN,SAMPLE,CHOOSE,ROTATE,TRANSLATE,MARKS,SHOT0,SHOT1 };
 const gh_enemy_move_actor*r=&s->runtime;gh_actor_motion*m=r->motion;const gh_title_player_view*a=&r->entry->object.view;uint32_t pc=0;
 const int native11 = gh_r700_em24_0c_owner(&m->b) && r->entry == m->b.model->enemy_entry &&
                      r->entry->object.view.bytes == p;
 const uint16_t call_flags = native11 ? (uint16_t)(2u * p[0x17c3]) : 0;
 if ((!r202_escort_owner(s, p) && !native11) || !s->player || !s->player->bytes ||
     s->player->size < 0x108 || !r->bindings->canonical_rate)
   return stop(s, 0x217560, GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){
  const unsigned phase=p[0x2f6];if(half(p+0x2f4)!=0x1100||phase>3||p[0x2f7])return stop(s,0x217560,GH_ACTOR_MOTION_UNSUPPORTED);
  if (!phase) {
    if (native11 ? !r700_em24_native_range_c1(s, p)
                 : (!completed_registered_motion_call(s, 0, 10, 0) ||
                    !(bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568))))
      return stop(s, 0x217560, GH_ACTOR_MOTION_UNSUPPORTED);
  } else if (!gh_r202_escort11_clip(m->b.model, a, phase == 3 ? 3 : 1))
    return stop(s, 0x217560, GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_phase=phase|1u;s->substate67_stage=phase&1u?TURN:BIND;
 }
 const unsigned clip=s->substate67_phase;
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;const gh_object_view*res=&r->entry->resource;
  if(!c->active){float angle;gh_actor_motion_status rc=escort11_player_angle(s,&angle);if(rc)return rc;size_t row=0x1668;
   if(clip==1)row=((angle>0)!=(native11&&p[0x17c3]))?0x1660:0x1670;else p[0x1864]=0;
   if(res->file_extent<row+8)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);s->reaction_resource_offset=(uint16_t)row;
   rc = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(res->bytes + row),
                                                      word(res->bytes + row + 4), 0, 3, call_flags, 1);
   if (rc)
     return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
  } else if (!c->complete && !gh_actor_motion_matches_pending_enemy_call(
                                 r->entry, c, m, s->reaction_resource_offset,
                                 s->reaction_resource_offset + 4, 0, 3, call_flags, 1))
    return stop(s, 0x217560, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_status rc=gh_actor_motion_call_step_002a8578(c);if(rc)return stop(s,c->frontier?c->frontier:0x2a8578,rc);
  if(!gh_r202_escort11_clip(m->b.model,a,clip))return stop(s,0x217560,GH_ACTOR_MOTION_UNSUPPORTED);
  if(clip==1)put(p+0x54c,bits(5.0f));p[0x2f6]=(uint8_t)clip;s->substate67_stage=TURN;
 }else if(!gh_r202_escort11_clip(m->b.model,a,clip))return stop(s,0x217560,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->substate67_stage==TURN){float from[3],to[3];const float rate=number(word(p+0x5a8));if(!position(a,from)||!isfinite(rate))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);memcpy(to,p+0x16a0,12);
  float delta;fenv_t env;const float work_rate=number(word((const uint8_t*)r->entry->b.work+0x55c));if(!isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);const float cap=mul(mul(rate,number(0x3dc90fdb)),work_rate);
  const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,number(word(p+0x104)),cap,&delta,&pc);const float next=status?0:add(number(word(p+0x104)),delta);if(fesetenv(&env)||status)return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
  float yaw;if(gh_id_angle_reference_001f7d48(next,&yaw))return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);put(p+0x104,bits(yaw));s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){int ended=0;gh_actor_motion_status rc=gh_actor_motion_step_00157c18(m,*r->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(rc)return stop(s,pc?pc:0x157c18,rc);s->substate67_stage=ended?CHOOSE:ROTATE;}
 if(s->substate67_stage==CHOOSE){gh_actor_motion_status rc=choose_after_substate_002705d8(s,p);if(rc)return rc;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(a,r->entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(a,r->entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=MARKS;}
 if(s->substate67_stage==MARKS){
  if(clip==1&&(half(p+0x3ac)&0x10u)){float angle;gh_actor_motion_status rc=escort11_player_angle(s,&angle);if(rc)return rc;if(ordered_abs(angle)<number(0x3f060a92))p[0x2f6]=2;}
  if(clip==3&&(half(p+0x3ac)&3u)&&!p[0x1864]){p[0x1864]=1;s->dagger[0]=(gh_om_r202_dagger_call){.part=10};s->dagger[1]=(gh_om_r202_dagger_call){.part=16};s->substate67_stage=SHOT0;}
  else s->substate67_stage=5;
 }
 for(unsigned i=0;i<2;i++)if(s->substate67_stage==SHOT0+i){
  if(!s->projectile_factory)return stop(s,0x26aa30,GH_ACTOR_MOTION_UNSUPPORTED);
  if(r->entry->reaction_move)return stop(s,0x26b240,GH_ACTOR_MOTION_BUSY);r->entry->reaction_move=s;
  gh_actor_motion_status rc=gh_om_r202_escort_dagger_0026aa30(&s->dagger[i],s->projectile_factory,r->entry,s->player,i?16:10,m->b.sound,m->b.sound_context,&pc);r->entry->reaction_move=NULL;
  if(rc)return stop(s,pc?pc:0x26aa30,rc);s->substate67_stage=i?5:SHOT1;
 }
 return advance_state0_tail(s,p);
}
