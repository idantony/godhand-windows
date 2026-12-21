/* 2383D0 updates the enemy side of an EM56 hold. The player and enemy
 * share a timer until the release motion takes over. */
static gh_actor_motion_status advance_em56_hold_002383d0(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 246, BIND, CONFIG, FOLLOW, SAMPLE, ROTATE, TRANSLATE, TIMER, TAIL };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || !gh_r406_ranged_binding(&m->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !s->player ||
      !s->player->bytes || s->player->size < 0x55c || p[0x2f7] > 1)
    return stop(s, 0x2383d0, GH_ACTOR_MOTION_UNSUPPORTED);
  uint8_t *q = s->player->bytes;
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    s->substate67_stage = (p[0x2f6] == 0 || p[0x2f6] == 2) ? BIND : p[0x2f6] <= 3 ? FOLLOW : TAIL;
  }
  if (s->substate67_stage == BIND) {
    const size_t row = (p[0x2f7] ? 0x2b24u : 0x2b40u) + (s->substate67_phase == 2 ? 8u : 0u);
    const gh_object_view *r = &e->entry.resource;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      if (r->file_extent < row + 8)
        return stop(s, 0x238478, GH_ACTOR_MOTION_BOUNDS);
      if (!s->substate67_phase)
        p[0x1864] = 0;
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(r->bytes + row), word(r->bytes + row + 4), 0, 0, 2u * p[0x17c3], 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    s->substate67_stage = CONFIG;
  }
  if (s->substate67_stage == CONFIG) {
    /*2609A8 writes both real Give parameter rows in this exact order. */
    for (unsigned k = 0; k < 2; k++) {
      const unsigned o = 0x1870 + k * 0x14;
      put(p + o, 0);
      put(p + o + 4, s->substate67_phase == 2 ? 60 : 4);
      put(p + o + 8, s->substate67_phase == 2 ? 0x41 : 0x3d);
      put(p + o + 12, UINT32_MAX);
      put_half(p + o + 16, 0);
    }
    if (!s->substate67_phase) {
      const unsigned rank = heat_category(s);
      if (!rank || rank > 5)
        return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
      static const uint8_t counts[] = {0, 15, 20, 25, 25, 30};
      unsigned required = counts[rank] + ((word(p + 0x16d4) & 0x4000000u) ? 5u : 0u);
      if (required > 35)
        required = 35;
      put_half(p + 0x568, 60);
      put_half(p + 0x56a, 0);
      put_half(p + 0x56c, 0);
      put_half(p + 0x56e, (uint16_t)required);
      p[0x2f6] = 1;
    } else {
      p[0x2f6] = 3;
      put(p + 0x54c, 0x40000000u);
    }
    put(p + 0x5f0, 15);
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    unsigned remaining = word(p + 0x5f0);
    if (remaining) {
      float origin[3];
      if (!position(a, origin))
        return stop(s, 0x238568, GH_ACTOR_MOTION_ARGUMENT);
      for (unsigned k = 0; k < 3; k++) {
        origin[k] = add(origin[k], number(word(q + 0x550 + k * 4)));
        if (!isfinite(origin[k]))
          return stop(s, 0x238568, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      put(p + 0x5f0, remaining - 1);
      memcpy(a->alias_f0, origin, 12);
    }
    if (p[0x2f6] == 1) {
      put(p + 0x54c, 0x40a00000u);
      const float speed = mul(number(word(p + 0x5a8)), (word(p + 0x16d4) & 0x4000000u) ? 3.0f : 2.0f);
      if (!isfinite(speed))
        return stop(s, 0x158288, GH_ACTOR_MOTION_UNSUPPORTED);
      put(p + 0x444, bits((half(p + 0x434) & 4u) ? -speed : speed));
    } else if (half(p + 0x56c))
      put(p + 0x54c, 0x40a00000u);
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    int ended;
    gh_actor_motion_status z = gh_actor_motion_step_00157c18(m, *s->runtime.bindings->canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    if (p[0x2f6] == 3 && ended)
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
    s->substate67_stage = TIMER;
  }
  if (s->substate67_stage == TIMER) {
    if (p[0x2f6] == 1) {
      const uint16_t timer = (uint16_t)(half(p + 0x568) - 1);
      put_half(p + 0x568, timer);
      if ((int16_t)timer <= 0) {
        p[0x2f6] = 2;
        q[0x2f6] = 4;
        if ((int16_t)half(p + 0x56a) >= (int16_t)half(p + 0x56e))
          put_half(q + 0x56c, 1);
        else
          put_half(p + 0x56c, 1);
      } else if (positive_hp(q) && (word((const uint8_t *)e->entry.b.work + 8) & 0xf0u)) {
        const uint16_t count = (uint16_t)(half(p + 0x56a) + 1);
        put_half(p + 0x56a, count);
        if ((int16_t)count == 5) {
          q[0x2f6] = 2;
          put_half(p + 0x568, 60);
        }
      }
    }
    s->substate67_stage = TAIL;
  }
  if (s->substate67_stage == TAIL)
    s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
