/*248FE0 original9F: return from high form, with native two-C1 cadence.*/
static int r704_return9f_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->pending_ai_pc == 0x248fe0 && s->substate67_stage == 233 &&
         half(p + 0x2f4) == 0x9f00 && p[0x2f6] == 3 && p[0x2f7] <= 1 && !p[0x17c3] && positive_hp(p) &&
         gh_enemy_r704_model(s->runtime.motion->b.model) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         bound_recovery_row(s, p[0x2f7] ? 0x3980 : 0x3998);
}
static gh_actor_motion_status advance_r704_return9f_00248fe0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 230, ERASE, SAMPLE, CHOOSE, ROTATE, TRANSLATE, DONE };
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || e != &s->enemy->entry || m != &s->enemy->motion.motion ||
      !gh_enemy_r704_model(m->b.model) ||
      (half(p + 0x2f4) != 0x9f00 && !(s->substate67_stage >= 234 && s->substate67_stage <= 236) &&
       !(s->substate67_stage >= 5 && s->substate67_stage < 230)) ||
      p[0x17c3] || word(p + 0x744) || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x248fe0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage >= 5 && s->substate67_stage < 230)
    return advance_state0_tail(s, p);
  p[0x617] = 1;
  put(p + 0x250, word(p + 0x250) | 0x40000u);
  if (!positive_hp(p))
    put(p + 0x54c, 0x40400000u);
  if (!s->substate67_stage) {
    const unsigned phase = p[0x2f6];
    if (phase > 3 || p[0x2f7] > 1)
      return stop(s, 0x248fe0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = (uint8_t)(phase | 1u);
    s->substate67_stage = phase & 1u ? SAMPLE : phase == 2 ? ERASE : BIND;
  }
  uint32_t pc = 0;
  gh_actor_motion_status st;
  const unsigned clip = s->substate67_phase;
  const unsigned row = clip == 1 ? (p[0x2f7] ? 0x3978 : 0x3990) : (p[0x2f7] ? 0x3980 : 0x3998);
  if (s->substate67_stage == ERASE) {
    if (!m->b.effect)
      return stop(s, 0x306200, GH_ACTOR_MOTION_UNSUPPORTED);
    st = m->b.effect(m->b.context, &e->object.view, 1, 2, &pc);
    if (st)
      return stop(s, pc ? pc : 0x306200, st);
    s->substate67_stage = BIND;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      if (clip == 1)
        put(p + 0x1764, 0x43960000u);
      st = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(e->resource.bytes + row),
                                                         word(e->resource.bytes + row + 4), 0, 3, 0, 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    if (clip == 1)
      put(p + 0x16d4, word(p + 0x16d4) & ~0x20000000u);
    p[0x2f6] = (uint8_t)clip;
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!bound_recovery_row(s, row) || !registered_motion_invocation(s, 0, 3, 0, 1, 1))
      return stop(s, 0x248fe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (clip == 1)
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    int ended = 0;
    st = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                       GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->substate67_stage = ROTATE;
    if (ended) {
      if (clip == 1)
        p[0x2f6] = 2;
      else if (!positive_hp(p)) {
        put(p + 0x2f4, 2);
        s->substate67_stage = DONE;
      } else {
        const float stun = number(word(p + 0x17cc));
        if (!isfinite(stun))
          return stop(s, 0x26f1d8, GH_ACTOR_MOTION_UNSUPPORTED);
        if (stun > 0) {
          enemy_decision(p, 1, 0xf, 0);
          s->substate67_stage = DONE;
        } else
          s->substate67_stage = CHOOSE;
      }
    }
  }
  if (s->substate67_stage == CHOOSE) {
    st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = DONE;
  }
  s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
