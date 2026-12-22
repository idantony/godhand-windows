/* Original PL00 selector16 ->11F438, far paired MD0 capture. */
static int r702_far_hold_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker_handle || b->grab_attacker_retired || !b->grab_attacker ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *r = &e->resource;
  return live.model == &e->initialize.model.model && live.actor == &e->object &&
         &live.actor->view == b->grab_attacker && e->handle == b->grab_attacker_handle &&
         e->b.work == b->work && e->b.init == b->init &&
         gh_stage7_em25_paired_binding(&live.enemy202->motion.motion.b) && r->bytes == b->grab_resource.bytes &&
         r->size == b->grab_resource.size && b->grab_resource.file_extent_known &&
         r->file_extent == b->grab_resource.file_extent &&
         r->source.owner == b->grab_resource.source.owner &&
         r->source.owner_identity == b->grab_resource.source.owner_identity &&
         r->source.kind == b->grab_resource.source.kind &&
         r->source.generation == b->grab_resource.source.generation;
}
static gh_player_frame_status hurt_r702_far_0011f438(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    PLACE,
    BIND,
    DROP,
    SCORE,
    DAMAGE,
    RUMBLE,
    FOLLOW,
    CAMERA,
    SAMPLE,
    END,
    ROTATE,
    TRANSLATE,
    CONTACT,
    SCORE2,
    DAMAGE2,
    VOICE,
    FADE,
    PENALTY,
    DEAD_FLAG,
    RUMBLE2
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  const gh_title_player_view *a = b->grab_attacker;
  uint32_t pc = 0;
  gh_player_frame_status z;
  if (!r702_far_hold_owner(b) || half(p + 0x2f4) != 0x1601 || p[0x2f6] > 3 || p[0x2f7])
    return fail(s, 0x11f438, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    s->hurt_phase = p[0x2f6] == 0 ? PLACE : p[0x2f6] == 2 ? BIND : FOLLOW;
  }
  if (s->hurt_phase == PLACE) {
    if ((z = place_grab_001299f0(s, a, 0x3d20902eu, 0x3dc985f0u)))
      return z;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    const unsigned phase = p[0x2f6], row = phase ? 0x14b8 : 0x14b0, slot = phase ? 31 : 30;
    uint32_t target;
    if ((phase != 0 && phase != 2) || !elf_word(b, 0x43a4a0 + slot * 4, &target) ||
        target != (phase ? 0x23a54cu : 0x23a53cu) || !b->initialize_motion)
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
    gh_player_init_status e = b->initialize_motion(b->motion_context, &req, &pc);
    if (e)
      return fail(s, pc ? pc : 0x2a8578,
                  e == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE);
    if (!phase)
      s->hurt_phase = DROP;
    else {
      put(p + 0x15b0, 1);
      sh(p + 0x56e, 15);
      p[0x2f6]++;
      s->hurt_phase = FOLLOW;
    }
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = drop_carried_prop_0012b928(s)))
      return z;
    s->hurt_phase = SCORE;
  }
  if (s->hurt_phase == SCORE) {
    if ((z = damage_score_001fa280(s, -320)))
      return z;
    s->hurt_phase = DAMAGE;
  }
apply_damage:
  if (s->hurt_phase == DAMAGE || s->hurt_phase == DAMAGE2) {
    const int second = s->hurt_phase == DAMAGE2;
    volatile float power = number(w(a->bytes + 0x76c)) * (second ? 50.0f : 20.0f);
    if (!isfinite(power) || power < -2147483648.0f || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    if (!second) {
      if ((int16_t)half(p + 0x54a) <= 0)
        sh(p + 0x54a, 1);
      s->hurt_phase = RUMBLE;
    } else {
      if ((int16_t)half(p + 0x54a) <= 0)
        sh(p + 0x54a, 0);
      s->hurt_phase = VOICE;
    }
  }
  if (s->hurt_phase == RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 0)))
      return z;
    put(p + 0x15b0, 1);
    sh(p + 0x56e, 15);
    p[0x2f6]++;
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    const int16_t remaining = (int16_t)half(p + 0x56e);
    if (remaining) {
      float next[3], offset[3];
      memcpy(next, actor->alias_f0, 12);
      memcpy(offset, a->bytes + 0x550, 12);
      for (unsigned k = 0; k < 3; k++) {
        volatile float value = next[k] + offset[k];
        if (!isfinite(value))
          return fail(s, 0x11f5c0, GH_PLAYER_FRAME_NUMERIC);
        next[k] = value;
      }
      sh(p + 0x56e, (uint16_t)(remaining - 1));
      memcpy(actor->alias_f0, next, 12);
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
    s->hurt_phase = CONTACT;
  }
  if (s->hurt_phase == CONTACT) {
    if (!(half(p + 0x3ac) & 1u) || !w(p + 0x15b0))
      return GH_PLAYER_FRAME_OK;
    put(p + 0x15b0, 0);
    s->hurt_phase = SCORE2;
  }
  if (s->hurt_phase == SCORE2) {
    if ((z = damage_score_001fa280(s, -320)))
      return z;
    s->hurt_phase = DAMAGE2;
    goto apply_damage;
  }
  if (s->hurt_phase == VOICE) {
    const int dead = (int16_t)half(p + 0x54a) <= 0;
    if ((z = hurt_sound(s, dead ? 0xd6 : 0xd7)))
      return z;
    s->hurt_phase = dead ? FADE : RUMBLE2;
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
    s->hurt_phase = DEAD_FLAG;
  }
  if (s->hurt_phase == DEAD_FLAG) {
    sh(p + 0x434, half(p + 0x434) | 8u);
    s->hurt_phase = RUMBLE2;
  }
  if (s->hurt_phase == RUMBLE2) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
  }
  return GH_PLAYER_FRAME_OK;
}
