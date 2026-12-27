/* The five real 262AA8 callers share the same native20C tables.
 * Keep the issued own C1 when2705D8 has already replaced raw AI bytes. */
static int r301_em0c_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_r301_em0c_jump_resource(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !positive_hp(p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (m->step_stage || m->sequence_stage || m->sequence_pending ||
      !completed_interval_sample(m, p, s->pending_ai_pc == 0x213ea8 ? 1u : 0u))
    return 0;
  switch (s->pending_ai_pc) {
  case 0x2130c8:
    return s->substate67_stage == 188 && gh_r301_em0c_creep_turn_row(m) == 0x1eb4;
  case 0x213710:
    return s->substate67_stage == 79 && gh_r301_em0c_walk_row(m) == 0x1ec4;
  /* 214200..214270 reaches262AA8 after sampling 1EBC's single interval;
   * 214184 may have returned the same wrapped C1 to idle first. */
  case 0x213ea8:
    return s->substate67_stage == 209 && !s->runtime.timers->held && !s->runtime.timers->loose &&
           !word(p + 0x6ec) && !word(p + 0x6f0) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1ebc) &&
           m->motion.frames == 31 &&
           ((half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
            (!word(p + 0x2f4) && stride_wrapped(m, p, 31)));

  case 0x214298:
    return (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 61) &&
           (gh_r301_em0c_creep_turn_row(m) == 0x85c || gh_r301_em0c_creep_turn_row(m) == 0x864);
  case 0x2147d0:
    return s->substate67_stage == 109 && gh_r301_em0c_step_row(m) != 0;
  default:
    return 0;
  }
}
/*444770[20C-200]=2650C0, then444BD0[20C-205]=266C50.
 * The near17 branch does not draw; the ranged branch has one DIVU
 * draw and always chooses19, unlike the neighboring EM0A's19/1A. */
static gh_actor_motion_status r301_em0c_range_choice(gh_enemy202_move *s, uint8_t *p, float distance,
                                                     float height, float player_angle, unsigned heat,
                                                     gh_game_mt random, int *chosen)
{
  uint32_t draw;
  if (!r301_em0c_choice_owner(s, p) || heat < 1 || heat > 5)
    return stop(s, 0x2650c0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (distance < (heat < 2 ? 4.0f : 6.25f)) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    return commit_attack_0026ee40(
        s, p, random, heat, !(draw & 7u) && height <= number(0x3dcccccdu) ? 0x4b : 0x15, 100, 0, chosen);
  }
  static const uint32_t limits[6] = {0, 0x3f060a92u, 0x3f490fdbu, 0x3f860a92u, 0x3f860a92u, 0x3fc90fdbu};
  const float heading = number(word(p + 0x768));
  if (!isfinite(heading))
    return stop(s, 0x2651ac, GH_ACTOR_MOTION_UNSUPPORTED);
  if (heat >= 2 && heading < number(limits[heat]) && distance > 9 && distance < 16) {
    s->enemy->b.entry.init->random = random;
    enemy_decision(p, 0, 0x17, 0);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  if (!word(p + 0x16e0) && ordered_abs(player_angle) < number(0x3f060a92u) && distance > 36 &&
      distance < 225) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!(draw % 3u) || (word(p + 0x16d4) & 0x800u)) {
      put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
      put(p + 0x16e0, 300);
      enemy_decision(p, 0, 0x19, 0);
      *chosen = 1;
    } else
      put(p + 0x16e0, 30);
  }
  s->enemy->b.entry.init->random = random;
  return GH_ACTOR_MOTION_OK;
}
