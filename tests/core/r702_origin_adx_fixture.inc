/* Real room SES/SEH and AFS clips through the existing native voice queue.
 * Recording transport proves submitted PCM and EOS, without audible output. */
static void check_room_origin_clips(gh_audio_registry *registry, gh_disc *disc, gh_sound_control *control,
                                  const void *elf, size_t elf_bytes, const char *bank_path, const char *room_path,
                                  const char *archive, const gate_clip_case *clips, unsigned count)
{
  size_t ses_bytes, room_bytes;
  uint8_t *ses = read_asset(disc, bank_path, &ses_bytes);
  uint8_t *room = read_asset(disc, room_path, &room_bytes);
  gh_bundle bundle;
  gh_bundle_entry seh;
  CHECK(!gh_bundle_open(room, room_bytes, &bundle) && !gh_bundle_find(&bundle, "SEH", 0, &seh) &&
        seh.bytes && seh.size);
  gh_audio_token token;
  CHECK(!gh_audio_commit_se_with_external_index(registry, 2, ses, ses_bytes, disc, &token) &&
        gh_audio_token_complete(registry, token));
  free(ses);
  gh_sound_span programs, sys, samples, afd;
  CHECK(!gh_audio_bank_views(registry, 2, &programs, &sys, &samples, &afd));
  for (unsigned k = 0; k < count; k++) {
    const gate_clip_case *clip = clips + k;
    const uint64_t expected =
        reference_clip_hash(registry, disc, elf, elf_bytes, archive, 2, clip, 0, 0);
    gh_se_mix mix;
    gh_se_voice_engine *voices = NULL;
    CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
          !gh_se_voice_create(registry, (gh_audio_output *)&transport, &mix, &voices));
    CHECK(!gh_se_voice_bind_origin_seh(voices, seh.bytes, seh.size) &&
          !gh_se_voice_bind_external_adx(voices, disc, control, elf, elf_bytes));
    const unsigned before = transport.count;
    uint32_t handle = 99;
    CHECK(gh_se_voice_request_origin(voices, 2, clip->program, -1, -1, 0, 1, &handle) ==
              GH_VOICE_UNSUPPORTED &&
          !handle && transport.count == before);
    uint8_t *row =
        (uint8_t *)programs.data + *(const uint32_t *)(programs.data + 4) + (unsigned)clip->program * 48;
    uint8_t saved[48];
    memcpy(saved, row, 48);
    row[40] ^= 1;
    CHECK(gh_se_voice_request_origin(voices, 2, clip->program, -1, -1, 0, 0, &handle) ==
              GH_VOICE_UNSUPPORTED &&
          !handle && transport.count == before);
    memcpy(row, saved, 48);
    CHECK(!gh_se_voice_request_origin(voices, 2, clip->program, -1, -1, 0, 0, &handle) && handle);
    gh_se_voice_info info = voice_info(voices, handle);
    CHECK(info.pending && !info.native_voice && info.bank == 2 && info.program == clip->program &&
          info.sample_slot == clip->row && info.rate == 48000);
    uint32_t duplicate = 99;
    CHECK(!gh_se_voice_request_origin(voices, 2, clip->program, -1, -1, 0, 0, &duplicate) && !duplicate);
    transport.fail_next = 1;
    CHECK(gh_se_voice_update(voices) == GH_VOICE_PLATFORM && transport.count == before &&
          voice_info(voices, handle).pending);
    CHECK(!gh_se_voice_update(voices) && transport.count == before + 1);
    info = voice_info(voices, handle);
    const recorded_voice *actual = transport.voices + before;
    CHECK(!info.pending && info.native_voice == before + 1 && info.channel == 48 && actual->channels == clip->channels &&
          actual->frames == clip->frames && actual->hash == expected && actual->nonzero);
    CHECK(!gh_se_voice_update(voices) && transport.count == before + 1);
    transport.voices[before].active = 0;
    CHECK(!gh_se_voice_update(voices) && !gh_se_voice_bank_nodes(voices, 2) &&
          gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS);
    CHECK(!gh_se_voice_finish_external_adx(voices));
    gh_se_voice_destroy(voices);
  }
  free(room);
}

static void check_r702_origin_adx(gh_audio_registry *registry, gh_disc *disc, gh_sound_control *control,
                                  const void *elf, size_t elf_bytes)
{
  const gate_clip_case clips[] = {{0x104, 6, 3, 2, 48, 114688, 105178, 93409},
                                  {0x106, 8, 4, 2, 48, 221184, 136138, 120930}};
  check_room_origin_clips(registry, disc, control, elf, elf_bytes, "se/r702.ses", "st7/r702.dat",
                          "se/r702.afs", clips, 2);
  puts(
      "PASS R702 original104/106 SES+realSEH/AFD6+8 AFS3+4 stereoPCM exact reference/duplicate/transport retry/EOS/flags+wrongmember negatives; recording transport only");
}

static void check_r800_gondola_adx(gh_audio_registry *registry, gh_disc *disc, gh_sound_control *control,
                                   const void *elf, size_t elf_bytes)
{
  const gate_clip_case clip = {0x10e, 0, 0, 1, 48, 2048, 48442, 86016};
  check_room_origin_clips(registry, disc, control, elf, elf_bytes, "se/r800.ses", "st8/r800.dat",
                          "se/r800.afs", &clip, 1);
  puts("PASS R800 gondola 10E mono PCM, duplicate suppression, transport retry and EOS");
}
