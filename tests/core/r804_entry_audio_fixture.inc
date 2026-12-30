static unsigned r804_four_seen, r804_44_seen;
/* Genuine R804 EMS/native model, original entrance, locomotion and attack C1s. */
static gh_voice_status r804_audio_request(r400_wake_rig *r, const gh_motion_sound_request *q,
                                          uint32_t *handle)
{
  gh_sequence_sound_proof proof = {0};
  const int core = q->bank == 0 && gh_actor_motion_sequence_sound_proof(q, &proof) && proof.bank == 0;
  return gh_se_voice_request_attached_sequence_resolved(
      r->voices, r, q, q->model, -1, core ? 0 : (int16_t)r->bank, q->program, q->argument7,
      (int32_t)q->argument8, r400_wake_env, r, r400_wake_draw, r, handle, q, r->banks);
}
static gh_actor_motion_status r804_audio_voice(void *opaque, const gh_motion_sound_request *q,
                                               uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  gh_sequence_sound_proof normalized = {0};
  const int mapped = q->bank == 0 && q->sequence_owner &&
                     gh_actor_motion_sequence_sound_proof(q, &normalized) && normalized.bank == 1;
  const int entrance_core = r->actor->entry.b.work->room == 0x804 && q->bank == 0 &&
                            (q->program == 0x8d || q->program == 0x8e || q->program == 0x83 ||
                             q->program == 0x84 || q->program == 0x87);
  if (q->bank != 1 && !mapped && !entrance_core)
    return GH_ACTOR_MOTION_OK; /* Unrelated CORE cues are outside this local PCM fixture. */
  const int direct = !q->sequence_owner;
  gh_actor_motion *m = &r->actor->motion.motion;
  const gh_game_mt random = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  const uint64_t generation = r->actor->entry.resource.source.generation;
  const int legacy_direct = entrance_core || q->program == 44 || q->program == 46;
  for (unsigned bad = 0; bad < (legacy_direct ? 0u : 2u); bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    else
      r->actor->entry.resource.source.generation++;
    uint32_t denied = 0;
    gh_voice_status refused = r804_audio_request(r, q, &denied);
    if (!refused || denied)
      fprintf(stderr, "negative dep%X program%d direct%d bad%u status%d handle%u\n",
              word(r->actor->entry.object.view.bytes + 0x564), q->program, direct, bad, refused, denied);
    C(refused != GH_VOICE_OK && !denied);
    C(!gh_se_voice_abort_attached_owner(r->voices, r));
    m->original_call.candidate_offset = candidate;
    r->actor->entry.resource.source.generation = generation;
    r->actor->entry.b.init->random = random;
    r->draws = draws;
  }
  gh_voice_status status = r804_audio_request(r, q, handle);
  if (status)
    fprintf(stderr, "R804 audio R%X stamp%u dep%X state%X program%d direct%d pc%X status%d\n",
            r->actor->entry.b.work->room, r->actor->entry.request.entry_number,
            word(r->actor->entry.object.view.bytes + 0x564),
            word(r->actor->entry.object.view.bytes + 0x2f4), q->program, direct,
            gh_se_voice_frontier(r->voices), status);
  C(!status && *handle);
  gh_se_voice_info info;
  uint8_t descriptor[48];
  gh_sound_span sample, tail;
  C(!gh_se_voice_query(r->voices, *handle, &info) && info.pending && info.frames &&
    !gh_audio_get_program(r->audio, info.bank, info.program, 0, descriptor) &&
    !gh_audio_sample_at(r->audio, info.bank, (int16_t)(descriptor[4] | (unsigned)descriptor[5] << 8),
                        &sample, &tail) &&
    info.rate == word(sample.data + 4));
  if (q->program == 4)
    r804_four_seen |= 1u << (unsigned)(info.program - 4);
  if (q->program == 44)
    r804_44_seen |= 1u << (unsigned)(info.program - 44);
  if (!legacy_direct) {
    r->actor->entry.resource.source.generation++;
    C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
    r->actor->entry.resource.source.generation--;
  }
  uint8_t *p = r->actor->entry.object.view.bytes;
  const uint32_t state = word(p + 0x2f4);
  put(p + 0x2f4, 0);
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, *handle, &info) && !info.pending &&
    info.native_voice);
  put(p + 0x2f4, state);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->pcm++;
  return direct ? GH_ACTOR_MOTION_BUSY : GH_ACTOR_MOTION_OK;
}
static void r804_audio_case(r400_wake_rig *r, const gh_actor_motion_bindings *b, unsigned row,
                            unsigned state, unsigned blend, unsigned release, unsigned hot,
                            unsigned frame_limit)
{
  gh_enemy_actor *a = r->actor;
  uint8_t *p = a->entry.object.view.bytes;
  const unsigned mirror = a->entry.b.work->room == 0x803 ? ((a->entry.request.flags >> 29) & 1u) : 0;
  put(p + 0x2f4, state);
  p[0x17c3] = (uint8_t)mirror;
  gh_actor_motion_call c = {0};
  const gh_actor_motion_status opened = gh_actor_motion_call_open_parameters_002a8578(
      &c, &a->motion.motion, b, word(b->resource + row),
      word(b->resource + row + ((row == 0xcc8 || row == 0x908) ? 8u : 4u) + 4 * hot), 0, blend,
      (uint16_t)(2u * mirror), (int)release);
  const gh_actor_motion_status stepped = opened ? opened : gh_actor_motion_call_step_002a8578(&c);
  if (opened || stepped)
    fprintf(stderr, "R804 bind R%X dep%X row%X state%X hot%u release%u pc%X status%d/%d\n",
            a->entry.b.work->room, word(p + 0x564), row, state, hot, release, c.frontier, opened, stepped);
  C(!opened && !stepped && c.complete);
  p[0x2f6] = row==0x2120?3:1;
  for (unsigned frame = 0; frame < frame_limit; frame++) {
    int ended = 0;
    uint32_t pc = 0;
    gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(&a->motion.motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      fprintf(stderr, "R804 sample R%X dep%X row%X frame%u pc%X status%d\n", a->entry.b.work->room,
              word(p + 0x564), row, frame, pc, status);
    C(!status);
    if (ended)
      break;
  }
}
static void verify_r804_audio_run(gh_disc *disc, gh_enemy_actor *a)
{
  const unsigned room = a->entry.b.work->room, dep = word(a->entry.object.view.bytes + 0x564);
  C(room == 0x804 && dep == 0x279);
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *p = a->entry.object.view.bytes, *raw = malloc(a->entry.object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, a->entry.object.view.size);
  const gh_game_mt random = a->entry.b.init->random;
  r400_wake_rig rig = {.actor = a};
  gh_dvd_jobs_init(&rig.dvd, disc);
  C(!gh_audio_registry_create(&rig.audio) && !gh_audio_startup_load(rig.audio, disc) &&
    !gh_sound_control_from_startup(&rig.control, disc, rig.audio));
  int32_t native = 0;
  gh_se_mix mix;
  C(!gh_audio_output_create(&rig.output, &native) && !gh_audio_output_set_gain(rig.output, 0) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(rig.audio, rig.output, &mix, &rig.voices) &&
    !gh_se_voice_bind_pitch_reference(rig.voices, disc));
  const gh_enemy_se_bindings sb = {.control = &rig.control,
                                   .registry = rig.audio,
                                   .disc = disc,
                                   .dvd = &rig.dvd,
                                   .default_heap = a->entry.b.room_heap,
                                   .room_heap = a->entry.b.room_heap,
                                   .voices = rig.voices};
  C(!gh_enemy_se_banks_from_startup(&sb, &rig.banks));
  gh_boot_work loading = *a->entry.b.work;
  put((uint8_t *)&loading + 0x5e4, word((uint8_t *)&loading + 0x5e4) & ~0x20000000u);
  int ready = 0;
  C(!gh_enemy_se_request_002cb278(rig.banks, &loading, (int32_t)dep, &rig.bank) && rig.bank > 0);
  for (unsigned poll = 0; poll < 32 && !ready; poll++)
    C(!gh_dvd_pump(&rig.dvd) && !gh_enemy_se_banks_update_002cf440(rig.banks) &&
      !gh_enemy_se_ready_002cb778(rig.banks, rig.bank, &ready));
  C(ready);
  a->entry.b.banks = rig.banks;
  a->b.entry.banks = rig.banks;
  gh_game_effects *effects = a->entry.b.effects;
  const gh_effect_release_bindings release = {.effects = effects,
                                              .esp = effects->esp_storage,
                                              .emitters = effects->emitter_storage,
                                              .esp_bytes = effects->esp_storage_bytes,
                                              .emitter_bytes = effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = effects};
  gh_actor_motion_bindings b = a->motion.motion.b;
  b.sound = r804_audio_voice;
  b.sound_context = &rig;
  b.effect = stage2_release_weapon_effect;
  b.context = (void *)&release;
  r804_audio_case(&rig, &b, 0x2148, 0x9800, 0, 1, 0, 320);
  C(rig.pcm == 12);
  static const unsigned rows[] = {0x1fb0, 0x1fb8, 0x1fb8, 0x1fc8}, states[] = {0, 0, 0x500, 0x600};
  for (unsigned i = 0; i < 4; i++) {
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    const unsigned before = rig.pcm;
    r804_audio_case(&rig, &b, rows[i], states[i], 10, 1, 0, 130);
    C(i ? rig.pcm > before : rig.pcm == before);
  }

  /* Both 214298 signs have two normalized footstep records. Test the
   * alternate turn selector with its real five-frame blend as well. */
  for (unsigned side = 0; side < 2; ++side) {
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    const unsigned before = rig.pcm;
    r804_audio_case(&rig, &b, 0x1fe4 + side * 8, 0x800 | (side << 24), 5, 1, 0, 29);
    C(rig.pcm == before + 2);
  }

  r804_four_seen = 0;
  r804_44_seen = 0;
  static const unsigned strikes[] = {0x2018, 0xcc8, 0x908};
  for (unsigned i = 0; i < 3; i++)
    for (unsigned hot = 0; hot < 2; hot++) {
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      const unsigned before = rig.pcm;
      r804_audio_case(&rig, &b, strikes[i], 0x1500, 10, 1, hot, 160);
      C(rig.pcm > before);
    }
  for (unsigned seed = 0; seed < 16 && (r804_four_seen != 3u || r804_44_seen != 7u); seed++) {
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    gh_game_mt_seed_0030f2b0(&a->entry.b.init->random, seed);
    r804_audio_case(&rig, &b, 0x2018, 0x1500, 10, 1, 0, 160);
  }
  C(r804_four_seen == 3u && r804_44_seen == 7u);
  /* Both paired clips. The footstep uses CORE AA and resolves to SE78 local17.
   * r804_audio_voice also probes stale calls and owner generations. */
  for (unsigned phase = 0; phase < 2; phase++) {
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    const unsigned before = rig.pcm;
    r804_audio_case(&rig, &b, phase ? 0x2120 : 0x2118, phase ? 0x25600 : 0x5600, 0, 1, 0, 190);
    C(rig.pcm - before == (phase ? 2 : 6));
  }
  C(!gh_enemy_se_banks_destroy(rig.banks));

  gh_se_voice_destroy(rig.voices);
  gh_audio_output_destroy(rig.output);
  gh_audio_registry_destroy(rig.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  a->entry.b.init->random = random;
  free(raw);
  free(old);
  puts(
      "PASS R804 real EMS/native EM79 C1 entrance: all12 entrance voices and original idle/walk/reverse C1s, local6/local17 boundaries, CORE8D/8E/83/84, all three normal/Heat15 strikes and all4/5,44/45/46 samples, deferred PCM and balanced bank owner.");
}
static void verify_r804_audio_fixture(gh_disc *disc, const uint8_t *elf, size_t elf_bytes, unsigned room_id,
                                      unsigned kind)
{
  char path[40];
  snprintf(path, sizeof(path), "st%u/r%03x.dat", room_id >> 8, room_id);
  size_t rn, en, ln;
  uint8_t *rd = load(disc, path, &rn);
  snprintf(path, sizeof(path), "em/em%02x.dat", kind - 0x200);
  uint8_t *em = load(disc, path, &en), *language = load(disc, "etc/core_usa.bin", &ln);
  const uint64_t em_hash = hash(em, en), room_hash = hash(rd, rn);
  gh_bundle bundle, lang;
  gh_bundle_entry ems, idd;
  C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems));
  gh_heap *heap;
  gh_room_pools pools = {0};
  C(!gh_heap_create(64 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &bundle, heap));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t cold_pc = 0;
  C(!gh_hitarea_objects_construct_001fde00(init, &cold_pc));
  uint8_t save_data[GH_CORE_SAVE_BYTES] = {0}, scenario = 0, serial = 0, stop = 0, state = 0;
  float rate = 1;
  gh_core_save_view save = {save_data, sizeof(save_data)};
  gh_boot_work work = {.room = (uint16_t)room_id, .phase569 = 2, .canonical_rate574 = 1};
  C(!gh_core_save_system_init(save) && !gh_game_init_002a5b18(init, &work, &state, &rate, save));
  put((uint8_t *)&work + 0x5e4, 0x20000000);
  work.canonical_rate574 = 1;
  gh_game_prepare prepare = {0};
  gh_room_state room = {0};
  gh_em_scene_placements placements = {.stop_flag = &stop};
  int loaded = 0;
  C(!gh_game_prepare_002a5d40(&prepare, save, (uint16_t)room_id, &state) &&
    !gh_room_state_select_002bebc8(&prepare, (uint16_t)room_id, 0, &room) &&
    !gh_em_scene_load_native_00294b98(&placements, &room, &ems, &work, 0,
                                      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &loaded) &&
    loaded);
  gh_enemy_request request = {0};
  int spawn = 0;
  int16_t hp = 0;
  uint32_t pc = 0;
  C(!gh_enemy_request_from_room_00294ca0(&room, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &request, &spawn,
                                         &hp, &pc) &&
    spawn && request.object_kind == kind && gh_enemy_is_cem00_placement(&request, (uint16_t)room_id));
  gh_stage_slots gs = {0}, rs = {0};
  gh_game_objects *global, *objects;
  int added = 0;
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &objects) &&
    !gh_stage_slots_reset(&gs, heap) && !gh_stage_slots_reset(&rs, heap));
  C(!gh_game_objects_add_pinned_001fece0(objects, kind, em, en, &added) && added &&
    !gh_game_objects_set_file_extent(objects, kind, em, en));
  gh_id_state *ids = calloc(1, sizeof(*ids));
  gh_id_runtime *id_runtime = NULL;
  gh_game_cockpit *cockpit = NULL;
  C(ids && !gh_bundle_open(language, ln, &lang) && !gh_id_find_language_data(&lang, &idd) &&
    !gh_id_system_init_002acc70(ids, &idd) && !gh_id_runtime_create(ids, 1, &id_runtime) &&
    !gh_id_runtime_set_path_policy(id_runtime, GH_ID_PATH_REFERENCE_NEAREST) &&
    !gh_game_cockpit_create(id_runtime, ids, &init->random, &cockpit) &&
    !gh_game_cockpit_initialize_00140c88(cockpit, save));
  uint32_t fog = 0;
  gh_enemy_entry_bindings b = {.init = init,
                               .pools = &pools,
                               .global_objects = global,
                               .room_objects = objects,
                               .work = &work,
                               .room_heap = heap,
                               .packet_heap = heap,
                               .fog_rgb = &fog,
                               .save = save,
                               .scenario14 = &scenario,
                               .factory_serial = &serial,
                               .policy = GH_STATIC_BINARY32_REFERENCE,
                               .boot_elf = elf,
                               .boot_elf_bytes = elf_bytes};
  size_t cn;
  uint8_t *core = load(disc, "etc/core.dat", &cn);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  C(effects && esp && emit &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, cn, &bundle));
  b.effects = effects;
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elf_bytes));
  gh_effect_create_bindings fx = {
      .storage = {effects, esp, emit, 0x100180, 0x26060, gh_effect_create_actor_match, effects},
      .work = &work,
      .random = &init->random};
  gh_game_scene_tables actors = {0};
  gh_game_math_globals math = {0};
  gh_camera_envelope camera = {0};
  gh_enemy_node_names names = {0};
  C(!gh_scene_actors_0012e670(&actors, &bundle) && !gh_game_math_globals_from_elf(&math, elf, elf_bytes) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff) &&
    !gh_game_camera_envelope_from_elf(&camera, elf, elf_bytes, &pc) &&
    !gh_enemy_node_names_from_elf(&names, elf, elf_bytes));
  gh_collision_pairs pairs = {0};
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_collision_scroll_mutation scroll = {0};
  gh_enemy_actor_bindings bindings = {.entry = b,
                                      .cockpit = cockpit,
                                      .ik = &ik,
                                      .canonical_rate = &work.canonical_rate574,
                                      .spawn_effect = &fx,
                                      .numeric_policy = GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                      .actors = &actors,
                                      .atan_coeff = camera.atan_coeff,
                                      .solids = &solids,
                                      .default_heap = heap,
                                      .node_names = &names,
                                      .shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE},
                                      .weapon_scroll = &scroll};

  gh_enemy_actor native_enemy = {0};
  gh_game_title_player *actor = NULL;
  gh_actor_motion_status entered =
      gh_enemy_actor_enter_002905d0(&native_enemy, &bindings, &request, 0, 0, &actor);
  if (entered)
    fprintf(stderr, "Entry R%X e%d pc%X stage%u\n", room_id, entered, native_enemy.frontier,
            native_enemy.stage);
  C(!entered && actor && native_enemy.stage == 13);
  C(actor->view.bytes[0x616]==1&&!actor->view.bytes[0x615]);
  verify_r804_audio_run(disc, &native_enemy);
  /* Drive the real 2147D0 continuation with an owned EM79 pair. Use an
   * incapacitated player to take 10B5B8's no-attack branch, then let
   * the expiry choose a new action without issuing a second motion. */
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
  uint8_t *p = actor->view.bytes;
  memcpy(player.view.alias_f0, actor->view.alias_f0, 16);
  float target_x;
  memcpy(&target_x, player.view.alias_f0, 4);
  target_x += 6.0f;
  memcpy(player.view.alias_f0, &target_x, 4);
  memcpy(player.view.bytes + 0x630, player.view.alias_f0, 12);
  put(player.view.bytes + 0x548, 0x00330064);
  put(player.view.bytes + 0x2f4, 1);
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager at = {0};
  gh_bundle_entry pfd;
  const int pf = gh_bundle_find(&bundle, "PFD", 0, &pfd);
  C(!gh_scene_nearcheck_bind_0031c1d0(&nav, pf ? NULL : &pfd) &&
    !gh_scene_at_initialize_units_002c0f90(&at, &bundle, heap, (uint16_t)room_id, 1));
  gh_game_pl_camera pl = {0};
  gh_game_camera *prior = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&pl, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = pl.identity;
  memcpy(pl.fields + 0x200, actor->view.alias_f0, 12);
  memcpy(pl.fields + 0x210, player.view.alias_f0, 12);
  gh_object_opacity_environment opacity = {init, &pl, &player.view, 1};
  gh_actor_motion *motion = &native_enemy.motion.motion;
  r400_wake_rig movement = {.actor = &native_enemy};
  gh_actor_motion_bindings binding = motion->b;
  C(effects == native_enemy.entry.b.effects);
  const gh_effect_release_bindings release = {.effects = effects,
                                              .esp = effects->esp_storage,
                                              .emitters = effects->emitter_storage,
                                              .esp_bytes = effects->esp_storage_bytes,
                                              .emitter_bytes = effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = effects};
  binding.effect = stage2_release_weapon_effect;
  binding.context = (void *)&release;
  r804_audio_case(&movement, &binding, 0x1ff4, 0x900, 10, 1, 0, 1);
  put(p + 0x600, 0x3f800000);
  put(p + 0x604, 0x40000000);
  for (unsigned sample = 0; sample < 3; ++sample) {
    put(p + 0x5a8, 0x3f800000);
    put(p + 0x618, sample == 2 ? 0x42100001 : 0x42100000);
    put(p + 0x16c0, 0x41200000);
    const gh_game_mt before = init->random;
    gh_enemy202_move step = {0};
    C(!gh_enemy202_move_bind_navigation(&step, &nav));
    C(!gh_enemy202_move_bind_scene_jump(&step, &at, &bundle));
    C(!gh_enemy202_move_bind_opacity(&step, &opacity));
    C(!gh_enemy202_move_bind_room_state(&step, &room));
    C(!gh_enemy202_move_bind_player_aux_698(&step, NULL));
    step.stage = 10;
    step.pending_ai_pc = 0x2147d0;
    step.substate67_stage = 109;
    int status = gh_enemy202_move_00208be0(&step, &native_enemy, &player.view, elf, elf_bytes);
    if (status || !step.original_returned || word(p + 0x2f4) != (sample == 2 ? 0x1300u : 0x10900u))
      fprintf(stderr, "EM79 sidestep timer sample %u status%d pc%X sub%u state%X timers%X/%X\n", sample,
              status, step.frontier, step.substate67_stage, word(p + 0x2f4), word(p + 0x600),
              word(p + 0x604));
    C(!status && step.original_returned && word(p + 0x2f4) == (sample == 2 ? 0x1300u : 0x10900u) &&
      !word(p + 0x600) &&
      word(p + 0x604) == (sample == 0   ? 0x40000000u
                          : sample == 1 ? 0x3f800000u
                                        : 0u) &&
      !memcmp(&before, &init->random, sizeof(before)));
  }
  init->active_camera = prior;
  C(!gh_scene_at_units_release(&at));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
  C(!gh_enemy_actor_shutdown_native(&native_enemy));
  C(!gh_scene_actors_reset_0012e800(&actors) && !gh_collision_scroll_mutation_release(&scroll) &&
    !gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs) &&
    !gh_game_cockpit_destroy(cockpit));
  gh_id_runtime_destroy(id_runtime);
  free(ids);
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  free(init);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(em_hash == hash(em, en) && room_hash == hash(rd, rn));
  free(language);
  free(em);
  free(rd);
  free(core);
  free(esp);
  free(emit);
  free(effects);
}
