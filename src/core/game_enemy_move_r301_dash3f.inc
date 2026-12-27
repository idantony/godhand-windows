/* Original22E6A0: native EM70 independently dashes toward its saved580
 *target; unlike22D938, no partner transaction or start-frame1 is involved. */
static gh_actor_motion_status advance_r301_dash3f_0022e6a0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 240, SETUP, MOVE, SAMPLE, AFTER, ROTATE, TRANSLATE };
  if (s->substate67_stage && s->substate67_stage < BIND)
    return advance_state0_tail(s, p);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!a || s->runtime.entry != &a->entry || m != &a->motion.motion || s->runtime.timers != &a->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r301_em70_dash3f_resource(&m->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || a->timers.held || a->timers.loose ||
      gh_enemy_timers_room_weapon(&a->timers) ||
      (s->substate67_stage < ROTATE && (half(p + 0x2f4) != 0x3f00 || p[0x2f6] > 1 || p[0x2f7])))
    return stop(s, 0x22e6a0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (gh_collision_solid_set_enabled_001351d8(s->runtime.bindings->solids, &a->entry.object.view, 0, &pc))
    return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x1724, 0x43960000);
  put(p + 0x16d4, word(p + 0x16d4) | 4u);
  if (!s->substate67_stage) {
    /* The selector can interrupt either the ordinary C1 or the 23B968
   * recovery. The latter was issued with t1=0 and a dependency-specific
   * SEQ. Validate the outgoing call before replacing it with 215C. */
    const unsigned row = gh_r301_em70_after_shot_row(&m->b);
    const int recovery = !p[0x2f6] && row && registered_motion_invocation(s, 0, 10, 0, 1, 0) &&
                         m->motion.offset == word(m->b.resource + row) &&
                         (m->sequence_offset == word(m->b.resource + row + 4) ||
                          m->sequence_offset == word(m->b.resource + row + 8));
    const int ordinary = completed_registered_motion_call(s, 0, p[0x2f6] ? 3 : 10, 0) &&
                         (p[0x2f6] ? gh_r301_em70_dash3f_row(m) != 0
                                   : ((bound_recovery_row(s, 0xcf8) && m->motion.frames == 41) ||
                                      (bound_recovery_row(s, 0xd18) && m->motion.frames == 29) ||
                                      (bound_recovery_row(s, 0xd20) && m->motion.frames == 27) ||
                                      (bound_recovery_row(s, 0xdb0) && m->motion.frames == 85)));
    /*22B790's real51-frame21F4 attack can select3F through2705D8.
     *22B868 issues start0/blend5/2mirror/release1, independently of
     *the ten-blend home/idle calls and after-shot6B rows above.*/
    const int attack37 = !p[0x2f6] && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
                         m->bound && m->complete && m->sequence_valid && m->motion.frames == 51 &&
                         m->motion.offset == word(m->b.resource + 0x21f4) &&
                         (m->sequence_offset == word(m->b.resource + 0x21f8) ||
                          m->sequence_offset == word(m->b.resource + 0x21fc));
    if (!recovery && !ordinary && !attack37)
      return stop(s, 0x22e6a0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = p[0x2f6] ? MOVE : BIND;
  }
  if (s->substate67_stage == BIND) {
    if (!s->substate67_motion.active) {
      p[0x1864] = 0;
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          &s->substate67_motion, m, &m->b, word(m->b.resource + 0x215c), word(m->b.resource + 0x2160), 0, 3,
          0, 1);
      if (z)
        return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(&s->substate67_motion);
    if (z)
      return stop(s, s->substate67_motion.frontier ? s->substate67_motion.frontier : 0x2a8578, z);
    s->substate67_stage = SETUP;
  }
  if (s->substate67_stage == SETUP) {
    float own[3];
    fenv_t env;
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(number(word(p + 0x580 + 4 * i))))
        return stop(s, 0x22e72c, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!position(&a->entry.object.view, own) || !set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x22e72c, GH_ACTOR_MOTION_UNSUPPORTED);
    for (unsigned i = 0; i < 3; i++)
      put(p + 0x590 + 4 * i, bits(mul(sub(number(word(p + 0x580 + 4 * i)), own[i]), number(0x3d23d70a))));
    if (fesetenv(&env))
      return stop(s, 0x22e778, GH_ACTOR_MOTION_CALLEE);
    put(p + 0x5f0, 0);
    ++p[0x2f6];
    s->substate67_stage = MOVE;
  }
  if (s->substate67_stage == MOVE) {
    if (!gh_r301_em70_dash3f_row(m))
      return stop(s, 0x22e7a4, GH_ACTOR_MOTION_UNSUPPORTED);
    const float rate = number(word(p + 0x5a8));
    float goal[3];
    memcpy(goal, p + 0x580, 12);
    if (!isfinite(rate))
      return stop(s, 0x22e7a4, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x54c, 0x40000000);
    const int moving = (half(p + 0x3ac) & 4u) != 0;
    if (!moving && word(p + 0x5f0)) {
      float own[3], player[3], angle, sn, cs;
      fenv_t env;
      if (!s->player || !position(s->player, player) || !position(&a->entry.object.view, own) ||
          !set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
      const float dx = sub(player[0], own[0]), dz = sub(player[2], own[2]);
      if (fesetenv(&env) ||
          gh_game_angle_001f8180(dx, dz, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc) ||
          gh_sdk_rotation_sincos_reference_0030a5d0(angle, &sn, &cs, GH_STATIC_BINARY32_REFERENCE, &pc) ||
          !set_round(&env, FE_TOWARDZERO))
        return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
      const unsigned dep = word(p + 0x564);
      const float lx = dep == 0x270   ? 4.0f
                       : dep == 0x271 ? -4.0f
                       : dep == 0x272 ? 2.0f
                       : dep == 0x273 ? -2.0f
                                      : 0.0f;
      goal[0] = add(player[0], mul(lx, cs));
      goal[1] = player[1];
      goal[2] = sub(player[2], mul(lx, sn));
      if (fesetenv(&env))
        return stop(s, 0x22e91c, GH_ACTOR_MOTION_CALLEE);
    }
    gh_actor_motion_status z = turn_toward_point_002a7498(s, p, goal, number(0x3f060a92));
    if (z)
      return z;
    if (moving) {
      for (unsigned i = 0; i < 3; i++)
        if (!isfinite(number(word(p + 0x590 + 4 * i))))
          return stop(s, 0x22e7dc, GH_ACTOR_MOTION_UNSUPPORTED);
      fenv_t env;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x22e7dc, GH_ACTOR_MOTION_CALLEE);
      for (unsigned i = 0; i < 3; i++)
        put(a->entry.object.view.alias_f0 + 4 * i,
            bits(add(number(word(a->entry.object.view.alias_f0 + 4 * i)),
                     mul(number(word(p + 0x590 + 4 * i)), rate))));
      if (fesetenv(&env))
        return stop(s, 0x22e810, GH_ACTOR_MOTION_CALLEE);
      put(p + 0x5f0, 1);
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status z = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->substate67_phase = (uint8_t)ended;
    s->substate67_stage = AFTER;
  }
  if (s->substate67_stage == AFTER) {
    if (s->substate67_phase)
      enemy_decision(p, 0, 0x38, 1);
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
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
