/* Actual247320, R803 authored appearance35. Original six-phase table43D750. */
static int mixed_app35_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->enemy->entry.b.work->room != 0x803 ||
      !gh_enemy_mixed_is_cem00_entry(&s->enemy->entry.request, 0x803) ||
      s->enemy->entry.request.appearance != 35 || half(p + 0x2f4) != 0x9500 || p[0x2f6] > 5 || p[0x2f7] ||
      !registered_stage6_owner(s, p))
    return 0;
  return 1;
}
static int mixed_app35_choose_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!mixed_app35_owner(s, p) || s->pending_ai_pc != 0x247320 || s->substate67_stage != 190)
    return 0;
  const unsigned dep = word(p + 0x564), phase = p[0x2f6];
  const unsigned row = phase == 5 ? 0x3700 : dep == 0x22c ? 0x3710 : dep == 0x21c ? 0x3708 : 0x36f0;
  return ((phase == 1 && dep != 0x244) || phase == 5) && bound_recovery_row(s, row) &&
         registered_motion_invocation(s, 0, phase == 5 ? 3 : 0, p[0x17c3] ? 2u : 0u, 1, 0);
}
static gh_actor_motion_status advance_mixed_app35_00247320(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 180, SAMPLE, ROTATE, TRANSLATE, POST, CHOOSE = 190 };
  if (!mixed_app35_owner(s, p))
    return stop(s, 0x247320, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_enemy_actor *a = s->enemy;
  gh_actor_motion *m = &a->motion.motion;
  const gh_object_view *r = &a->entry.resource;
  uint32_t pc = 0;
  put(p + 0x16d0, word(p + 0x16d0) | 0x20000u);
  if (!a->b.solids || gh_collision_solid_set_enabled_001351d8(a->b.solids, &a->entry.object.view, 0, &pc))
    return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (!(p[0x2f6] & 1u)) {
      memset(&s->substate67_motion, 0, sizeof(s->substate67_motion));
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    const unsigned phase = p[0x2f6], dep = word(p + 0x564);
    const unsigned row = phase == 2     ? 0x36f8
                         : phase == 4   ? 0x3700
                         : dep == 0x22c ? 0x3710
                         : dep == 0x21c ? 0x3708
                                        : 0x36f0;
    if (!r->bytes || !r->file_extent_known || r->file_extent < row + 8)
      return stop(s, 0x2473d4, GH_ACTOR_MOTION_BOUNDS);
    if (!call->active) {
      gh_actor_motion_status x = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(r->bytes + row), word(r->bytes + row + 4), 0, phase ? 3 : 0,
          p[0x17c3] ? 2 : 0, 0);
      if (x)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
    }
    gh_actor_motion_status x = gh_actor_motion_call_step_002a8578(call);
    if (x)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
    ++p[0x2f6];
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    if (!a->b.canonical_rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status x =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (ended && p[0x2f6] != 3) {
      if (p[0x2f6] == 1 && word(p + 0x564) == 0x244) {
        ++p[0x2f6];
        s->substate67_stage = ROTATE;
      } else
        s->substate67_stage = CHOOSE;
    } else
      s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    const gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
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
    s->substate67_stage = POST;
  }
  if (s->substate67_stage == POST) {
    if (half(p + 0x2f4) == 0x9500 && p[0x2f6] == 3 &&
        ((word(p + 0x16d0) & 0x20000000u) || number(word(p + 0x16c0)) > 0))
      p[0x2f6] = 4;
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
