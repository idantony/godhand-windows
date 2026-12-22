/* 2387B8. EM42 keeps the solid disabled and owns 36D0/36D4 while
 * PL00 borrows the three clips immediately following that pair. */
static gh_actor_motion_status advance_em42_hold_002387b8(gh_enemy202_move *s, uint8_t *p)
{
  enum { ENTER = 246, BIND, SAMPLE, ROTATE, TRANSLATE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || s->runtime.entry != &e->entry || !registered_stage6_owner(s, p) ||
      !gh_em42_lender(&e->entry, e->entry.b.work) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || e->entry.object.view.bytes != p)
    return stop(s, 0x2387b8, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_title_player_view *a = &e->entry.object.view;
  if (!s->substate67_stage)
    s->substate67_stage = ENTER;
  if (s->substate67_stage == ENTER) {
    if (!e->b.solids || gh_collision_solid_set_enabled_001351d8(e->b.solids, a, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x54c, 0x40400000u);
    s->substate67_stage = !p[0x2f6] ? BIND : p[0x2f6] == 1 ? SAMPLE : 5;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    const uint8_t *r = e->entry.resource.bytes;
    if (!c->active) {
      p[0x1864] = 0;
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(r + 0x36d0), word(r + 0x36d4), 0, 0, 0, 0);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    p[0x2f6]++;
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
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
