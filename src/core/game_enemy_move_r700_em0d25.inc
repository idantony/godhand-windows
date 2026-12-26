/* Original2276B0, table438660: all ten EM0D ranged phases. */
static gh_actor_motion_status advance_r700_em0d25_002276b0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 180, TURN, SAMPLE, CHOICE, ROTATE, TRANSLATE, MARKERS, TIMER };
  gh_enemy_actor *a = s->enemy;
  uint32_t pc = 0;
  if (!a || !gh_r700_em0d25_owner(&a->motion.motion.b) || !registered_stage6_owner(s, p) ||
      (half(p + 0x2f4) != 0x2500 && s->substate67_stage < CHOICE) || !a->b.canonical_rate)
    return stop(s, 0x2276b0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion *m = &a->motion.motion;
  const uint8_t *r = a->entry.resource.bytes;
  if (!s->substate67_stage) {
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    const float distance = number(word(p + 0x618));
    if (!isfinite(distance) || p[0x2f6] > 9 || p[0x2f7] || p[0x17c3] > 1)
      return stop(s, 0x227704, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!p[0x2f6] && distance < 36)
      p[0x2f6] = 8;
    s->substate67_phase = p[0x2f6];
    if (!(p[0x2f6] & 1)) {
      if (!p[0x2f6])
        p[0x1864] = 0;
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = (p[0x2f6] == 1 || p[0x2f6] == 3 || p[0x2f6] == 9) ? TURN : SAMPLE;
  }
  const unsigned original = s->substate67_phase, phase = original | 1u;
  if (s->substate67_stage == BIND) {
    const unsigned rows[] = {0x1f10, 0x1f18, 0x1f2c, 0x1f24, 0x1f34};
    const unsigned row = rows[original / 2];
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      gh_actor_motion_status e = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(r + row), word(r + row + 4), 0, (original == 2 || original == 8) ? 3 : 10,
          2u * p[0x17c3], 1);
      if (e)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, e);
    }
    gh_actor_motion_status e = gh_actor_motion_call_step_002a8578(c);
    if (e)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, e);
    if (original == 2 || original == 8)
      put(p + 0x5f0, 1);
    if (original == 4) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      static const float timers[] = {0, 20, 10, 5, 0, 0};
      put(p + 0x600, bits(timers[heat]));
    }
    ++p[0x2f6];
    s->substate67_stage = (phase == 1 || phase == 3 || phase == 9) ? TURN : SAMPLE;
  }
  if (s->substate67_stage == TURN) {
    put(p + 0x16d4, word(p + 0x16d4) | 0x20000u);
    float origin[3], target[3], turn;
    const float yaw = number(word(p + 0x104)), rate = number(word(p + 0x5a8));
    fenv_t env;
    if (!position(&a->entry.object.view, origin) || !position(s->player, target) || !isfinite(rate) ||
        !set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    const float cap =
        mul(mul(rate, number(0x3dc90fdb)), number(word((const uint8_t *)a->entry.b.work + 0x55c)));
    gh_player_target_status t =
        gh_player_target_angle_002da038(s->elf, s->elf_bytes, origin, target, yaw, cap, &turn, &pc);
    float next = t ? yaw : add(yaw, turn);
    if (fesetenv(&env) || t)
      return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_id_angle_reference_001f7d48(next, &next))
      return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x104, bits(next));
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    gh_actor_motion_status e =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (e)
      return stop(s, pc ? pc : 0x157c18, e);
    if (ended && phase == 1)
      ++p[0x2f6];
    else if (ended && phase == 3)
      p[0x2f6] = 4;
    s->substate67_stage = ended && (phase == 7 || phase == 9) ? CHOICE : ROTATE;
  }
  if (s->substate67_stage == CHOICE) {
    if (phase == 7 && number(word(p + 0x618)) > 25)
      enemy_decision(p, 0, 0x6c, 0);
    else {
      gh_actor_motion_status e = choose_after_substate_002705d8(s, p);
      if (e)
        return e;
    }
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
    s->substate67_stage = MARKERS;
  }
  if (s->substate67_stage == MARKERS) {
    if ((phase == 3 || phase == 9) && (half(p + 0x3ac) & 1u) && word(p + 0x5f0))
      return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (phase == 9 && (half(p + 0x3ac) & 16u)) {
      int chosen = 0;
      gh_actor_motion_status e = attack_choice_00262aa8(s, p, &chosen);
      if (e)
        return e;
    }
    s->substate67_stage = TIMER;
  }
  if (s->substate67_stage == TIMER) {
    if (phase == 5) {
      const float next = sub(number(word(p + 0x600)), number(word(p + 0x5a8)));
      if (!isfinite(next))
        return stop(s, 0x227978, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x600, bits(next));
      if (next <= 0) {
        const float dist = number(word(p + 0x618));
        p[0x2f6] = dist > 225 || dist < 9 ? 6 : 2;
      }
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
