/* Native mixed EMS fixture supplies the genuine actor/resource/MD owner. */
static gh_voice_status mixed_audio_request(r400_wake_rig*r,const gh_motion_sound_request*q,uint32_t*handle)
{
 return gh_se_voice_request_attached_sequence_resolved(r->voices,r,q,q->model,-1,(int16_t)r->bank,q->program,
   q->argument7,(int32_t)q->argument8,r400_wake_env,r,r400_wake_draw,r,handle,q,r->banks);
}
static gh_actor_motion_status mixed_audio_voice(void*opaque,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  gh_sequence_sound_proof normalized = {0};
  const int mapped = q->bank == 0 && q->sequence_owner &&
                     gh_actor_motion_sequence_sound_proof(q, &normalized) && normalized.bank == 1;
  if (q->bank != 1 && !mapped)
    return GH_ACTOR_MOTION_OK; /* Unrelated CORE cues are outside this local PCM fixture. */
  const int direct = !q->sequence_owner;
  gh_actor_motion *m = &r->actor->motion.motion;
  const gh_game_mt random = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  const uint64_t generation = r->actor->entry.resource.source.generation;
  const unsigned dep = word(r->actor->entry.object.view.bytes + 0x564);
  const int legacy_direct =
      (direct && r->actor->entry.b.work->room == 0x603 && dep >= 0x270 && dep <= 0x273) ||
      (r->actor->entry.b.work->room == 0x803 && dep == 0x21c && q->program == 37);
  for (unsigned bad = 0; bad < (legacy_direct ? 0u : 2u); bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    else
      r->actor->entry.resource.source.generation++;
    uint32_t denied = 0;
    gh_voice_status refused = mixed_audio_request(r, q, &denied);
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
  gh_voice_status status = mixed_audio_request(r, q, handle);
  if (status)
    fprintf(stderr, "mixed audio R%X stamp%u dep%X state%X program%d direct%d pc%X status%d\n",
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
static void mixed_audio_case(r400_wake_rig *r, const gh_actor_motion_bindings *b, unsigned row,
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
    fprintf(stderr, "mixed bind R%X dep%X row%X state%X hot%u release%u pc%X status%d/%d\n",
            a->entry.b.work->room, word(p + 0x564), row, state, hot, release, c.frontier, opened, stepped);
  C(!opened && !stepped && c.complete);
  p[0x2f6] = 1;
  for (unsigned frame = 0; frame < frame_limit; frame++) {
    int ended = 0;
    uint32_t pc = 0;
    gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(&a->motion.motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (status)
      fprintf(stderr, "mixed sample R%X dep%X row%X frame%u pc%X status%d\n", a->entry.b.work->room,
              word(p + 0x564), row, frame, pc, status);
    C(!status);
    if (ended)
      break;
  }
}
static int mixed_audio_cue(r400_wake_rig*r,const gh_actor_motion_bindings*b,unsigned row,unsigned state,unsigned release,const uint8_t*elf,size_t elf_bytes)
{
  gh_enemy_actor *a = r->actor;
  uint8_t *p = a->entry.object.view.bytes;
  put(p + 0x2f4, state);
  p[0x17c3] = (uint8_t)(a->entry.b.work->room == 0x803 ? ((a->entry.request.flags >> 29) & 1u) : 0);
  gh_actor_motion_call c = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&c, &a->motion.motion, b, word(b->resource + row),
                                                   word(b->resource + row + 4), 0, 10, 2u * p[0x17c3],
                                                   (int)release) &&
    !gh_actor_motion_call_step_002a8578(&c) && c.complete);
  p[0x2f6] = 1;
  unsigned frame = 0;
  for (; frame < 180; frame++) {
    int ended = 0;
    uint32_t pc = 0;
    C(!gh_actor_motion_step_00157c18(&a->motion.motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
    if (word(p + 0x3ac) & 3u)
      break;
  }
  if (frame >= 180)
    return 0;
  put(p + 0x5f0, 1);
  gh_enemy202_move move = {.stage = 10,
                           .pending_ai_pc = state == 0x6c00 ? 0x23c620 : 0x23b968,
                           .substate67_stage = 108,
                           .substate67_phase = state == 0x6c00 ? 0x6c : 0x6b};
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, a->entry.b.pools, a->entry.b.work, &present) && present);
  const unsigned before = r->pcm;
  gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, &player.view, elf, elf_bytes);
  if (status != GH_ACTOR_MOTION_BUSY)
    fprintf(stderr, "mixed cue R%X dep%X row%X pc%X stage%u status%d\n", a->entry.b.work->room,
            word(p + 0x564), row, move.frontier, move.substate67_stage, status);
  C(status == GH_ACTOR_MOTION_BUSY && move.substate67_stage == 109 && !move.original_returned &&
    !a->entry.reaction_move && r->pcm == before + 1);
  C(!gh_game_title_player_release(&player));
  return 1;
}

typedef struct{gh_game_player_factory*factory;gh_actor_model model;} mixed_audio_player_context;
static gh_player_init_status mixed_audio_player_model(void*opaque,gh_game_title_player*player,gh_boot_work*work,
 const gh_bundle_entry*md,const gh_bundle_entry*tm,uint32_t mode,int*original,uint32_t*pc)
{
  mixed_audio_player_context *c = opaque;
  const gh_actor_model_status status =
      gh_actor_model_initialize_00149738(&c->model, &player->view, work, c->factory->b.pools, md, tm, 0,
                                         mode, GH_STATIC_BINARY32_REFERENCE, original);
  *pc = c->model.frontier;
  return status ? GH_PLAYER_INIT_UNSUPPORTED : GH_PLAYER_INIT_OK;
}
/* Direct Take sound unit seam: native PL00 factory/model prefix and genuine
 * attacker SeBank. 109AA0's Give37/38 wiring is exercised by real replay. */
static void mixed_audio_player_take(r400_wake_rig*r,gh_disc*disc)
{
  gh_enemy_actor *a = r->actor;
  gh_game_title_player player = {0};
  gh_game_player_factory factory = {0};
  uint8_t serial = 0;
  int original = 0;
  const gh_player_factory_bindings fb = {.player = &player,
                                         .pools = a->entry.b.pools,
                                         .global_objects = a->entry.b.global_objects,
                                         .room_objects = a->entry.b.room_objects,
                                         .work = a->entry.b.work,
                                         .disc = disc,
                                         .save = a->entry.b.save,
                                         .factory_serial = &serial};
  C(!gh_game_player_factory_create_0030fa98(&factory, &fb, &original) && original);
  mixed_audio_player_context c = {.factory = &factory};
  C(!gh_actor_model_bind_packet_inputs(&c.model, a->entry.b.packet_heap, a->entry.b.fog_rgb));
  gh_game_player_init prefix = {0};
  const gh_player_init_bindings pb = {.factory = &factory,
                                      .work = a->entry.b.work,
                                      .current_player = &player,
                                      .model_initialize_00149738 = mixed_audio_player_model,
                                      .model_context = &c};
  C(gh_game_player_initialize_00107f58(&prefix, &pb) == GH_PLAYER_INIT_UNSUPPORTED &&
    prefix.frontier == 0x30fa98 && c.model.ready && factory.global_reference);
  for (unsigned local = 0; local < 2; local++) {
    const int16_t base = local ? 32 : 0x112, bank = local ? (int16_t)r->bank : 0;
    unsigned seen = 0;
    for (unsigned trial = 0; trial < 16 && seen != (local ? 3u : 1u); trial++) {
      gh_game_mt_seed_0030f2b0(&a->entry.b.init->random, trial);
      gh_motion_sound_request request = {.model = &c.model,
                                         .actor = &player.view,
                                         .bank = local ? 1 : 0,
                                         .program = base,
                                         .other_actor = local ? &a->entry.object.view : NULL};
      const gh_game_mt random = a->entry.b.init->random;
      const unsigned draws = r->draws;
      const uint16_t room = a->entry.b.work->room;
      const uint32_t kind = word(player.view.bytes + 0x2fc);
      for (unsigned bad = 0; bad < 2; bad++) {
        if (!bad)
          a->entry.b.work->room = 0x602;
        else
          put(player.view.bytes + 0x2fc, 0x1010000u);
        uint32_t denied = 0;
        C(gh_se_voice_request_attached_sequence_resolved(r->voices, r, &request, &c.model, -1, bank, base,
                                                         0, 0, r400_wake_env, r, r400_wake_draw, r, &denied,
                                                         &request, r->banks) != GH_VOICE_OK &&
          !denied);
        C(!gh_se_voice_abort_attached_owner(r->voices, r));
        a->entry.b.work->room = room;
        put(player.view.bytes + 0x2fc, kind);
        a->entry.b.init->random = random;
        r->draws = draws;
      }
      uint32_t handle = 0;
      const gh_voice_status status = gh_se_voice_request_attached_sequence_resolved(
          r->voices, r, &request, &c.model, -1, bank, base, 0, 0, r400_wake_env, r, r400_wake_draw, r,
          &handle, &request, r->banks);
      if (status)
        fprintf(stderr, "R603 player Take dep%X logical%d/%d resolved%d pc%X status%d\n",
                word(a->entry.object.view.bytes + 0x564), request.bank, base, bank,
                gh_se_voice_frontier(r->voices), status);
      C(!status && handle);
      gh_se_voice_info info;
      C(!gh_se_voice_query(r->voices, handle, &info) && info.pending && info.rate == 16000 && info.frames);
      seen |= 1u << (unsigned)(info.program - base);
      if (info.position_mode) {
        c.model.native_identity = NULL;
        C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
        c.model.native_identity = &c.model;
      }
      C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, handle, &info) &&
        info.native_voice && !info.pending && info.rate == 16000);
      C(!gh_se_voice_abort_attached_owner(r->voices, r));
      r->pcm++;
    }
    C(seen == (local ? 3u : 1u));
  }
  C(!gh_actor_model_release(&c.model) && !gh_game_player_factory_release_prefix(&factory));
  puts(
      "PASS R603 native PL00 factory/model prefix, CORE112 and both banked20h/21h samples, wrong room/class, positional owner checks and deferred PCM");
}

static void verify_mixed_audio(gh_disc*disc,gh_enemy_actor*a,const uint8_t*elf,size_t elf_bytes)
{
  const unsigned room = a->entry.b.work->room, dep = word(a->entry.object.view.bytes + 0x564);
  if ((room != 0x506 && room != 0x603 && room != 0x803) ||
      (room == 0x803 && dep != 0x22c && dep != 0x21c && dep != 0x244))
    return;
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
  gh_game_effects *effects = a->entry.b.effects;
  const gh_effect_release_bindings release = {.effects = effects,
                                              .esp = effects->esp_storage,
                                              .emitters = effects->emitter_storage,
                                              .esp_bytes = effects->esp_storage_bytes,
                                              .emitter_bytes = effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = effects};
  gh_actor_motion_bindings b = a->motion.motion.b;
  b.sound = mixed_audio_voice;
  b.sound_context = &rig;
  b.effect = stage2_release_weapon_effect;
  b.context = (void *)&release;
  unsigned cases = 0;
#define MIXED_RESTORE()                                                                                    \
  do {                                                                                                     \
    *a = *old;                                                                                             \
    memcpy(p, raw, a->entry.object.view.size);                                                             \
    a->entry.b.banks = rig.banks;                                                                          \
    a->b.entry.banks = rig.banks;                                                                          \
  } while (0)
  if (room == 0x506) {
    const unsigned rows0e[] = {0x2fd4, 0x2fe0, 0x3000};
    for (unsigned i = 0; i < (dep == 0x20e ? 3u : 1u); i++)
      for (unsigned hot = 0; hot < 2; hot++) {
        MIXED_RESTORE();
        unsigned before = rig.pcm;
        mixed_audio_case(&rig, &b, dep == 0x20e ? rows0e[i] : 0x2f60, 0x1500, 10, 1, hot, 120);
        C(rig.pcm > before);
        cases++;
      }
    for (unsigned six_c = 0; six_c < 2; six_c++)
      for (unsigned i = 0; i < (dep == 0x20e ? 3u : 2u); i++) {
        const unsigned row = dep == 0x20e ? 0x2fbc + 8 * i : 0x2fa4 + 8 * i,
                       state = six_c ? 0x6c00 : 0x6b00;
        MIXED_RESTORE();
        /* The R506 6B and 6C calls at 23C348 and 23D138 pass t1=0. */
        mixed_audio_case(&rig, &b, row, state, 10, 1, 0, 150);
        C(a->motion.motion.original_call.release_previous);
        cases++;
        MIXED_RESTORE();
        cases += (unsigned)mixed_audio_cue(&rig, &b, row, state, 1, elf, elf_bytes);
      }
    if (dep == 0x20e) {
      static const unsigned rows[] = {0x830, 0x838, 0x840, 0x85c, 0x864},
                            states[] = {0x500, 0x700, 0x600, 0x800, 0x800};
      for (unsigned i = 0; i < 5; i++) {
        MIXED_RESTORE();
        unsigned before = rig.pcm;
        mixed_audio_case(&rig, &b, rows[i], states[i], i > 2 ? 5 : 10, 1, 0, 100);
        C(rig.pcm > before);
        cases++;
      }
    }
  } else if (room == 0x603) {
    static const unsigned recovery[] = {0x2224, 0x2248, 0x2230, 0x2254, 0x223c};
    for (unsigned i = 0; i < 2; i++)
      for (unsigned hot = 0; hot < 2; hot++) {
        MIXED_RESTORE();
        unsigned before = rig.pcm;
        mixed_audio_case(&rig, &b, i ? 0x2218 : 0xdb0, 0x1500, 10, 1, hot, 100);
        C(rig.pcm > before);
        cases++;
      }
    for (unsigned six_c = 0; six_c < 2; six_c++)
      for (unsigned draw = 0; draw < 4; draw++) {
        MIXED_RESTORE();
        gh_game_mt_seed_0030f2b0(&a->entry.b.init->random, draw);
        cases += (unsigned)mixed_audio_cue(&rig, &b, recovery[dep - 0x270], six_c ? 0x6c00 : 0x6b00, 0, elf,
                                           elf_bytes);
      }
  } else if (dep == 0x244) {
    static const unsigned rows44[] = {0x365c, 0x366c, 0x3684};
    for (unsigned i = 0; i < 3; i++)
      for (unsigned hot = 0; hot < 2; hot++) {
        MIXED_RESTORE();
        unsigned before = rig.pcm;
        mixed_audio_case(&rig, &b, rows44[i], 0x1500, 10, 1, hot, 130);
        C(rig.pcm > before);
        cases++;
      }
  } else {
    static const unsigned rows1a[] = {0x1134, 0x114c, 0x1158, 0x1164},
                          rows1c[] = {0x114c, 0x1158, 0x1164, 0x1188, 0x11a8, 0x1194, 0x117c, 0x1140};
    for (unsigned i = 0; i < (dep == 0x21c ? 8u : 4u); i++)
      for (unsigned hot = 0; hot < 2; hot++) {
        MIXED_RESTORE();
        unsigned before = rig.pcm;
        mixed_audio_case(&rig, &b, dep == 0x21c ? rows1c[i] : rows1a[i],
                         dep == 0x21c ? (i < 3   ? 0x1500
                                         : i < 6 ? 0x4800
                                                 : 0x1600)
                                      : 0x1500,
                         10, 1, hot, 130);
        C(rig.pcm > before);
        cases++;
      }
    if (dep == 0x22c)
      for (unsigned variant = 0; variant < 2; variant++)
        for (unsigned hot = 0; hot < 2; hot++) {
          MIXED_RESTORE();
          unsigned before = rig.pcm;
          mixed_audio_case(&rig, &b, variant ? 0x1494 : 0x1460, 0x4b00 | (variant << 24), 10, 1, hot, 110);
          C(rig.pcm >= before + 2);
          cases++;
        }
    if (dep == 0x21c) {
      MIXED_RESTORE();
      unsigned before = rig.pcm;
      mixed_audio_case(&rig, &b, 0x1544, 0x4b00, 10, 1, 0, 70);
      C(rig.pcm == before + 2);
      cases++;
    }
    for (unsigned six_c = 0; six_c < 2; six_c++)
      for (unsigned i = 0; i < 2; i++) {
        const unsigned row = 0x13e8 + 8 * i, state = six_c ? 0x6c00 : 0x6b00;
        MIXED_RESTORE();
        mixed_audio_case(&rig, &b, row, state, 10, dep == 0x21c ? 1 : 0, 0, 100);
        cases++;
        MIXED_RESTORE();
        cases += (unsigned)mixed_audio_cue(&rig, &b, row, state, dep == 0x21c ? 1 : 0, elf, elf_bytes);
      }
  }
  if (room == 0x603) {
    MIXED_RESTORE();
    mixed_audio_player_take(&rig, disc);
  }
  C(!gh_enemy_se_banks_destroy(rig.banks));
#undef MIXED_RESTORE
  gh_se_voice_destroy(rig.voices);
  gh_audio_output_destroy(rig.output);
  gh_audio_registry_destroy(rig.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  a->entry.b.init->random = random;
  free(raw);
  free(old);
  printf(
      "PASS mixed real R%03X EMS%u dep%X: %u C1/direct cases, %u native PCM, C1/generation rejection for registered finite paths and deferred update\n",
      room, a->entry.request.entry_number, dep, cases, rig.pcm);
}
