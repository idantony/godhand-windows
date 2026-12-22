/* R804 paired throw. Preserve the live attacker and resume at the last completed call. */
static int em79_hold_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker_handle || b->grab_attacker_retired || !b->grab_attacker ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil ||
      !live.actor || &live.actor->view != b->grab_attacker)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *o = &e->resource;
  return e->b.init == b->init && live.model == &e->initialize.model.model && live.actor == &e->object &&
         e->handle == b->grab_attacker_handle && gh_em79_lender(e, b->work) &&
         o->bytes == b->grab_resource.bytes && o->size == b->grab_resource.size &&
         b->grab_resource.file_extent_known && o->file_extent == b->grab_resource.file_extent &&
         o->source.owner == b->grab_resource.source.owner &&
         o->source.generation == b->grab_resource.source.generation;
}
static gh_player_frame_status place_em79_throw(gh_game_player_frame *s)
{
  const gh_player_frame_bindings *b = &s->b;
  const gh_title_player_view *actor = &b->player->view, *attacker = b->grab_attacker;
  if (!actor->alias_f0 || !attacker->alias_f0)
    return fail(s, 0x11e748, GH_PLAYER_FRAME_UNSUPPORTED);
  uint8_t *p = actor->bytes;
  const float yaw = number(w(p + 0x104));
  float sn, cs, player_xyz[4], attacker_xyz[4], opposite;
  uint32_t pc = 0;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sn, &cs, GH_STATIC_BINARY32_REFERENCE, &pc))
    return fail(s, pc ? pc : 0x147988, GH_PLAYER_FRAME_UNSUPPORTED);
  volatile float reversed = yaw + number(0x40490fdb);
  if (gh_id_angle_reference_001f7d48(reversed, &opposite))
    return fail(s, 0x1f7d48, GH_PLAYER_FRAME_NUMERIC);
  const float stage_basis[16] = {cs, 0, -sn, 0, 0, 1, 0, 0, sn, 0, cs, 0, 0, number(0x3f8147ae), 0, 1};
  const float stage_offset[3] = {0, 0, number(0xc0333333)};
  if (gh_scene_at_apply_world_001508d8(stage_basis, stage_offset, player_xyz))
    return fail(s, 0x30a2b0, GH_PLAYER_FRAME_NUMERIC);
  const float pair_basis[16] = {
      cs, 0, -sn, 0, 0, 1, 0, 0, sn, 0, cs, 0, player_xyz[0], player_xyz[1], player_xyz[2], 1};
  const float attacker_offset[3] = {number(0xbe13f7cf), 0, number(0x3f7cc63f)};
  if (gh_scene_at_apply_world_001508d8(pair_basis, attacker_offset, attacker_xyz))
    return fail(s, 0x30a2b0, GH_PLAYER_FRAME_NUMERIC);
  memcpy(actor->alias_f0, player_xyz, 12);
  memcpy(attacker->alias_f0, attacker_xyz, 12);
  sf(attacker->bytes + 0x104, opposite);
  return GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status hurt_em79_0011e748(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    BONUS,
    CAMERA,
    SAMPLE,
    EXIT_CAMERA,
    ROTATE,
    TRANSLATE,
    CONTACT,
    DAMAGE,
    RUMBLE,
    VOICE,
    FADE,
    PENALTY
  };

  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  uint32_t pc = 0;
  if (!em79_hold_owner(b) || half(p + 0x2f4) != 0x1301 || p[0x2f6] > 3 || p[0x2f7])
    return fail(s, 0x11e748, GH_PLAYER_FRAME_UNSUPPORTED);
  const gh_title_player_view *a = b->grab_attacker;
  gh_player_frame_status z;
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x15f4, w(p + 0x15f4) | 0x2000u);
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;

    static const uint8_t steps[4] = {DROP, CAMERA, BIND, CAMERA};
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
    if ((z = place_em79_throw(s)))
      return z;
    s->hurt_phase = BIND;
  }

  if (s->hurt_phase == BIND) {
    unsigned phase = p[0x2f6], row = gh_em79_hold_row(phase), slot = phase ? 0x1a : 0x19;
    uint32_t target;
    if (!row || !elf_word(b, 0x43a4a0 + 4 * slot, &target) || target != 0x23a4fc + 16 * (slot - 0x19) ||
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
    sh(p + 0x56e, 60);
    put(p + 0x15b0, 1);
    put(p + 0x15b4, 0);
    s->hurt_phase = BONUS;
  }
  if (s->hurt_phase == BONUS) {
    if (p[0x2f6] == 2 && (z = damage_score_001fa280(s, -100)))
      return z;
    p[0x2f6]++;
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
    s->hurt_phase = ROTATE;
    if (s->motion_ended) {
      if (p[0x2f6] == 3 && (int16_t)half(p + 0x54a) <= 0)
        b->work->flags |= 8;
      else
        s->hurt_phase = EXIT_CAMERA;
    }
  }
  if (s->hurt_phase == EXIT_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->damage_camera_exit(b->damage_context, b, &pc)))
      return fail(s, pc ? pc : 0x124f60, z);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    put(p + 0x2f4, s->hurt_sample_phase == 1 ? 0 : 0x401);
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
    s->hurt_phase = CONTACT;
  }
  if (s->hurt_phase == CONTACT) {
    if (!(half(p + 0x3ac) & 1u) || w(p + 0x15b4))
      return GH_PLAYER_FRAME_OK;
    if ((z = damage_score_001fa280(s, s->hurt_sample_phase == 1 ? 160 : 320)))
      return z;
    put(p + 0x15b4, 1);
    s->hurt_phase = DAMAGE;
  }
  if (s->hurt_phase == DAMAGE) {
    volatile float power = number(w(a->bytes + 0x76c)) * (s->hurt_sample_phase == 1 ? 5.0f : 50.0f);
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    s->hurt_phase = RUMBLE;
  }
  if (s->hurt_phase == RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    if (s->hurt_sample_phase == 1)
      return GH_PLAYER_FRAME_OK;
    s->hurt_phase = VOICE;
  }
  if (s->hurt_phase == VOICE) {
    const int dead = (int16_t)half(p + 0x54a) < 1;
    if (dead)
      sh(p + 0x54a, 0);
    if ((z = hurt_sound(s, dead ? 0xd6 : 0xd7)))
      return z;
    if (!dead)
      return GH_PLAYER_FRAME_OK;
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
  }
  return GH_PLAYER_FRAME_OK;
}
