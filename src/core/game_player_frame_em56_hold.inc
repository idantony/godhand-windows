/* 11FD10 drives the player side of an EM56 hold. Timeout and escape
 * each bind their own release motion before returning control. */
static gh_player_frame_status hurt_em56_hold_0011fd10(gh_game_player_frame *s)
{
  enum {
    ENTER = 1,
    CAMERA,
    PLACE,
    DRAW,
    BIND,
    CONFIG,
    FOLLOW,
    SAMPLE,
    ROTATE,
    TRANSLATE,
    VIBRATE,
    COUNTER,
    VIBRATE_ALT,
    TIMER,
    DAMAGE,
    HIT_DRAW,
    HIT_BIND,
    HIT_SAMPLE,
    HIT_ROTATE,
    HIT_TRANSLATE,
    HIT_VIBRATE,
    HIT_EFFECT,
    HIT_SOUND,
    RELEASE_PLACE,
    RELEASE_BIND,
    RELEASE_FOLLOW,
    RELEASE_CAMERA,
    RELEASE_EXIT,
    DIRECT_PLACE,
    DIRECT_BIND,
    DIRECT_CONFIG,
    DIRECT_INPUT,
    DIRECT_SOUND,
    DIRECT_PARTICLE_DRAW,
    DIRECT_PARTICLE_EFFECT
  };
  const gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  gh_enemy_ems_live live = {0};
  const gh_title_player_view *a = b->grab_attacker;
  if (!b->player->view.alias_f0 || !a || !a->bytes || !b->enemies || !b->grab_attacker_handle ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 ||
      live.actor != &live.enemy202->entry.object || a != &live.actor->view ||
      live.enemy202->entry.b.init != b->init || live.enemy202->entry.b.work != b->work ||
      !gh_r406_ranged_binding(&live.enemy202->motion.motion.b) || p[0x2f7] > 1 ||
      (a->bytes[0x2f5] == 0x5a && a->bytes[0x2f7] != p[0x2f7]))
    return fail(s, 0x11fd10, GH_PLAYER_FRAME_UNSUPPORTED);
  uint8_t *q = a->bytes;
  if (!s->hurt_phase) {
    p[0x648] = 30;
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    put(p + 0x640, b->grab_attacker_handle);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    s->hurt_sample_phase = p[0x2f6];
    if (!p[0x2f6])
      s->hurt_phase = CAMERA;
    else if (p[0x2f6] == 1)
      s->hurt_phase = FOLLOW;
    else if (p[0x2f6] == 2)
      s->hurt_phase = DIRECT_PLACE;
    else if (p[0x2f6] == 3)
      s->hurt_phase = DIRECT_INPUT;
    else if (p[0x2f6] == 4)
      s->hurt_phase = RELEASE_PLACE;
    else if (p[0x2f6] == 5)
      s->hurt_phase = RELEASE_FOLLOW;
    else
      return fail(s, 0x11fd10, GH_PLAYER_FRAME_UNSUPPORTED);
  }
  if (s->hurt_phase == DIRECT_PLACE || s->hurt_phase == RELEASE_PLACE) {
    const int release = s->hurt_phase == RELEASE_PLACE;
    const gh_player_frame_status z =
        place_grab_001299f0(s, a, 0xbdcccccdu, release ? 0x3fc00000u : 0x3f800000u);
    if (z)
      return z;
    s->hurt_phase = release ? RELEASE_BIND : DIRECT_BIND;
  }
  if (s->hurt_phase == DIRECT_BIND || s->hurt_phase == RELEASE_BIND) {
    const int release = s->hurt_phase == RELEASE_BIND;
    const size_t row = release ? (p[0x2f7] ? 0x6acu : 0x810u) : (p[0x2f7] ? 0x2c50u : 0x2c58u);
    const uint8_t *resource = release ? b->resource : b->grab_resource.bytes;
    const size_t extent = release ? b->resource_bytes : b->grab_resource.size;
    if (!resource || extent < row + 8 || !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request r = {.player = b->player,
                                        .model = b->model,
                                        .work = b->work,
                                        .resource = resource,
                                        .resource_bytes = extent,
                                        .motion_offset = w(resource + row),
                                        .sequence_candidate_offset = w(resource + row + 4),
                                        .release_previous_sequence = 1,
                                        .rate = b->rate,
                                        .blend_frames = release ? 3 : 0};
    const gh_player_init_status z = b->initialize_motion(b->motion_context, &r, &pc);
    if (z)
      return fail(s, pc ? pc : 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    if (release) {
      sh(p + 0x56e, 15);
      put(p + 0x54c, 0x40000000);
      p[0x2f6] = 5;
      s->hurt_sample_phase = 5;
      s->hurt_phase = RELEASE_FOLLOW;
    } else
      s->hurt_phase = DIRECT_CONFIG;
  }
  if (s->hurt_phase == DIRECT_CONFIG) {
    put(p + 0x15b0, 0);
    put(p + 0x15b8, 0);
    put(p + 0x15b4, 4);
    put(p + 0x1668, 10);
    put(p + 0x1660, 0);
    put(p + 0x1670, 0x2c);
    put(p + 0x1678, 0);
    sh(p + 0x1680, 10);
    put(p + 0x166c, 100);
    put(p + 0x1664, 0);
    put(p + 0x1674, 0x1d);
    put(p + 0x167c, 0);
    sh(p + 0x1682, 10);
    p[0x2f6] = 3;
    s->hurt_sample_phase = 3;
    s->hurt_phase = DIRECT_INPUT;
  }
  if (s->hurt_phase == DIRECT_INPUT) {
    put(p + 0x54c, 0x40a00000);
    p[0x648] = 30;
    if (!a->alias_f0)
      return fail(s, 0x124e68, GH_PLAYER_FRAME_UNSUPPORTED);
    float turn;
    const float yaw = number(w(p + 0x104));
    if (gh_player_target_angle_002da038(
            b->elf, b->elf_bytes, (const float *)(const void *)b->player->view.alias_f0,
            (const float *)(const void *)a->alias_f0, yaw, number(0x3ec90fdb), &turn, &pc))
      return fail(s, pc ? pc : 0x2a7498, GH_PLAYER_FRAME_UNSUPPORTED);
    float next;
    volatile float aimed = yaw + turn;
    if (gh_id_angle_reference_001f7d48(aimed, &next))
      return fail(s, 0x1f7d48, GH_PLAYER_FRAME_UNSUPPORTED);
    sf(p + 0x104, next);
    uint32_t cooldown = w(p + 0x15b8);
    if (cooldown)
      put(p + 0x15b8, --cooldown);
    int32_t count = (int32_t)w(p + 0x15b0) + 1, level = (int32_t)w(p + 0x15b4);
    put(p + 0x15b0, (uint32_t)count);
    if (w((const uint8_t *)b->work + 8) & 0xf0u) {
      static const uint8_t thresholds[] = {9, 8, 7, 6, 5, 4, 3, 2};
      const int goal = (unsigned)level < 8 ? thresholds[level] : 9;
      if (count < goal)
        level++;
      if (count > goal)
        level--;
      if (level < 0)
        level = 0;
      if (level > 7)
        level = 7;
      put(p + 0x15b4, (uint32_t)level);
      put(p + 0x15b0, 0);
      put(p + 0x15b8, 10);
    } else if ((int32_t)cooldown <= 0) {
      put(p + 0x15b8, 5);
      if (--level < 0)
        level = 0;
      put(p + 0x15b4, (uint32_t)level);
    }
    static const float speeds[] = {1, 1.25f, 1.5f, 1.75f, 2, 2.25f, 2.5f, 3};
    const float speed = (unsigned)level < 8 ? speeds[level] : 1;
    sf(p + 0x5a8, speed);
    sf(p + 0x444, (half(p + 0x434) & 4u) ? -speed : speed);
    s->hurt_phase = RELEASE_CAMERA;
  }
  if (s->hurt_phase == RELEASE_FOLLOW) {
    unsigned remaining = half(p + 0x56e);
    if (remaining) {
      float v[3];
      memcpy(v, b->player->view.alias_f0, 12);
      for (unsigned k = 0; k < 3; k++) {
        volatile float n = v[k] + number(w(q + 0x550 + k * 4));
        v[k] = n;
        if (!isfinite(v[k]))
          return fail(s, 0x120530, GH_PLAYER_FRAME_UNSUPPORTED);
      }
      memcpy(b->player->view.alias_f0, v, 12);
      sh(p + 0x56e, (uint16_t)(remaining - 1));
    }
    if ((int16_t)half(p + 0x56c))
      put(p + 0x54c, 0x40a00000);
    s->hurt_phase = RELEASE_CAMERA;
  }
  if (s->hurt_phase == RELEASE_CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status z = b->grab_camera(b->motion_context, b->model, &pc);
    if (z)
      return fail(s, pc ? pc : 0x124ec0, z);
    put(p + 0x15f4, w(p + 0x15f4) | 2u);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == CAMERA) {
    if (w(p + 0x15f4) & 2u) {
      if (!b->damage_camera_exit)
        return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
      const gh_player_frame_status z = b->damage_camera_exit(b->damage_context, b, &pc);
      if (z)
        return fail(s, pc ? pc : 0x124f60, z);
      put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    }
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status z = drop_carried_prop_0012b928(s);
    if (z)
      return z;
    z = place_grab_001299f0(s, a, 0xbdcccccdu, 0x3f800000u);
    if (z)
      return z;
    s->hurt_phase = DRAW;
  }
  if (s->hurt_phase == DRAW) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&b->init->random, &draw))
      return fail(s, 0x31cfe0, GH_PLAYER_FRAME_UNSUPPORTED);
    static const size_t rows[] = {0x140, 0x4dc, 0x4e4};
    s->idle_motion_word = rows[draw % 3u];
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    const size_t row = s->idle_motion_word;
    if (!b->resource || b->resource_bytes < row + 8 || !b->initialize_motion)
      return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request r = {.player = b->player,
                                        .model = b->model,
                                        .work = b->work,
                                        .resource = b->resource,
                                        .resource_bytes = b->resource_bytes,
                                        .motion_offset = w(b->resource + row),
                                        .sequence_candidate_offset = w(b->resource + row + 4),
                                        .release_previous_sequence = 1,
                                        .rate = b->rate};
    const gh_player_init_status z = b->initialize_motion(b->motion_context, &r, &pc);
    if (z)
      return fail(s, pc ? pc : 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = CONFIG;
  }
  if (s->hurt_phase == CONFIG) {
    sh(p + 0x56a, 5);
    sh(p + 0x56e, 15);
    sh(p + 0x56c, 0);
    p[0x2f6] = 1;
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    unsigned remaining = half(p + 0x56e);
    if (remaining) {
      float v[3];
      memcpy(v, b->player->view.alias_f0, 12);
      for (unsigned k = 0; k < 3; k++) {
        volatile float n = v[k] + number(w(q + 0x550 + k * 4));
        v[k] = n;
        if (!isfinite(v[k]))
          return fail(s, 0x11fea8, GH_PLAYER_FRAME_UNSUPPORTED);
      }
      memcpy(b->player->view.alias_f0, v, 12);
      sh(p + 0x56e, (uint16_t)(remaining - 1));
    }
    put(p + 0x54c, 0x40a00000u);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request r = {.player = b->player,
                                        .model = b->model,
                                        .work = b->work,
                                        .resource = b->resource,
                                        .resource_bytes = b->resource_bytes,
                                        .rate = b->rate};
    gh_player_frame_status z = b->advance_motion(b->motion_context, &r, &s->motion_ended, &pc);
    if (z)
      return fail(s, pc ? pc : 0x157c18, z);
    s->hurt_phase = (s->hurt_sample_phase == 5 && s->motion_ended) ? RELEASE_EXIT : ROTATE;
  }
  if (s->hurt_phase == RELEASE_EXIT) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status z = b->damage_camera_exit(b->damage_context, b, &pc);
    if (z)
      return fail(s, pc ? pc : 0x124f60, z);
    put(p + 0x15f4, w(p + 0x15f4) & ~2u);
    put(p + 0x2f4, 0);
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
    if (s->hurt_sample_phase == 5)
      return GH_PLAYER_FRAME_OK;
    if (s->hurt_sample_phase == 3) {
      if (!(half(p + 0x3ac) & 3u))
        return GH_PLAYER_FRAME_OK;
      s->hurt_phase = DIRECT_SOUND;
    } else
      s->hurt_phase = (half(q + 0x3ac) & 3u) ? HIT_DRAW : VIBRATE;
  }
  /*11FF0C resamples a new own PL00 clip before the part4 impact.
  * Private stages retain the one draw and the second sample on retry. */
  if (s->hurt_phase == HIT_DRAW) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&b->init->random, &draw))
      return fail(s, 0x31cfe0, GH_PLAYER_FRAME_UNSUPPORTED);
    static const size_t rows[] = {0x140, 0x4dc, 0x4e4};
    s->idle_motion_word = rows[draw % 3u];
    s->hurt_phase = HIT_BIND;
  }
  if (s->hurt_phase == HIT_BIND) {
    const size_t row = s->idle_motion_word;
    if (!b->resource || b->resource_bytes < row + 8 || !b->initialize_motion)
      return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request r = {.player = b->player,
                                        .model = b->model,
                                        .work = b->work,
                                        .resource = b->resource,
                                        .resource_bytes = b->resource_bytes,
                                        .motion_offset = w(b->resource + row),
                                        .sequence_candidate_offset = w(b->resource + row + 4),
                                        .release_previous_sequence = 1,
                                        .rate = b->rate};
    const gh_player_init_status z = b->initialize_motion(b->motion_context, &r, &pc);
    if (z)
      return fail(s, pc ? pc : 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = HIT_SAMPLE;
  }
  if (s->hurt_phase == HIT_SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request r = {.player = b->player,
                                        .model = b->model,
                                        .work = b->work,
                                        .resource = b->resource,
                                        .resource_bytes = b->resource_bytes,
                                        .rate = b->rate};
    const gh_player_frame_status z = b->advance_motion(b->motion_context, &r, &s->motion_ended, &pc);
    if (z)
      return fail(s, pc ? pc : 0x157c18, z);
    s->hurt_phase = HIT_ROTATE;
  }
  if (s->hurt_phase == HIT_ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = HIT_TRANSLATE;
  }
  if (s->hurt_phase == HIT_TRANSLATE) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = HIT_VIBRATE;
  }
  if (s->hurt_phase == HIT_VIBRATE) {
    const gh_player_frame_status z = hurt_vibration_0012c348(s, 0);
    if (z)
      return z;
    s->hurt_phase = HIT_EFFECT;
  }
  if (s->hurt_phase == HIT_EFFECT) {
    if (!b->model || !b->model->parts_ready)
      return fail(s, 0x14a038, GH_PLAYER_FRAME_UNSUPPORTED);
    if (b->model->part_count > 4) {
      if (!b->effect_create)
        return fail(s, 0x306838, GH_PLAYER_FRAME_UNSUPPORTED);
      const gh_player_frame_effect_request r = {.actor = &b->player->view,
                                                .kind = 0x10,
                                                .parameter_bits = 0x58,
                                                .argument3 = 4,
                                                .mode = UINT32_MAX,
                                                .selector = -1};
      const gh_player_frame_status z = b->effect_create(b->effect_context, &r, &pc);
      if (z)
        return fail(s, pc ? pc : 0x306838, z);
    }
    s->hurt_phase = HIT_SOUND;
  }
  if (s->hurt_phase == HIT_SOUND) {
    const gh_player_frame_status z = hurt_sound(s, 0xa);
    if (z)
      return z;
    s->hurt_phase = COUNTER;
  }
  if (s->hurt_phase == DIRECT_SOUND) {
    const gh_player_frame_status z = hurt_sound(s, 0x123);
    if (z)
      return z;
    s->hurt_phase = DIRECT_PARTICLE_DRAW;
  }
  if (s->hurt_phase == DIRECT_PARTICLE_DRAW) {
    gh_game_mt random = b->init->random;
    uint32_t draw[3];
    for (unsigned i = 0; i < 3; i++)
      if (gh_game_mt_next_0030f348(&random, draw + i))
        return fail(s, 0x31d020, GH_PLAYER_FRAME_UNSUPPORTED);
    float local[3], world[4];
    for (unsigned i = 0; i < 3; i++) {
      volatile float scaled = number(gh_frame_jitter_bits_0031d020_word(draw[i])) * 0.2f;
      local[i] = scaled;
    }
    {
      volatile float y = local[1] + 1.3f, z = local[2] + 0.6f;
      local[1] = y;
      local[2] = z;
    }
    if (gh_scene_at_apply_world_001508d8((const float *)(const void *)(p + 0x80), local, world))
      return fail(s, 0x30a2b0, GH_PLAYER_FRAME_UNSUPPORTED);
    for (unsigned i = 0; i < 3; i++) {
      if (!isfinite(world[i]))
        return fail(s, 0x30a2b0, GH_PLAYER_FRAME_UNSUPPORTED);
      memcpy(s->damage_position + i, world + i, 4);
    }
    b->init->random = random;
    s->hurt_phase = DIRECT_PARTICLE_EFFECT;
  }
  if (s->hurt_phase == DIRECT_PARTICLE_EFFECT) {
    if (!b->effect_create)
      return fail(s, 0x306838, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_effect_request r = {
        .actor = &b->player->view, .kind = 0x40, .argument3 = 0x40, .mode = UINT32_MAX, .selector = -1};
    const gh_player_frame_status z = b->effect_create(b->effect_context, &r, &pc);
    if (z)
      return fail(s, pc ? pc : 0x306838, z);
    return GH_PLAYER_FRAME_OK;
  }
  if (s->hurt_phase == VIBRATE) {
    gh_player_frame_status z = hurt_vibration_0012c348(s, 0);
    if (z)
      return z;
    s->hurt_phase = COUNTER;
  }
  if (s->hurt_phase == COUNTER) {
    if (half(p + 0x3ac) & 1u) {
      if (w(p + 0x15b4)) {
        put(p + 0x15b4, 0);
        s->hurt_phase = VIBRATE_ALT;
      } else
        s->hurt_phase = TIMER;
    } else {
      put(p + 0x15b4, 1);
      s->hurt_phase = TIMER;
    }
  }
  if (s->hurt_phase == VIBRATE_ALT) {
    const gh_player_frame_status z = hurt_vibration_0012c348(s, 2);
    if (z)
      return z;
    s->hurt_phase = TIMER;
  }
  if (s->hurt_phase == TIMER) {
    const uint16_t count = (uint16_t)(half(p + 0x56a) - 1);
    sh(p + 0x56a, count);
    if ((int16_t)count > 0)
      return GH_PLAYER_FRAME_OK;
    sh(p + 0x56a, 10);
    s->hurt_phase = DAMAGE;
  }
  if (s->hurt_phase == DAMAGE) {
    volatile float scaled = number(w(q + 0x76c)) * 12.0f;
    if (!isfinite(scaled) || scaled >= 2147483648.0f || scaled < -2147483648.0f)
      return fail(s, 0x120098, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status z = damage_hp_0012c0f8(s, (int32_t)nearbyintf(scaled));
    if (z)
      return z;
    return GH_PLAYER_FRAME_OK;
  }
  return GH_PLAYER_FRAME_OK;
}
