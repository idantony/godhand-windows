#include "game_actor_motion_r702_native.h"

/* Genuine R702 EMS/native EM1E model, original locomotion and recovery C1s. */
static gh_voice_status r702_audio_request(r400_wake_rig *r, const gh_motion_sound_request *q,
                                          uint32_t *handle)
{
  gh_sequence_sound_proof proof = {0};
  const int core = q->bank == 0 && gh_actor_motion_sequence_sound_proof(q, &proof) && proof.bank == 0;
  return gh_se_voice_request_attached_sequence_resolved(
      r->voices, r, q, q->model, -1, core ? 0 : (int16_t)r->bank, q->program, q->argument7,
      (int32_t)q->argument8, r400_wake_env, r, r400_wake_draw, r, handle, q, r->banks);
}
static gh_actor_motion_status r702_audio_voice(void *opaque, const gh_motion_sound_request *q,
                                               uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  gh_sequence_sound_proof normalized = {0};
  const int mapped = q->bank == 0 && q->sequence_owner &&
                     gh_actor_motion_sequence_sound_proof(q, &normalized) && normalized.bank == 1;
  const int combo_core = q->sequence_owner && q->bank == 0 && normalized.source_program != 0xaa &&
                         word(r->actor->entry.object.view.bytes + 0x2f4) == 0x11600 &&
                         normalized.resource &&
                         gh_r702_plain_combo_pair(&q->sequence_owner->b, q->sequence_owner->motion.offset,
                                                  q->sequence_owner->sequence_offset);
  if (q->bank != 1 && !mapped && !combo_core)
    return GH_ACTOR_MOTION_OK; /* Unrelated CORE cues are outside this local PCM fixture. */
  const int direct = !q->sequence_owner;
  gh_actor_motion *m = &r->actor->motion.motion;
  const gh_game_mt random = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  const uint64_t generation = r->actor->entry.resource.source.generation;
  for (unsigned bad = 0; bad < 2; bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    else
      r->actor->entry.resource.source.generation++;
    uint32_t denied = 0;
    gh_voice_status refused = r702_audio_request(r, q, &denied);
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
  gh_voice_status status = r702_audio_request(r, q, handle);
  if (status)
    fprintf(stderr, "R702 audio R%X stamp%u dep%X state%X program%d direct%d pc%X status%d\n",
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
  r->actor->entry.resource.source.generation++;
  C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
  r->actor->entry.resource.source.generation--;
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
static void r702_audio_case(r400_wake_rig *r, const gh_actor_motion_bindings *b, unsigned row,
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
      &c, &a->motion.motion, b, word(b->resource + row), word(b->resource + row + 4 + 4 * hot), 0, blend,
      (uint16_t)(2u * mirror), (int)release);
  const gh_actor_motion_status stepped = opened ? opened : gh_actor_motion_call_step_002a8578(&c);
  if (opened || stepped)
    fprintf(stderr, "R702 bind R%X dep%X row%X state%X hot%u release%u pc%X status%d/%d\n",
            a->entry.b.work->room, word(p + 0x564), row, state, hot, release, c.frontier, opened, stepped);
  C(!opened && !stepped && c.complete);
  p[0x2f6] = 1;
  for (unsigned frame = 0; frame < frame_limit; frame++) {
    int ended = 0;
    uint32_t pc = 0;
    gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(&a->motion.motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      fprintf(stderr, "R702 sample R%X dep%X row%X frame%u pc%X status%d\n", a->entry.b.work->room,
              word(p + 0x564), row, frame, pc, status);
    C(!status);
    if (ended)
      break;
  }
}
static void verify_r702_audio_run(gh_disc *disc, gh_enemy_actor *a)
{
  const unsigned room = a->entry.b.work->room, dep = word(a->entry.object.view.bytes + 0x564);
  C(room == 0x702 && (dep == 0x201 || dep == 0x20d || dep == 0x224 || dep == 0x225 || dep == 0x228 || dep == 0x24d));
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
  b.sound = r702_audio_voice;
  b.sound_context = &rig;
  b.effect = stage2_release_weapon_effect;
  b.context = (void *)&release;
  if (dep == 0x224) {
    static const unsigned attack_rows[] = {0x1610, 0x18c4, 0x18d0};
    for (unsigned hot = 0; hot < 2; hot++)
      for (unsigned i = 0; i < 3; i++) {
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        const unsigned before = rig.pcm;
        r702_audio_case(&rig, &b, attack_rows[i], i == 2 ? 0x1001500 : 0x1500, 10, 1, hot, 125);
        C(rig.pcm > before);
      }
    *a = *old;
    memcpy(p, raw, a->entry.object.view.size);
    a->entry.b.banks = rig.banks;
    a->b.entry.banks = rig.banks;
    const unsigned hold_pcm = rig.pcm;
    r702_audio_case(&rig, &b, 0x518, 0x4d00, 0, 1, 0, 125);
    C(rig.pcm > hold_pcm);
  } else if (dep == 0x20d) {
    /* 2147D0 uses the high byte of the action to choose the side.
     * The two audio samples need opposite selections on this unmirrored actor. */
    static const unsigned rows[] = {0x830, 0x838, 0x840, 0x84c, 0x854, 0x85c, 0x864},
                          states[] = {0x500, 0x700, 0x600, 0x900, 0x01000900, 0x800, 0x800};
    for (unsigned i = 0; i < 7; i++) {
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      const unsigned before = rig.pcm;
      r702_audio_case(&rig, &b, rows[i], states[i], i > 4 ? 5 : 10, 1, 0, 110);
      C(rig.pcm > before);
    }
    /* Same real MD4 model as the seven locomotion calls, all authored attacks. */
    static const unsigned attacks[] = {0x93c, 0x8d8, 0x918, 0x8cc, 0x924, 0x930, 0x8f0, 0x8e4};
    for (unsigned hot = 0; hot < 2; hot++)
      for (unsigned i = 0; i < 8; i++) {
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        const unsigned before = rig.pcm;
        r702_audio_case(&rig, &b, attacks[i], 0x1500, 10, 1, hot, 125);
        C(rig.pcm > before);
      }
  } else {
    const int em01=a->entry.request.dependency_kind==0x201;
    const unsigned first = em01 ? 0x3c4 : 0x13e8, last = em01 ? 0x3ec : 0x13f0;
    for (unsigned six_c = 0; six_c < 2; six_c++)
      for (unsigned row = first; row <= last; row += 8) {
        if (!six_c && row == 0x3e4)
          continue;
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        const unsigned before = rig.pcm;
        r702_audio_case(&rig, &b, row, six_c ? 0x6c00 : 0x6b00, 10, 1, 0, 150);
        C(row == 0x13e8 ? rig.pcm == before : rig.pcm > before);
      }
  }
  if (dep == 0x225 || dep == 0x24d) {
    static const unsigned rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
    for (unsigned hot = 0; hot < 2; hot++)
      for (unsigned i = 0; i < 4; i++) {
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        const unsigned before = rig.pcm;
        r702_audio_case(&rig, &b, rows[i], 0x1500, 10, 1, hot, 125);
        C(rig.pcm > before);
      }
  }
  if (a->entry.request.dependency_kind == 0x201) {
    C(gh_r702_plain_binding(&b));
    for (unsigned hot = 0; hot < 2; hot++) {
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      const unsigned before = rig.pcm;
      r702_audio_case(&rig, &b, 0x174, 0x11600, 10, 1, hot, 125);
      C(rig.pcm - before == 14);
    }
    static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
    for (unsigned hot = 0; hot < 2; hot++)
      for (unsigned i = 0; i < 9; i++) {
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.banks;
        a->b.entry.banks = rig.banks;
        const unsigned before = rig.pcm;
        r702_audio_case(&rig, &b, rows[i], 0x1500, 10, 1, hot, 125);
        C(rig.pcm > before);
      }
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
  printf(
      "PASS R702 real EMS%u dep%X original C1 local PCM, C1/generation rejection, native deferred output and balanced bank owner\n",
      a->entry.request.entry_number, dep);
}
/* Plain EM1E uses 201 or 228. Both bind 174/178 or 174/17C,
 * with the latter sequence at heat5. The 138/13C pair is a different row. */
static void verify_r702_plain_combo(gh_enemy_actor *a)
{
  gh_actor_motion_bindings *b = &a->motion.motion.b;
  uint8_t *p = a->entry.object.view.bytes;
  C(a->entry.request.dependency_kind == 0x201 &&
    word(p + 0x564) == (a->entry.request.dependency_flags & 1u ? 0x228u : 0x201u) &&
    a->entry.initialize.model.occurrence == 2 && gh_r702_plain_binding(b));
  const uint32_t state = word(p + 0x2f4);
  const uint8_t phase = p[0x2f6], variant = p[0x2f7], mirror = p[0x17c3];
  put(p + 0x2f4, 0x1600);
  p[0x2f6] = p[0x2f7] = p[0x17c3] = 0;
  const size_t motion = word(b->resource + 0x174), seq = word(b->resource + 0x178),
               hot = word(b->resource + 0x17c), other = word(b->resource + 0x138),
               other_seq = word(b->resource + 0x13c);
  C(gh_r702_plain_combo_pair(b, motion, seq) && gh_r702_plain_combo_pair(b, motion, hot));
  C(gh_r702_native_parameters(b, motion, seq, 0, 10, 0) &&
    gh_r702_native_parameters(b, motion, hot, 0, 10, 0));
  C(!gh_r702_plain_combo_pair(b, other, other_seq) &&
    !gh_r702_native_parameters(b, other, other_seq, 0, 10, 0));
  C(!gh_r702_native_parameters(b, motion, seq, 0, 3, 0) &&
    !gh_r702_native_parameters(b, motion, seq, 0, 10, 2));
  gh_actor_motion_bindings foreign = *b;
  foreign.resource++;
  C(!gh_r702_plain_combo_pair(&foreign, motion, seq));
  put(p + 0x2f4, state);
  p[0x2f6] = phase;
  p[0x2f7] = variant;
  p[0x17c3] = mirror;
}

static void verify_r702_audio_fixture(gh_disc *disc, const uint8_t *elf, size_t elf_bytes, unsigned room_id,
                                      unsigned kind, unsigned stamp)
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
  C(!gh_enemy_set_data_flags_00295498(&room, (uint16_t)stamp,
                                      word(room.active + 12 + stamp * 24 + 8) & 0x7fffffffu));
  gh_enemy_request request = {0};
  int spawn = 0;
  int16_t hp = 0;
  uint32_t pc = 0;
  C(!gh_enemy_request_from_room_00294ca0(&room, stamp, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &request,
                                         &spawn, &hp, &pc) &&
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
  if(request.dependency_kind==0x201)
    verify_r702_plain_combo(&native_enemy);
  verify_r702_audio_run(disc, &native_enemy);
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
