/*247588: original EM13 arrival, including the real attached37A and camera. */
static gh_actor_motion_status advance_r506_entry_00247588(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 220, WEAPON, CAMERA, CHOOSE, ROTATE, TRANSLATE, SAMPLE };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = e ? &e->motion.motion : NULL;
  uint32_t pc = 0;
  if (!m || s->runtime.entry != &e->entry || s->runtime.motion != m || !e->b.canonical_rate ||
      !gh_r506_native_resource(&m->b) || e->entry.request.entry_number != 2 ||
      (word(p + 0x2f4) & 0xff00ffffu) != 0x9700u || p[0x2f6] > 1 || p[0x17c3] > 1)
    return stop(s, 0x247588, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x54c, 0x40400000u);
  put(p + 0x16d0, word(p + 0x16d0) | 0x30000u);
  put(p + 0x250, word(p + 0x250) | 0x10000u);
  if (!s->substate67_stage)
    s->substate67_stage = p[0x2f6] ? CAMERA : BIND;
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    gh_actor_motion_status x;
    if (!c->active) {
      x = gh_actor_motion_call_open_parameters_002a8578(c, m, &m->b, word(m->b.resource + 0x2fb4),
                                                        word(m->b.resource + 0x2fb8), 0, 0,
                                                        (uint16_t)(2u * p[0x17c3]), 1);
      if (x)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    }
    x = gh_actor_motion_call_step_002a8578(c);
    if (x)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, x);
    s->substate67_stage = WEAPON;
  }
  if (s->substate67_stage == WEAPON) {
    gh_actor_motion_status x = gh_enemy_r506_37a_entry_001d0778(e, &pc);
    if (x)
      return stop(s, pc ? pc : 0x1d0778, x);
    ++p[0x2f6];
    s->substate67_stage = CAMERA;
  }
  if (s->substate67_stage == CAMERA) {
    if (!gh_r506_entry_bound(m) || !s->r704_split_camera)
      return stop(s, 0x138e38, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_camera_status c = gh_game_devil_camera_bind_parts_00139b68(s->r704_split_camera, e->b.entry.init,
                                                                  m->b.model, 27, 28, &pc);
    if (c)
      return stop(s, pc ? pc : 0x139b68,
                  c == GH_CAMERA_BUSY ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended = 0;
    gh_actor_motion_status x =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    if (ended) {
      gh_camera_status c = gh_game_devil_camera_restore_00124f60(s->r704_split_camera, s->r704_split_follow,
                                                                 e->b.entry.init, &pc);
      if (c)
        return stop(s, pc ? pc : 0x124f60,
                    c == GH_CAMERA_BUSY ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->substate67_stage = ended ? CHOOSE : ROTATE;
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status x = choose_after_substate_002705d8(s, p);
    if (x)
      return x;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_scaled_0014f9f0(&e->entry.object.view, e->entry.b.work, 1,
                                                GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&e->entry.object.view, e->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
