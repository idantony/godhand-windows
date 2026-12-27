/* Explicit API authorization fixture; services owns the real race receipt. */
typedef struct {
  int active;
  int16_t program;
  float position[4];
} dograce_result_voice_authority;
static int dograce_result_voice_authorize(const void *opaque, int16_t program, const float position[4])
{
  const dograce_result_voice_authority *a = opaque;
  return a->active && program == a->program && !memcmp(position, a->position, 16);
}
static void check_dograce_result_positioned(gh_audio_registry *registry, gh_disc *disc,
                                            gh_sound_control *control, const void *elf, size_t elf_bytes)
{
  unsigned variants = 0;
  for (unsigned test = 0; test < 4; test++) {
    gh_se_voice_engine *voices = new_engine(registry, disc, control, elf, elf_bytes);
    /* Pitch tables are bound at startup, before voices enter the queue. */
    if (test != 3)
      CHECK(!gh_se_voice_bind_pitch_reference(voices, disc));
    dograce_result_voice_authority a = {.program = test == 2 ? 0x38 : 0x35, .position = {0, 0, 0, 1}};
    gh_game_mt mt, expected;
    gh_game_mt_seed_0030f2b0(&mt, test);
    expected = mt;
    uint32_t handle = 99;
    CHECK(gh_se_voice_request_dograce_result_002cb968(voices, &a, dograce_result_voice_authorize, a.program,
                                                      a.position, attached_sequence_probe, NULL, &mt,
                                                      &handle) == GH_VOICE_UNSUPPORTED &&
          !handle && !memcmp(&mt, &expected, sizeof(mt)));
    a.active = 1;
    CHECK(gh_se_voice_request_dograce_result_002cb968(voices, &a, dograce_result_voice_authorize, 0x36,
                                                      a.position, attached_sequence_probe, NULL, &mt,
                                                      &handle) == GH_VOICE_UNSUPPORTED &&
          !handle && !memcmp(&mt, &expected, sizeof(mt)));
    uint32_t draw = 0;
    int16_t selected = a.program;
    if (a.program == 0x35) {
      CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
      selected += (int16_t)(draw & 1);
      variants |= 1u << (draw & 1);
    }
    CHECK(!gh_se_voice_request_dograce_result_002cb968(voices, &a, dograce_result_voice_authorize,
                                                       a.program, a.position, attached_sequence_probe, NULL,
                                                       &mt, &handle) &&
          handle && !memcmp(&mt, &expected, sizeof(mt)));
    gh_se_voice_info info = voice_info(voices, handle);
    CHECK(info.pending && !info.bank && info.program == selected && info.position_mode == 2 &&
          info.sample_slot == (test == 2          ? 39u
                               : selected == 0x36 ? 38u
                                                  : 37u) &&
          info.rate == (test == 2 ? 18000u : 16000u));
    a.active = 0;
    if (test == 3) {
      const unsigned before_submit = transport.count;
      CHECK(gh_se_voice_update(voices) == GH_VOICE_UNSUPPORTED &&
            gh_se_voice_frontier(voices) == 0x37d760 && voice_info(voices, handle).pending &&
            transport.count == before_submit && !memcmp(&mt, &expected, sizeof(mt)));
      CHECK(gh_se_voice_bind_pitch_reference(voices, disc) == GH_VOICE_UNSUPPORTED);
      gh_se_voice_destroy(voices);
      continue;
    }
    CHECK(!gh_se_voice_update(voices));
    info = voice_info(voices, handle);
    CHECK(!info.pending && info.native_voice);
    const unsigned native = info.native_voice;
    CHECK(transport.voices[native - 1].channels == 1 && transport.voices[native - 1].nonzero &&
          !transport.voices[native - 1].loop_frames);
    /* Original result code does not retain a stop handle: finite native EOF. */
    transport.voices[native - 1].active = 0;
    CHECK(!gh_se_voice_update(voices) && gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS &&
          !gh_se_voice_active_nodes(voices) && !memcmp(&mt, &expected, sizeof(mt)));
    gh_se_voice_destroy(voices);
  }
  CHECK(variants == 3);
}
