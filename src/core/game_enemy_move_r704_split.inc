/* Original EM65 state9A,247B18. Child-bearing teardown remains an explicit frontier. */
static gh_actor_motion_status advance_r704_split_00247b18(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  if (!e || !m || !gh_enemy_r704_model(m->b.model) || e != &s->enemy->entry ||
      (half(p + 0x2f4) != 0x9a00 && !(word(p + 0x2f4) == 0x9c00 &&
                                      ((s->substate67_stage >= 5 && s->substate67_stage < 240) ||
                                       s->substate67_stage == 244 || s->substate67_stage == 245) &&
                                      m->blend_frames == 3 && bound_recovery_row(s, 0x3778) &&
                                      gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))) ||
      p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x247b18, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x250, word(p + 0x250) | 0x40000u);
  if (s->substate67_stage >= 5 && s->substate67_stage < 240)
    return advance_state0_tail(s, p);
  if (!s->substate67_stage)
    s->substate67_stage = 240;
  gh_actor_motion_status status;
  uint32_t pc = 0;
  if (s->substate67_stage == 240) {
    if (!(p[0x2f6] & 1)) {
      p[0x1864] = 0;
      const unsigned row = p[0x2f6] ? 0x3778 : 0x38b0;
      gh_actor_motion_call *c = &s->substate67_motion;
      if (!c->active || c->complete) {
        memset(c, 0, sizeof(*c));
        status = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(e->resource.bytes + row),
                                                               word(e->resource.bytes + row + 4), 0,
                                                               p[0x2f6] ? 3 : 0, 0, 1);
        if (status)
          return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
      }
      status = gh_actor_motion_call_step_002a8578(c);
      if (status)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
      if (!p[0x2f6]) {
        if (word(p + 0x744))
          return stop(s, 0x27e7f0, GH_ACTOR_MOTION_UNSUPPORTED);
        put(p + 0x1768, 0x44160000);
        status = hide_named_node(s, 0x42cad0);
        if (status)
          return status;
      }
      p[0x2f6]++;
    }
    s->substate67_stage = 241;
  }
  if (s->substate67_stage == 241) {
    if (p[0x2f6] == 1) {
      put(p + 0x54c, 0x40400000);
      if (!s->r704_split_camera)
        return stop(s, 0x138e38, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_camera_status c = gh_game_devil_camera_bind_parts_00139b68(s->r704_split_camera, e->b.init,
                                                                    m->b.model, 36, 37, &pc);
      if (c)
        return stop(s, pc ? pc : 0x139b68,
                    c == GH_CAMERA_BUSY ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    }
    s->substate67_stage = 242;
  }
  if (s->substate67_stage == 242) {
    int ended = 0;
    status = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                           GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_stage = ended && p[0x2f6] == 1 ? 243 : 244;
    if (ended && p[0x2f6] == 3)
      put(p + 0x2f4, 0x9c00);
  }
  if (s->substate67_stage == 243) {
    gh_camera_status c =
        gh_game_devil_camera_restore_00124f60(s->r704_split_camera, s->r704_split_follow, e->b.init, &pc);
    if (c)
      return stop(s, pc ? pc : 0x124f60,
                  c == GH_CAMERA_BUSY ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 246;
  }
  if (s->substate67_stage == 246) {
    if (word(p + 0x744))
      return stop(s, 0x312708, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_effect_create_call *c = &s->death_effect_create;
    const gh_effect_create_request request = {0xbd, 0x19, &e->object.view, 1, -1};
    gh_effect_create_bindings bindings = s->impact_bindings;
    bindings.model = m->b.model;
    if (e->reaction_move && e->reaction_move != s)
      return stop(s, 0x306528, GH_ACTOR_MOTION_BUSY);
    e->reaction_move = s;
    gh_effect_status effect = GH_EFFECT_OK;
    if (!c->active || c->complete)
      effect = gh_effect_create_r704_attack(c, &request, m->b.model);
    if (!effect)
      effect = gh_game_effect_create_00306528(c, &bindings);
    e->reaction_move = NULL;
    if (effect || !c->complete)
      return stop(s, c->frontier ? c->frontier : 0x306528,
                  effect == GH_EFFECT_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE);
    put(p + 0x16d4, word(p + 0x16d4) | 0x20000000u);
    p[0x2f6] = 2;
    p[0x186c] = 2;
    s->substate67_stage = 244;
  }
  if (s->substate67_stage == 244) {
    if (gh_player_root_rotation_0014f9f0(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 245;
  }
  if (s->substate67_stage == 245) {
    if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
