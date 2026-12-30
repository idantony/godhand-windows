/* PL00 01/1D and 01/1E share the resumable hold preparation and sample
 * tail. 1215C8 has its own borrowed row, score and input exit; only
 * 1212D0 owns the initial and interval HP debits. */
static int em64_hold_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker || b->grab_attacker_retired || !b->grab_attacker_handle ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil ||
      live.actor != &live.enemy202->entry.object ||
      live.model != &live.enemy202->entry.initialize.model.model || &live.actor->view != b->grab_attacker)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *r = &b->grab_resource;
  return e->b.init == b->init && e->handle == b->grab_attacker_handle &&
         gh_r602_em64_hold_lender(e, b->work) && r->bytes == e->resource.bytes &&
         r->size == e->resource.size && r->file_extent_known && r->file_extent == e->resource.file_extent &&
         r->source.owner == e->resource.source.owner &&
         r->source.owner_identity == e->resource.source.owner_identity &&
         r->source.generation == e->resource.source.generation;
}
static gh_player_frame_status em64_hold_damage(gh_game_player_frame *s, float multiplier)
{
  volatile float power = number(w(s->b.grab_attacker->bytes + 0x76c)) * multiplier;
  if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
    return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
  return damage_hp_0012c0f8(s, (int32_t)power);
}
static gh_player_frame_status hurt_em64_001212d0(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    INITIAL_HIT,
    INITIAL_RUMBLE,
    SCORE,
    FOLLOW,
    CAMERA,
    SAMPLE,
    EXIT_CAMERA,
    ROTATE,
    TRANSLATE,
    HIT15,
    RUMBLE15,
    HIT20,
    HIT20_DAMAGE,
    DEATH,
    DEATH_SCORE,
    RUMBLE20,
    DONE,
    INPUT,
    INPUT_EXIT
  };
  const gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  const int release = s->state_entry == 0x1215c8;
  const unsigned state = release ? 0x1e01u : 0x1d01u;
  const int committed_tail = release && s->hurt_phase >= ROTATE;
  if (!em64_hold_owner(b) || (!committed_tail && (half(p + 0x2f4) != state || p[0x2f6] > 1 || p[0x2f7])))
    return fail(s, release ? 0x1215c8 : 0x1212d0, GH_PLAYER_FRAME_UNSUPPORTED);
  gh_player_frame_status e;
  const gh_title_player_view *a = b->grab_attacker;
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    s->hurt_phase = p[0x2f6] ? FOLLOW : DROP;
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((e = drop_carried_prop_0012b928(s)))
      return e;
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    if ((e = place_grab_001299f0(s, a, release ? 0xbe83a29cu : 0xbe7381d8u,
                                       release ? 0x3fd2161eu : 0x3fc5288du)))
      return e;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    uint32_t target;
    const unsigned slot = release ? 0x2du : 0x2cu, row = release ? 0x33e4u : 0x33dcu;
    if (!elf_word(b, 0x43a4a0 + 4 * slot, &target) ||
        target != (release ? 0x23a810u : 0x23a800u) || !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_object_view *r = &b->grab_resource;
    if (!r->bytes || !r->file_extent_known || r->file_extent > r->size || r->file_extent < row + 8)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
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
    if (!release)
      put(p + 0x15b4, 1);
    sh(p + 0x56e, 15);
    s->hurt_phase = release ? SCORE : INITIAL_HIT;
  }
  if (s->hurt_phase == INITIAL_HIT) {
    if ((e = em64_hold_damage(s, 15.0f)))
      return e;
    s->hurt_phase = INITIAL_RUMBLE;
  }
  if (s->hurt_phase == INITIAL_RUMBLE) {
    if ((e = hurt_vibration_0012c348(s, 2)))
      return e;
    s->hurt_phase = SCORE;
  }
  if (s->hurt_phase == SCORE) {
    if ((e = damage_score_001fa280(s, release ? -100 : 320)))
      return e;
    ++p[0x2f6];
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    const unsigned count = half(p + 0x56e);
    if (count) {
      float delta[3], next[3];
      memcpy(delta, a->bytes + 0x550, 12);
      memcpy(next, b->player->view.alias_f0, 12);
      for (unsigned i = 0; i < 3; ++i) {
        next[i] = add(next[i], delta[i]);
        if (!isfinite(next[i]))
          return fail(s, release ? 0x121700 : 0x121438, GH_PLAYER_FRAME_NUMERIC);
      }
      sh(p + 0x56e, (uint16_t)(count - 1));
      memcpy(b->player->view.alias_f0, next, 12);
    }
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((e = b->grab_camera(b->motion_context, b->model, &pc)))
      return fail(s, pc ? pc : 0x124ec0, e);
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
    if ((e = b->advance_motion(b->motion_context, &req, &s->motion_ended, &pc)))
      return fail(s, pc ? pc : 0x157c18, e);
    s->hurt_phase = ROTATE;
    if (s->motion_ended) {
      if (!release && (int16_t)half(p + 0x54a) <= 0)
        b->work->flags |= 8u;
      else
        s->hurt_phase = EXIT_CAMERA;
    }
  }
  if (s->hurt_phase == EXIT_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((e = b->damage_camera_exit(b->damage_context, b, &pc)))
      return fail(s, pc ? pc : 0x124f60, e);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    put(p + 0x2f4, release ? 0 : 0x401);
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = TRANSLATE;
  }
  if (s->hurt_phase == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = release ? INPUT : HIT20;
    if (!release && !(half(p + 0x3ac) & 1u))
      put(p + 0x15b0, 1);
    else if (!release && w(p + 0x15b0)) {
      put(p + 0x15b0, 0);
      s->hurt_phase = HIT15;
    }
  }
  if (s->hurt_phase == HIT15) {
    if ((e = em64_hold_damage(s, 15.0f)))
      return e;
    s->hurt_phase = RUMBLE15;
  }
  if (s->hurt_phase == RUMBLE15) {
    if ((e = hurt_vibration_0012c348(s, 2)))
      return e;
    s->hurt_phase = HIT20;
  }
  if (s->hurt_phase == HIT20) {
    if (!(half(p + 0x3ac) & 2u)) {
      put(p + 0x15b4, 1);
      s->hurt_phase = DONE;
    } else if (!w(p + 0x15b4))
      s->hurt_phase = DONE;
    else {
      put(p + 0x15b4, 0);
      s->hurt_phase = HIT20_DAMAGE;
    }
  }
  if (s->hurt_phase == HIT20_DAMAGE) {
    if ((e = em64_hold_damage(s, 20.0f)))
      return e;
    s->hurt_phase = RUMBLE20;
    if ((int16_t)half(p + 0x54a) <= 0) {
      sh(p + 0x54a, 0);
      s->hurt_phase = DEATH;
    }
  }
  if (s->hurt_phase == DEATH) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((e = b->death_fade(b->damage_context, &pc)))
      return fail(s, pc ? pc : 0x2ca718, e);
    s->hurt_phase = DEATH_SCORE;
  }
  if (s->hurt_phase == DEATH_SCORE) {
    if ((e = damage_score_001fa280(s, 1000)))
      return e;
    sh(p + 0x434, half(p + 0x434) | 8u);
    s->hurt_phase = RUMBLE20;
  }
  if (s->hurt_phase == RUMBLE20) {
    if ((e = hurt_vibration_0012c348(s, 2)))
      return e;
    s->hurt_phase = DONE;
  }
  if (s->hurt_phase == INPUT) {
    if ((e = hurt_input_00123938(s)))
      return e;
    s->hurt_phase = s->input_result ? INPUT_EXIT : DONE;
  }
  if (s->hurt_phase == INPUT_EXIT) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((e = b->damage_camera_exit(b->damage_context, b, &pc)))
      return fail(s, pc ? pc : 0x124f60, e);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    s->hurt_phase = DONE;
  }
  return GH_PLAYER_FRAME_OK;
}
