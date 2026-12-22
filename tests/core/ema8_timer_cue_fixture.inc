#include "se_voice.h"
#include "audio_startup.h"
#include "audio_events.h"
typedef struct {
  const gh_actor_model *model;
  uint16_t level;
  uint32_t choice;
  unsigned draws, probes;
} ema8_timer_audio;
static gh_voice_status ema8_timer_probe(void *context, const float position[4], int update,
                                        gh_se_attached_environment *env, uint32_t *pc)
{
  ema8_timer_audio *a = context;
  (void)position;
  (void)update;
  ++a->probes;
  *env = (gh_se_attached_environment){.gain64_bits = 0x3f800000, .se_level_q8 = a->level, .output_mode = 1};
  env->listener_position_c0[3] = 0x3f800000;
  for (unsigned i = 0; i < 4; i++)
    env->listener_matrix_d0[5 * i] = 0x3f800000;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_voice_status ema8_timer_draw(void *context, uint32_t *word_out, uint32_t *pc)
{
  ema8_timer_audio *a = context;
  ++a->draws;
  *word_out = a->choice;
  *pc = 0;
  return GH_VOICE_OK;
}
/* Caller is one of the six real R600/R601 A8 factory owners. This is an
 * explicit original28696C timer-C1 component, not a natural AI replay. */
static void check_ema8_timer_cue(gh_disc *disc, gh_enemy2a2_virtual_init *actor,
                                 const gh_effect_release_bindings *effects)
{
  gh_enemy2a2_init *pfx = &actor->prefix;
  gh_actor_model *model = &pfx->model.model;
  gh_enemy_entry *entry = (gh_enemy_entry *)model->enemy_entry;
  uint8_t *p = model->root.bytes;
  C(entry && entry->request.object_kind == 0x2a8 && gh_enemy_entry_model_is_registered_heavy(model));
  put(p + 0x2f4, 0x200);
  gh_actor_motion_call c1 = {0};
  gh_actor_motion_bindings mb = pfx->motion.b;
  mb.effect = stage2_release_weapon_effect;
  mb.context = (void *)effects;
  C(!gh_actor_motion_call_open_parameters_002a8578(&c1, &pfx->motion, &mb,
                                                   word(entry->resource.bytes + 0x28),
                                                   word(entry->resource.bytes + 0x2c), 0, 10, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&c1));
  p[0x2f6] = 1;
  const gh_game_mt mt = entry->b.init->random;
  const unsigned borrowers = model->sound_borrowers;
  size_t ses_size;
  uint8_t *ses = load(disc, "se/ema2.ses", &ses_size);
  const uint64_t authored_hash = hash(ses, ses_size);
  gh_sound_bank authored;
  C(!gh_sound_bank_open(ses, ses_size, &authored) && authored.sections[2].size >= 32);
  gh_audio_registry *registry = NULL;
  gh_audio_output *output = NULL;
  gh_audio_token token;
  int32_t native;
  C(!gh_audio_registry_create(&registry) && !gh_audio_commit_se(registry, 10, ses, ses_size, &token) &&
    !gh_audio_output_create(&output, &native) && !gh_audio_output_set_gain(output, 0));
  gh_se_mix mix;
  gh_se_voice_engine *voices = NULL;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0x4000, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, output, &mix, &voices) &&
    !gh_se_voice_bind_pitch_reference(voices, disc));
  ema8_timer_audio audio = {.model = model, .level = mix.se_level_q8};
  uint32_t key = 0, handle = 0;
  for (unsigned alternate = 0; alternate < 2; alternate++) {
    audio.choice = alternate;
    audio.draws = audio.probes = 0;
    handle = 0;
    gh_voice_status status =
        gh_se_voice_request_attached(voices, &audio, &key, model, -1, 10, 0x5a, 0, 0, ema8_timer_probe,
                                     &audio, ema8_timer_draw, &audio, &handle);
    if (status)
      fprintf(stderr, "EMA8 timer R%X stamp%u alt%u status%d pc%X\n", model->work->room,
              entry->request.entry_number, alternate, status, gh_se_voice_frontier(voices));
    gh_se_voice_info info;
    const int16_t *prepared = NULL;
    size_t frames = 0;
    C(!status && handle && audio.draws == 1 && !gh_se_voice_query(voices, handle, &info) && info.pending &&
      !info.native_voice && info.bank == 10 && info.program == 0x5a + (int)alternate &&
      info.sample_slot == alternate && info.rate == 11025 && info.adsr1 == 0x80ff && info.adsr2 == 0x5fcb &&
      !gh_se_voice_pcm_view(voices, handle, &prepared, &frames) && prepared && frames &&
      info.frames == frames);
    gh_sound_span sample, tail;
    gh_adpcm_pcm reference = {0};
    C(!gh_audio_sample_at(registry, 10, alternate, &sample, &tail) &&
      word(sample.data) == (alternate ? 0x18e0u : 0xb30u) && word(sample.data + 4) == 11025 &&
      word(sample.data + 8) == 0x5fcb80ff && !gh_audio_decode_ps_adpcm(tail.data, tail.size, &reference) &&
      reference.frames == (alternate ? 6580u : 6104u));
    /* pcm_view includes native Q12 interpolation and key-on envelope, so raw
   * ADPCM samples must not be compared with the rendered output bytes. */
    const size_t rendered_frames = (reference.frames * 4096u + info.pitch_q12 - 1u) / info.pitch_q12;
    unsigned nonzero = 0;
    for (size_t i = 0; i < frames; i++)
      nonzero |= prepared[i] != 0;
    C(frames == rendered_frames && nonzero);
    gh_audio_pcm_release(&reference);
    C(!gh_se_voice_abort_attached_owner(voices, &audio) && model->sound_borrowers == borrowers);
  }
  for (unsigned bad = 0; bad < 4; bad++) {
    const gh_object_view resource = entry->resource;
    const uint32_t borrowed = pfx->motion.b.borrowed_resource_handle;
    const size_t candidate = pfx->motion.original_call.candidate_offset;
    if (!bad)
      entry->resource.source.generation++;
    if (bad == 1) {
      entry->resource.bytes += 16;
      entry->resource.file_extent -= 16;
    }
    if (bad == 2)
      pfx->motion.b.borrowed_resource_handle = entry->handle;
    if (bad == 3)
      pfx->motion.original_call.candidate_offset++;
    audio.choice = 0;
    handle = 0;
    C(gh_se_voice_request_attached(voices, &audio, &key, model, -1, 10, 0x5a, 0, 0, ema8_timer_probe,
                                   &audio, ema8_timer_draw, &audio, &handle) == GH_VOICE_UNSUPPORTED &&
      !handle);
    C(!gh_se_voice_abort_attached_owner(voices, &audio));
    entry->resource = resource;
    pfx->motion.b.borrowed_resource_handle = borrowed;
    pfx->motion.original_call.candidate_offset = candidate;
    C(model->sound_borrowers == borrowers);
  }
  /* Keep original5A program/ADSR/rate while substituting the real neighboring
  * 5B sample offset. A valid recording is not a valid5A binding. */
  uint8_t *sample0 = (uint8_t *)authored.sections[2].data;
  const uint32_t original_offset = word(sample0);
  put(sample0, word(sample0 + 16));
  C(!gh_audio_commit_se(registry, 10, ses, ses_size, &token));
  handle = 0;
  audio.choice = 0;
  C(gh_se_voice_request_attached(voices, &audio, &key, model, -1, 10, 0x5a, 0, 0, ema8_timer_probe, &audio,
                                 ema8_timer_draw, &audio, &handle) == GH_VOICE_UNSUPPORTED &&
    !handle);
  C(!gh_se_voice_abort_attached_owner(voices, &audio));
  put(sample0, original_offset);
  C(!gh_audio_commit_se(registry, 10, ses, ses_size, &token) && hash(ses, ses_size) == authored_hash &&
    model->sound_borrowers == borrowers && !memcmp(&mt, &entry->b.init->random, sizeof(mt)));
  gh_se_voice_destroy(voices);
  gh_audio_output_destroy(output);
  gh_audio_registry_destroy(registry);
  free(ses);
  puts(
      "PASS genuine A8 MD0/1/2 timer5A+5B authored PCM/raw ADPCM+Q12 duration, old-generation/wrong-resource/borrowed-C1/candidate and real-neighbor sample refusal; no submitted native voice");
}
