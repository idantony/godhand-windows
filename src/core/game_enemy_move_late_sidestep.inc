/* R804's own EM79 MD0. The registered idle1FB0/1FB8 or issued
 * locomotion predecessor remains current when2147D0 selects state0900. */
static int r804_sidestep_native_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r804_entry_binding(&s->runtime.motion->b) ||
      s->runtime.motion->b.model->part_count != 30 || s->runtime.entry->resource.file_extent != 2034944u ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_factory ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_stage ||
      s->runtime.timers->room_weapon_drop_stage)
    return 0;
  return 1;
}
static int r804_sidestep_native_call(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r804_sidestep_native_owner(s, p) || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  return bound_recovery_row(s, 0x1ff4) || bound_recovery_row(s, 0x1ffc);
}
static int r804_sidestep_native_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r804_sidestep_native_owner(s, p) || s->pending_ai_pc != 0x2147d0 || p[0x2f7] > 2)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (half(p + 0x2f4) == 0x900 && !p[0x2f6]) {
    if (c->active && !c->complete)
      return s->substate67_stage == 103 &&
             (s->reaction_resource_offset == 0x1ff4 || s->reaction_resource_offset == 0x1ffc) &&
             gh_actor_motion_matches_pending_enemy_call(
                 s->runtime.entry, c, s->runtime.motion, s->reaction_resource_offset,
                 s->reaction_resource_offset + 4, 0, 10, 2u * p[0x17c3], 1);
    return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8) ||
            bound_recovery_row(s, 0x1fc0) || bound_recovery_row(s, 0x1fc8));
  }
  return ((half(p + 0x2f4) == 0x900 && p[0x2f6] == 1) ||
          (s->substate67_stage >= 106 && s->substate67_stage <= 109)) &&
         r804_sidestep_native_call(s, p);
}

/*435D60[276-202] ->214B74: original native EM76 MD0 side steps.
 *Both calls are start0/blend10/release1; variant2 draws only in SELECT.
 *The old own C1 authenticates entry; the exact2294/229C call owns every
 *later sample, pending bind, chooser and root-motion continuation. */
static int r700_native09_call(const gh_enemy202_move *s, const uint8_t *p)
{
  return r700_native_boss_combat_owner(s, p) && !p[0x17c3] &&
         completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x2294) || bound_recovery_row(s, 0x229c));
}
static int r700_native09_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || s->pending_ai_pc != 0x2147d0 || !r700_native_boss_combat_owner(s, p) || p[0x17c3])
    return 0;
  const unsigned stage = s->substate67_stage;
  if (half(p + 0x2f4) == 0x900 && !p[0x2f6] && p[0x2f7] <= 2) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return stage == 103 &&
             (s->reaction_resource_offset == 0x2294 || s->reaction_resource_offset == 0x229c) &&
             gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion,
                                                        s->reaction_resource_offset,
                                                        s->reaction_resource_offset + 4, 0, 10, 0, 1);
    if (!stage || stage == 102)
      return r700_native_handoff_call(s, p);
    return stage == 103 && r700_native09_call(s, p);
  }
  return (
      ((half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2) || (stage >= 106 && stage <= 109)) &&
      r700_native09_call(s, p));
}
/*2147D0/435D60: EM60 selects3058/3060; EM64 both sides326C. */
/* 435D60[256-202] enters 2148A4. The two unarmed rows use
 * the same 214BD8 call as the other late-game sidesteps. */
static int late_boss_sidestep_profile(const gh_enemy202_move *s, const gh_late_boss *b)
{
  return b && (b->dependency == 0x260 || b->dependency == 0x264 ||
               /* R406 uses the same435D60[256-202] ->2148A4,
                * own66C/674 released C1 and downstream choice receipts. */
               (b->dependency == 0x256 &&
                gh_r406_ranged_binding(&s->runtime.motion->b)));
}
static int late_boss_sidestep_call(const gh_enemy202_move*s,const uint8_t*p)
{
 if(r700_native09_call(s,p)||r804_sidestep_native_call(s,p))return 1;
 const gh_late_boss*b=late_boss_choice_family(s,p);
 return late_boss_sidestep_profile(s,b)&&
  completed_registered_motion_call(s,0,10,late_boss_call_flags(p))&&
  (bound_recovery_row(s,gh_enemy_sidestep_row(b->dependency,0,0))||
   bound_recovery_row(s,gh_enemy_sidestep_row(b->dependency,1,0)));
}
static int late_boss_sidestep_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(r700_native09_entry(s,p)||r804_sidestep_native_entry(s,p))return 1;
 const gh_late_boss*b=late_boss_choice_family(s,p);
 if(!late_boss_sidestep_profile(s,b)||s->pending_ai_pc!=0x2147d0||p[0x2f7]>2)return 0;
 const gh_actor_motion_call*c=&s->substate67_motion;
 if(half(p+0x2f4)==0x900&&!p[0x2f6]){
  if(c->active&&!c->complete)return s->substate67_stage==103&&
   gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,c,s->runtime.motion,
    s->reaction_resource_offset,s->reaction_resource_offset+4,0,10,late_boss_call_flags(p),1)&&
   (s->reaction_resource_offset==gh_enemy_sidestep_row(b->dependency,0,0)||
    s->reaction_resource_offset==gh_enemy_sidestep_row(b->dependency,1,0));
  return late_boss_approach_call(s,p)||(completed_registered_motion_call(s,0,10,late_boss_call_flags(p))&&
   (bound_recovery_row(s,b->first)||bound_recovery_row(s,b->dependency==0x256?0x25dc:b->first+8)));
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
