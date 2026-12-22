/* The source is the primary1312256-byte MD0, not a260890 clone. */
static int r703_phase4_pair(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  return e && s->enemy && s->pending_ai_pc == 0x245a18 && e->b.work && e->b.work->room == 0x703 &&
         e->request.object_kind == 0x21f && word(p + 0x564) == 0x21f &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) && registered_stage6_owner(s, p) &&
         e->resource.file_extent == 1312256u && !e->initialize.model.occurrence && e->b.init &&
         e->b.init->enemy_em1f_primary == &e->object && p[0x615] && !(word(p + 0x16d4) & 0x100000u) &&
         !p[0x17c3] && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x704) &&
         !s->runtime.timers->held && !s->runtime.timers->loose &&
         completed_registered_motion_call(s, 0, 3, 0) &&
         bound_attack_pair(s, (const uint16_t[]){0x3544}, 1);
}
static int r703_phase4_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && p && s->substate67_stage == 244 && word(p + 0x2f4) == 0x58b00u && (half(p + 0x3ac) & 0x10u) &&
         r703_phase4_pair(s, p);
}
static int r703_phase4_effect_request(const gh_actor_model *model, const gh_effect_create_call *c)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  const uint8_t *p = e ? e->object.view.bytes : NULL;
  return s && p && c && s->substate67_stage == 241 && word(p + 0x2f4) == 0x48b00u &&
         r703_phase4_pair(s, p) && model == s->runtime.motion->b.model && &s->death_effect_create == c &&
         c->active && c->identity == c && c->request.bank == 0x77 && c->request.index == 10 &&
         c->request.actor == &e->object.view && !c->request.mode && c->request.selector == -1 &&
         c->configuration_model == model &&
         c->configuration_nested_scale == ((half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u) &&
         c->configuration_nested_flags == ((half(p + 0x434) & 2u) ? 0x80u : 0) &&
         !c->configuration_nested_group && !c->attachment_selector && word(p + 0x574) == 2 &&
         !half(p + 0x570);
}
/* Original245E24..246060, primary EM1F non-clone arm.
 * Called after245DB8's existing odd MT branch has set phase4. No RNG here.
 * Direct77:A reuses captured original77 trail creation and update. */
static gh_actor_motion_status advance_r703_phase4_00245e24(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 240, EFFECT, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE };
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !s->enemy || !p || s->pending_ai_pc != 0x245a18 || !e->b.work || e->b.work->room != 0x703 ||
      e->request.object_kind != 0x21f || word(p + 0x564) != 0x21f ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) || !registered_stage6_owner(s, p) ||
      e->resource.file_extent != 1312256u || e->initialize.model.occurrence || !positive_hp(p) ||
      half(p + 0x2f4) != 0x8b00 || (p[0x2f6] != 4 && p[0x2f6] != 5) || p[0x2f7] || p[0x17c3] || !p[0x615] ||
      !e->b.init || e->b.init->enemy_em1f_primary != &e->object || (word(p + 0x16d4) & 0x100000u) ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x704) || s->runtime.timers->held ||
      s->runtime.timers->loose)
    return stop(s, 0x245e24, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage && p[0x2f6] == 5) {
    if (!completed_registered_motion_call(s, 0, 3, 0) ||
        !bound_attack_pair(s, (const uint16_t[]){0x3544}, 1))
      return stop(s, 0x245f70, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == 237) {
    if (!completed_registered_motion_call(s, 0, 3, 0) || !bound_recovery_row(s, 0x3538))
      return stop(s, 0x245e24, GH_ACTOR_MOTION_UNSUPPORTED);
    /* The predecessor call is complete. Retire its cursor before opening the
     * distinct3544 MOT; never replay or mistake the3538 receipt for this bind. */
    memset(&s->substate67_motion, 0, sizeof(s->substate67_motion));
    s->substate67_stage = BIND;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      s->substate67_phase = heat == 5 ? 8 : 4;
      const gh_actor_motion_status st = gh_actor_motion_call_open_parameters_002a8578(
          c, s->runtime.motion, &s->runtime.motion->b, word(e->resource.bytes + 0x3544),
          word(e->resource.bytes + 0x3544 + s->substate67_phase), 0, 3, 0, 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    if ((s->substate67_phase != 4 && s->substate67_phase != 8) ||
        !gh_actor_motion_matches_pending_enemy_call(e, c, s->runtime.motion, 0x3544,
                                                    0x3544 + s->substate67_phase, 0, 3, 0, 1))
      return stop(s, 0x245e64, GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    s->substate67_stage = EFFECT;
  }
  if (s->substate67_stage == EFFECT) {
    if (!completed_registered_motion_call(s, 0, 3, 0) ||
        !bound_attack_pair(s, (const uint16_t[]){0x3544}, 1))
      return stop(s, 0x245e84, GH_ACTOR_MOTION_UNSUPPORTED);
    /* The original heat5 branch and normal branch both create77:A. */
    unsigned heat = heat_category(s);
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_effect_create_call *c = &s->death_effect_create;
    if (c->active && c->request.bank == 0x77 && c->request.index == 8) {
      if (!c->complete || c->identity != c || c->request.actor != &e->object.view)
        return stop(s, 0x245e84, GH_ACTOR_MOTION_UNSUPPORTED);
      /* Published77:8 instances retain their own registry/source receipt. */
      memset(c, 0, sizeof(*c));
    }
    gh_effect_create_bindings b = s->impact_bindings;
    b.model = s->runtime.motion->b.model;
    if (!b.storage.effects || b.work != e->b.work || b.random != &e->b.init->random)
      return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!c->active) {
      const gh_effect_create_request req = {
          .bank = 0x77, .index = 10, .actor = &e->object.view, .mode = 0, .selector = -1};
      if (gh_effect_create_begin(c, &req))
        return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x574, 2);
      put_half(p + 0x570, 0);
      c->configuration_model = b.model;
      c->configuration_nested_scale = (half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u;
      c->configuration_nested_flags = (half(p + 0x434) & 2u) ? 0x80u : 0;
    }
    s->enemy->entry.reaction_move = s;
    const gh_effect_status fx = gh_game_effect_create_00306528(c, &b);
    s->enemy->entry.reaction_move = NULL;
    if (fx || !c->complete)
      return stop(s, c->frontier ? c->frontier : 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
    heat = heat_category(s);
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x245f54, GH_ACTOR_MOTION_CALLEE);
    const uint32_t ticks = (uint32_t)mul(15.0f, factors[heat]);
    if (fesetenv(&env))
      return stop(s, 0x245f54, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x5f0, ticks);
    put(p + 0x600, word(p + 0x104));
    p[0x2f6] = 5;
    s->substate67_stage = TURN;
  }
  uint32_t pc = 0;
  gh_title_player_view *actor = &s->enemy->entry.object.view;
  if (s->substate67_stage == TURN) {
    if (word(p + 0x5f0)) {
      float from[3], to[3], turn, tracking, yaw;
      fenv_t env;
      if (!position(actor, from) || !position(s->player, to) || !set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
      /* Unlike phase1, this cap has no work55C multiplier. */
      const float cap = mul(number(word(p + 0x5a8)), number(0x3e490fdb));
      const gh_player_target_status st = gh_player_target_angle_002da038(
          s->elf, s->elf_bytes, from, to, number(word(p + 0x600)), cap, &turn, &pc);
      const float next_tracking = st ? 0 : add(number(word(p + 0x600)), turn);
      const float next_yaw = st ? 0 : add(number(word(p + 0x104)), turn);
      if (fesetenv(&env) || st)
        return stop(s, pc ? pc : 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_id_angle_reference_001f7d48(next_tracking, &tracking) ||
          gh_id_angle_reference_001f7d48(next_yaw, &yaw))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x5f0, word(p + 0x5f0) - 1);
      put(p + 0x600, bits(tracking));
      put(p + 0x104, bits(yaw));
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!s->enemy->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    const gh_actor_motion_status st = gh_actor_motion_step_00157c18(
        s->runtime.motion, *s->enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    const gh_actor_motion_status st = choose_after_substate_002705d8(s, p);
    if (st)
      return st;
    /* Original245FF0 returns into the common root/Give tail even on end. */
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = GIVE;
  }
  if (s->substate67_stage != GIVE)
    return stop(s, 0x245f70, GH_ACTOR_MOTION_UNSUPPORTED);
  /* Phase4 never stamps new Give parameters:260B30 consumes the real
   * retained hand records. Its existing profile certificates remain in force. */
  if (!p[0x1864]) {
    const gh_actor_motion_status st = gh_enemy_attack_area_00260b30(s);
    if (st)
      return st;
  }
  if (half(p + 0x3ac) & 3u)
    put(p + 0x5fc, 1);
  if (word(p + 0x5fc))
    put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
  s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
