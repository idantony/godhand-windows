static int r700_player10_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker_handle || b->grab_attacker_retired || !b->grab_attacker ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil ||
      !live.actor || &live.actor->view != b->grab_attacker)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *o = &e->resource;
  return e->b.init == b->init && live.model == &e->initialize.model.model && live.actor == &e->object &&
         e->handle == b->grab_attacker_handle && gh_r700_hold53_lender(e, b->work) &&
         o->bytes == b->grab_resource.bytes && o->size == b->grab_resource.size &&
         b->grab_resource.file_extent_known && o->file_extent == b->grab_resource.file_extent &&
         o->source.owner == b->grab_resource.source.owner &&
         o->source.generation == b->grab_resource.source.generation;
}
/*Original3BD32C[10] ->11DA30. EM76 alone owns the2428/2430 borrow.*/
static gh_player_frame_status hurt_r700_native10_0011da30(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    SCORE,
    FIRST_DAMAGE,
    FIRST_RUMBLE,
    FOLLOW,
    CAMERA,
    SAMPLE,
    END,
    ROTATE,
    TRANSLATE,
    HIT,
    SCORE_HIT,
    DAMAGE_HIT,
    SOUND_HIT,
    FADE,
    PENALTY,
    RUMBLE
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  const gh_title_player_view *a = b->grab_attacker;
  uint32_t pc = 0;
  gh_player_frame_status z;
  if (!r700_player10_owner(b) || half(p + 0x2f4) != 0x1001 || p[0x2f6] > 3 || p[0x2f7])
    return fail(s, 0x11da30, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    static const uint8_t next[] = {DROP, FOLLOW, BIND, FOLLOW};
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
    if ((z = place_grab_001299f0(s, a, 0xbdeb1c43u, 0x3f81a9fcu)))
      return z;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    const unsigned phase = p[0x2f6], row = gh_r700_player10_row(phase), slot = phase ? 20 : 19;
    uint32_t target;
    if (!row || !elf_word(b, 0x43a4a0 + 4 * slot, &target) || target != (phase ? 0x23a4acu : 0x23a49cu) ||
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
    const gh_player_init_status status = b->initialize_motion(b->motion_context, &req, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    put(p + 0x15b0, 1);
    put(p + 0x15b4, 1);
    sh(p + 0x56e, 15);
    s->hurt_phase = SCORE;
  }
  if (s->hurt_phase == SCORE) {
    if ((z = damage_score_001fa280(s, p[0x2f6] ? 100 : -320)))
      return z;
    s->hurt_phase = p[0x2f6] ? FOLLOW : FIRST_DAMAGE;
    p[0x2f6]++;
  }
  if (s->hurt_phase == FIRST_DAMAGE) {
    volatile float power = number(w(a->bytes + 0x76c)) * 50.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    if ((int16_t)half(p + 0x54a) < 1)
      sh(p + 0x54a, 1);
    s->hurt_phase = FIRST_RUMBLE;
  }
  if (s->hurt_phase == FIRST_RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 0)))
      return z;
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    const uint16_t remaining = half(p + 0x56e);
    if (remaining) {
      float next[3], delta[3];
      memcpy(next, actor->alias_f0, 12);
      memcpy(delta, a->bytes + 0x550, 12);
      for (unsigned i = 0; i < 3; i++) {
        volatile float value = next[i] + delta[i];
        if (!isfinite(value))
          return fail(s, 0x11dbd4, GH_PLAYER_FRAME_NUMERIC);
        next[i] = value;
      }
      memcpy(actor->alias_f0, next, 12);
      sh(p + 0x56e, remaining - 1);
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
    s->hurt_phase = HIT;
  }
  if (s->hurt_phase == HIT) {
    if (!(half(p + 0x3ac) & 1u)) {
      put(p + 0x15b0, 1);
      return GH_PLAYER_FRAME_OK;
    }
    if (!w(p + 0x15b0))
      return GH_PLAYER_FRAME_OK;
    put(p + 0x15b0, 0);
    s->hurt_phase = SCORE_HIT;
  }
  if (s->hurt_phase == SCORE_HIT) {
    if ((z = damage_score_001fa280(s, -320)))
      return z;
    s->hurt_phase = DAMAGE_HIT;
  }
  if (s->hurt_phase == DAMAGE_HIT) {
    volatile float power = number(w(a->bytes + 0x76c)) * 50.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    s->hurt_phase = SOUND_HIT;
  }
  if (s->hurt_phase == SOUND_HIT) {
    if ((z = hurt_sound(s, (int16_t)half(p + 0x54a) > 0 ? 0xd7 : 0xd6)))
      return z;
    if ((int16_t)half(p + 0x54a) > 0)
      s->hurt_phase = RUMBLE;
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
    s->hurt_phase = RUMBLE;
  }
  if (s->hurt_phase == RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
  }
  return GH_PLAYER_FRAME_OK;
}
