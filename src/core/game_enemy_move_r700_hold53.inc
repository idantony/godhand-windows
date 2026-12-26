/*Original3BF1C8[53] ->237078. Actual EM76 hold240C/escape2420.*/
static int r700_hold53_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x237078 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      (!gh_late_take_profile(s->runtime.motion->b.model) ||
       gh_late_take_profile(s->runtime.motion->b.model)->dependency != 0x276) ||
      invalid_registered_motion_witness(s) || s->runtime.timers != &s->enemy->timers)
    return 0;
  return !p[0x17c3] && !p[0x2f7] && !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle;
}
static gh_actor_motion_status advance_r700_hold53_00237078(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 220, FOLLOW, STEP, ROTATE, TRANSLATE, FINISH };
  if (!r700_hold53_owner(s, p) || !s->player || !s->player->bytes || s->player->size < 0x698)
    return stop(s, 0x237078, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  gh_title_player_view *a = &e->entry.object.view;
  uint8_t *pl = s->player->bytes;
  uint32_t pc = 0;
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != 0x5300 || p[0x2f6] > 3 ||
        (p[0x2f6] && (!completed_registered_motion_call(s, 0, 0, 0) ||
                      !(bound_recovery_row(s, 0x240c) || bound_recovery_row(s, 0x2420)))))
      return stop(s, 0x237078, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x54c, 0x40400000u);
    if (p[0x2f6] == 2)
      s->substate67_motion = (gh_actor_motion_call){0};
    s->substate67_stage = (p[0x2f6] == 0 || p[0x2f6] == 2) ? BIND : FOLLOW;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      const uint8_t *r = e->entry.resource.bytes;
      p[0x1864] = 0;
      gh_actor_motion_status st =
          gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(r + (p[0x2f6] ? 0x2420 : 0x240c)),
                                                        word(r + (p[0x2f6] ? 0x2424 : 0x2410)), 0, 0, 0, 1);
      if (st)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    }
    gh_actor_motion_status st = gh_actor_motion_call_step_002a8578(c);
    if (st)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, st);
    /*43A2C0[heat-1], then original237190 last-HP override60.*/
    const unsigned heat = heat_category(s);
    static const uint16_t threshold[] = {15, 15, 20, 25, 25, 30};
    if (!p[0x2f6]) {
      put_half(p + 0x56e, 60);
      put_half(p + 0x568, (int16_t)half(pl + 0x54a) < 2 ? 60 : threshold[heat <= 5 ? heat : 0]);
      put_half(p + 0x56a, 20);
      p[0x2f6] = 1;
    } else {
      put_half(p + 0x56e, 15);
      p[0x2f6] = 3;
    }
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    unsigned remaining = half(p + 0x56e);
    if (remaining) {
      float next[3], delta[3];
      if (!position(a, next))
        return stop(s, 0x2374f0, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(delta, pl + 0x550, 12);
      for (unsigned i = 0; i < 3; i++) {
        next[i] = add(next[i], delta[i]);
        if (!isfinite(next[i]))
          return stop(s, 0x237504, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put_half(p + 0x56e, (uint16_t)(remaining - 1));
      memcpy(a->alias_f0, next, 12);
    }
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    int ended = 0;
    if (!e->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    s->state71_exit = (uint8_t)(p[0x2f6] >= 2);
    gh_actor_motion_status st =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (st)
      return stop(s, pc ? pc : 0x157c18, st);
    if (ended)
      enemy_decision(p, 0, 0x6c, 0);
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
    s->substate67_stage = FINISH;
  }
  if (s->substate67_stage == FINISH) {
    if (!s->state71_exit) {
      const unsigned delay = half(p + 0x56a);
      if (delay)
        put_half(p + 0x56a, (uint16_t)(delay - 1));
      else {
        const uint32_t pressed = word((const uint8_t *)e->entry.b.work + 8);
        put_half(p + 0x568, (uint16_t)(half(p + 0x568) - ((pressed & 0xf0u) ? 1u : 0u) -
                                       ((pressed & 0xf00000u) ? 4u : 0u)));
      }
      if (half(p + 0x3ac) & 0x10u) {
        if ((int16_t)half(p + 0x568) <= 0) {
          pl[0x2f6] = 2;
          p[0x2f6] = 2;
        }
        put_half(p + 0x56a, 999);
      }
    } else if (s->state71_exit && (half(p + 0x3ac) & 1u)) {
      gh_actor_motion_status st = direct_damage_0028fb88(s, p, 20, 0);
      if (st)
        return st;
      if (!positive_hp(p))
        put_half(p + 0x54a, 1);
    }
    s->state71_exit = 0;
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
