/*231AC0's actual20F default leaf, distinct from EM44's1200 pair.
 *Only dep21F enters phases2/3 at232248; native20F never reads35A0. */
/*2705D8 changes only the destination. The released61-frame8FC C1
 *remains the actual predecessor until idle or walking opens its new call. */
static int r700_em0f_reverse44_identity(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.motion && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p &&
         (gh_r700_em0f_reverse44_resource(&s->runtime.motion->b) ||
          gh_r301_em0c_reverse44_resource(&s->runtime.motion->b)) &&
         registered_own_motion_resource(s) &&
         (gh_r301_em0c_reverse44_resource(&s->runtime.motion->b) ||
          gh_actor_motion_r203_em08_binding(&s->runtime.motion->b) ||
          registered_stage6_owner_mirror(s, p, p[0x17c3])) &&
         !invalid_registered_motion_witness(s) && positive_hp(p);
}
static int r700_em0f_reverse44_handoff(const gh_enemy202_move *s, const uint8_t *p)
{
  return r700_em0f_reverse44_identity(s, p) && p[0x1864] <= 1 &&
         gh_r700_em0f_reverse44_clip(s->runtime.motion) &&
         r702_issued_attack_ended_sample(s->runtime.motion, p);
}
static int r700_em0f_reverse44_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!r700_em0f_reverse44_identity(s, p) || s->pending_ai_pc != 0x231ac0)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (post)
    return gh_r700_em0f_reverse44_clip(m);
  if (half(p + 0x2f4) != 0x4400 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (gh_r700_em0f_reverse44_clip(m))
    return 1;
  if (s->substate67_stage == 161 && s->substate67_motion.active && !s->substate67_motion.complete) {
    for (unsigned d = 4; d <= 8; d += 4)
      if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x8fc,
                                                     0x8fc + d, 0, 3, 2u * p[0x17c3], 1))
        return 1;
    return 0;
  }
  if (p[0x2f6] || (s->substate67_stage && s->substate67_stage != 160))
    return 0;
  if (gh_r301_em0c_reverse44_resource(&m->b)) {
    if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
      return (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864)) &&
             completed_interval_sample(m, p, 0);
    if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
      return 0;
    const unsigned prior[] = {0x1eac, 0x1eb4, 0x1ec4, 0x1ed0, 0x1ed8};
    for (unsigned i = 0; i < sizeof(prior) / sizeof(*prior); i++)
      if (bound_recovery_row(s, prior[i]) && completed_interval_sample(m, p, 0))
        return 1;
    return 0;
  }
  if(gh_actor_motion_r203_em08_binding(&m->b))
    return completed_registered_motion_call(s,0,5,0)&&
      (bound_recovery_row(s,0x1594)||bound_recovery_row(s,0x159c))&&completed_interval_sample(m,p,0);
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned rows[6] = {0xcf8, 0xd00, 0xd08, 0xd10, 0xd18, 0xd20};
  for (unsigned i = 0; i < 6; i++)
    if (bound_recovery_row(s, rows[i]))
      return completed_interval_sample(m, p, rows[i] == 0xd08 ? 2u : 0u);
  return 0;
}
static int r700_em0f_reverse44_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->pending_ai_pc == 0x231ac0 && s->substate67_stage == 167 && word(p + 0x2f4) == 0x14400u &&
         r700_em0f_reverse44_handoff(s, p);
}
