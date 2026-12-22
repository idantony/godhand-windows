/* 247218: R805 entrance, original state 0094. The collision grace
 * counter reaches zero one update before the original clears +623. */
static int r805_arrival_choose_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x247218 || s->substate67_stage != 190 ||
      word(p + 0x2f4) != 0x19400 || !registered_stage6_owner(s, p))
    return 0;
  const unsigned row = gh_r805_arrival_row(&s->runtime.motion->b);
  return row && bound_recovery_row(s, row) &&
         completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2u : 0u);
}
static gh_actor_motion_status advance_r805_arrival_00247218(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 180, SAMPLE, ROTATE, TRANSLATE, POST, CHOOSE = 190 };
  gh_enemy_actor *a = s->enemy;
  if (!a || s->runtime.entry != &a->entry || s->runtime.motion != &a->motion.motion ||
      p != a->entry.object.view.bytes || !a->b.canonical_rate)
    return stop(s, 0x247218, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!s->substate67_stage) {
    if (!gh_r805_arrival_row(&m->b) || half(p + 0x2f4) != 0x9400 || p[0x2f7])
      return stop(s, 0x247218, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x617] = 1;
    if (p[0x2f6] > 1) {
      s->substate67_stage = 5;
      return advance_state0_tail(s, p);
    }
    s->substate67_stage = p[0x2f6] ? SAMPLE : BIND;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      const unsigned row = gh_r805_arrival_row(&m->b);
      if (!row)
        return stop(s, 0x247250, GH_ACTOR_MOTION_UNSUPPORTED);
      const uint8_t *r = m->b.resource + row;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(r), word(r + 4), 0, 10, p[0x17c3] ? 2u : 0u, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    put_half(p + 0x568, 10);
    p[0x623] = 1;
    ++p[0x2f6];
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    const gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    const gh_actor_motion_status status = choose_after_substate_002705d8(s, p);
    if (status)
      return status;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&a->entry.object.view, a->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&a->entry.object.view, a->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = POST;
  }
  if (s->substate67_stage == POST) {
    const uint16_t remaining = half(p + 0x568);
    if ((int16_t)remaining > 0)
      put_half(p + 0x568, (uint16_t)(remaining - 1));
    else
      p[0x623] = 0;
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
