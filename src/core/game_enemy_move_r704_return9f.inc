/*248D00 original9E. The entrance byte stream is31CEF8; the
 * ended16<distance²<144 branch separately takes one31CFE0 MT draw. */
static int r704_retreat9e_clip(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry && p &&
         p == s->enemy->entry.object.view.bytes && s->runtime.motion == &s->enemy->motion.motion &&
         s->pending_ai_pc == 0x248d00 && gh_enemy_r704_model(s->runtime.motion->b.model) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
         registered_motion_invocation(s, 0, 10, 0, 1, 1) &&
         (bound_recovery_row(s, 0x38c8) || bound_recovery_row(s, 0x38e0));
}
static int r704_retreat9e_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r704_retreat9e_clip(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (s->substate67_stage == 204)
    return word(p + 0x2f4) == (0x19e00u | ((uint32_t)p[0x2f7] << 24)) && p[0x2f7] <= 1 &&
           card_attack_ended(m, p, bound_recovery_row(s, 0x38c8) ? 61 : 39, 0x10);
  if (s->substate67_stage != 209 || heat_category(s) < 3 || !completed_interval_sample(m, p, 0x10))
    return 0;
  const uint16_t state = half(p + 0x2f4);
  return (state == 0x9e00 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
         (!p[0x2f6] && !p[0x2f7] &&
          (state == 0 || state == 0x800 || state == 0x6c00 || state == 0x1300 || state == 0x8900));
}
static int r704_retreat9e_return_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return r704_retreat9e_clip(s, p) && s->substate67_stage == 205 && half(p + 0x2f4) == 0x9e00 &&
         p[0x2f6] == 1 && p[0x2f7] <= 1 &&
         card_attack_ended(s->runtime.motion, p, bound_recovery_row(s, 0x38c8) ? 61 : 39, 0x10);
}
static gh_actor_motion_status advance_r704_retreat9e_00248d00(gh_enemy202_move *s, uint8_t *p)
{
  enum { RAY = 200, BIND, TURN, SAMPLE, DECIDE, CHOOSE, ROTATE, TRANSLATE, MARK, FOLLOW };
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!s->enemy || e != &s->enemy->entry || m != &s->enemy->motion.motion || !s->player ||
      !gh_enemy_r704_model(m->b.model) || p[0x17c3] || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x248d00, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage >= 5 && s->substate67_stage < 200)
    return advance_state0_tail(s, p);
  put(p + 0x250, word(p + 0x250) | 0x40000u);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x9e00 || p[0x2f6] > 1 || p[0x2f7] > 1 ||
        (p[0x2f6] && (!r704_retreat9e_clip(s, p) || !bound_recovery_row(s, p[0x2f7] ? 0x38e0 : 0x38c8))))
      return stop(s, 0x248d00, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = 0;
    s->substate67_stage = p[0x2f6] ? TURN : RAY;
  }
  gh_actor_motion_status rc;
  if (s->substate67_stage == RAY) {
    float origin[3], sine, cosine;
    if (!position(&e->object.view, origin) || !s->enemy->b.actors)
      return stop(s, 0x131e10, GH_ACTOR_MOTION_BOUNDS);
    if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p + 0x104)), &sine, &cosine,
                                                  GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    const float matrix[16] = {cosine, 0, -sine,  0, 0,         1,         0,         0,
                              sine,   0, cosine, 0, origin[0], origin[1], origin[2], 1};
    gh_scene_ray_request ray = {.mask = 7, .segmented = 1};
    int hit = 0;
    if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){0, .5f, 0}, ray.from) ||
        gh_scene_at_apply_world_001508d8(matrix, (const float[3]){0, .5f, -8}, ray.to))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
      return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_frame_random *frame = s->grab_frame_random ? s->grab_frame_random : m->b.sequence_random;
    uint8_t draw;
    if (!frame ||
        (s->grab_frame_random && m->b.sequence_random && s->grab_frame_random != m->b.sequence_random) ||
        gh_frame_random_byte_0031cef8(frame, &draw))
      return stop(s, 0x31cef8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (hit == 1 || !(draw & 3u))
      p[0x2f7] = 1;
    s->substate67_stage = BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned row = p[0x2f7] ? 0x38e0 : 0x38c8;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      rc = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(e->resource.bytes + row),
                                                         word(e->resource.bytes + row + 4), 0, 10, 0, 1);
      if (rc)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    }
    rc = gh_actor_motion_call_step_002a8578(c);
    if (rc)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    p[0x2f6] = 1;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    if (!r704_retreat9e_clip(s, p))
      return stop(s, 0x248d00, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    float from[3], to[3];
    if (!position(&e->object.view, from) || !position(s->player, to))
      return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
    rc = turn_pi16_002a7498(s, p, from, to);
    if (rc)
      return rc;
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    rc = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                       GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    s->substate67_stage = ended ? DECIDE : ROTATE;
  }
  if (s->substate67_stage == DECIDE) {
    const float distance = number(word(p + 0x618));
    if (!isfinite(distance))
      return stop(s, 0x248eac, GH_ACTOR_MOTION_BOUNDS);
    if (distance > 16 && distance < 144) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&e->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      enemy_decision(p, 0, (draw & 1u) ? 0x17 : 0x31, 0);
      s->substate67_phase = 0x80;
      s->substate67_stage = ROTATE;
    } else {
      int chosen = 0;
      rc = attack_choice_00262aa8(s, p, &chosen);
      if (rc)
        return rc;
      if (chosen) {
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = CHOOSE;
    }
  }
  if (s->substate67_stage == CHOOSE) {
    rc = choose_after_substate_002705d8(s, p);
    if (rc)
      return rc;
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
    if (s->substate67_phase & 0x80) {
      s->substate67_stage = 5;
      return advance_state0_tail(s, p);
    }
    s->substate67_stage = MARK;
  }
  if (s->substate67_stage == MARK) {
    if (half(p + 0x3ac) & 1u) {
      p[0x617] = 1;
      put(p + 0x54c, 0x40400000u);
    }
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    if (half(p + 0x3ac) & 0x10u) {
      const unsigned heat = heat_category(s);
      if (!heat || heat > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      if (heat >= 3) {
        int chosen = 0;
        rc = attack_choice_00262aa8(s, p, &chosen);
        if (rc)
          return rc;
      }
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}

/*22A258 state31: one original3914 C1, two independently latched
 * hand launches at every authored bit1 window, then native2705D8. */
static int r704_throw31_clip(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.motion->b.model &&
         s->runtime.motion->b.model->root.bytes == p && p &&
         gh_enemy_r704_model(s->runtime.motion->b.model) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         bound_recovery_row(s, 0x3914);
}
static int r704_throw31_return_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return r704_throw31_clip(s, p) && s->pending_ai_pc == 0x22a258 && s->substate67_stage == 213 &&
         word(p + 0x2f4) == 0x13100u && card_attack_ended(s->runtime.motion, p, 86, 0);
}
int gh_enemy_r704_throw31_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!q || !s || s->pending_ai_pc != 0x22a258 || !r704_throw31_clip(s, m->root.bytes) ||
      word(m->root.bytes + 0x2f4) != 0x13100u || !(half(m->root.bytes + 0x3ac) & 1u))
    return 0;
  const unsigned i = s->substate67_stage == 216 ? 0 : s->substate67_stage == 217 ? 1 : 2;
  if (i > 1)
    return 0;
  const gh_om_r202_dagger_call *c = &s->dagger[i];
  return c->stage == 3 && !c->complete && c->source == e && c->source_handle == e->handle &&
         c->part == (i ? 18u : 14u) && q == &c->sound && q->model == m && q->actor == &e->object.view &&
         q->bank == 1 && q->program == 0x1e && !q->part && !q->other_actor && !q->argument7 &&
         !q->argument8 && !q->sequence_owner;
}
static gh_actor_motion_status advance_r704_throw31_0022a258(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 210, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, SHOT0, SHOT1 };
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!s->enemy || e != &s->enemy->entry || m != &s->enemy->motion.motion ||
      !gh_enemy_r704_model(m->b.model) || !s->player || p[0x17c3] || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x22a258, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage >= 5 && s->substate67_stage < 210)
    return advance_state0_tail(s, p);
  p[0x186a] = 2;
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x3100 || p[0x2f6] > 1 || p[0x2f7] || (p[0x2f6] && !r704_throw31_clip(s, p)))
      return stop(s, 0x22a258, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = p[0x2f6] ? TURN : BIND;
  }
  gh_actor_motion_status rc;
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      rc = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(e->resource.bytes + 0x3914),
                                                         word(e->resource.bytes + 0x3918), 0, 3, 0, 1);
      if (rc)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    }
    rc = gh_actor_motion_call_step_002a8578(c);
    if (rc)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, rc);
    put(p + 0x5f0, 1);
    put(p + 0x5f4, 1);
    p[0x2f6] = 1;
    s->substate67_stage = TURN;
  }
  if (s->substate67_stage == TURN) {
    if (!r704_throw31_clip(s, p))
      return stop(s, 0x22a258, GH_ACTOR_MOTION_UNSUPPORTED);
    float from[3], to[3];
    if (!position(&e->object.view, from) || !position(s->player, to))
      return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
    rc = turn_limited_002a7498(s, p, from, to, 0x3dc90fdbu);
    if (rc)
      return rc;
    put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    rc = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                       GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (rc)
      return stop(s, pc ? pc : 0x157c18, rc);
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    rc = choose_after_substate_002705d8(s, p);
    if (rc)
      return rc;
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
    s->substate67_stage = SHOT0;
  }
  for (unsigned i = 0; i < 2; i++)
    if (s->substate67_stage == (i ? SHOT1 : SHOT0)) {
      const unsigned latch = i ? 0x5f4 : 0x5f0;
      gh_om_r202_dagger_call *shot = &s->dagger[i];
      if (!(half(p + 0x3ac) & 1u))
        put(p + latch, 1);
      else if (word(p + latch) || (shot->stage && !shot->complete)) {
        if (word(p + latch)) {
          put(p + latch, 0);
          memset(shot, 0, sizeof(*shot));
        }
        if (!s->projectile_factory)
          return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
        if (e->reaction_move)
          return stop(s, 0x26b240, GH_ACTOR_MOTION_BUSY);
        e->reaction_move = s;
        rc = gh_om_r202_escort_dagger_0026aa30(shot, s->projectile_factory, e, s->player, i ? 18 : 14,
                                               m->b.sound, m->b.sound_context, &pc);
        e->reaction_move = NULL;
        if (rc)
          return stop(s, pc ? pc : 0x26aa30, rc);
      }
      s->substate67_stage = i ? 5 : SHOT1;
    }
  return advance_state0_tail(s, p);
}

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
