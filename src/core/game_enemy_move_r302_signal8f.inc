int gh_enemy_r302_signal8f_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !c || !s->enemy || e != &s->enemy->entry || s->runtime.entry != e ||
      s->runtime.motion != m->motion_owner || c != &s->death_effect_create ||
      s->pending_ai_pc != 0x2464e0 || s->substate67_stage != 9 || s->death_effect_cursor ||
      !gh_r302_signal8f_effect_record(m->motion_owner) || !c->active || c->identity != c ||
      c->request.actor != &e->object.view || c->request.bank != 0xaa || c->request.index != 4 ||
      c->request.mode || c->request.selector != -1 || c->configuration_model != m ||
      c->configuration_nested_scale != word(e->object.view.bytes + 0x114) ||
      c->configuration_nested_flags != ((half(e->object.view.bytes + 0x434) & 2u) ? 0x80u : 0u) ||
      c->configuration_nested_group || c->attachment_selector)
    return 0;
  return 1;
}
/* 2464E0: original AT0 signal, opening86-frame gesture followed by
 * its101-frame idle. Only the REL's real20000000 bit releases the wait. */
static gh_actor_motion_status advance_r302_signal8f_002464e0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 236, SAMPLE, ROTATE, TRANSLATE, CHOOSE };
  gh_enemy_actor *enemy = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  gh_enemy_entry *e = s->runtime.entry;
  if (!enemy || e != &enemy->entry || m != &enemy->motion.motion || s->pending_ai_pc != 0x2464e0 ||
      !registered_r302_em52_owner(&s->runtime) || !gh_r302_signal8f_resource(&m->b) ||
      half(p + 0x2f4) != 0x8f00 || p[0x2f6] > 3 || p[0x2f7] || !positive_hp(p) || word(p + 0x6ec) ||
      word(p + 0x6f0) || gh_enemy_timers_weapon_kind(s->runtime.timers))
    return stop(s, 0x2464e0, GH_ACTOR_MOTION_UNSUPPORTED);
  uint32_t pc = 0;
  put(p + 0x54c, 0x40400000u);
  p[0x617] = 1;
  if (!s->substate67_stage) {
    const unsigned phase = p[0x2f6], row = gh_r302_signal8f_row(m);
    if (!phase) {
      /* The actual AT0 sample interrupts its own6B idle24F4. */
      if (!completed_registered_motion_call(s, 0, 10, 0) || !bound_recovery_row(s, 0x24f4))
        return stop(s, 0x246550, GH_ACTOR_MOTION_UNSUPPORTED);
    } else if ((phase <= 2 && row != 0x2504) || (phase == 3 && row != 0x24ec))
      return stop(s, 0x2464e0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = (phase == 0 || phase == 2) ? BIND : SAMPLE;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    const unsigned row = p[0x2f6] ? 0x24ec : 0x2504;
    if (!call->active) {
      p[0x1864] = 0;
      if (!p[0x2f6])
        put(p + 0x16d0, word(p + 0x16d0) & ~0x20000000u);
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(e->resource.bytes + row), word(e->resource.bytes + row + 4), 0, 10, 0, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    ++p[0x2f6];
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(
        m, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    if (p[0x2f6] == 1 && ended)
      p[0x2f6] = 2;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_scaled_0014f9f0(&e->object.view, e->b.work, 1, GH_STATIC_BINARY32_REFERENCE,
                                                &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = CHOOSE;
  }
  if (s->substate67_stage == CHOOSE) {
    if (p[0x2f6] == 3 && (word(p + 0x16d0) & 0x20000000u)) {
      gh_actor_motion_status status = choose_after_substate_002705d8(s, p);
      if (status)
        return status;
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
