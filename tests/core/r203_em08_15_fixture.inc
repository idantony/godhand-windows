/* Use the genuine R203 app12 registered actor and actual MD2.
 * Audio is isolated here; each request must still match its original SEQ. */
static gh_actor_motion_status r203_em08_15_test_sound(void *context, const gh_motion_sound_request *q,
                                                      uint32_t *handle, uint32_t *pc)
{
  (void)context;
  const gh_actor_motion *m = q ? q->sequence_owner : NULL;
  C(q && m && q->model && m == q->model->motion_owner && gh_actor_motion_r203_em08_binding(&m->b) &&
    m->motion.offset == word(m->b.resource + 0x15dc) && m->sequence_offset == word(m->b.resource + 0x15e0));
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const unsigned count = (unsigned)(seq[14] | (unsigned)seq[15] << 8),
                 off = (unsigned)(seq[12] | (unsigned)seq[13] << 8);
  C(seq[0x1a] == 1 && q->sequence_record_index < count && off >= 32 &&
    m->sequence_offset + off + count * 12 <= m->b.resource_bytes);
  const uint8_t *r = seq + off + 12 * q->sequence_record_index;
  C(!memcmp(q->sequence_record, r, 12) && q->bank == r[8] &&
    (unsigned short)q->program == (unsigned)(r[2] | (unsigned)r[3] << 8) + (r[8] & 0x30u) * 16u);
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static void verify_r203_em08_15(gh_enemy_actor *a, const gh_enemy_actor_bindings *b, const gh_bundle *room,
                                gh_scene_nearcheck *nav, gh_scene_at_manager *areas,
                                const gh_object_opacity_environment *opacity, gh_title_player_view *player,
                                const void *elf, size_t elf_size)
{
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = a->entry.object.view.bytes;
  gh_game_init_state *init = b->entry.init;
  gh_game_effects *effects = b->entry.effects;
  const gh_actor_motion old = *m;
  const gh_enemy_timers timers = a->timers;
  const gh_game_mt old_mt = init->random;
  const size_t bytes = a->entry.object.view.size;
  uint8_t *raw = malloc(bytes);
  C(raw);
  memcpy(raw, p, bytes);
  uint8_t player_position[16], player_target[12];
  memcpy(player_position, player->alias_f0, 16);
  memcpy(player_target, player->bytes + 0x630, 12);
  const uint32_t tick = word((const uint8_t *)b->entry.work + 0x210);
  const uint16_t old_heat =
      (uint16_t)(b->entry.save.bytes[0x1c] | (unsigned)b->entry.save.bytes[0x1d] << 8);
  gh_effect_release_bindings storage = {effects,
                                        effects->esp_storage,
                                        effects->emitter_storage,
                                        effects->esp_storage_bytes,
                                        effects->emitter_storage_bytes,
                                        gh_effect_create_actor_match,
                                        effects};
  const gh_effect_create_bindings impact = {.storage = storage,
                                            .work = b->entry.work,
                                            .random = &init->random,
                                            .model = m->b.model,
                                            .atan_coeff = b->atan_coeff};
  gh_display_state display = {0};
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0, pc = 0;
  C(!gh_display_state_from_elf(&display, elf, elf_size) &&
    !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
  const gh_camera_projection_display screen = {&display.screen_width, &display.screen_height_bits,
                                               &display.pixel_aspect_bits, &display.initialized,
                                               GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  /* Arrival leaves eye==target. Use an actual finite view for this FX test,
   * preserving the caller's camera and active identity. */
  gh_game_pl_camera camera = *opacity->camera;
  float eye[3], target[3];
  memcpy(target, a->entry.object.view.alias_f0, 12);
  memcpy(eye, target, 12);
  eye[1] += 2;
  eye[2] += 5;
  memcpy(camera.fields + 0x200, eye, 12);
  memcpy(camera.fields + 0x210, target, 12);
  gh_object_opacity_environment own_opacity = *opacity;
  own_opacity.camera = &camera;
  C(!gh_game_camera_project_00138740(&camera, &screen, &pc));
  C(!gh_effect_create_bind_trail_pools(effects, b->entry.pools));
  const gh_effects_frame_bindings fx = {.storage = storage,
                                        .work = b->entry.work,
                                        .init = init,
                                        .globals = &r203_test_fx_globals,
                                        .profile = &profile,
                                        .clock = r203_evade_clock,
                                        .clock_context = &clock,
                                        .atan_coeff = b->atan_coeff,
                                        .actors = b->actors,
                                        .current_player = player,
                                        .camera = &camera,
                                        .display = &display,
                                        .policy = GH_STATIC_BINARY32_REFERENCE};
  for (unsigned mirror = 0; mirror < 2; mirror++) {
    memcpy(p, raw, bytes);
    *m = old;
    a->timers = timers;
    init->random = old_mt;
    b->entry.save.bytes[0x1c] = b->entry.save.bytes[0x1d] = 0;
    p[0x17c3] = (uint8_t)mirror;
    /* Walk currently certifies mirror0; mirror1 retains the supported
     * own punch C1. The real selector still releases/reopens that C1. */
    put(p + 0x2f4, mirror ? 0x1500 : 0x1300);
    m->b.effect = stage2_release_weapon_effect;
    m->b.context = &storage;
    m->b.sound = r203_em08_15_test_sound;
    gh_actor_motion_call walk = {0};
    const size_t source_row = mirror ? 0x15dc : 0x1578;
    C(!gh_actor_motion_call_open_parameters_002a8578(&walk, m, &m->b, word(m->b.resource + source_row),
                                                     word(m->b.resource + source_row + 4), 0, 10,
                                                     (uint16_t)(2 * mirror), 1) &&
      !gh_actor_motion_call_step_002a8578(&walk) && walk.complete);
    put(p + 0x2f4, 0x1500);
    put(p + 0x700, 0);
    p[0x570] = 1;
    p[0x571] = 0;
    float close[4];
    memcpy(close, a->entry.object.view.alias_f0, 16);
    close[0] += .5f;
    memcpy(player->alias_f0, close, 16);
    memcpy(player->bytes + 0x630, close, 12);
    unsigned moves = 0, gives = 0, types = 0;
    for (unsigned frame = 0; frame < 80; frame++) {
      put((uint8_t *)b->entry.work + 0x210, tick + frame + 1);
      gh_enemy202_move move = {0};
      C(!gh_enemy202_move_bind_navigation(&move, nav) &&
        !gh_enemy202_move_bind_scene_jump(&move, areas, room) &&
        !gh_enemy202_move_bind_opacity(&move, &own_opacity) &&
        !gh_enemy202_move_bind_player_aux_698(&move, NULL));
      if (!frame) {
        const gh_game_mt before = init->random;
        C(gh_enemy202_move_00208be0(&move, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          move.frontier == 0x306528 && !memcmp(&before, &init->random, sizeof(before)));
        C(move.reaction_resource_offset == 0x15dc && m->original_call.complete &&
          m->original_call.release_previous && m->original_call.motion_offset == 0x28cbc0 &&
          m->original_call.candidate_offset == 0x28e000 && m->original_call.blend_frames == 10 &&
          m->original_call.flags == 2 * mirror);
        const gh_actor_motion bound = *m;
        const uint64_t generation = a->entry.resource.source.generation;
        const uint32_t queue = word(p + 0x3b8), placement = a->entry.request.flags;
        C(gh_effect_registered_r203_evade_record(m->b.model, &a->entry.object.view));
        for (unsigned bad = 0; bad < 8; bad++) {
          if (!bad)
            m->original_call.candidate_offset++;
          if (bad == 1)
            m->original_call.release_previous = 0;
          if (bad == 2)
            a->entry.resource.source.generation++;
          if (bad == 3)
            put(p + 0x3b8, 0x5ff);
          if (bad == 4)
            m->sequence_time = 4;
          if (bad == 5)
            m->sequence_window = 0;
          if (bad == 6)
            p[0x17c3] = (uint8_t)(1 - mirror);
          if (bad == 7)
            a->entry.request.flags ^= 8;
          C(!gh_effect_registered_r203_evade_record(m->b.model, &a->entry.object.view) &&
            !memcmp(&before, &init->random, sizeof(before)));
          *m = bound;
          a->entry.resource.source.generation = generation;
          put(p + 0x3b8, queue);
          p[0x17c3] = (uint8_t)mirror;
          a->entry.request.flags = placement;
        }
        uint8_t *held = malloc(bytes);
        C(held);
        memcpy(held, p, bytes);
        C(gh_enemy202_move_00208be0(&move, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
          move.frontier == 0x306528 && !memcmp(held, p, bytes) &&
          !memcmp(&before, &init->random, sizeof(before)));
        free(held);
      }
      C(!gh_enemy202_move_bind_impact(&move, &impact));
      const gh_game_mt before = init->random;
      const gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, player, elf, elf_size);
      if (status)
        fprintf(stderr, "EM08 15 mirror%u frame%u e%u pc%X stage%u state%X\n", mirror, frame, status,
                move.frontier, move.substate67_stage, word(p + 0x2f4));
      C(!status && move.original_returned && !memcmp(&before, &init->random, sizeof(before)));
      moves++;
      if (!frame) {
        unsigned found = 0;
        for (unsigned i = 0; i < 256; i++) {
          gh_effect_emitter_view v = {0};
          if (gh_effect_create_emitter_at(effects, i, &v) || v.actor != &a->entry.object.view ||
              word(v.payload + 0x18c) != 0x6e0058)
            continue;
          C(gh_effect_em00_attack_emitter_is_bound(&v) && v.part == m->b.model->parts + 16);
          found++;
          gh_effect_emitter_view wrong = v;
          wrong.serial++;
          C(!gh_effect_em00_attack_emitter_is_bound(&wrong));
        }
        C(found == 4);
      }
      if (word(p + 0x3ac) & 3) {
        gives++;
        /* The genuine app12 EM08 retains its original power multiplier,
         * unlike R202's escort used by the earlier component regression. */
        C(word(p + 0x76c) == 0x4019999au && !word(p + 0x16ec));
        C((word(a->hitareas.units[4].bytes + 0x44) >> 16) == 0x37 &&
          word(a->hitareas.units[4].bytes + 0x4c) == 48);
      }
      gh_game_effects_frame step = {0};
      const gh_effect_status updated = gh_game_effects_frame_update_0030f228(&step, &fx);
      if (updated)
        fprintf(stderr, "EM08 6E FX mirror%u frame%u e%u pc%X\n", mirror, frame, updated, step.frontier);
      C(!updated);
      for (unsigned i = 0; i < 1024; i++) {
        gh_effect_esp_view v = {0};
        if (gh_effect_create_esp_at(effects, i, &v) || v.actor != &a->entry.object.view)
          continue;
        C(gh_effect_attack_esp_is_bound(effects, &v));
        types |= 1u << v.type;
      }
      if (word(p + 0x2f4) != 0x11500)
        break;
    }
    C(moves < 80 && gives &&
      (types & ((1u << 0) | (1u << 9) | (1u << 0x12))) == ((1u << 0) | (1u << 9) | (1u << 0x12)));
    /* These captured sources remain valid after the actor's AI/HP change. */
    put(p + 0x548, word(p + 0x548) & 65535u);
    put(p + 0x2f4, 0);
    unsigned released = 0;
    C(!gh_game_effect_release_00306200(&storage, &a->entry.object.view, 0, 2, &pc, &released));
    int refs = 1;
    for (unsigned age = 0; age < 200 && refs; age++) {
      gh_game_effects_frame step = {0};
      C(!gh_game_effects_frame_update_0030f228(&step, &fx) &&
        !gh_effect_create_actor_has_live_refs(effects, &a->entry.object.view, &refs));
    }
    C(!refs);
  }
  memcpy(p, raw, bytes);
  *m = old;
  a->timers = timers;
  init->random = old_mt;
  free(raw);
  memcpy(player->alias_f0, player_position, 16);
  memcpy(player->bytes + 0x630, player_target, 12);
  b->entry.save.bytes[0x1c] = (uint8_t)old_heat;
  b->entry.save.bytes[0x1d] = (uint8_t)(old_heat >> 8);
  put((uint8_t *)b->entry.work + 0x210, tick);
  puts(
      "PASS R203 EM08 actual15DC C1/fullMove rotation+translation/Give37/end2705D8/both mirrors/8 producer negatives/pause retry/4 native58:6E+ESP00+09+12/mode2 retirement");
}
