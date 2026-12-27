/*4352E0[276-202] ->213384: native MD0 home227C/2280.
 * The same completed own C1 survives selection until the common tail. */
static int r700_native05_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x2130c8 || !em75_76_walk_owner(s, p) || p[0x2f7] ||
      p[0x17c3] > 1)
    return 0;
  const unsigned stage = s->substate67_stage;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (half(p + 0x2f4) == 0x500 && !p[0x2f6]) {
    if (c->active && !c->complete)
      return stage == 180 &&
             gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x227c,
                                                        0x2280, 0, 10, 2u * p[0x17c3], 1);
    if (stage && stage != 180)
      return 0;
    return em75_76_walk_handoff(s, p);
  }
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x227c) &&
         ((half(p + 0x2f4) == 0x500 && p[0x2f6] == 1) || (stage >= 184 && stage <= 191) ||
          (stage >= 5 && stage <= 32));
}
/*435500: 256->2137C4;260->213880;264->213890.
 * EM56 chooses25EC/25F4 from route04000000 only at the original bind. */
/*4352E0[256-202] ->2131C8 fixes25DC/25E0 for mode05.
 *Retain the same released own C1 through both selectors and their tail. */
static int r806_original05_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b || b->dependency != 0x256 || s->pending_ai_pc != 0x2130c8 || p[0x17c3]>1)
    return 0;
  const unsigned stage = s->substate67_stage;
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (half(p + 0x2f4) == 0x500 && !p[0x2f6] && !p[0x2f7]) {
    if (call->active && !call->complete)
      return stage == 180 && gh_actor_motion_matches_pending_enemy_call(
                                 s->runtime.entry, call, s->runtime.motion, 0x25dc, 0x25e0, 0, 10, late_boss_call_flags(p), 1);
    if (stage && stage != 180)
      return 0;
    return completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)) &&
           (bound_recovery_row(s, 0x25ac) || bound_recovery_row(s, 0x25dc) ||
            bound_recovery_row(s, 0x25e4)) &&
           completed_interval_sample(s->runtime.motion, p, 0);
  }
  return completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)) && bound_recovery_row(s, 0x25dc) &&
         completed_interval_sample(s->runtime.motion, p, 0) &&
         ((half(p + 0x2f4) == 0x500 && p[0x2f6] == 1 && !p[0x2f7]) || (stage >= 184 && stage <= 191) ||
          (stage >= 5 && stage <= 32));
}
static size_t late_boss_approach_row(const gh_enemy202_move*s,const uint8_t*p)
{
 (void)s;if(word(p+0x564)==0x275||word(p+0x564)==0x276)return 0x228c; /*435500[275/276-202]->213A44*/
 if(word(p+0x564)==0x279)return 0x1fc8;
 return word(p+0x564)==0x256?(word(p+0x16d4)&0x04000000u?0x25f4:0x25ec):
  word(p+0x564)==0x260?0x3050:0x3274;
}
static int late_boss_approach_call(const gh_enemy202_move*s,const uint8_t*p)
{
  if((r700_native_boss_combat_owner(s,p)||r401_em75_owner(s,p))&&p[0x17c3]<=1&&
     completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_recovery_row(s,0x228c))
    return 1;
  if (s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && gh_r804_entry_binding(&s->runtime.motion->b) &&
      registered_own_motion_resource(s) && p[0x17c3] <= 1 &&
      completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1fc8))
    return 1;
  if (!late_boss_choice_family(s, p) || !completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)))
    return 0;
  return word(p + 0x564) == 0x256 ? (bound_recovery_row(s, 0x25ec) || bound_recovery_row(s, 0x25f4))
                                  : bound_recovery_row(s, late_boss_approach_row(s, p));
}
static int late_boss_approach_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  /* Native stamp0 follows the same213710 controller, not an EM76
   * disguise.23E8 is an actual predecessor alongside2274/227C. */
  if (s->pending_ai_pc == 0x213710 && (r700_native_boss_combat_owner(s, p) || r401_em75_owner(s, p)) && !p[0x2f7] && p[0x17c3] <= 1) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (half(p + 0x2f4) == 0x600 && !p[0x2f6]) {
      if (c->active && !c->complete)
        return s->substate67_stage == 72 &&
               gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x228c,
                                                          0x2290, 0, 10, 2u * p[0x17c3], 1);
      return em75_76_walk_handoff(s,p);
    }
    return ((half(p + 0x2f4) == 0x600 && p[0x2f6] == 1) ||
            (s->substate67_stage >= 78 && s->substate67_stage <= 81)) &&
           late_boss_approach_call(s, p);
  }
  /*4356DC ->213820 selects EM79's actual1FC8/1FCC walk. */
  if (s->enemy && s->pending_ai_pc == 0x213710 && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      gh_r804_entry_binding(&s->runtime.motion->b) && registered_own_motion_resource(s) &&
      !invalid_registered_motion_witness(s) && positive_hp(p) && !p[0x2f7] && p[0x17c3] <= 1 &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && !s->enemy->timers.held && !s->enemy->timers.loose &&
      !s->enemy->timers.room_weapon_handle) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (half(p + 0x2f4) == 0x600 && !p[0x2f6]) {
      if (c->active && !c->complete)
        return s->substate67_stage == 72 &&
               gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x1fc8,
                                                          0x1fcc, 0, 10, 2u * p[0x17c3], 1);
      return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
             (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8));
    }
    return ((half(p + 0x2f4) == 0x600 && p[0x2f6] == 1) ||
            (s->substate67_stage >= 78 && s->substate67_stage <= 81)) &&
           late_boss_approach_call(s, p);
  }
 const gh_late_boss*b=late_boss_choice_family(s,p);
 if(!b||s->pending_ai_pc!=0x213710||p[0x2f7])return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(half(p+0x2f4)==0x600&&!p[0x2f6]){
  if(c->active&&!c->complete)return s->substate67_stage==72&&
    gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,
      late_boss_approach_row(s,p),late_boss_approach_row(s,p)+4,0,10,late_boss_call_flags(p),1);
  return completed_registered_motion_call(s,0,10,late_boss_call_flags(p))&&
    (bound_recovery_row(s,b->first)||bound_recovery_row(s,b->dependency==0x256?0x25dc:b->first+8)||
     (b->dependency==0x256&&bound_recovery_row(s,0x25e4)&&completed_interval_sample(s->runtime.motion,p,0)));
 }
 return ((half(p+0x2f4)==0x600&&p[0x2f6]==1)||
   (s->substate67_stage>=78&&s->substate67_stage<=81))&&late_boss_approach_call(s,p);
}
/* Original213FA8/213FB4 bind25E4/25E8. 214274
 * passes this released looping C1 directly to262AA8;214184 and2141EC
 * pass the same sampled C1 to2705D8. Never substitute an idle receipt. */
static int r806_original07_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b || b->dependency != 0x256 || s->runtime.entry->b.work->room != 0x806 ||
      s->pending_ai_pc != 0x213ea8 ||
      (s->substate67_stage != 203 && s->substate67_stage != 207 && s->substate67_stage != 209) ||
      !completed_registered_motion_call(s, 0, 10, late_boss_call_flags(p)) ||
      !bound_recovery_row(s, 0x25e4) || !completed_interval_sample(s->runtime.motion, p, 0) ||
      s->runtime.motion->step_stage || s->runtime.motion->sequence_stage ||
      s->runtime.motion->sequence_pending)
    return 0;
  const int wrapped = stride_wrapped(s->runtime.motion, p, s->runtime.motion->motion.frames);
  if (s->substate67_stage == 203 && !wrapped && !p[0x436])
    return 0;
  if (half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return 1;
  /* The first chooser may change only the selector before214274. */
  const uint32_t state = word(p + 0x2f4);
  return wrapped && (!state || state == 0x800 || state == 0x1300 || state == 0x6c00 || state == 0x8800 ||
                     state == 0x8900);
}
static int late_boss_approach_choice(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->substate67_stage==188&&r806_original05_owner(s,p))return 1;
 if(s->substate67_stage==209&&r806_original07_sample(s,p))return 1;
  /* EM79's registered 1FC0 chase reaches the same 262AA8 selector
  * after 213EA8 finishes sampling the current interval. */
  if (s->pending_ai_pc == 0x213ea8 && s->substate67_stage == 209 && s->enemy &&
      s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      gh_r804_entry_binding(&s->runtime.motion->b) && s->runtime.entry->object.view.bytes == p &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && half(p+0x2f4)==0x700u&&p[0x2f6]==1&&p[0x2f7]<=1&& p[0x17c3]<=1 && positive_hp(p) &&
      completed_registered_motion_call(s, 0, 10, 2u*p[0x17c3]) && bound_recovery_row(s, 0x1fc0) &&
      completed_interval_sample(s->runtime.motion, p, 0))
    return 1;
  return s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 && late_boss_approach_owner(s, p);
}
static int late_boss_approach_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(s->substate67_stage==190&&r806_original05_owner(s,p))return 1;
 if((s->substate67_stage==203||s->substate67_stage==207)&&r806_original07_sample(s,p))return 1;
 return s->pending_ai_pc==0x213710&&s->substate67_stage==78&&
  half(p+0x2f4)==0x600&&p[0x2f6]==1&&!p[0x2f7]&&late_boss_approach_call(s,p);
}
