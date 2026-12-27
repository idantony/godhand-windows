/* Original22D938 primary half of the registered293B68 pair. */
static gh_actor_motion_status r603_pair3d_face(gh_enemy202_move *s, uint8_t *p, const float target[3],
                                               float cap)
{
  float own[3], turn, yaw;
  uint32_t pc = 0;
  fenv_t env;
  if (!position(&s->enemy->entry.object.view, own) || !isfinite(cap) || cap < 0 ||
      !set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x2da038, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_player_target_status z = gh_player_target_angle_002da038(s->elf, s->elf_bytes, own, target,
                                                              number(word(p + 0x104)), cap, &turn, &pc);
  yaw = z ? 0 : add(number(word(p + 0x104)), turn);
  if (fesetenv(&env) || z || gh_id_angle_reference_001f7d48(yaw, &yaw))
    return stop(s, pc ? pc : 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x104, bits(yaw));
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status advance_r603_pair3d_0022d938(gh_enemy202_move *s, uint8_t *p)
{
  enum { D_BIND = 210, D_SETUP, D_POSITION, D_STEP, D_AFTER, D_CHOOSE, D_ROT, D_TRANS, D_TIMER, D_GIVE };
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!a || s->runtime.entry != &a->entry || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      a->entry.object.view.bytes != p || !gh_r603_pair3d_resource(&m->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      word(p + 0x6ec) || word(p + 0x6f0) || a->timers.held || a->timers.loose ||
      gh_enemy_timers_room_weapon(&a->timers) ||
      (s->substate67_stage < D_ROT && (half(p + 0x2f4) != 0x3d00 || p[0x2f6] > 9 || p[0x2f7])))
    return stop(s, 0x22d938, GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_enemy_entry *peer = NULL;
  gh_actor_motion_status status = r603_pair3e_peer(s, &peer);
  if (status)
    return status;
  gh_title_player_view *root = &a->entry.object.view;
  const gh_title_player_view *other = &peer->object.view;
  if (!root->alias_f0 || !other->alias_f0)
    return stop(s, 0x22d96c, GH_ACTOR_MOTION_UNSUPPORTED);
  const float rate = number(word(p + 0x5a8));
  if (!isfinite(rate) || rate < 0)
    return stop(s, 0x22d938, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    put(p + 0x16d4, word(p + 0x16d4) | 4u);
    if (gh_collision_solid_set_enabled_001351d8(a->b.solids, root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x1720, 0x43960000u);
    s->substate67_stage = (p[0x2f6] & 1u) ? D_POSITION : D_BIND;
  }
  if (s->substate67_stage == D_BIND) {
    const unsigned phase = p[0x2f6], row = phase == 0   ? 0x215c
                                           : phase == 2 ? 0x2164
                                           : phase == 4 ? 0x218c
                                           : phase == 6 ? 0x2174
                                                        : 0x2184;
    if (!s->substate67_motion.active) {
      if (!phase)
        p[0x1864] = 0;
      if (phase == 4 || phase == 8) {
        float yaw;
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x1f7d48, GH_ACTOR_MOTION_CALLEE);
        const float raw = add(number(word(p + 0x104)), number(phase == 4 ? 0x3f32b8c2 : 0x3f060a92));
        if (fesetenv(&env) || gh_id_angle_reference_001f7d48(raw, &yaw))
          return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
        put(p + 0x104, bits(yaw));
      }
      status = gh_actor_motion_call_open_parameters_002a8578(
          &s->substate67_motion, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + 4),
          phase == 0 ? 0x3f800000u : 0u, phase < 4 ? 3 : 0, 0, 1);
      if (status)
        return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, status);
    }
    status = gh_actor_motion_call_step_002a8578(&s->substate67_motion);
    if (status)
      return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, status);
    s->substate67_stage = D_SETUP;
  }
  if (s->substate67_stage == D_SETUP) {
    const unsigned phase = p[0x2f6];
    if (phase == 2) {
      float target[3];
      memcpy(target, other->alias_f0, 12);
      status = r603_pair3d_face(s, p, target, number(0x40490fdb));
      if (status)
        return status;
    }
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x22da2c, GH_ACTOR_MOTION_CALLEE);
    if (phase == 0) {
      for (unsigned i = 0; i < 3; i++)
        put(p + 0x590 + 4 * i,
            bits(mul(sub(number(word(p + 0x580 + 4 * i)), number(word(root->alias_f0 + 4 * i))),
                     number(0x3d23d70a))));
      put(p + 0x5f0, 0);
    } else if (phase == 2) {
      float yaw;
      if (gh_id_angle_reference_001f7d48(add(number(word(p + 0x104)), number(0x40490fdb)), &yaw)) {
        (void)fesetenv(&env);
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put(other->bytes + 0x104, bits(yaw));
      float sine, cosine;
      if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p + 0x104)), &sine, &cosine,
                                                    GH_STATIC_BINARY32_REFERENCE, &pc)) {
        (void)fesetenv(&env);
        return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      const float lx = number(0xbe8816f0), lz = number(0x406e17c2);
      const float goal[3] = {add(number(word(root->alias_f0)), add(mul(lx, cosine), mul(lz, sine))),
                             number(word(root->alias_f0 + 4)),
                             add(number(word(root->alias_f0 + 8)), sub(mul(lz, cosine), mul(lx, sine)))};
      for (unsigned i = 0; i < 3; i++)
        put(p + 0x580 + 4 * i, bits(goal[i]));
    } else if (phase == 6) {
      const unsigned heat = heat_category(s);
      if (!heat) {
        (void)fesetenv(&env);
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put(p + 0x600, heat == 5 ? 0x42340000 : 0x42700000);
      put(p + 0x604, heat == 5 ? 0x3f000000 : 0x3e99999a);
      put(p + 0x5f0, 1);
    }
    if (fesetenv(&env))
      return stop(s, 0x22da2c, GH_ACTOR_MOTION_CALLEE);
    ++p[0x2f6];
    s->substate67_stage = D_POSITION;
  }
  if (s->substate67_stage == D_POSITION) {
    const unsigned phase = p[0x2f6], row = phase == 1   ? 0x215c
                                           : phase == 3 ? 0x2164
                                           : phase == 5 ? 0x218c
                                           : phase == 7 ? 0x2174
                                                        : 0x2184;
    if (gh_r603_pair3d_row(m) != row)
      return stop(s, 0x22d938, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned flags = half(p + 0x3ac);
    if (phase == 1) {
      put(p + 0x54c, 0x40000000);
      float goal[3];
      memcpy(goal, ((flags & 4u) || !word(p + 0x5f0)) ? p + 0x580 : other->alias_f0, 12);
      status = r603_pair3e_turn(s, p, goal);
      if (status)
        return status;
      if (flags & 4u) {
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x22da94, GH_ACTOR_MOTION_CALLEE);
        for (unsigned i = 0; i < 3; i++)
          put(root->alias_f0 + 4 * i,
              bits(add(number(word(root->alias_f0 + 4 * i)), mul(number(word(p + 0x590 + 4 * i)), rate))));
        if (fesetenv(&env))
          return stop(s, 0x22da94, GH_ACTOR_MOTION_CALLEE);
        put(p + 0x5f0, 1);
      }
    } else if (phase == 3)
      put(p + 0x54c, 0x40000000);
    else if (phase == 5 || phase == 7) {
      const float distance = number(word(p + 0x618));
      if (!isfinite(distance) || distance < 0)
        return stop(s, 0x22de34, GH_ACTOR_MOTION_UNSUPPORTED);
      const int turn = phase == 5 || (distance > 36.0f && word(p + 0x5f0));
      if (phase == 7 && !turn)
        put(p + 0x5f0, 0);
      if (turn) {
        float goal[3];
        if (!s->player || !position(s->player, goal))
          return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x2a7498, GH_ACTOR_MOTION_CALLEE);
        const float cap =
            mul(mul(rate, number(0x3e490fdb)), number(word((const uint8_t *)a->entry.b.work + 0x55c)));
        if (fesetenv(&env))
          return stop(s, 0x2a7498, GH_ACTOR_MOTION_CALLEE);
        status = r603_pair3d_face(s, p, goal, cap);
        if (status)
          return status;
      }
    }
    s->substate67_stage = D_STEP;
  }
  if (s->substate67_stage == D_STEP) {
    int ended = 0;
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    status = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                           GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->substate67_phase = (uint8_t)ended;
    s->substate67_stage = D_AFTER;
  }
  if (s->substate67_stage == D_AFTER) {
    const unsigned phase = p[0x2f6];
    if ((phase == 1 || phase == 3 || phase == 5) && s->substate67_phase)
      ++p[0x2f6];
    if (phase == 7) {
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x22dea8, GH_ACTOR_MOTION_CALLEE);
      const float speed = mul(number(word(p + 0x604)), rate);
      if (fesetenv(&env))
        return stop(s, 0x22dea8, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x338, bits(speed));
    }
    s->substate67_stage = (phase == 9 && s->substate67_phase) ? D_CHOOSE : D_ROT;
  }
  if (s->substate67_stage == D_CHOOSE) {
    status = choose_after_knockdown_00274fe8(s, p);
    if (status)
      return status;
    s->substate67_stage = D_ROT;
  }
  if (s->substate67_stage == D_ROT) {
    if (gh_player_root_rotation_0014f9f0(root, a->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = D_TRANS;
  }
  if (s->substate67_stage == D_TRANS) {
    if (gh_player_root_translation_0014f928(root, a->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = D_TIMER;
  }
  if (s->substate67_stage == D_TIMER) {
    if (half(p + 0x2f4) == 0x3d00 && (p[0x2f6] == 5 || p[0x2f6] == 6 || p[0x2f6] == 7)) {
      if (p[0x2f6] == 7) {
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x22dec0, GH_ACTOR_MOTION_CALLEE);
        const float left = sub(number(word(p + 0x600)), rate);
        if (fesetenv(&env) || !isfinite(left))
          return stop(s, 0x22dec0, GH_ACTOR_MOTION_CALLEE);
        put(p + 0x600, bits(left));
        if (left <= 0)
          p[0x2f6] = 8;
      }
      if (other->bytes[0x2f4])
        p[0x2f6] = 8;
    }
    s->substate67_stage = D_GIVE;
  }
  if (s->substate67_stage == D_GIVE) {
    if (half(p + 0x3ac) & 1u) {
      stamp19_attack_parameters(p, 40, 0, 0x3e);
      status = gh_enemy_attack_area_00260b30(s);
      if (status)
        return status;
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
