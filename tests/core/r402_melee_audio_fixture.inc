/* Genuine R402 EMS0, twelve authored attack SEQs and six recovery SEQs.
 * Audio stays muted; native SE/PCM validation runs without private QA flags. */
static gh_actor_motion_status r402_melee_test_voice(void *opaque, const gh_motion_sound_request *request,
                                                    uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  if (request->bank != 1)
    return GH_ACTOR_MOTION_OK;
  gh_sequence_sound_proof proof = {0};
  C(gh_actor_motion_sequence_sound_proof(request, &proof) && proof.source_bank == 1);
  const unsigned program = (unsigned)request->program;
  C(program == 4 || program == 6 || program == 10 || program == 11 || program == 16);
  gh_actor_motion *m = &r->actor->motion.motion;
  const gh_game_mt mt = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  m->original_call.candidate_offset++;
  uint32_t denied = 0;
  C(gh_se_voice_request_attached_sequence_resolved(
        r->voices, r, request, request->model, -1, (int16_t)r->bank, request->program, request->argument7,
        (int32_t)request->argument8, r400_wake_env, r, r400_wake_draw, r, &denied, request,
        r->banks) != GH_VOICE_OK &&
    !denied);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  m->original_call.candidate_offset = candidate;
  r->actor->entry.b.init->random = mt;
  r->draws = draws;
  const gh_voice_status status = gh_se_voice_request_attached_sequence_resolved(
      r->voices, r, request, request->model, -1, (int16_t)r->bank, request->program, request->argument7,
      (int32_t)request->argument8, r400_wake_env, r, r400_wake_draw, r, handle, request, r->banks);
  if (status)
    fprintf(stderr, "R402 native voice program%u rowM%zx pc%X status%d\n", program, m->motion.offset,
            gh_se_voice_frontier(r->voices), status);
  C(!status && *handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(r->voices, *handle, &info) && info.pending && info.rate == 11025 && info.frames);
  r->actor->entry.resource.source.generation++;
  C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
  r->actor->entry.resource.source.generation--;
  uint8_t *p = r->actor->entry.object.view.bytes;
  const uint32_t state = word(p + 0x2f4);
  put(p + 0x2f4, 0);
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, *handle, &info) && !info.pending &&
    info.native_voice && info.rate == 11025);
  put(p + 0x2f4, state);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->pcm++;
  return GH_ACTOR_MOTION_OK;
}
static void verify_r402_melee_audio(gh_disc *disc, gh_enemy_actor *a)
{
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *p = a->entry.object.view.bytes, *raw = malloc(a->entry.object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, a->entry.object.view.size);
  gh_game_init_state *init = a->entry.b.init;
  const gh_game_mt mt = init->random;
  r400_wake_rig rig = {.actor = a};
  gh_dvd_jobs_init(&rig.dvd, disc);
  C(!gh_audio_registry_create(&rig.audio) && !gh_audio_startup_load(rig.audio, disc) &&
    !gh_sound_control_from_startup(&rig.control, disc, rig.audio));
  int32_t native;
  gh_se_mix mix;
  C(!gh_audio_output_create(&rig.output, &native) && !gh_audio_output_set_gain(rig.output, 0) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(rig.audio, rig.output, &mix, &rig.voices) &&
    !gh_se_voice_bind_pitch_reference(rig.voices, disc));
  gh_enemy_se_bindings sb = {.control = &rig.control,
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
  C(!gh_enemy_se_request_002cb278(rig.banks, &loading, 0x240, &rig.bank) && rig.bank > 0);
  for (unsigned poll = 0; poll < 32 && !ready; poll++)
    C(!gh_dvd_pump(&rig.dvd) && !gh_enemy_se_banks_update_002cf440(rig.banks) &&
      !gh_enemy_se_ready_002cb778(rig.banks, rig.bank, &ready));
  C(ready);
  a->entry.b.banks = rig.banks;
  a->b.entry.banks = rig.banks;
  gh_actor_motion *m = &a->motion.motion;
  gh_actor_motion_bindings b = m->b;
  b.sound = r402_melee_test_voice;
  b.sound_context = &rig;
  static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac,
                                  0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  static const unsigned trigger[] = {14, 5, 7, 7, 14, 22, 2, 9, 17, 6, 7, 4};
  unsigned tested = 0;
  for (unsigned i = 0; i < 12; i++)
    for (unsigned hot = 0; hot < (i == 10 ? 1u : 2u); hot++) {
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      put(p + 0x2f4, i < 6 ? 0x1500u : hot?0x6b00u:0x6c00u);
      p[0x17c3] = 0;
      const unsigned row = rows[i];
      const size_t motion = word(b.resource + row), seq = word(b.resource + row + (i<6 && hot ? 8 : 4));
      gh_actor_motion_call call = {0};
      const gh_actor_motion_status opened =
          gh_actor_motion_call_open_parameters_002a8578(&call, m, &b, motion, seq, 0, 10, 0, 1);
      const gh_actor_motion_status bound = opened ? opened : gh_actor_motion_call_step_002a8578(&call);
      if (bound)
        fprintf(stderr, "R402 bind row%X hot%u open%d bind%d pc%X stage%u rawstate%X\n", row, hot, opened,
                bound, call.frontier, call.stage, word(p + 0x2f4));
      C(!bound && call.complete && m->original_call.release_previous);
      p[0x2f6] = 1;
      C(gh_actor_motion_matches_enemy_call(&a->entry, m, 0, 1, 0) && m->blend_frames == 10 &&
        m->sequence_valid);
      const unsigned before = rig.pcm;
      unsigned frame = 0;
      for (; frame < trigger[i] + 3 && rig.pcm == before; frame++) {
        int ended = 0;
        uint32_t pc = 0;
        const gh_actor_motion_status sampled =
            gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
        if (sampled)
          fprintf(stderr, "R402 row%X hot%u frame%u step%d pc%X\n", row, hot, frame, sampled, pc);
        C(!sampled);
      }
      C(rig.pcm == before + 1);
      tested++;
    }
  C(tested == 23 && rig.pcm == 23);
  C(!gh_enemy_se_banks_destroy(rig.banks));
  gh_se_voice_destroy(rig.voices);
  gh_audio_output_destroy(rig.output);
  gh_audio_registry_destroy(rig.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  init->random = mt;
  free(raw);
  free(old);
  puts(
      "PASS R402 real EMS0 MD0 six attack pairs/twelve SEQs and five 6B plus six 6C SEQs native muted PCM, stale C1 and generation rejection, deferred playback");
}
