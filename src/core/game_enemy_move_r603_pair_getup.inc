/*22DF78/22E658 ->274FE8 retains the actual completed pair landing.
 *No paid-Take ledger exists on this original cooperative attack exit. */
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
  return !p[0x2f6] &&
         (gh_r603_pair3d_row(s->runtime.motion) == 0x2184 ||
          gh_r603_pair3e_row(s->runtime.motion) == 0x2184) &&
         card_attack_ended(s->runtime.motion, p, 66, 8) &&
         completed_interval_sample(s->runtime.motion, p, 1);
}
