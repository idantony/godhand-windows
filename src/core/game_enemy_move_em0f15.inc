/* Shared original native20F melee owner: no room-dependent attack FSM. */
static int r700_em0f_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x21a538 ||
      (!gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
       !gh_r201_solo_unarmed_resource(&s->runtime.motion->b)) ||
      word(p + 0x564) != 0x20f || !registered_stage6_owner_mirror(s, p, p[0x17c3]) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      s->runtime.timers->held || s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_factory)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned stage = s->substate67_stage;
  const int issued = completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                     m->motion.offset == word(m->b.resource + 0xdb0) &&
                     (m->sequence_offset == word(m->b.resource + 0xdb4) ||
                      m->sequence_offset == word(m->b.resource + 0xdb8));
  if (issued && ((half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1) || (stage >= 164 && stage <= 169) ||
                 (stage >= 5 && stage <= 38)))
    return 1;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6])
    return 0;
  if (stage == 161 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0xdb0,
                                                      heat_category(s) == 5 ? 0xdb8 : 0xdb4, 0, 10,
                                                      2u * p[0x17c3], 1);
  if ((!stage || stage == 160) &&
      (r700_wave_idle_predecessor(s, p) || r700_wave_terminal_predecessor(s, p)))
    return 1;
  /* 214298's real EM0F turn keeps D28 (variant0) or D40
   * (variant1) while its chooser replaces the action with1500.
   * The same completed start0/blend5/flags0 C1 still owns entry. */
  if ((!stage || stage == 160) && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0xd28) || bound_recovery_row(s, 0xd30) || bound_recovery_row(s, 0xd40) ||
       bound_recovery_row(s, 0xd48) || bound_recovery_row(s, 0xd50)))
    return 1;
  if ((stage && stage != 160) || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned rows[] = {0xd00, 0xd08, 0xd10, 0xf94};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (bound_recovery_row(s, rows[i]))
      return 1;
  return 0;
}
