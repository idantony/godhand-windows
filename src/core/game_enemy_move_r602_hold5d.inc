/*3BF1C8[5D] ->238C50. The real paired actor keeps its own C1;
 *PL1D independently borrows33DC and consumes its authored damage intervals. */
static int r602_hold5d_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->pending_ai_pc == 0x238c50 && s->substate67_stage == 225 && s->substate67_phase >= 2 &&
         late_boss_choice_family(s, p) && gh_r602_em64_hold_row(s->runtime.motion) == 0x33d4 &&
         card_attack_ended(s->runtime.motion, p, 71, 0) &&
         completed_interval_sample(s->runtime.motion, p, 0);
}
static gh_actor_motion_status advance_r602_hold5d_00238c50(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 220, BIND, CONFIG, FOLLOW, SAMPLE, CHOOSE, ROTATE, TRANSLATE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || m != &e->motion.motion || s->runtime.timers != &e->timers ||
      s->pending_ai_pc != 0x238c50 || e->entry.object.view.bytes != p ||
      !gh_r602_em64_hold_lender(&e->entry, e->entry.b.work) || invalid_registered_motion_witness(s) ||
      half(p + 0x2f4) != 0x5d00 || p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] || !s->player ||
      !s->player->bytes || s->player->size < 0x698 || half(s->player->bytes + 0x2fe) != 0x100)
    return stop(s, 0x238c50, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    if ((p[0x2f6] & 1u) && gh_r602_em64_hold_row(m) != (p[0x2f6] == 1 ? 0x33ccu : 0x33d4u))
      return stop(s, 0x238c50, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!p[0x2f6] && !gh_r602_em64_grab_row(m))
      return stop(s, 0x238cc4, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = (p[0x2f6] & 1u) ? FOLLOW : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned row = s->substate67_phase < 2 ? 0x33cc : 0x33d4;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      p[0x1864] = 0;
      const gh_actor_motion_status x = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + 4), 0, 0, 0, 1);
      if (x)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    }
    const gh_actor_motion_status x = gh_actor_motion_call_step_002a8578(c);
    if (x)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    s->substate67_stage = CONFIG;
  }
  if (s->substate67_stage == CONFIG) {
    if (s->substate67_phase < 2) {
      /*238CFC cancels a real helper in740, never silently clears it. */
      if (word(p + 0x740))
        return stop(s, 0x27dce8, GH_ACTOR_MOTION_UNSUPPORTED);
    } else {
      put(p + 0x54c, 0x40a00000);
      const unsigned rank = heat_category(s);
      static const uint32_t duration[6] = {0x43340000u, 0x43340000u, 0x43160000u,
                                           0x42f00000u, 0x42f00000u, 0x42b40000u};
      if (rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x16e4, duration[rank]);
    }
    put_half(p + 0x56e, 15);
    ++p[0x2f6];
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    if (s->substate67_phase < 2)
      put(p + 0x54c, 0x40400000);
    const unsigned remaining = half(p + 0x56e);
    if (remaining) {
      float next[3], delta[3];
      if (!position(a, next))
        return stop(s, 0x238d40, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(delta, s->player->bytes + 0x550, 12);
      for (unsigned i = 0; i < 3; ++i) {
        next[i] = add(next[i], delta[i]);
        if (!isfinite(next[i]))
          return stop(s, 0x238d48, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put_half(p + 0x56e, (uint16_t)(remaining - 1));
      memcpy(a->alias_f0, next, 12);
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    const gh_actor_motion_status x =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    s->substate67_stage = ROTATE;
    if (ended) {
      if (s->substate67_phase < 2 || heat_category(s) < 3)
        enemy_decision(p, 0, 0x6c, 0);
      else
        s->substate67_stage = CHOOSE;
    }
  }
  if (s->substate67_stage == CHOOSE) {
    const gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
