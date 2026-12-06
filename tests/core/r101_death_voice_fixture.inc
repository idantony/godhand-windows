/* Only decode pending PCM here; no output submission or device timing claim. */
static void check_r101_death_voice_pending(gh_disc *disc, gh_audio_output *output) {
  gh_audio_registry *registry;
  C(!gh_audio_registry_create(&registry) && !gh_audio_startup_load(registry, disc));
  uint8_t program[48];
  gh_sound_span descriptor, tail;
  C(!gh_audio_get_program(registry, 3, 14, 0, program));
  C(program[4] == 13 && !program[5] && !gh_audio_sample_at(registry, 3, 13, &descriptor, &tail) &&
    descriptor.size == 16);
  uint32_t sample_words[4];
  memcpy(sample_words, descriptor.data, 16);
  C(sample_words[0] == 36224 && sample_words[1] == 11025 && sample_words[2] == 0x5fcb80ff &&
    !sample_words[3]);
  uint64_t reference = 0;
  size_t reference_frames = 0;
  for (unsigned variant = 0; variant < 9; variant++) {
    gh_se_mix mix;
    gh_se_voice_engine *voices;
    C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
      !gh_se_voice_create(registry, output, &mix, &voices) &&
      !gh_se_voice_bind_pitch_reference(voices, disc));
    gh_boot_work work = {.room = variant == 0 ? 0x100 : variant == 4 ? 0x999 : 0x101};
    uint8_t raw[0x1980] = {0};
    memcpy(raw + 0x214, &(uint32_t){0x41d220}, 4);
    memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
    memcpy(raw + 0x2f4, &(uint32_t){variant >= 7 ? 0x00010a01 : variant == 3 ? 0x301 : 2}, 4);
    if (variant == 8)
      work.room = 0x200;
    if (variant == 2)
      memcpy(raw + 0x54a, &(uint16_t){1}, 2);
    memcpy(raw + 0xb0, (float[]){0, 0, 1, 1}, 16);
    gh_actor_model model = {.bound = 1,
                            .parts_ready = 1,
                            .work = &work,
                            .root = {.bytes = raw,
                                     .size = sizeof(raw),
                                     .alias_f0 = raw + 0xb0,
                                     .original_vtable214 = variant == 5 ? 0 : 0x41d220}};
    model.native_identity = &model;
    uint32_t handle = 0;
    gh_voice_status status =
        gh_se_voice_request_attached(voices, &model, &handle, &model, -1, variant == 6 ? 3 : 0,
                                     0xd6, 0, 0, attached_probe, NULL, NULL, NULL, &handle);
    if (variant < 2 || variant == 4 || variant >= 7) {
      C(!status && handle);
      gh_se_voice_info info;
      C(!gh_se_voice_query(voices, handle, &info) && info.pending && !info.native_voice &&
        info.bank == 3 && info.program == 14 && info.sample_slot == 13 && info.adsr2 == 0x5fcb);
      const int16_t *pcm;
      size_t frames;
      C(!gh_se_voice_pcm_view(voices, handle, &pcm, &frames) && frames);
      uint64_t hash = UINT64_C(14695981039346656037);
      size_t nonzero = 0;
      for (size_t i = 0; i < frames; i++) {
        uint16_t sample = (uint16_t)pcm[i];
        nonzero += sample != 0;
        hash = (hash ^ (sample & 255)) * UINT64_C(1099511628211);
        hash = (hash ^ (sample >> 8)) * UINT64_C(1099511628211);
      }
      C(nonzero && frames == 123717 && hash == UINT64_C(0xb8916ebd0d205fc1));
      if (!variant) {
        reference = hash;
        reference_frames = frames;
      } else
        C(hash == reference && frames == reference_frames);
    } else if (variant == 6)
      C(!handle); /* Existing bank lookup can return a silent no-voice. */
    else
      C(status != GH_VOICE_OK && !handle);
    C(!gh_se_voice_abort_attached_owner(voices, &model) && !model.sound_borrowers);
    gh_se_voice_destroy(voices);
  }
  gh_audio_registry_destroy(registry);
  puts("PASS original pending death PCM and lethal A01 cue independent of room; living/state/identity rejected, "
       "wrong bank emits no voice; no device submission");
}
