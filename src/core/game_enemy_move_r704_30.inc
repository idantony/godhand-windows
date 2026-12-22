/* Original EM65 selector30,4387F0 phase table. Own-resource C1 only. */
static gh_actor_motion_status advance_r704_30_00229d08(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || !m || !gh_enemy_r704_model(m->b.model) || e != &s->enemy->entry ||
      (half(p + 0x2f4) != 0x3000 &&
       !(((s->substate67_stage >= 234 && s->substate67_stage <= 236) ||
          (s->substate67_stage >= 5 && s->substate67_stage < 230)) &&
         (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800) && registered_motion_invocation(s, 0, 3, 0, 1, 1) &&
         (bound_recovery_row(s, 0x37c8) || bound_recovery_row(s, 0x3760)))) ||
      p[0x2f6] > 11 || p[0x2f7] || p[0x17c3] || word(p + 0x6ec) || s->enemy->timers.held ||
      !s->runtime.bindings->canonical_rate)
    return stop(s, 0x229d08, GH_ACTOR_MOTION_UNSUPPORTED);
  if (word(p + 0x744))
    return stop(s, 0x27ea50, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->substate67_stage >= 5 && s->substate67_stage < 230)
    return advance_state0_tail(s, p);
  p[0x186a] = 2;
  if (!s->substate67_stage)
    s->substate67_stage = 230;
  uint32_t pc = 0;
  gh_actor_motion_status status;
  const unsigned phase = p[0x2f6];
  if (s->substate67_stage == 230) {
    if (!(phase & 1u)) {
      const unsigned heat = heat_category(s);
      if (!heat)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      const unsigned row = phase == 0   ? 0x3758
                           : phase == 2 ? 0x37ac
                           : phase == 4 ? 0x37b8
                           : phase == 6 ? 0x37c0
                           : phase == 8 ? 0x37c8
                                        : 0x3760;
      const unsigned seq = row == 0x37ac ? (heat == 5 ? 0x37b0 : 0x37b4) : row + 4;
      gh_actor_motion_call *c = &s->substate67_motion;
      if (!c->active || c->complete) {
        memset(c, 0, sizeof(*c));
        status = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(e->resource.bytes + row),
                                                               word(e->resource.bytes + seq), 0, 3, 0, 1);
        if (status)
          return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
      }
      status = gh_actor_motion_call_step_002a8578(c);
      if (status)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, status);
      p[0x2f6]++;
      if (!phase) {
        put(p + 0x5f0, 1);
        put_half(p + 0x568, 0);
      }
      if (phase == 2) {
        for (unsigned off = 0x1870; off <= 0x1884; off += 0x14) {
          put(p + off, 0x38);
          put(p + off + 4, 40);
          put(p + off + 8, 0x3e);
          put(p + off + 12, 0);
          put_half(p + off + 16, 240);
        }
        put_half(p + 0x568, 1);
        put_half(p + 0x56a, 4);
        put(p + 0x5d0, 0x47c34ff3);
        put(p + 0x5d4, 0x47c34ff3);
        put(p + 0x5d8, 0x47c34ff3);
        put(p + 0x5f4, 0);
        put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
      }
      if (phase == 4) {
        static const uint32_t timers[] = {0x43340000, 0x43160000, 0x42f00000, 0x42f00000, 0x42b40000};
        put(p + 0x16e4, timers[heat - 1]);
      }
    }
    s->substate67_stage = 231;
  }
  if (s->substate67_stage == 231) {
    if (p[0x2f6] == 1 || (p[0x2f6] == 3 && number(word(p + 0x618)) > 25 && half(p + 0x568))) {
      float target[3];
      if (!position(s->player, target))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
      status = turn_toward_point_002a7498(s, p, target, number(0x3dc90fdb));
      if (status)
        return status;
    } else if (p[0x2f6] == 3)
      put_half(p + 0x568, 0);
    s->substate67_stage = 232;
  }
  if (s->substate67_stage == 232) {
    int ended = 0;
    status = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                           GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    if (ended) {
      if (p[0x2f6] == 3) {
        const uint16_t loops = (uint16_t)(half(p + 0x56a) - 1);
        put_half(p + 0x56a, loops);
        if ((int16_t)loops <= 0)
          p[0x2f6] = 10;
      } else if (p[0x2f6] == 9 || p[0x2f6] == 11)
        s->substate67_stage = 233;
      else
        p[0x2f6]++;
    }
    if (s->substate67_stage == 232)
      s->substate67_stage = 234;
  }
  if (s->substate67_stage == 233) {
    status = choose_after_substate_002705d8(s, p);
    if (status)
      return status;
    s->substate67_stage = 234;
  }
  if (s->substate67_stage == 234) {
    if (gh_player_root_rotation_0014f9f0(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 235;
  }
  if (s->substate67_stage == 235) {
    if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 236;
  }
  if (s->substate67_stage == 236) {
    if (phase == 3 || phase == 2) {
      status = gh_enemy_attack_area_00260b30(s);
      if (status)
        return status;
      int wall = 0;
      status = enemy_wall_00275888(s, p, 5, &wall);
      if (status)
        return status;
      if (wall)
        p[0x2f6] = 4;
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
