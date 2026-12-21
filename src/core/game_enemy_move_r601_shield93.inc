/* Original R601 app29 selector93: a timed rest followed by its authored
 * shield sweep. No extra draw on retry or phase3 completion. */
static int r601_shield93_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!registered_stage6_owner(s, p) || s->enemy->entry.b.work->room != 0x601 ||
      s->enemy->entry.request.entry_number != 1 || s->enemy->entry.request.appearance != 29 ||
      s->enemy->entry.request.dependency_kind != 0x21a || half(p + 0x2f4) != 0x9300 || p[0x2f6] > 3 ||
      p[0x2f7] || gh_enemy_timers_weapon_kind(&s->enemy->timers) != 0x366)
    return 0;
  return 1;
}
static int r601_shield93_choose_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->pending_ai_pc == 0x247050 && s->substate67_stage == 206 && r601_shield93_owner(s, p) &&
         (p[0x2f6] == 1 || p[0x2f6] == 2) && number(word(p + 0x16c0)) > 0 &&
         completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0x10a8);
}
static gh_actor_motion_status advance_r601_shield93_00247050(gh_enemy202_move *s, uint8_t *p)
{
  enum {
    WAIT_BIND = 200,
    DRAW,
    WAIT_SAMPLE,
    WAIT_ROTATE,
    WAIT_TRANSLATE,
    WAIT_TIMER,
    WAIT_CHOOSE,
    SWEEP_BIND,
    SHIELD_SET,
    SWEEP_SAMPLE,
    SWEEP_ROTATE,
    SWEEP_TRANSLATE
  };
  if (!r601_shield93_owner(s, p))
    return stop(s, 0x247050, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *enemy = s->enemy;
  gh_actor_motion *m = &enemy->motion.motion;
  const gh_object_view *r = &enemy->entry.resource;
  const gh_title_player_view *actor = &enemy->entry.object.view;
  uint32_t pc = 0;
  if (r->file_extent < 0x11b8 || !enemy->b.canonical_rate)
    return stop(s, 0x247050, GH_ACTOR_MOTION_ARGUMENT);
  p[0x617] = 1;
  if (!s->substate67_stage) {
    static const unsigned phases[] = {WAIT_BIND, WAIT_SAMPLE, SWEEP_BIND, SWEEP_SAMPLE};
    s->substate67_stage = phases[p[0x2f6]];
  }
  if (s->substate67_stage == WAIT_BIND || s->substate67_stage == SWEEP_BIND) {
    const int sweep = s->substate67_stage == SWEEP_BIND;
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      const gh_actor_motion_status x = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(r->bytes + (sweep ? 0x11a8 : 0x10a8)),
          word(r->bytes + (sweep ? 0x11b4 : 0x10ac)), 0, 10, 0, 1);
      if (x)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
    }
    const gh_actor_motion_status x = gh_actor_motion_call_step_002a8578(call);
    if (x)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
    s->substate67_stage = sweep ? SHIELD_SET : DRAW;
  }
  if (s->substate67_stage == DRAW) {
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x2470e0, GH_ACTOR_MOTION_CALLEE);
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&enemy->b.entry.init->random, &draw)) {
      fesetenv(&env);
      return stop(s, 0x31d020, GH_ACTOR_MOTION_ARGUMENT);
    }
    const float timer = add(mul(number(gh_frame_jitter_bits_0031d020_word(draw)), 150.0f), 150.0f);
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x2470f4, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x600, bits(timer));
    p[0x2f6] = 1;
    s->substate67_stage = WAIT_SAMPLE;
  }
  if (s->substate67_stage == SHIELD_SET) {
    gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&enemy->timers);
    if (!held || !held->weapon || !gh_registered_equipment_owner(&enemy->entry, held, 0x366))
      return stop(s, 0x1d05a0, GH_ACTOR_MOTION_UNSUPPORTED);
    /* Original1D05A0(0): only the selector bytes change; the shield Move
   * owns the later motion and effect call. Never bind it prematurely here. */
    put(held->weapon->object.view.bytes + 0x2f4, 0x000e0600u);
    p[0x2f6] = 3;
    s->substate67_stage = SWEEP_SAMPLE;
  }
  if (s->substate67_stage == WAIT_SAMPLE || s->substate67_stage == SWEEP_SAMPLE) {
    const int sweep = s->substate67_stage == SWEEP_SAMPLE;
    const size_t row = sweep ? 0x11a8 : 0x10a8;
    if (!completed_registered_motion_call(s, 0, 10, 0) || m->motion.offset != word(r->bytes + row) ||
        m->sequence_offset != word(r->bytes + (sweep ? 0x11b4 : 0x10ac)))
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    const gh_actor_motion_status x = gh_actor_motion_step_00157c18(
        m, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (sweep && ended)
      p[0x2f6] = 0;
    s->substate67_stage = sweep ? SWEEP_ROTATE : WAIT_ROTATE;
  }
  if (s->substate67_stage == WAIT_ROTATE || s->substate67_stage == SWEEP_ROTATE) {
    const int sweep = s->substate67_stage == SWEEP_ROTATE;
    if (gh_player_root_rotation_0014f9f0(actor, enemy->b.entry.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = sweep ? SWEEP_TRANSLATE : WAIT_TRANSLATE;
  }
  if (s->substate67_stage == WAIT_TRANSLATE || s->substate67_stage == SWEEP_TRANSLATE) {
    const int sweep = s->substate67_stage == SWEEP_TRANSLATE;
    if (gh_player_root_translation_0014f928(actor, enemy->b.entry.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = sweep ? 5 : WAIT_TIMER;
  }
  if (s->substate67_stage == WAIT_TIMER) {
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x24713c, GH_ACTOR_MOTION_CALLEE);
    const float timer = sub(number(word(p + 0x600)), number(word(p + 0x5a8)));
    if (fesetenv(&env) || !isfinite(timer))
      return stop(s, 0x24713c, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x600, bits(timer));
    if (timer <= 0)
      p[0x2f6] = 2;
    s->substate67_stage = number(word(p + 0x16c0)) > 0 ? WAIT_CHOOSE : 5;
  }
  if (s->substate67_stage == WAIT_CHOOSE) {
    const gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
