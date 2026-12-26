/*238F10: real EM65 hold. PL00 owns its independent borrowed-motion side. */
static gh_actor_motion_status advance_r704_hold5e_00238f10(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 230, BIND, CONFIG, RELEASE, SAMPLE, CHOOSE, ROTATE, TRANSLATE, COUNTER, DAMAGE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || m != &e->motion.motion || s->runtime.timers != &e->timers ||
      !gh_r704_hold_binding(&m->b) || invalid_registered_motion_witness(s) || half(p + 0x2f4) != 0x5e00 ||
      p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] || !s->player || !s->player->bytes || s->player->size < 0x698 ||
      half(s->player->bytes + 0x2fe) != 0x100)
    return stop(s, 0x238f10, GH_ACTOR_MOTION_UNSUPPORTED);
  uint8_t *pl = s->player->bytes;
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    if ((p[0x2f6] & 1u) && !gh_r704_hold_bound(m, p[0x2f6] == 1 ? 0x39dc : 0x39e4))
      return stop(s, 0x238f10, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = (p[0x2f6] & 1u) ? SAMPLE : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned row = s->substate67_phase == 2 ? 0x39e4 : 0x39dc;
    gh_actor_motion_call *c = &s->substate67_motion;
    gh_actor_motion_status x;
    if (!c->active) {
      p[0x1864] = 0;
      x = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(m->b.resource + row),
                                                        word(m->b.resource + row + 4), 0, 0, 0, 1);
      if (x)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    }
    x = gh_actor_motion_call_step_002a8578(c);
    if (x)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    s->substate67_stage = CONFIG;
  }
  if (s->substate67_stage == CONFIG) {
    put_half(p + 0x56e, 15);
    if (s->substate67_phase == 0) {
      const unsigned rank = heat_category(s);
      static const uint16_t counts[6] = {0, 15, 20, 25, 25, 30};
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      put_half(p + 0x568, counts[rank]);
      put_half(p + 0x56a, 0);
      s->substate67_stage = SAMPLE;
    } else {
      put(p + 0x16d4, word(p + 0x16d4) & ~0x20000000u);
      s->substate67_stage = RELEASE;
    }
    if (s->substate67_phase == 0)
      ++p[0x2f6];
  }
  if (s->substate67_stage == RELEASE) {
    unsigned slot = 0;
    gh_effect_status x = gh_game_effect_release_00306200(&s->impact_bindings.storage, a, 1, 2, &pc, &slot);
    if (x)
      return stop(s, pc ? pc : 0x306200, GH_ACTOR_MOTION_UNSUPPORTED);
    put_half(p + 0x568, 1);
    ++p[0x2f6];
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended = 0;
    gh_actor_motion_status x =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (ended && s->substate67_phase < 2)
      enemy_decision(p, 0, 0x6c, 0);
    if (ended && s->substate67_phase >= 2) {
      if ((int16_t)half(p + 0x54a) < 2) {
        e->entry.r704_hold_escape_death.resource = e->entry.resource.source;
        e->entry.r704_hold_escape_death.motion = m->motion.offset;
        e->entry.r704_hold_escape_death.sequence = m->sequence_offset;
        e->entry.r704_hold_escape_death.valid = 1;
        put_half(p + 0x54a, 0);
        put(p + 0x2f4, 2);
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = CHOOSE;
    } else
      s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(a, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->substate67_phase < 2 ? COUNTER : DAMAGE;
  }
  if (s->substate67_stage == COUNTER) {
    if ((int16_t)half(p + 0x56a))
      put_half(p + 0x56a, (uint16_t)(half(p + 0x56a) - 1u));
    else {
      const uint32_t buttons = word((const uint8_t *)e->entry.b.work + 8);
      if (buttons & 0xf0u)
        put_half(p + 0x568, (uint16_t)(half(p + 0x568) - 1u));
      if (buttons & 0xf00000u)
        put_half(p + 0x568, (uint16_t)(half(p + 0x568) - 4u));
    }
    if (half(p + 0x3ac) & 0x10u) {
      if ((int16_t)half(p + 0x568) <= 0) {
        pl[0x2f6] = 2;
        p[0x2f6] = 2;
      }
      put_half(p + 0x56a, 999);
    }
    s->substate67_stage = 5;
  }
  if (s->substate67_stage == DAMAGE) {
    if (half(p + 0x3ac) & 1u) {
      if ((int16_t)half(p + 0x568)) {
        /*2391F8: own28FB88(50,NULL,0,0), then floor only this escape at1. */
        const int hp = (int16_t)half(p + 0x54a);
        put_half(p + 0x54a, (uint16_t)(hp > 50 ? hp - 50 : 1));
        put_half(p + 0x568, 0);
      }
    } else
      put_half(p + 0x568, 1);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
