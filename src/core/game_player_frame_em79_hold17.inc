/* Original PL00 class1/11 ->11DE30, EM79 enemy54's paired hold. */
static gh_player_frame_status hurt_em79_0011de30(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    SCORE,
    FOLLOW,
    CAMERA,
    SAMPLE,
    END,
    ROTATE,
    TRANSLATE,
    TICK,
    HIT,
    DAMAGE,
    RUMBLE,
    CONTACT,
    SCORE2,
    DAMAGE2,
    DEAD,
    FADE,
    PENALTY,
    RUMBLE2
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  const gh_title_player_view *a = b->grab_attacker;
  gh_player_frame_status z;
  uint32_t pc = 0;
  if (!em79_hold_owner(b) || half(p + 0x2f4) != 0x1101 || p[0x2f6] > 3 || p[0x2f7])
    return fail(s, 0x11de30, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    static const uint8_t next[] = {DROP, FOLLOW, BIND, CAMERA};
    s->hurt_phase = next[p[0x2f6]];
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = drop_carried_prop_0012b928(s)))
      return z;
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    if ((z = place_grab_001299f0(s, a, 0x3e16d5d0u, 0x3fb3f7cfu)))
      return z;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    const unsigned phase = p[0x2f6], row = gh_em79_hold17_row(phase), slot = phase ? 0x16 : 0x15;
    uint32_t target;
    if (!row || !elf_word(b, 0x43a4a0 + slot * 4, &target) || target != (phase ? 0x23a4ccu : 0x23a4bcu) ||
        !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_object_view *r = &b->grab_resource;
    const gh_player_motion_request req = {.player = b->player,
                                          .work = b->work,
                                          .model = b->model,
                                          .resource = r->bytes,
                                          .resource_bytes = r->size,
                                          .rate = b->rate,
                                          .motion_offset = w(r->bytes + row),
                                          .sequence_candidate_offset = w(r->bytes + row + 4),
                                          .release_previous_sequence = 1};
    gh_player_init_status status = b->initialize_motion(b->motion_context, &req, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    if (!phase) {
      put(p + 0x15b0, 1);
      put(p + 0x15b4, 0);
      sh(p + 0x56e, 60);
    }
    s->hurt_phase = SCORE;
  }
  if (s->hurt_phase == SCORE) {
    if ((z = damage_score_001fa280(s, p[0x2f6] ? 100 : -320)))
      return z;
    p[0x2f6]++;
    s->hurt_phase = p[0x2f6] == 1 ? FOLLOW : CAMERA;
  }
  if (s->hurt_phase == FOLLOW) {
    const int16_t remaining = (int16_t)half(p + 0x56e);
    if (remaining) {
      float position[3], offset[3];
      memcpy(position, actor->alias_f0, 12);
      memcpy(offset, a->bytes + 0x550, 12);
      for (unsigned i = 0; i < 3; i++) {
        volatile float next = position[i] + offset[i];
        if (!isfinite(next))
          return fail(s, 0x11df94, GH_PLAYER_FRAME_NUMERIC);
        position[i] = next;
      }
      sh(p + 0x56e, (uint16_t)(remaining - 1));
      memcpy(actor->alias_f0, position, 12);
    }
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->grab_camera(b->motion_context, b->model, &pc)))
      return fail(s, pc ? pc : 0x124ec0, z);
    put(p + 0x15f4, w(p + 0x15f4) | 2u);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request req = {.player = b->player,
                                          .work = b->work,
                                          .model = b->model,
                                          .resource = b->resource,
                                          .resource_bytes = b->resource_bytes,
                                          .rate = b->rate};
    if ((z = b->advance_motion(b->motion_context, &req, &s->motion_ended, &pc)))
      return fail(s, pc ? pc : 0x157c18, z);
    s->hurt_sample_phase = p[0x2f6];
    s->hurt_phase = s->motion_ended ? END : ROTATE;
  }
  if (s->hurt_phase == END) {
    if (s->hurt_sample_phase == 1 && (int16_t)half(p + 0x54a) <= 0)
      b->work->flags |= 8u;
    else {
      if (s->hurt_sample_phase == 3 && (int16_t)half(p + 0x54a) < 1)
        sh(p + 0x54a, 1);
      if (!b->damage_camera_exit)
        return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
      if ((z = b->damage_camera_exit(b->damage_context, b, &pc)))
        return fail(s, pc ? pc : 0x124f60, z);
      put(p + 0x15f4, w(p + 0x15f4) & ~2u);
      put(p + 0x2f4, s->hurt_sample_phase == 1 ? 0x401u : 0);
    }
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = TRANSLATE;
  }
  if (s->hurt_phase == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    if (s->hurt_sample_phase == 3)
      return GH_PLAYER_FRAME_OK;
    s->hurt_phase = TICK;
  }
  if (s->hurt_phase == TICK) {
    const int32_t timer = (int32_t)w(p + 0x15b4);
    if (timer > 0)
      put(p + 0x15b4, (uint32_t)(timer - 1));
    s->hurt_phase = HIT;
  }
  if (s->hurt_phase == HIT) {
    if ((half(p + 0x3ac) & 1u) && (int32_t)w(p + 0x15b4) <= 0) {
      put(p + 0x15b4, 5);
      s->hurt_phase = DAMAGE;
    } else
      s->hurt_phase = CONTACT;
  }
  if (s->hurt_phase == DAMAGE) {
    volatile float power = number(w(a->bytes + 0x76c)) * 10.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    if ((int16_t)half(p + 0x54a) < 2)
      sh(p + 0x54a, 1);
    s->hurt_phase = RUMBLE;
  }
  if (s->hurt_phase == RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = CONTACT;
  }
  if (s->hurt_phase == CONTACT) {
    if (!(half(p + 0x3ac) & 2u) || !w(p + 0x15b0))
      return GH_PLAYER_FRAME_OK;
    put(p + 0x15b0, 0);
    s->hurt_phase = SCORE2;
  }
  if (s->hurt_phase == SCORE2) {
    if ((z = damage_score_001fa280(s, -320)))
      return z;
    s->hurt_phase = DAMAGE2;
  }
  if (s->hurt_phase == DAMAGE2) {
    volatile float power = number(w(a->bytes + 0x76c)) * 20.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    s->hurt_phase = DEAD;
  }
  if (s->hurt_phase == DEAD) {
    if ((int16_t)half(p + 0x54a) > 0)
      s->hurt_phase = RUMBLE2;
    else {
      sh(p + 0x54a, 0);
      s->hurt_phase = FADE;
    }
  }
  if (s->hurt_phase == FADE) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->death_fade(b->damage_context, &pc)))
      return fail(s, pc ? pc : 0x2ca718, z);
    s->hurt_phase = PENALTY;
  }
  if (s->hurt_phase == PENALTY) {
    if ((z = damage_score_001fa280(s, -1000)))
      return z;
    sh(p + 0x434, half(p + 0x434) | 8u);
    s->hurt_phase = RUMBLE2;
  }
  if (s->hurt_phase == RUMBLE2) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
  }
  return GH_PLAYER_FRAME_OK;
}
