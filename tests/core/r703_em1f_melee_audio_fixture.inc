/* Genuine R703 EMS actor and the ten original EM1F attack SEQs.
 * Local audio only: CORE footstep records are outside this fixture's claims. */
typedef struct {
  r400_wake_rig base;
  unsigned variant, selected[3], locals[3], negatives;
} r703_melee_audio_rig;
static gh_actor_motion_status r703_melee_test_voice(void *opaque, const gh_motion_sound_request *request,
                                                    uint32_t *handle, uint32_t *pc)
{
  r703_melee_audio_rig *r = opaque;
  gh_enemy_actor *a = r->base.actor;
  gh_actor_motion *m = &a->motion.motion;
  *handle = 0;
  *pc = 0;
  if (request->bank != 1)
    return GH_ACTOR_MOTION_OK;
  gh_sequence_sound_proof proof;
  C(gh_actor_motion_sequence_sound_proof(request, &proof) && proof.source_bank == 1);
  const unsigned program = (unsigned)request->program;
  C(program == 4 || program == 6 || program == 37);
  /* Select each real descriptor variant by finding an ordinary MT seed;
  * the runtime still consumes the original draw itself. */
  unsigned found = 0;
  gh_game_mt start, expected;
  for (unsigned seed = 1; seed <= 64 && !found; seed++) {
    gh_game_mt candidate, probe;
    uint32_t draw;
    gh_game_mt_seed_0030f2b0(&candidate, seed);
    probe = candidate;
    C(!gh_game_mt_next_0030f348(&probe, &draw));
    if (program != 4 || draw % 3u == r->variant) {
      start = candidate;
      expected = program == 4 ? probe : candidate;
      found = 1;
    }
  }
  C(found);
  a->entry.b.init->random = start;
  const unsigned draws = r->base.draws;
  const size_t candidate = m->original_call.candidate_offset;
  uint8_t *p = a->entry.object.view.bytes;
  const uint32_t state = word(p + 0x2f4);
  const uint64_t generation = a->entry.resource.source.generation;
  for (unsigned bad = 0; bad < 3; bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    if (bad == 1)
      a->entry.resource.source.generation++;
    if (bad == 2)
      put(p + 0x2f4, state | 0x01000000u);
    uint32_t denied = 0;
    const gh_voice_status rejected = gh_se_voice_request_attached_sequence_resolved(
        r->base.voices, r, request, request->model, -1, (int16_t)r->base.bank, request->program, 0, 0,
        r400_wake_env, &r->base, r400_wake_draw, &r->base, &denied, request, r->base.banks);
    if (rejected == GH_VOICE_OK || denied)
      fprintf(stderr, "R703 NEG bad%u program%u record%zu mot%zx code%d handle%u pcm%u\n", bad, program,
              proof.record_index, m->motion.offset, rejected, denied, r->base.pcm);
    C(rejected != GH_VOICE_OK && !denied);
    C(!gh_se_voice_abort_attached_owner(r->base.voices, r));
    m->original_call.candidate_offset = candidate;
    a->entry.resource.source.generation = generation;
    put(p + 0x2f4, state);
    a->entry.b.init->random = start;
    r->base.draws = draws;
    r->negatives++;
  }
  const gh_voice_status status = gh_se_voice_request_attached_sequence_resolved(
      r->base.voices, r, request, request->model, -1, (int16_t)r->base.bank, request->program, 0, 0,
      r400_wake_env, &r->base, r400_wake_draw, &r->base, handle, request, r->base.banks);
  if (status)
    fprintf(stderr, "R703 local%u record%zu M%zx pc%X status%d\n", program, proof.record_index,
            m->motion.offset, gh_se_voice_frontier(r->base.voices), status);
  C(!status && *handle && r->base.draws == draws + (program == 4) &&
    !memcmp(&expected, &a->entry.b.init->random, sizeof(expected)));
  gh_se_voice_info info;
  const unsigned rate = program == 37 ? 16000 : 11025;
  C(!gh_se_voice_query(r->base.voices, *handle, &info) && info.pending && info.frames &&
    info.rate == rate && info.program == (int16_t)(program + (program == 4 ? r->variant : 0)));
  const int16_t *pcm = NULL;
  size_t frames = 0;
  /* Original SES pitch range is resolved at37D760, after request. */
  C(!info.pitch_q12 &&
    gh_se_voice_pcm_view(r->base.voices, *handle, &pcm, &frames) == GH_VOICE_UNSUPPORTED);
  uint8_t descriptor[48];
  gh_sound_span sample, tail;
  C(!gh_audio_get_program(r->base.audio, info.bank, info.program, 0, descriptor) &&
    !gh_audio_sample_at(r->base.audio, info.bank, (int16_t)(word(descriptor + 4) & 65535u), &sample,
                        &tail));
  gh_adpcm_pcm reference = {0};
  C(!gh_audio_decode_ps_adpcm(tail.data, tail.size, &reference) && reference.samples && reference.frames);
  const size_t source_frames = reference.frames;
  unsigned nonzero = 0;
  for (size_t i = 0; i < source_frames; i++)
    nonzero |= reference.samples[i] != 0;
  C(nonzero);
  gh_audio_pcm_release(&reference);
  if (program == 4)
    r->selected[r->variant]++;
  r->locals[program == 4 ? 0 : program == 6 ? 1 : 2]++;
  a->entry.resource.source.generation++;
  C(gh_se_voice_update(r->base.voices) != GH_VOICE_OK);
  a->entry.resource.source.generation--;
  /* Deferred finite playback retains its captured source, not the later C1. */
  put(p + 0x2f4, 0);
  C(!gh_se_voice_update(r->base.voices) && !gh_se_voice_query(r->base.voices, *handle, &info) &&
    !info.pending && info.native_voice && info.rate == rate && info.pitch_q12 &&
    info.frames == ((uint64_t)source_frames * 4096u + info.pitch_q12 - 1u) / info.pitch_q12);
  put(p + 0x2f4, state);
  C(!gh_se_voice_abort_attached_owner(r->base.voices, r));
  r->base.pcm++;
  return GH_ACTOR_MOTION_OK;
}
static void verify_r703_em1f_melee_audio(gh_disc *disc, gh_enemy_actor *a)
{
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *p = a->entry.object.view.bytes, *raw = malloc(a->entry.object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, a->entry.object.view.size);
  gh_game_init_state *init = a->entry.b.init;
  const gh_game_mt mt = init->random;
  r703_melee_audio_rig rig = {.base = {.actor = a}};
  gh_dvd_jobs_init(&rig.base.dvd, disc);
  C(!gh_audio_registry_create(&rig.base.audio) && !gh_audio_startup_load(rig.base.audio, disc) &&
    !gh_sound_control_from_startup(&rig.base.control, disc, rig.base.audio));
  int32_t native;
  gh_se_mix mix;
  C(!gh_audio_output_create(&rig.base.output, &native) && !gh_audio_output_set_gain(rig.base.output, 0) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(rig.base.audio, rig.base.output, &mix, &rig.base.voices) &&
    !gh_se_voice_bind_pitch_reference(rig.base.voices, disc));
  gh_enemy_se_bindings sb = {.control = &rig.base.control,
                             .registry = rig.base.audio,
                             .disc = disc,
                             .dvd = &rig.base.dvd,
                             .default_heap = a->entry.b.room_heap,
                             .room_heap = a->entry.b.room_heap,
                             .voices = rig.base.voices};
  C(!gh_enemy_se_banks_from_startup(&sb, &rig.base.banks));
  gh_boot_work loading = *a->entry.b.work;
  put((uint8_t *)&loading + 0x5e4, word((uint8_t *)&loading + 0x5e4) & ~0x20000000u);
  int ready = 0;
  C(!gh_enemy_se_request_002cb278(rig.base.banks, &loading, 0x21f, &rig.base.bank) && rig.base.bank > 0);
  for (unsigned poll = 0; poll < 32 && !ready; poll++)
    C(!gh_dvd_pump(&rig.base.dvd) && !gh_enemy_se_banks_update_002cf440(rig.base.banks) &&
      !gh_enemy_se_ready_002cb778(rig.base.banks, rig.base.bank, &ready));
  C(ready);
  gh_actor_motion *m = &a->motion.motion;
  gh_actor_motion_bindings b = m->b;
  b.sound = r703_melee_test_voice;
  b.sound_context = &rig;
  static const unsigned rows[] = {0x3514, 0x3520, 0x352c, 0x3564, 0x35ac}, last[] = {13, 13, 36, 27, 26},
                        counts[] = {2, 2, 4, 3, 4};
  unsigned tested = 0;
  for (unsigned row = 0; row < 5; row++)
    for (unsigned hot = 0; hot < 2; hot++)
      for (unsigned mirror = 0; mirror < 2; mirror++) {
        *a = *old;
        memcpy(p, raw, a->entry.object.view.size);
        a->entry.b.banks = rig.base.banks;
        a->b.entry.banks = rig.base.banks;
        put(p + 0x2f4, 0x1500);
        p[0x17c3] = (uint8_t)mirror;
        rig.variant = (row + hot + mirror) % 3u;
        gh_actor_motion_call call = {0};
        const gh_actor_motion_status opened = gh_actor_motion_call_open_parameters_002a8578(
            &call, m, &b, word(b.resource + rows[row]), word(b.resource + rows[row] + 4 + 4 * hot), 0, 10,
            2u * mirror, 1);
        const gh_actor_motion_status bound = opened ? opened : gh_actor_motion_call_step_002a8578(&call);
        if (bound || !call.complete)
          fprintf(stderr, "R703 BIND row%X hot%u mirror%u open%d bind%d pc%X stage%u pcm%u\n", rows[row],
                  hot, mirror, opened, bound, call.frontier, call.stage, rig.base.pcm);
        C(!bound && call.complete && m->sequence_valid);
        p[0x2f6] = 1;
        const unsigned before = rig.base.pcm;
        for (unsigned frame = 0; frame < last[row] + 3; frame++) {
          int ended;
          uint32_t pc = 0;
          const gh_actor_motion_status status =
              gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
          if (status)
            fprintf(stderr, "R703 audio row%X hot%u mirror%u frame%u pc%X status%d\n", rows[row], hot,
                    mirror, frame, pc, status);
          C(!status);
        }
        C(rig.base.pcm == before + counts[row]);
        tested++;
      }
  C(tested == 20 && rig.base.pcm == 60 && rig.negatives == 180 && rig.locals[0] == 24 &&
    rig.locals[1] == 8 && rig.locals[2] == 28 && rig.selected[0] && rig.selected[1] && rig.selected[2]);
  C(!gh_enemy_se_banks_destroy(rig.base.banks));
  gh_se_voice_destroy(rig.base.voices);
  gh_audio_output_destroy(rig.base.output);
  gh_audio_registry_destroy(rig.base.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  init->random = mt;
  free(raw);
  free(old);
  puts(
      "PASS R703 ten true attack SEQs mirrored/unmirrored:60 local PCM requests,4..6 natural MT variants,11025/16000 rates,180 stale-call/source/C1 negatives,deferred playback after C1 change;CORE cues outside scope");
}
