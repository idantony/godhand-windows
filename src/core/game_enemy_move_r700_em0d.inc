/* Original227BB0: R700's two EM76/EM0D appearance7 actors.
 * Reuse the registered native actor, motion and shared Move tail. */
static gh_actor_motion_status advance_r700_em0d_wait_00227bb0(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 120, SAMPLE, ROTATE, TRANSLATE, SELECT };
  gh_enemy_actor *a = s->enemy;
  uint32_t pc = 0;
  if (!a || !((a->entry.b.work->room == 0x700 && a->entry.request.object_kind == 0x276) ||
      (a->entry.b.work->room==0x407 && gh_enemy_mixed_is_cem00_entry(&a->entry.request,0x407))) ||
      a->entry.request.dependency_kind != 0x20d || a->entry.request.appearance != 7 ||
      !registered_stage6_owner(s, p) || !bound_recovery_row(s, 0x1eac) ||
      (half(p + 0x2f4) != 0x2600 &&
       !(half(p + 0x2f4) == 0x2500 && s->substate67_stage >= 5 && s->substate67_stage < 39)) ||
      p[0x2f6] > 1 || p[0x2f7] || !a->b.canonical_rate)
    return stop(s, 0x227bb0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion *m = &a->motion.motion;
  const gh_object_view *r = &a->entry.resource;
  if (!s->substate67_stage) {
    if (p[0x2f6] && !completed_registered_motion_call(s, 0, 0, 0))
      return stop(s, 0x227bb0, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    if (!p[0x2f6]) {
      p[0x1864] = 0;
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *call = &s->substate67_motion;
    if (!call->active) {
      const gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          call, m, &m->b, word(r->bytes + 0x1eac), word(r->bytes + 0x1eb0), 0, 0, 0, 1);
      if (status)
        return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    }
    const gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(call);
    if (status)
      return stop(s, call->frontier ? call->frontier : 0x2a8578, status);
    p[0x2f6]++;
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    const gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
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
    s->substate67_stage = SELECT;
  }
  if (s->substate67_stage == SELECT) {
    const float distance = number(word(p + 0x618));
    if (!isfinite(distance))
      return stop(s, 0x227c60, GH_ACTOR_MOTION_UNSUPPORTED);
    if (distance < 484.0f)
      enemy_decision(p, 0, 0x25, 0);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
