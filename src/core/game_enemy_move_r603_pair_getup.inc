/*236BD4 keeps the original Take ledger while its independent escape loss
 *changes HP. Authenticate that completed ownFFC, without widening the
 *earlier turn/grab paid3 certificate to unrelated post-damage actors. */
static unsigned hold_escape_damage(unsigned rank)
{
  return rank == 5 ? 15u : rank == 4 ? 18u : 20u;
}
/*22DF78/22E658 ->274FE8 retains the actual completed pair landing.
 *No paid-Take ledger exists on this original cooperative attack exit. */
/* The positive R301 EM71 Give07 retains its own EBC landing after
 *274FE8 selects0D01. Do not reuse a per-update Take or a lethal receipt. */
static int r301_em71_paid_recovery_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !gh_r603_attack_owner(&s->runtime.motion->b))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  return e->b.work->room == 0x301 && e->request.entry_number == 2 && e->request.object_kind == 0x270 &&
         !e->request.flags && !e->request.appearance && word(p + 0x564) == 0x271 && half(p + 0x640) == 2 &&
         p[0x1651] == 2 && p[0x17c3] <= 1 && positive_hp(p) && half(p + 0x54a) <= half(p + 0x548) &&
         word(p + 0x17b4) == 3 && word(p + 0x17ac) == half(p + 0x54a) + 3u &&
         word(p + 0x17ac) <= half(p + 0x548) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) &&
         !word(p + 0x704) && !s->runtime.timers->held && !s->runtime.timers->loose &&
         !gh_enemy_timers_room_weapon(s->runtime.timers);
}
static int r301_em71_paid_landing_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  return r301_em71_paid_recovery_owner(s, p) && completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
         bound_recovery_row(s, 0xebc) && s->runtime.motion->motion.frames == 19 &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending && completed_interval_sample(s->runtime.motion, p, 2);
}
static int r603_pair_getup_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r603_pair_getup_resource(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x2f7] || p[0x2f6] > 1 || p[0x17c3] > 1 ||
      (half(p + 0x2f4) != 0xd01 && half(p + 0x2f4) != 0x1401) || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->runtime.timers->held || s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  if (s->substate67_stage == 230 && s->substate67_motion.active) {
    const unsigned mode = half(p + 0x2f4), row = mode == 0xd01 ? (half(p + 0x3ac) & 0x200u ? 0xf34 : 0xf3c)
                                                               : (half(p + 0x3ac) & 0x200u ? 0xf54 : 0xf5c);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row, row + 4, 0,
                                                      mode == 0xd01 ? 10 : 3, 2u * p[0x17c3], 1);
  }
  if (gh_r603_pair_getup_row(s->runtime.motion))
    return 1;
  /*236C18/274FE8 may select the same0D after the real escape.
   *The original600/3 Take ledger survives the independent20/18/15
   *loss; only this own completedFFC may precede257C8C'sF34/F3C. */
  if (!p[0x2f6] && half(p + 0x2f4) == 0xd01 && s->runtime.entry->b.work->room == 0x301) {
    const gh_enemy_entry *e = s->runtime.entry;
    const gh_actor_motion *m = s->runtime.motion;
    const unsigned rank = heat_category(s);
    if (e->published && e->handle && gh_r301_em71_escape_paid(&m->b) && rank >= 1 && rank <= 5 &&
        word(p + 0x17ac) == (unsigned)half(p + 0x54a) + 3u + hold_escape_damage(rank) && p[0x436] &&
        bound_recovery_row(s, 0xffc) && completed_registered_motion_call(s, 0, 3, 0) &&
        m->motion.frames == 59 && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
        half(p + 0x3ac) == 0x208 && completed_interval_sample(m, p, 1))
      return 1;
  }
  /*442430[271-202]=257C8C selectsF34/F3C, the existing native
   *get-up rows. Admit only the completed paid EBC predecessor to0D01. */
  if (!p[0x2f6] && half(p + 0x2f4) == 0xd01 && r301_em71_paid_landing_sample(s, p) && p[0x436] &&
      s->runtime.motion->sequence_time == 18.0f && word(p + 0x430) == bits(18.0f))
    return 1;
  return !p[0x2f6] &&
         (gh_r603_pair3d_row(s->runtime.motion) == 0x2184 ||
          gh_r603_pair3e_row(s->runtime.motion) == 0x2184) &&
         card_attack_ended(s->runtime.motion, p, 66, 8) &&
         completed_interval_sample(s->runtime.motion, p, 1);
}
