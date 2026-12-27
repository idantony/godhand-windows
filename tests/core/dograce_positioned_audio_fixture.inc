/* API authorization contract, not a fabricated registered race task.
 * Actual SES/AFD/AFS and the existing recorder validate native DSP lifetime. */
typedef struct {
  int active;
  float position[4];
} dograce_audio_authority;
static int dograce_audio_authorize(const void *opaque, int16_t program, const float position[4])
{
  const dograce_audio_authority *a = opaque;
  return a->active &&
         (program == 0 || program == 1 || program == 2 || program == 3 || program == 0xb0 ||
          program == 0xb1) &&
         !memcmp(position, a->position, 16);
}
static void check_dograce_positioned_audio(gh_audio_registry *registry, gh_disc *disc,
                                           gh_sound_control *control, const void *elf, size_t elf_bytes)
{
  size_t bytes;
  uint8_t *ses = read_asset(disc, "se/r000.ses", &bytes);
  gh_audio_token token;
  CHECK(!gh_audio_commit_se_with_external_index(registry, 2, ses, bytes, disc, &token) &&
        gh_audio_token_complete(registry, token));
  free(ses);
  const int16_t programs[6] = {0, 1, 2, 3, 0xb0, 0xb1};
  const size_t first[6] = {0, 58968, 80248, 13792, 0, 0}, repeat[6] = {0, 44828, 64120, 114688, 0, 0};
  for (unsigned i = 0; i < 6; i++) {
    gh_se_voice_engine *voices = new_engine(registry, disc, control, elf, elf_bytes);
    dograce_audio_authority authority = {.position = {0, 0, 0, 1}};
    uint32_t handle = 99;
    CHECK(gh_se_voice_request_dograce_002cb968(voices, &authority, dograce_audio_authorize, programs[i],
                                               authority.position, attached_sequence_probe, NULL,
                                               &handle) == GH_VOICE_UNSUPPORTED &&
          !handle);
    authority.active = 1;
    CHECK(!gh_se_voice_request_dograce_002cb968(voices, &authority, dograce_audio_authorize, programs[i],
                                                authority.position, attached_sequence_probe, NULL,
                                                &handle) &&
          handle);
    gh_se_voice_info info = voice_info(voices, handle);
    CHECK(info.pending && info.position_mode == 2 && !info.attached_model && info.bank == 2 &&
          info.program == programs[i]);
    authority.active = 0; /* Publication survives the synchronous issuer returning. */
    const unsigned before = transport.count;
    if (i == 1 || i == 2) {
      transport.expected_loop_first = first[i];
      transport.expected_loop_frames = repeat[i];
    }
    CHECK(!gh_se_voice_update(voices));
    info = voice_info(voices, handle);
    transport.expected_loop_first = transport.expected_loop_frames = 0;
    CHECK(!info.pending && info.native_voice && transport.count == before + 1);
    const unsigned native = info.native_voice;
    const recorded_voice *record = transport.voices + native - 1;
    CHECK(record->active && record->nonzero && record->channels == (i == 3 ? 2u : 1u) &&
          record->loop_first == first[i] && record->loop_frames == repeat[i]);
    if (i == 3)
      CHECK(info.frames == 132991 && info.rate == 48000 && record->frames == 132991);
    int accepted = 0;
    CHECK(!gh_se_voice_request_stop_00375050(voices, handle, 5, &accepted) && accepted);
    for (unsigned tick = 0; tick < 14 && gh_se_voice_active_nodes(voices); tick++)
      CHECK(!gh_se_voice_update(voices));
    CHECK(!gh_se_voice_active_nodes(voices) && !gh_se_voice_external_adx_nodes(voices) &&
          gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS &&
          !transport.voices[native - 1].active && transport.voices[native - 1].stops == 1);
    gh_se_voice_destroy(voices);
  }
}
