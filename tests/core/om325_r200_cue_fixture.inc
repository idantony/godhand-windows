#include "se_voice.h"
#include "audio_startup.h"
#include "audio_events.h"
#include "game_om_frame.h"
/* The supplied ELF sets a1=2 and a2=0 before the real 2CBA48 call.
 * A caller supplies the genuine factory OM325 at its break phase. */
static uint32_t om325_cue_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
#include "elf_file_span.h"
static uint32_t om325_cue_elf_word(const uint8_t *elf, size_t size, uint32_t address)
{
  const uint8_t *p = gh_elf_file_span(elf, size, address, 4);
  C(p);
  return gh_elf_le32(p);
}

typedef struct {
  unsigned probes, draws;
  uint16_t level;
} om325_cue_observation;
static gh_voice_status om325_cue_probe(void *context, const float position[4], int update,
                                       gh_se_attached_environment *environment, uint32_t *pc)
{
  om325_cue_observation *o = context;
  (void)update;
  ++o->probes;
  *environment =
      (gh_se_attached_environment){.gain64_bits = 0x3f800000, .se_level_q8 = o->level, .output_mode = 1};
  memcpy(environment->listener_position_c0, position, sizeof(environment->listener_position_c0));
  environment->listener_position_c0[3] = 0x3f800000;
  for (unsigned i = 0; i < 4; ++i)
    environment->listener_matrix_d0[5 * i] = 0x3f800000;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_voice_status om325_cue_draw(void *context, uint32_t *word, uint32_t *pc)
{
  om325_cue_observation *o = context;
  ++o->draws;
  *word = 0;
  *pc = 0;
  return GH_VOICE_OK;
}
static void check_om325_r200_cue(gh_disc *disc, gh_actor_model *model)
{
  const gh_om_factory *factory = NULL;
  gh_om_object *object = (gh_om_object *)gh_om_registered_model_owner(model, &factory);
  C(object && factory && gh_om325_break_factory(model) == factory && model->work &&
    model->work->room == 0x200);
  const gh_object_view resource = object->resource;
  const unsigned borrowers = model->sound_borrowers;
  size_t index;
  gh_disc_entry file;
  C(!gh_disc_find(disc, "se/r200.ses", &index) && !gh_disc_entry_at(disc, index, &file));
  uint8_t *ses = malloc((size_t)file.size);
  C(ses && !gh_disc_read(disc, index, 0, ses, (size_t)file.size));
  gh_sound_bank bank;
  C(!gh_sound_bank_open(ses, (size_t)file.size, &bank));
  C(bank.sections[0].size >= 0x20 + 48 && bank.sections[2].size >= 32 &&
    om325_cue_word(bank.sections[0].data) == 0x33 && om325_cue_word(bank.sections[0].data + 4) == 0x20);
  const uint8_t *row0 = bank.sections[0].data + 0x20;
  C(!om325_cue_word(row0) && om325_cue_word(row0 + 4) == 0x02170000u && om325_cue_word(row0 + 8) == 0x254 &&
    om325_cue_word(row0 + 12) == 0x200000 && om325_cue_word(row0 + 16) == 0x00780078 &&
    om325_cue_word(row0 + 24) == 0x0080ff00 && om325_cue_word(row0 + 32) == 0x00030004);
  gh_audio_registry *registry = NULL;
  gh_audio_output *output = NULL;
  gh_audio_token token;
  int32_t native;
  C(!gh_audio_registry_create(&registry) &&
    !gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token));
  uint8_t descriptor[48];
  gh_sound_span sample, tail;
  C(!gh_audio_get_program(registry, 2, 0, 0, descriptor) && om325_cue_word(descriptor + 4) == 0x02170000u &&
    !gh_audio_sample_at(registry, 2, 0, &sample, &tail) && sample.size == 16 &&
    om325_cue_word(sample.data) == 0x11be0 && om325_cue_word(sample.data + 4) == 16000 &&
    om325_cue_word(sample.data + 8) == 0x5fc080ffu && !om325_cue_word(sample.data + 12));
  C(!gh_audio_output_create(&output, &native) && !gh_audio_output_set_gain(output, 0));
  float gain = 1;
  C(!gh_audio_output_get_gain(output, &gain) && gain == 0);
  gh_se_mix mix;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0x4000, GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
  gh_se_voice_engine *voices = NULL;
  C(!gh_se_voice_create(registry, output, &mix, &voices) && !gh_se_voice_bind_pitch_reference(voices, disc));
  om325_cue_observation observation = {.level=mix.se_level_q8};
  uint32_t handle = 0, key = 0;
  C(!gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 0, 0, 0, om325_cue_probe,
                                  &observation, om325_cue_draw, &observation, &handle) &&
    handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices, handle, &info) && info.pending && !info.pitch_q12 && !observation.draws &&
    info.bank == 2 && !info.program && !info.sample_slot && info.rate == 16000);
  /* The live voice is unresolved until update and its PCM is then owned
   * by the native output. Decode this slot independently for comparison. */
  gh_adpcm_pcm reference = {0};
  C(!gh_audio_decode_ps_adpcm(tail.data, tail.size, &reference) && reference.frames && reference.samples);
  size_t nonzero = 0;
  for (size_t i = 0; i < reference.frames; ++i)
    nonzero += reference.samples[i] != 0;
  const size_t frames = reference.frames;
  gh_audio_pcm_release(&reference);
  C(nonzero && !gh_se_voice_update(voices));
  C(!gh_se_voice_query(voices, handle, &info) && info.native_voice && !info.pending && info.pitch_q12 &&
    info.bank == 2 && info.program == 0 && info.sample_slot == 0 && info.rate == 16000 &&
    info.adsr1 == 0x80ff && info.adsr2 == 0x5fc0 &&
    info.frames == ((uint64_t)frames * 4096u + info.pitch_q12 - 1u) / info.pitch_q12 &&
    observation.probes && !observation.draws && model->sound_borrowers == borrowers + 1);
  C(!gh_audio_output_get_gain(output, &gain) && gain == 0);
  C(!gh_se_voice_abort_attached_owner(voices, object) && model->sound_borrowers == borrowers);
  const unsigned probes = observation.probes, draws = observation.draws;
  /* Wrong part, stale resource generation and copied native model all fail
   * before environment probing or pitch draws, with no borrowed sound. */
  for (unsigned bad = 0; bad < 3; ++bad) {
    gh_actor_model copied = *model;
    if (bad == 1)
      object->resource.source.generation++;
    handle = 0;
    C(gh_se_voice_request_attached(voices, object, &key, bad == 2 ? &copied : model, bad == 0 ? 0 : -1, 2,
                                   0, 0, 0, om325_cue_probe, &observation, om325_cue_draw, &observation,
                                   &handle) == (bad == 2 ? GH_VOICE_ARGUMENT : GH_VOICE_UNSUPPORTED) &&
      !handle);
    C(!gh_se_voice_abort_attached_owner(voices, object));
    object->resource = resource;
    C(observation.probes == probes && observation.draws == draws && model->sound_borrowers == borrowers);
  }
  /* The real neighboring sample is not the authored2:0 sound. Keep the
   * descriptor and16000Hz metadata while substituting only its ADPCM offset. */
  uint8_t *sample0 = (uint8_t *)bank.sections[2].data;
  const uint32_t offset = om325_cue_word(sample0);
  C(offset != om325_cue_word(sample0 + 16));
  memcpy(sample0, sample0 + 16, 4);
  C(!gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token));
  handle = 0;
  C(gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 0, 0, 0, om325_cue_probe, &observation,
                                 om325_cue_draw, &observation, &handle) == GH_VOICE_UNSUPPORTED &&
    !handle && !gh_se_voice_abort_attached_owner(voices, object));
  memcpy(sample0, &offset, 4);
  C(!gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token) &&
    model->sound_borrowers == borrowers && !gh_audio_output_get_gain(output, &gain) && gain == 0);
  gh_se_voice_destroy(voices);
  gh_audio_output_destroy(output);
  gh_audio_registry_destroy(registry);
  free(ses);
  puts("PASS OM325 realR200.SES2:0 slot0/16000Hz/nonzeroPCM/native muted gain0; wrongpart/stalegeneration/copiedmodel and sample substitution refusals");
}
