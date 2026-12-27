/* Original22B790/22B9E0; native EM70 five share the packed MD0.
 * Selector6 projectile remains an explicit26BEF0 frontier, never a fake shot. */
static gh_actor_motion_status advance_r603_attack(gh_enemy202_move *s, uint8_t *p)
{
  enum { BIND = 231, TRACK, SAMPLE, CHOOSE, ROTATE, TRANSLATE, MARKERS, SHOT, SHOT_SOUND };
  gh_enemy_actor *e = s->enemy;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!e || !m || !e->b.canonical_rate || !registered_stage6_owner(s, p) || !gh_r603_attack_owner(&m->b) ||
      !registered_own_motion_resource(s) || s->runtime.entry != &e->entry || m != &e->motion.motion ||
      e->timers.held || e->timers.loose || e->timers.room_weapon_handle)
    return stop(s, s->pending_ai_pc, GH_ACTOR_MOTION_UNSUPPORTED);
  const int far = s->pending_ai_pc == 0x22b9e0;
  const int dash_return=far&&gh_r301_em70_dash3f_resource(&m->b)&&p[0x2f7]==1;
  if(!s->substate67_stage&&dash_return&&!p[0x2f6]&&!gh_r301_em70_dash3f_row(m))
    return stop(s,0x22b9e0,GH_ACTOR_MOTION_UNSUPPORTED);
  if (!s->substate67_stage) {
    if (half(p + 0x2f4) != (far ? 0x3800 : 0x3700) || p[0x2f6] > (far ? 5 : 1) ||
        (p[0x2f7]&&!dash_return))
      return stop(s, s->pending_ai_pc, GH_ACTOR_MOTION_UNSUPPORTED);
    if ((p[0x2f6] & 1) && (!completed_registered_motion_call(s, 0, far ? 3 : 5, 2u * p[0x17c3]) ||
                           !gh_r603_attack_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                                      m->start_frame_bits, m->blend_frames, m->flags)))
      return stop(s, s->pending_ai_pc, GH_ACTOR_MOTION_UNSUPPORTED);
    p[0x186a] = 2;
    put(p + 0x16d4, word(p + 0x16d4) | 0x400u);
    if (far)
      put(p + 0x16d0, word(p + 0x16d0) | 0x400u);
    if (!far) {
      gh_actor_motion_status z = enemy_attack_record_contact_00262a10(s, p);
      if (z)
        return z;
    }
    if (!(p[0x2f6] & 1)) {
      p[0x1864] = 0; /*276468's retained mirror is the native17C3 selector. */
      s->reaction_resource_offset = far ? (p[0x2f6] == 0   ? 0x2200
                                           : p[0x2f6] == 2 ? 0x2208
                                                           : 0x2210)
                                        : 0x21f4;
      s->substate67_phase = (uint8_t)(!far && heat_category(s) == 5 ? 8 : 4);
      if (!far)
        stamp19_attack_parameters(p, 20, 0, 0x37);
      s->substate67_stage = BIND;
    } else
      s->substate67_stage = TRACK;
  }
  if (s->substate67_stage == BIND) {
    gh_actor_motion_call *c = &s->substate67_motion;
    const uint8_t *r = e->entry.resource.bytes + s->reaction_resource_offset;
    if (!c->active) {
      gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          c, m, &m->b, word(r), word(r + s->substate67_phase), 0, far ? 3 : 5, 2u * p[0x17c3], 1);
      if (z)
        return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    }
    gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(c);
    if (z)
      return stop(s, c->frontier ? c->frontier : 0x2a8578, z);
    if (!far) {
      uint32_t ticks;
      z = r203_far_wait(s, 10, &ticks);
      if (z)
        return z;
      put(p + 0x5f0, ticks);
      put(p + 0x5fc, 0);
    } else if (!p[0x2f6]) {
      put(p + 0x5fc, 0);
      put_half(p + 0x56a, 0);
    } else if (p[0x2f6] == 2) {
      put(p + 0x600, 0);
      put_half(p + 0x568, 1);
      put(p + 0x5f8, 1);
    }
    ++p[0x2f6];
    s->substate67_stage = TRACK;
  }
  if (s->substate67_stage == TRACK) {
    const int tracking = !far || (!p[0x2f7]&&
        ((p[0x2f6] == 1) || (p[0x2f6] == 3 && word(p + 0x5f0))));
    if (tracking && (!far || p[0x2f6] == 3)) {
      if (word(p + 0x5f0))
        put(p + 0x5f0, word(p + 0x5f0) - 1);
      else if (!far) {
        s->substate67_stage = SAMPLE;
      }
    }
    if (tracking && s->substate67_stage == TRACK) {
      float target[3];
      if (!position(s->player, target))
        return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_actor_motion_status z =
          turn_toward_point_002a7498(s, p, target, number(far && p[0x2f6] == 3 ? 0x3d490fdb : 0x3e490fdb));
      if (z)
        return z;
    }
    s->substate67_stage = SAMPLE;
  }
  if (s->substate67_stage == SAMPLE) {
    int ended;
    gh_actor_motion_status z =
        gh_actor_motion_step_00157c18(m, *e->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (z)
      return stop(s, pc ? pc : 0x157c18, z);
    s->state71_exit = (uint8_t)(ended != 0);
    s->substate67_stage = ROTATE;
    if (ended) {
      if (!far)
        s->substate67_stage = CHOOSE;
      else if (p[0x2f6] == 5)
        enemy_decision(p, 0, 0x6b, p[0x2f7]);
      else if (p[0x2f6] == 3) {
        put_half(p + 0x568, half(p + 0x568) - 1);
        if ((int16_t)half(p + 0x568) <= 0)
          ++p[0x2f6];
      } else
        ++p[0x2f6];
    }
  }
  if (s->substate67_stage == CHOOSE) {
    gh_actor_motion_status z = choose_after_substate_002705d8(s, p);
    if (z)
      return z;
    s->substate67_stage = ROTATE;
  }
  if (s->substate67_stage == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&e->entry.object.view, e->entry.b.work,
                                         GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&e->entry.object.view, e->entry.b.work,
                                            GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = MARKERS;
  }
  if (s->substate67_stage == MARKERS) {
    if (far) {
      if (number(word(p + 0x600)) > 0)
        put(p + 0x600, bits(sub(number(word(p + 0x600)), *e->b.canonical_rate)));
      else if (half(p + 0x3ac) & 1u) {
        if (!gh_r301_em70_dash3f_resource(&m->b) || e->entry.request.entry_number > 4 ||
            word(p + 0x564) < 0x270 || word(p + 0x564) > 0x274)
          return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
        s->projectile_create[0] = (gh_om_runtime_create){0};
        s->r301_shot_stage = 0;
        s->r301_shot_heat = 0;
        s->substate67_stage = SHOT;
      }
    } else {
      gh_actor_motion_status z = gh_enemy_attack_area_00260b30(s);
      if (z)
        return z;
    }
    if(s->substate67_stage==MARKERS){
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
    }
  }
  if (s->substate67_stage == SHOT) {
    const gh_enemy202_move *previous = e->entry.reaction_move;
    if (previous && previous != s)
      return stop(s, 0x26bef0, GH_ACTOR_MOTION_BUSY);
    e->entry.reaction_move = s;
    gh_actor_motion_status z = r301_em70_shot(s);
    e->entry.reaction_move = previous;
    if (z)
      return z;
    put(p + 0x600, 0x40400000);
    s->substate67_stage = SHOT_SOUND;
  }
  if (s->substate67_stage == SHOT_SOUND) {
    if (!m->b.sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!s->reaction_sound.model)
      s->reaction_sound = (gh_motion_sound_request){
          .model = m->b.model, .actor = &e->entry.object.view, .bank = 1, .program = 0x22};
    const gh_enemy202_move *previous = e->entry.reaction_move;
    uint32_t handle = 0;
    if (previous && previous != s)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
    e->entry.reaction_move = s;
    gh_actor_motion_status z = m->b.sound(m->b.sound_context, &s->reaction_sound, &handle, &pc);
    e->entry.reaction_move = previous;
    if (z)
      return stop(s, pc ? pc : 0x2cba48, z);
    s->reaction_sound = (gh_motion_sound_request){0};
    if (half(p + 0x3ac) & 3u)
      put(p + 0x5fc, 1);
    if (word(p + 0x5fc))
      put(p + 0x16d4, word(p + 0x16d4) & ~0x400u);
    s->substate67_stage = 5;
  }
  return advance_state0_tail(s, p);
}
