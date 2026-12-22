/* 41C710 dispatches player state 01/19. Remember completed calls
 * when audio, the grab camera or a motion requests another update. */
static int em42_hold_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker_handle || b->grab_attacker_retired || !b->grab_attacker ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil ||
      !live.actor || &live.actor->view != b->grab_attacker)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *o = &e->resource;
  return e->b.init == b->init && live.model == &e->initialize.model.model && live.actor == &e->object &&
         e->handle == b->grab_attacker_handle && gh_em42_lender(e, b->work) &&
         o->bytes == b->grab_resource.bytes && o->size == b->grab_resource.size &&
         b->grab_resource.file_extent_known && o->file_extent == b->grab_resource.file_extent &&
         o->source.owner == b->grab_resource.source.owner &&
         o->source.generation == b->grab_resource.source.generation;
}
static gh_player_frame_status hurt_em42_001205d8(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    SCORE,
    RELEASE,
    CAMERA,
    SAMPLE,
    EXIT_CAMERA,
    ROTATE,
    TRANSLATE,
    CONTACT,
    FIRST_RUMBLE,
    SECOND,
    FADE,
    PENALTY,
    SECOND_RUMBLE,
    DECIDE,
    FINISH_RUMBLE,
    FINISH_SCORE
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  uint32_t pc = 0;
  if (!em42_hold_owner(b) || half(p + 0x2f4) != 0x1901 || p[0x2f6] > 5 || p[0x2f7])
    return fail(s, 0x1205d8, GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_title_player_view *a = b->grab_attacker;
  gh_player_frame_status z;
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    static const uint8_t steps[6] = {DROP, CAMERA, BIND, CAMERA, RELEASE, SAMPLE};
    s->hurt_phase = steps[p[0x2f6]];
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = drop_carried_prop_0012b928(s)))
      return z;
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    if ((z = place_grab_001299f0(s, a, 0xbe09d495u, 0x3f432618u)))
      return z;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == RELEASE) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->damage_camera_exit(b->damage_context, b, &pc)))
      return fail(s, pc ? pc : 0x124f60, z);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    unsigned phase = p[0x2f6], row = gh_em42_hold_row(phase),
             slot = phase == 0   ? 0x23
                    : phase == 2 ? 0x25
                                 : 0x24;
    uint32_t target;
    if (!row || !elf_word(b, 0x43a4a0 + 4 * slot, &target) || target != 0x23a5b0 + 16 * (slot - 0x23) ||
        !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_object_view *r = &b->grab_resource;
    const gh_player_motion_request request = {.player = b->player,
                                              .work = b->work,
                                              .model = b->model,
                                              .resource = r->bytes,
                                              .resource_bytes = r->size,
                                              .rate = b->rate,
                                              .motion_offset = w(r->bytes + row),
                                              .sequence_candidate_offset = w(r->bytes + row + 4),
                                              .release_previous_sequence = 1};
    const gh_player_init_status status = b->initialize_motion(b->motion_context, &request, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    if (!phase) {
      sh(p + 0x56e, 60);
      put(p + 0x15b0, 1);
      put(p + 0x15b4, 1);
      s->hurt_phase = SCORE;
    } else if (phase == 2) {
      sh(p + 0x54a, 0);
      s->hurt_phase = FINISH_RUMBLE;
    } else {
      p[0x2f6] = 5;
      s->hurt_phase = SAMPLE;
    }
  }
  if (s->hurt_phase == SCORE) {
    if ((z = damage_score_001fa280(s, 320)))
      return z;
    p[0x2f6] = 1;
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == FINISH_RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = FINISH_SCORE;
  }
  if (s->hurt_phase == FINISH_SCORE) {
    if ((z = damage_score_001fa280(s, 320)))
      return z;
    s->hurt_phase = FADE;
  }
  if (s->hurt_phase == FADE) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->death_fade(b->damage_context, &pc)))
      return fail(s, pc ? pc : 0x2ca718, z);
    s->hurt_phase = PENALTY;
  }
  if (s->hurt_phase == PENALTY) {
    if ((z = damage_score_001fa280(s, 1000)))
      return z;
    sh(p + 0x434, half(p + 0x434) | 8u);
    if (p[0x2f6] == 2) {
      p[0x2f6] = 3;
      s->hurt_phase = CAMERA;
    } else
      s->hurt_phase = SECOND_RUMBLE;
  }
  if (s->hurt_phase == CAMERA) {
    if (p[0x2f6] == 3)
      sh(p + 0x434, half(p + 0x434) | 8u);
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
    s->hurt_phase = ROTATE;
    if (s->motion_ended) {
      if (p[0x2f6] == 1) {
        p[0x2f6] = 4;
        if ((int16_t)half(p + 0x54a) < 1)
          sh(p + 0x54a, 1);
        s->hurt_phase = EXIT_CAMERA;
      } else if (p[0x2f6] == 3)
        b->work->flags |= 8;
      else
        put(p + 0x2f4, 0);
    }
  }
  if (s->hurt_phase == EXIT_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->damage_camera_exit(b->damage_context, b, &pc)))
      return fail(s, pc ? pc : 0x124f60, z);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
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
    if (s->hurt_sample_phase != 1)
      return GH_PLAYER_FRAME_OK;
    s->hurt_phase = CONTACT;
  }
  if (s->hurt_phase == CONTACT) {
    if ((half(p + 0x3ac) & 1u) && w(p + 0x15b4)) {
      volatile float power = number(w(a->bytes + 0x76c)) * 5.0f;
      if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
        return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
      if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
        return z;
      put(p + 0x15b4, 0);
      s->hurt_phase = FIRST_RUMBLE;
    } else {
      put(p + 0x15b4, 1);
      s->hurt_phase = SECOND;
    }
  }
  if (s->hurt_phase == FIRST_RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = SECOND;
  }
  if (s->hurt_phase == SECOND) {
    if ((half(p + 0x3ac) & 2u) && w(p + 0x15b0)) {
      volatile float power = number(w(a->bytes + 0x76c)) * 10.0f;
      if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
        return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
      if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
        return z;
      put(p + 0x15b0, 0);
      if ((int16_t)half(p + 0x54a) < 1) {
        sh(p + 0x54a, 1);
        s->hurt_phase = FADE;
        return hurt_em42_001205d8(s);
      }
      s->hurt_phase = SECOND_RUMBLE;
    } else
      s->hurt_phase = DECIDE;
  }
  if (s->hurt_phase == SECOND_RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = DECIDE;
  }
  if (s->hurt_phase == DECIDE && (half(p + 0x3ac) & 0x200u) && (int16_t)half(p + 0x54a) < 11)
    p[0x2f6] = 2;
  return GH_PLAYER_FRAME_OK;
}
