/* Original2380D0: far paired grab, shared225 and texture-exchanged24D. */
static gh_actor_motion_status advance_r702_far59_002380d0(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 200, BIND, HEAT, FOLLOW, SAMPLE, CHOOSE, ROTATE, TRANSLATE, INPUT, BRANCH };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || s->runtime.motion != &e->motion.motion ||
      s->runtime.timers != &e->timers || e->entry.object.view.bytes != p || !gh_stage7_em25_paired_binding(&m->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || e->timers.held || e->timers.loose ||
      e->timers.room_weapon_handle || !s->player || !s->player->bytes || s->player->size < 0x55c ||
      !positive_hp(p) || half(p + 0x2f4) != 0x5900 || p[0x2f6] > 3 || p[0x2f7])
    return stop(s, 0x2380d0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *actor = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, actor, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = (p[0x2f6] & 1u) ? FOLLOW : BIND;
  }
  if (s->substate67_stage == BIND) {
    const unsigned phase = p[0x2f6], row = phase ? 0x14a8 : 0x14a0;
    gh_actor_motion_call *c = &s->substate67_motion;
    if (!c->active) {
      p[0x1864] = 0;
      const gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(m->b.resource + row), word(m->b.resource + row + 4), 0, 0, 0, 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    const gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    put_half(p + 0x56e, 15);
    s->substate67_stage = phase ? FOLLOW : HEAT;
    if (phase)
      p[0x2f6]++;
  }
  if (s->substate67_stage == HEAT) {
    const unsigned heat = heat_category(s);
    if (heat < 1 || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    static const uint16_t limits[] = {15, 20, 25, 25, 30};
    put_half(p + 0x568, (int16_t)half(s->player->bytes + 0x54a) < 2 ? 25 : limits[heat - 1]);
    put_half(p + 0x56a, 0);
    p[0x2f6]++;
    s->substate67_stage = FOLLOW;
  }
  if (s->substate67_stage == FOLLOW) {
    const int16_t remaining = (int16_t)half(p + 0x56e);
    if (remaining) {
      float next[3], offset[3];
      memcpy(next, actor->alias_f0, 12);
      memcpy(offset, s->player->bytes + 0x550, 12);
      for (unsigned i = 0; i < 3; i++) {
        const float value = add(next[i], offset[i]);
        if (!isfinite(value))
          return stop(s, 0x23820c, GH_ACTOR_MOTION_UNSUPPORTED);
        next[i] = value;
      }
      put_half(p + 0x56e, (uint16_t)(remaining - 1));
      memcpy(actor->alias_f0, next, 12);
    }
    put(p + 0x54c, 0x40400000u);
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    if (!s->runtime.bindings->canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_phase = p[0x2f6];
    int ended = 0;
    const gh_actor_motion_status z = gh_actor_motion_step_00157c18(
        m, *s->runtime.bindings->canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->state71_exit = (uint8_t)ended;
    if (ended && s->substate67_phase == 1)
      enemy_decision(p, 0, 0x6c, 0);
    s->substate67_stage = ended && s->substate67_phase == 3 ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    const gh_actor_motion_status z = choose_after_substate_002705d8(s, p);
    if (z)
      return z;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, e->entry.b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = s->substate67_phase == 1 ? INPUT : 5;
  }
  if (s->substate67_stage == INPUT) {
    const int16_t cooldown = (int16_t)half(p + 0x56a);
    if (cooldown > 0)
      put_half(p + 0x56a, (uint16_t)(cooldown - 1));
    else {
      if (!s->grab_buttons)
        return stop(s, 0x2db770, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_action_set_request request = {.priority = 11, .life = 19, .unknown20 = 16};
      int original;
      unsigned slot;
      if (gh_action_button_set_001f7858(s->grab_buttons, &request, &original, &slot, &pc))
        return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
      const uint32_t pressed = word((const uint8_t *)e->entry.b.work + 8);
      const unsigned timer = half(p + 0x568);
      put_half(p + 0x568,
               (uint16_t)(timer - ((pressed & 0xf0u) ? 1u : 0u) - ((pressed & 0xf00000u) ? 4u : 0u)));
    }
    s->substate67_stage = BRANCH;
  }
  if (s->substate67_stage == BRANCH) {
    if (half(p + 0x3ac) & 0x10u) {
      if ((int16_t)half(p + 0x568) <= 0) {
        p[0x2f6] = 2;
        s->player->bytes[0x2f6] = 2;
      }
      put_half(p + 0x56a, 999);
    }
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
