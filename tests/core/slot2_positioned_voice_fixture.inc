/* Low-level positioned API contract only. This fixture does NOT certify
 * the services Slot2 issuer or manufacture a registered machine/scroll.
 * It uses the explicit authorization callback as the API's trust boundary. */
typedef struct {
  unsigned room, calls;
  int active;
  float position[4];
} slot2_voice_authority;
static int slot2_voice_authorize(const void *opaque, int16_t program, const float position[4])
{
  slot2_voice_authority *a = (slot2_voice_authority *)opaque;
  ++a->calls;
  return a->active && (a->room == 5 || a->room == 6) && program >= 0 && program <= 2 &&
         !memcmp(position, a->position, sizeof(a->position));
}
static void check_slot2_positioned_pcm(gh_disc *disc, gh_audio_output *output)
{
  gh_audio_registry *registry = NULL;
  gh_audio_token token;
  gh_disc_entry entry;
  size_t index;
  C(!gh_audio_registry_create(&registry));
  for (unsigned room = 5; room <= 6; room++) {
    const char *path = room == 5 ? "se/r005.ses" : "se/r006.ses";
    C(!gh_disc_find(disc, path, &index) && !gh_disc_entry_at(disc, index, &entry));
    uint8_t *ses = malloc((size_t)entry.size);
    C(ses && !gh_disc_read(disc, index, 0, ses, (size_t)entry.size));
    C(!gh_audio_commit_se(registry, 2, ses, (size_t)entry.size, &token) &&
      gh_audio_token_complete(registry, token));
    free(ses);
    gh_se_mix mix;
    gh_se_voice_engine *voices = NULL;
    C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    C(!gh_se_voice_create(registry, output, &mix, &voices) &&
      !gh_se_voice_bind_pitch_reference(voices, disc));
    slot2_voice_authority authority = {.room = room, .active = 1, .position = {1, 2, 3, 1}};
    for (unsigned program = 0; program < 3; program++) {
      gh_sound_span sample, tail;
      gh_adpcm_pcm decoded = {0};
      C(!gh_audio_sample_at(registry, 2, program, &sample, &tail) && sample.size == 16);
      C((program ? gh_audio_decode_ps_adpcm_loop(tail.data, program == 2 ? 15824 : 3648, &decoded)
                 : gh_audio_decode_ps_adpcm(tail.data, tail.size, &decoded)) == GH_VOICE_OK);
      C(decoded.samples && decoded.source_bytes == (program == 2 ? 15824u : program ? 3648u : 5856u));
      C(decoded.loop_first == (program == 2 ? 27692u
                               : program    ? 6384u
                                            : 0u) &&
        decoded.loop_frames == (program == 2 ? 26936u
                                : program    ? 5544u
                                             : 0u));
      C(decoded.frames == (program == 2 ? 54628u : program ? 11928u : 10248u));
      gh_audio_pcm_release(&decoded);
      uint32_t handle = 99;
      authority.room = 4;
      C(gh_se_voice_request_slot2_002cb968(voices, &authority, slot2_voice_authorize, (int16_t)program,
                                           authority.position, attached_probe, NULL,
                                           &handle) == GH_VOICE_UNSUPPORTED &&
        !handle && gh_se_voice_frontier(voices) == 0x2cb968);
      authority.room = room;
      authority.active = 0;
      C(gh_se_voice_request_slot2_002cb968(voices, &authority, slot2_voice_authorize, (int16_t)program,
                                           authority.position, attached_probe, NULL,
                                           &handle) == GH_VOICE_UNSUPPORTED &&
        !handle);
      authority.active = 1;
      C(!gh_se_voice_request_slot2_002cb968(voices, &authority, slot2_voice_authorize, (int16_t)program,
                                            authority.position, attached_probe, NULL, &handle) &&
        handle);
      gh_se_voice_info info;
      C(!gh_se_voice_query(voices, handle, &info) && info.pending && !info.native_voice && info.bank == 2 &&
        info.program == (int16_t)program && info.sample_slot == program &&
        info.rate == (program == 2 ? 22050u : 16000u) && info.position_mode == 2 && !info.attached_model &&
        info.source_position[0] == 1 && info.source_position[1] == 3.3f && info.source_position[2] == 3);
      const int16_t *pcm_data = NULL;
      size_t frames = 0;
      C(!gh_se_voice_pcm_view(voices, handle, &pcm_data, &frames) && pcm_data && frames > 0);
      if (program)
        C(frames == (program == 2 ? 54628u : 11928u));
      /* Original command queue rejects invalid ticks without consuming a slot.
    * Pending-bank stop releases an unsubmitted owned PCM immediately. */
      int accepted = 7;
      C(gh_se_voice_request_stop_00375050(voices, handle, -2, &accepted) == GH_VOICE_UNSUPPORTED &&
        !accepted);
      C(!gh_se_voice_request_stop_00375050(voices, handle, 5, &accepted) && accepted);
      C(!gh_se_voice_stop_bank_002cbc58(voices, 2, 0));
      C(gh_se_voice_query(voices, handle, &info) == GH_VOICE_BOUNDS);
      C(gh_se_voice_pcm_view(voices, handle, &pcm_data, &frames) == GH_VOICE_BOUNDS);
    }
    uint32_t refused = 99;
    C(gh_se_voice_request_slot2_002cb968(voices, &authority, slot2_voice_authorize, 3, authority.position,
                                         attached_probe, NULL, &refused) == GH_VOICE_UNSUPPORTED &&
      !refused);
    gh_se_voice_destroy(voices);
  }
  gh_audio_registry_destroy(registry);
  puts(
      "PASS actual R005/R006 Slot2 three PCM programs, two exact loop markers, explicit authorization and pending stop/release");
}
