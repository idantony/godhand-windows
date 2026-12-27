/* The same registered guards use the original21A654/21B1C8 selector,
 *21F658 C1,260B30 Give and21FC4C/2705D8 tails. */
static int r201_guard_attack_identity(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r201_guard_attack_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6ec) ||
      word(p + 0x708))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  return !t->held && !t->loose && !t->room_weapon_handle && !t->room_weapon_factory &&
         !t->room_weapon_stage && !t->room_weapon_drop_stage;
}
static int r201_guard_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!r201_guard_attack_identity(s, p) || s->pending_ai_pc != 0x21a538)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (post)
    return gh_r201_guard_attack_row(m) != 0;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const gh_actor_motion_call *call = &s->substate67_motion;
    const unsigned row = s->reaction_resource_offset;
    if (!gh_r201_guard_attack_pair(&m->b, call->motion_offset, call->candidate_offset))
      return 0;
    const unsigned seq = row + ((call->candidate_offset == word(m->b.resource + row + 4)) ? 4u : 8u);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, m, row, seq, 0, 10,
                                                      2u * p[0x17c3], 1);
  }
  if (p[0x2f6] || s->substate67_stage >= 162)
    return gh_r201_guard_attack_row(m) != 0;
  if (gh_r201_guard_attack_row(m))
    return 1;
  /* Actual16928 precursor: MD1 213710660/664. The MD0 sibling
   *uses the native underflow C0/C4 leaf. No stale idle or recoil shortcut. */
  const unsigned row = s->runtime.entry->request.entry_number == 4 ? 0x660 : 0xc0;
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, row);
}
static int r201_guard_attack_followup(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r201_guard_attack_owner(s, p, 1) || s->substate67_stage != MELEE_FOLLOWUP_STAGE ||
      half(p + 0x2f4) != 0x1500 || p[0x2f6] != 1 || p[0x2f7] || p[0x1864])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  uint16_t count, observed;
  const uint8_t *track = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return track && isfinite(m->sequence_time) && m->sequence_time >= 0 &&
         m->sequence_time < m->motion.frames && isfinite(m->sequence_window) && m->sequence_window >= 0 &&
         gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) == observed;
}
static int r201_guard_attack_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return r201_guard_attack_owner(s, p, 1) && s->substate67_stage == 166 && s->state71_exit &&
         half(p + 0x2f4) == 0x1500 && p[0x2f6] == 1 && !p[0x2f7] &&
         card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0);
}
