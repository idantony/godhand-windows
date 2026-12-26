/* 2282B8: one fixed MD2 strike; no motion-choice MT. */
static int escort29_pair(const gh_enemy202_move*s,const uint8_t*p)
{
  if ((!r202_escort_owner(s, p) && !gh_r700_em24_0c_owner(&s->runtime.motion->b)) ||
      !gh_r202_escort29_clip(s->runtime.motion->b.model, &s->runtime.entry->object.view))
    return 0;
  for (unsigned at = 0x1870; at <= 0x1884; at += 0x14)
    if (word(p + at) != 3 || word(p + at + 4) != 20 || word(p + at + 8) != 0x46 ||
        word(p + at + 12) != UINT32_MAX || half(p + at + 16))
      return 0;
  return 1;
}
static int escort29_return(const gh_enemy202_move*s,const uint8_t*p)
{ return s->pending_ai_pc==0x2282b8&&s->substate67_stage==233&&half(p+0x2f4)==0x2900&&p[0x2f6]==1&&!p[0x2f7]&&escort29_pair(s,p); }
static gh_actor_motion_status advance_escort_002282b8(gh_enemy202_move*s,uint8_t*p)
{
 enum { BIND=230,TURN,SAMPLE,CHOOSE,ROTATE,TRANSLATE,GIVE };
 const gh_enemy_move_actor*r=&s->runtime;gh_actor_motion*m=r->motion;const gh_title_player_view*a=&r->entry->object.view;uint32_t pc=0;
 const int native24 = s->enemy && r->entry == &s->enemy->entry && m == &s->enemy->motion.motion &&
                      r->timers == &s->enemy->timers && r->entry->object.view.bytes == p &&
                      gh_r700_em24_0c_owner(&m->b) && !invalid_registered_motion_witness(s);
 const unsigned flags = native24 ? 2u * p[0x17c3] : 0;
 if ((!r202_escort_owner(s, p) && !native24) || !s->player || !r->hitareas || !r->bindings->canonical_rate)
   return stop(s, 0x2282b8, GH_ACTOR_MOTION_UNSUPPORTED);
 const unsigned stage=s->substate67_stage;
 if(!stage){
   if (half(p + 0x2f4) != 0x2900 || p[0x2f6] > 1 || p[0x2f7] ||
       (p[0x2f6]
            ? !escort29_pair(s, p)
            : (native24
                   ? !r700_em24_native_range_c1(s, p)
                   : (native24 ? !r700_em24_native_range_c1(s, p)
                               : (!completed_registered_motion_call(s, 0, 10, 0) ||
                                  !(bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568)))))))
     return stop(s, 0x2282b8, GH_ACTOR_MOTION_UNSUPPORTED);
   s->substate67_stage = p[0x2f6] ? TURN : BIND;
 }else if(!(s->substate67_motion.active&&!s->substate67_motion.complete)&&stage!=BIND&&!escort29_pair(s,p))return stop(s,0x2282b8,GH_ACTOR_MOTION_UNSUPPORTED);
 if (s->substate67_motion.active && !s->substate67_motion.complete &&
     !gh_actor_motion_matches_pending_enemy_call(r->entry, &s->substate67_motion, m, 0x15f0, 0x15f4, 0, 10,
                                                 flags, 1))
   return stop(s, 0x2282b8, GH_ACTOR_MOTION_UNSUPPORTED);
 p[0x186a]=2;put(p+0x16d4,word(p+0x16d4)|0x400u);
 gh_actor_motion_status rc=enemy_attack_record_contact_00262a10(s,p);if(rc)return rc;
 if(s->substate67_stage==BIND){
  gh_actor_motion_call*c=&s->substate67_motion;
  if((c->active&&c->complete&&!escort29_pair(s,p))||(!c->active&&(!completed_registered_motion_call(s,0,10,0)||!(bound_recovery_row(s,0x1560)||bound_recovery_row(s,0x1568)))))return stop(s,0x2282b8,GH_ACTOR_MOTION_UNSUPPORTED);
  if(!c->active){const gh_object_view*res=&r->entry->resource;if(res->file_extent<0x15f8)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
   p[0x1864]=0;stamp19_attack_parameters(p,20,3,0x46);
   rc = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(res->bytes + 0x15f0),
                                                      word(res->bytes + 0x15f4), 0, 10, flags, 1);
   if (rc)
     return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
  }
  rc=gh_actor_motion_call_step_002a8578(c);if(rc)return stop(s,c->frontier?c->frontier:0x2a8578,rc);
  const unsigned heat=heat_category(s);static const uint8_t tracking[]={11,12,13,13,15};if(heat<1||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x5f0,tracking[heat-1]);put(p+0x5fc,0);p[0x2f6]=1;s->substate67_stage=TURN;
 }
 if(s->substate67_stage==TURN){if(word(p+0x5f0)){float from[3],to[3];if(!position(a,from)||!position(s->player,to))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
   rc=turn_pi16_002a7498(s,p,from,to);if(rc)return rc;put(p+0x5f0,word(p+0x5f0)-1);}
  s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){int ended=0;rc=gh_actor_motion_step_00157c18(m,*r->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(rc)return stop(s,pc?pc:0x157c18,rc);s->substate67_stage=ended?CHOOSE:ROTATE;}
 if(s->substate67_stage==CHOOSE){rc=choose_after_substate_002705d8(s,p);if(rc)return rc;s->substate67_stage=ROTATE;}
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(a,r->entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(a,r->entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=GIVE;}
 if(s->substate67_stage==GIVE){if(!p[0x1864]){rc=gh_enemy_attack_area_00260b30(s);if(rc)return rc;}if(half(p+0x3ac)&3u)put(p+0x5fc,1);if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);s->substate67_stage=5;}
 return advance_state0_tail(s,p);
}
