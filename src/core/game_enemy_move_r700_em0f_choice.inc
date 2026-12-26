/* Actual211FBC calls262AA8 after the retained native sidestep/home
 * continuation. Do not route EM0F through EM0B's 265380 decisions. */
static int r700_em0f_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.motion && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         gh_r700_wave_walk_binding(&s->runtime.motion->b) && word(p + 0x564) == 0x20f &&
         s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !word(p + 0x2f4) && positive_hp(p) &&
         p[0x17c3] <= 1 && registered_stage6_owner(s, p) && !s->enemy->timers.held &&
         !s->enemy->timers.loose && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20)) && !s->runtime.motion->step_stage &&
         !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending;
}
static gh_actor_motion_status r700_em0f_attack_choice(gh_enemy202_move *s, uint8_t *p, float distance,
                                                      float angle, unsigned heat, int *chosen)
{
  if (!r700_em0f_idle_choice(s, p) || heat < 1 || heat > 5)
    return stop(s, 0x263584, GH_ACTOR_MOTION_UNSUPPORTED);
  static const uint32_t limits[] = {0, 0x3f860a92, 0x3fc90fdb, 0x4016cbe4, 0x4016cbe4, 0x40490fdb};
  if (angle > number(limits[heat])) {
    if (!s->enemy->entry.b.work->language && heat < 3)
      return GH_ACTOR_MOTION_OK;
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x26363c, GH_ACTOR_MOTION_UNSUPPORTED);
    const float next = sub(number(word(p + 0x171c)), number(word(p + 0x5a8)));
    if (fesetenv(&env) || !isfinite(next))
      return stop(s, 0x263644, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x171c, bits(next));
    if (next > 0)
      return GH_ACTOR_MOTION_OK;
  } else
    put(p + 0x171c, heat < 3 ? 0x44160000u : 0x43960000u);
  gh_game_mt random = s->enemy->entry.b.init->random;
  uint32_t draw;
  unsigned action, variant = 0;
  if (distance < 20.25f) {
    if (number(word(p + 0x1714)) > 0)
      draw = 1;
    else if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (draw & 1u) {
      if (distance > 6.25f) {
        float a[3], b[3];
        if (!position(&s->enemy->entry.object.view, a) || !position(s->player, b))
          return stop(s, 0x270d00, GH_ACTOR_MOTION_UNSUPPORTED);
        if (fabsf(sub(a[1], b[1])) > number(0x3dcccccdu))
          goto far_choice;
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        action = (draw & 1u) ? 0x4b : 0x63;
      } else {
        if (gh_game_mt_next_0030f348(&random, &draw))
          return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
        action = (draw & 1u) ? 0x15 : 0xa;
        variant = action == 0xa;
      }
    } else {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      action = (draw & 1u) ? 0xa : 0x34;
      variant = action == 0xa;
    }
    s->enemy->entry.b.init->random = random;
    enemy_decision(p, 0, (uint8_t)action, (uint8_t)variant);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
far_choice:
  /*444BD0[20F] ->266FFC. Preserve both draws and the forced800 bit. */
  if (word(p + 0x16e0) || angle >= number(0x3f060a92) || number(word(p + 0x1714)) > 0 || distance <= 16 ||
      distance >= 36) {
    s->enemy->entry.b.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  if ((int16_t)half(p + 0x54a) < (int16_t)half(p + 0x548) / 2) {
    s->enemy->entry.b.init->random = random;
    enemy_decision(p, 0, 0x36, 0);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((draw & 1u) && !(word(p + 0x16d4) & 0x800u)) {
    s->enemy->entry.b.init->random = random;
    put(p + 0x16e0, 30);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
  }
  put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  action = (draw & 1u) || distance > 64 ? 0x34 : 0x63;
  return commit_attack_0026ee40(s, p, random, heat, action, 100, 30, chosen);
}
