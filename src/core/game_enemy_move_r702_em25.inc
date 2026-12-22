/* Original437150[225-202] ->21BC74, one four-way MT draw. */
static int r702_em25_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  const int r701=gh_r701_em25_attack_binding(&m->b);
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || (!gh_r702_em25_binding(&m->b)&&!r701) ||
      (!registered_stage6_owner(s, p)&&!r701) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle)
    return 0;
  if (post)
    return gh_r702_em25_pair(m);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return gh_r702_em25_pair(m);
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    if ((row != 0x3cc8 && row != 0x3cd4 && row != 0x3d10 && row != 0x3d1c) || (delta != 4 && delta != 8))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  /*2146E0 samples the real3CB8/3CC0 turn. On end2705D8 may
   * select15 immediately, before a new C1 replaces that predecessor. */
  if ((!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0x3cb8) || bound_recovery_row(s, 0x3cc0)) && p[0x436] == 1 && !m->step_stage &&
      !m->sequence_stage && !m->sequence_pending && m->motion.frames &&
      m->sequence_time >= m->motion.frames - 1)
    return 1;
  if (gh_r702_em25_pair(m))
    return (half(p + 0x3ac) & 0x10u) != 0;
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x3c88) || bound_recovery_row(s, 0x3c90) || bound_recovery_row(s, 0x3c98) ||
          bound_recovery_row(s, 0x3ca0) || bound_recovery_row(s, 0x3ca8) || bound_recovery_row(s, 0x3cb0));
}
static gh_actor_motion_status r702_em25_select_attack(gh_enemy202_move *s, uint8_t *p)
{
  const unsigned heat = heat_category(s);
  uint32_t draw;
  if (!heat || heat > 5)
    return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
  if (gh_game_mt_next_0030f348(&s->runtime.entry->b.init->random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned choice = draw & 3u, rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c}, ticks[] = {35, 60, 20, 20};
  stamp19_attack_parameters(p, 20, 0, choice == 2 ? 0x3e : 0x37);
  for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
    put(p + off + 12, 0);
    put_half(p + off + 16, 0xf0);
  }
  if (choice == 3)
    put(p + 0x188c, 0x3e);
  static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
  const uint32_t tracking = (uint32_t)mul((float)ticks[choice], factors[heat]);
  if (fesetenv(&env))
    return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
  put(p + 0x5f0, tracking);
  put(p + 0x5f4, 0);
  put(p + 0x5fc, 0);
  put(p + 0x604, 0);
  put(p + 0x608, 0x3f800000u);
  put(p + 0x60c, 0);
  p[0x1864] = 0;
  s->reaction_resource_offset = (uint16_t)rows[choice];
  s->substate67_phase = heat == 5 ? 8 : 4;
  return GH_ACTOR_MOTION_OK;
}
