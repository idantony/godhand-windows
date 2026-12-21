/* Uses the actual startup CORE/PL00 SES and ADPCM with muted XAudio2. */
static gh_voice_status pickup_de_probe(void *context, const float position[4], int update,
                                       gh_se_attached_environment *env, uint32_t *pc)
{
  (void)position;
  (void)update;
  *env = *(gh_se_attached_environment *)context;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_voice_status fade_voice_draw(void *context, uint32_t *word, uint32_t *pc)
{
  *word = *(const uint32_t *)context;
  *pc = 0;
  return GH_VOICE_OK;
}
static void check_player_fade(gh_audio_registry *registry, gh_disc *disc, gh_audio_output *output,
                              uint16_t room, int16_t request, unsigned row, unsigned sample, uint32_t draw)
{
  /* test_se_voice's shared registry loads CORE only. Use an independent
  * real startup registry so the remapped PL00 bank3 exists. */
  gh_audio_registry *pickup_registry;
  C(!gh_audio_registry_create(&pickup_registry) && !gh_audio_startup_load(pickup_registry, disc));
  registry = pickup_registry;
  gh_se_mix mix;
  gh_se_voice_engine *voices;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
  C(!gh_se_voice_create(registry, output, &mix, &voices) &&
    !gh_se_voice_bind_pitch_reference(voices, disc));
  gh_boot_work work = {.room = room};
  uint8_t raw[0x1980] = {0};
  memcpy(raw + 0x214, &(uint32_t){0x41d220}, 4);
  memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
  memcpy(raw + 0x5a8, &(float){1}, 4);
  memcpy(raw + 0x2f4, &(uint32_t){0x02010000}, 4);
  gh_actor_model model = {
      .bound = 1,
      .parts_ready = 1,
      .work = &work,
      .root = {.bytes = raw, .size = sizeof(raw), .alias_f0 = raw + 0xb0, .original_vtable214 = 0x41d220}};
  model.native_identity = &model;
  gh_se_attached_environment env = {.output_mode = 1,
                                    .gain64_bits = 0x3f800000,
                                    .se_level_q8 = 0x5a00,
                                    .listener_matrix_d0 = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
  uint32_t handle = 0;
  C(!gh_se_voice_request_attached(voices, &model, &handle, &model, -1, 0, request, 0, 0, pickup_de_probe, &env,
                                  fade_voice_draw, &draw, &handle) &&
    handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices, handle, &info) && info.pending && info.bank == 3 && (unsigned)info.program == row &&
    info.sample_slot == sample && info.rate == 11025 && info.adsr1 == 0x80ff && info.adsr2 == 0x5fcb);
  /* The new allowance is strictly an already submitted finite voice. */
  env.system_flags_5e4 = 0x0a000000;
  C(gh_se_voice_update(voices) == GH_VOICE_UNSUPPORTED && gh_se_voice_frontier(voices) == 0x2ce588);
  C(!gh_se_voice_query(voices, handle, &info) && info.pending && !info.native_voice);
  env.system_flags_5e4 = 0;
  C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, handle, &info) && info.native_voice &&
    !info.pending);
  const uint32_t native = info.native_voice;
  float before, right, after;
  C(!gh_audio_output_voice_gain_query(output, native, &before, &right) && before > 0 && before == right);
  env.system_flags_5e4 = 0x0a000000;
  /* Wrong room, live model identity and speed retain their strict rejects. */
  for (unsigned bad = 0; bad < 3; bad++) {
    if (!bad)
      work.room = 0x101;
    if (bad == 1)
      model.native_identity = NULL;
    if (bad == 2)
      memcpy(raw + 0x5a8, &(float){2}, 4);
    C(gh_se_voice_update(voices) != GH_VOICE_OK && gh_se_voice_frontier(voices));
    C(!gh_audio_output_voice_gain_query(output, native, &after, &right) && after == before &&
      right == before);
    work.room = room;
    model.native_identity = &model;
    memcpy(raw + 0x5a8, &(float){1}, 4);
  }
  env.gain64_bits = 0x3f000000;
  C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, handle, &info) &&
    info.native_voice == native && !info.pending);
  C(!gh_audio_output_voice_gain_query(output, native, &after, &right) && after > 0 && after < before &&
    after == right);
  env.gain64_bits = 0;
  for (unsigned tick = 0; tick < 24; tick++)
    C(!gh_se_voice_update(voices));
  C(!gh_audio_output_voice_gain_query(output, native, &after, &right) && !after && !right);
  C(!gh_se_voice_detach_actor_002ce488(voices, &model) && !model.sound_borrowers);
  gh_se_voice_destroy(voices);
  gh_audio_registry_destroy(pickup_registry);
}
static void check_r102_pickup_de_fade(gh_audio_registry *registry, gh_disc *disc, gh_audio_output *output)
{
  check_player_fade(registry, disc, output, 0x102, 0xde, 0x16, 20, 0);
  for (unsigned i = 0; i < 3; i++)
    check_player_fade(registry, disc, output, 0x400, 0xd7, 15 + i, 14 + i, i);
  check_player_fade(registry, disc, output, 0x400, 0xd0, 8, 8, 0);
  check_player_fade(registry, disc, output, 0x400, 0xd4, 12, 12, 0);
  puts(
      "PASS PL00 pickup, fall and impact fades retain native source, reject pending/room/identity/speed changes");
}
