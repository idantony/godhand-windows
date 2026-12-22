/* Original248058 state9C. All580 vectors and F0 writes use the actual native aliases. */
static gh_actor_motion_status advance_r704_float_00248058(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || !e || !m || !gh_enemy_r704_model(m->b.model) || e != &s->enemy->entry ||
      (half(p + 0x2f4) != 0x9c00 &&
       !(s->substate67_stage >= 5 && s->substate67_stage < 230 && bound_recovery_row(s, 0x38b8) &&
         registered_motion_invocation(s, 0, 10, 0, 1, 0))) ||
      p[0x2f6] > 5 || p[0x2f7] > 1 || p[0x17c3] || word(p + 0x744) || !s->runtime.bindings->canonical_rate)
    return stop(s, 0x248058, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage >= 5 && s->substate67_stage < 230)
    return advance_state0_tail(s, p);
  put(p + 0x250, word(p + 0x250) | 0x40000u);
  float actor[3], player[3];
  if (!position(&e->object.view, actor) || !position(s->player, player))
    return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
  const float speed = number(word(p + 0x5a8));
  if (!isfinite(speed) || speed <= 0 || !isfinite(number(word(p + 0x600))))
    return stop(s, 0x248058, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage)
    s->substate67_stage = 230;
  gh_actor_motion_status status;
  uint32_t pc = 0;
  if (s->substate67_stage == 230) {
    if (!p[0x2f6]) {
      p[0x1864] = 0;
      if (!p[0x2f7]) {
        gh_actor_motion_call *c = &s->substate67_motion;
        if (!c->active || c->complete) {
          memset(c, 0, sizeof(*c));
          status = gh_actor_motion_call_open_parameters_002a8578(
              c, m, &m->b, word(e->resource.bytes + 0x38b8), word(e->resource.bytes + 0x38bc), 0, 10, 0, 0);
          if (status)
            return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
        }
        status = gh_actor_motion_call_step_002a8578(c);
        if (status)
          return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
        p[0x2f7] = 1;
      }
      put(p + 0x600, 0x42700000);
      p[0x2f6] = 1;
    }
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = 231;
  }
  if (s->substate67_stage == 231) {
    if (p[0x2f6] == 2) {
      float radius, yaw = number(word(p + 0x104));
      unsigned side = 0;
      int wrap = 0;
      fenv_t fp;
      if (!isfinite(yaw) || !isfinite(number(word(p + 0x618))) || !set_round(&fp, FE_TOWARDZERO))
        return stop(s, 0x248228, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_game_mt random = e->b.init->random;
      uint32_t draw;
      if (number(word(p + 0x618)) < 36) {
        if (gh_game_mt_next_0030f348(&random, &draw)) {
          (void)fesetenv(&fp);
          return stop(s, 0x31d020, GH_ACTOR_MOTION_UNSUPPORTED);
        }
        yaw = add(add(yaw, number(0x40490fdb)),
                  mul(number(gh_frame_jitter_bits_0031d020_word(draw)), number(0x3f060a92)));
        radius = 1;
        side = 1;
        wrap = 1;
      } else {
        float distance = sqrtf(distance_xz(actor, player));
        distance = sub(distance, 3);
        if (distance > 5) {
          distance = 5;
          if (gh_game_mt_next_0030f348(&random, &draw)) {
            (void)fesetenv(&fp);
            return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
          }
          if (draw & 1u) {
            if (gh_game_mt_next_0030f348(&random, &draw)) {
              (void)fesetenv(&fp);
              return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
            }
            distance = 2.5f;
            yaw = (draw & 1u) ? add(yaw, number(0x3f860a92)) : sub(yaw, number(0x3f860a92));
            wrap = 1;
          }
        }
        radius = mul(distance, number(0x3e4ccccd));
      }
      if (fesetenv(&fp) || !isfinite(radius) || !isfinite(yaw))
        return stop(s, 0x2483a4, GH_ACTOR_MOTION_UNSUPPORTED);
      if (wrap && gh_id_angle_reference_001f7d48(yaw, &yaw))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      /* Preserve the original draw once across a suspended SDK rotation. */
      e->b.init->random = random;
      s->path_target[0] = yaw;
      s->path_target[1] = radius;
      s->path_target[2] = (float)side;
      s->substate67_stage = 232;
    } else if (p[0x2f6] == 4) {
      float v[4];
      memcpy(v, p + 0x580, 16);
      for (unsigned i = 0; i < 4; i++)
        if (!isfinite(v[i]))
          return stop(s, 0x101e28, GH_ACTOR_MOTION_UNSUPPORTED);
      fenv_t fp;
      if (!set_round(&fp, FE_TOWARDZERO))
        return stop(s, 0x101e28, GH_ACTOR_MOTION_CALLEE);
      const float length = sqrtf(add(add(mul(v[0], v[0]), mul(v[1], v[1])), mul(v[2], v[2])));
      if (length > 0) {
        volatile float reciprocal = 1.0f / length;
        for (unsigned i = 0; i < 4; i++)
          v[i] = mul(v[i], reciprocal);
      }
      for (unsigned i = 0; i < 4; i++)
        v[i] = mul(v[i], .5f);
      if (fesetenv(&fp))
        return stop(s, 0x248578, GH_ACTOR_MOTION_CALLEE);
      const unsigned heat = heat_category(s);
      if (!heat)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(p + 0x580, v, 16);
      put(p + 0x600, bits(number(word(p + 0x618)) < 12.25f ? (heat == 1   ? 30.0f
                                                              : heat == 2 ? 20.0f
                                                                          : 10.0f)
                                                           : 10.0f));
      p[0x2f6] = 5;
      s->substate67_phase = 5;
      s->substate67_stage = 233;
    } else
      s->substate67_stage = p[0x2f6] == 1 ? 234 : 233;
  }
  if (s->substate67_stage == 232) {
    float sine, cosine;
    if (gh_sdk_rotation_sincos_reference_0030a5d0(s->path_target[0], &sine, &cosine,
                                                  GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t fp;
    if (!set_round(&fp, FE_TOWARDZERO))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_CALLEE);
    const float v[4] = {mul(sine, s->path_target[1]), 0, mul(cosine, s->path_target[1]), 0};
    if (fesetenv(&fp))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_CALLEE);
    memcpy(p + 0x580, v, 16);
    p[0x2f7] = (uint8_t)s->path_target[2];
    put(p + 0x600, 0x40a00000);
    p[0x2f6] = 3;
    s->substate67_phase = 3;
    s->substate67_stage = 233;
  }
  if (s->substate67_stage == 233) {
    float v[4], next[3];
    memcpy(v, p + 0x580, 16);
    for (unsigned i = 0; i < 4; i++)
      if (!isfinite(v[i]))
        return stop(s, 0x248410, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t fp;
    if (!set_round(&fp, FE_TOWARDZERO))
      return stop(s, 0x248410, GH_ACTOR_MOTION_CALLEE);
    for (unsigned i = 0; i < 3; i++)
      next[i] = add(actor[i], mul(v[i], speed));
    if (s->substate67_phase == 5) {
      const float damping = sub(1, mul(speed, number(0x3e19999a)));
      for (unsigned i = 0; i < 4; i++)
        v[i] = mul(v[i], damping);
    }
    const float timer = sub(number(word(p + 0x600)), speed);
    if (fesetenv(&fp))
      return stop(s, 0x248410, GH_ACTOR_MOTION_CALLEE);
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(next[i]))
        return stop(s, 0x248410, GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(e->object.view.alias_f0, next, 12);
    if (s->substate67_phase == 5)
      memcpy(p + 0x580, v, 16);
    else {
      put(p + 0x600, bits(timer));
      if (timer <= 0)
        p[0x2f6] = 4;
    }
    s->substate67_stage = 234;
  }
  if (s->substate67_stage == 234) {
    fenv_t fp;
    if (!set_round(&fp, FE_TOWARDZERO))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_CALLEE);
    const float limit = mul(speed, number(s->substate67_phase == 1 ? 0x3dc90fdb : 0x3ec90fdb));
    if (fesetenv(&fp))
      return stop(s, 0x2a7498, GH_ACTOR_MOTION_CALLEE);
    status = turn_toward_point_002a7498(s, p, player, limit);
    if (status)
      return status;
    s->substate67_stage = 235;
  }
  if (s->substate67_stage == 235) {
    int ended;
    status = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                           GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_stage = 236;
  }
  if (s->substate67_stage == 236) {
    if (gh_player_root_rotation_0014f9f0(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 237;
  }
  if (s->substate67_stage == 237) {
    if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 238;
  }
  if (s->substate67_stage == 238) {
    if (s->substate67_phase == 1 || s->substate67_phase == 5) {
      fenv_t fp;
      if (!set_round(&fp, FE_TOWARDZERO))
        return stop(s, 0x2486e4, GH_ACTOR_MOTION_CALLEE);
      const float timer = sub(number(word(p + 0x600)), speed);
      if (fesetenv(&fp))
        return stop(s, 0x2486e4, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x600, bits(timer));
      if (s->substate67_phase == 1 && timer <= 0) {
        if (number(word(p + 0x618)) > 16 && number(word(p + 0x1768)) <= 0)
          enemy_decision(p, 0, 0x9f, 0);
        else
          p[0x2f6]++;
        s->substate67_stage = 5;
      } else if (s->substate67_phase == 1 || timer <= 0)
        s->substate67_stage = 239;
      else
        s->substate67_stage = 5;
    } else
      s->substate67_stage = 5;
  }
  if (s->substate67_stage == 239) {
    int chosen = 0;
    status = attack_choice_00262aa8(s, p, &chosen);
    if (status)
      return status;
    if (!chosen) {
      if (s->substate67_phase == 5)
        p[0x2f6] = 0;
      else if (number(word(p + 0x760)) > number(0x3fc90fdb)) {
        put(p + 0x16d4, word(p + 0x16d4) | 1u);
        enemy_decision(p, 0, 8, 0);
      }
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
