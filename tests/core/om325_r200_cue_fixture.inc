#include "se_voice.h"
#include "audio_startup.h"
#include "game_om_frame.h"
/* Actual199594 requests2:2, whose authored R200.SES descriptor is disabled.
 * A caller supplies the genuine factory OM325 at its break phase. */
static uint32_t om325_cue_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
typedef struct {
  unsigned probes, draws;
} om325_cue_observation;
static gh_voice_status om325_cue_probe(void *context, const float position[4], int update,
                                       gh_se_attached_environment *environment, uint32_t *pc)
{
  om325_cue_observation *o = context;
  (void)position;
  (void)update;
  (void)environment;
  ++o->probes;
  *pc = 0x2cba48;
  return GH_VOICE_UNSUPPORTED;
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
  C(bank.sections[0].size >= 0x20 + 3 * 48 && om325_cue_word(bank.sections[0].data) == 0x33 &&
    om325_cue_word(bank.sections[0].data + 4) == 0x20);
  uint8_t *row0 = (uint8_t *)bank.sections[0].data + 0x20, *row2 = row0 + 2 * 48;
  C((size_t)(row2 - ses) == 0xf0 && om325_cue_word(row2 + 12) == 0x80000000u && !om325_cue_word(row2 + 4) &&
    !om325_cue_word(row2 + 32) && om325_cue_word(row2 + 40) == 0xffff);
  gh_audio_registry *registry = NULL;
  gh_audio_output *output = NULL;
  gh_audio_token token;
  int32_t native;
  C(!gh_audio_registry_create(&registry) &&
    !gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token));
  uint8_t descriptor[48], unchanged[48];
  memset(descriptor, 0xa5, sizeof(descriptor));
  memcpy(unchanged, descriptor, sizeof(descriptor));
  C(gh_audio_get_program(registry, 2, 2, 0, descriptor) == GH_AUDIO_DISABLED &&
    !memcmp(descriptor, unchanged, sizeof(descriptor)));
  /* This neighboring real sample is deliberately NOT OM325's2:2 audio. */
  gh_sound_span sample, tail;
  C(!gh_audio_get_program(registry, 2, 0, 0, descriptor) && om325_cue_word(descriptor + 4) == 0x02170000u &&
    !gh_audio_sample_at(registry, 2, 0, &sample, &tail) && sample.size >= 16 &&
    om325_cue_word(sample.data) == 0x11be0 && om325_cue_word(sample.data + 4) == 16000 &&
    om325_cue_word(sample.data + 8) == 0x5fc080ffu && !om325_cue_word(sample.data + 12));
  C(!gh_audio_output_create(&output, &native) && !gh_audio_output_set_gain(output, 0));
  gh_se_mix mix;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
  gh_se_voice_engine *voices = NULL;
  C(!gh_se_voice_create(registry, output, &mix, &voices));
  om325_cue_observation observation = {0};
  uint32_t handle = 0, key = 0;
  C(!gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 2, 0, 0, om325_cue_probe,
                                  &observation, om325_cue_draw, &observation, &handle) &&
    !handle && !observation.probes && !observation.draws && model->sound_borrowers == borrowers &&
    !gh_se_voice_update(voices));
  /* New producer guard, distinct from the generic disabled-row lookup. */
  C(gh_se_voice_request_attached(voices, object, &key, model, 0, 2, 2, 0, 0, om325_cue_probe, &observation,
                                 om325_cue_draw, &observation, &handle) == GH_VOICE_UNSUPPORTED &&
    !handle);
  object->resource.source.generation++;
  C(gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 2, 0, 0, om325_cue_probe, &observation,
                                 om325_cue_draw, &observation, &handle) == GH_VOICE_UNSUPPORTED &&
    !handle);
  object->resource = resource;
  C(!observation.probes && !observation.draws && model->sound_borrowers == borrowers);
  /* Enabling2:2 with R200's real row0/sample0 must not manufacture an OM325
  * PCM profile. Registry copies the image, so restore bank before cleanup. */
  uint8_t authored[48];
  memcpy(authored, row2, 48);
  memcpy(row2, row0, 48);
  C(!gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token));
  C(gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 2, 0, 0, om325_cue_probe, &observation,
                                 om325_cue_draw, &observation, &handle) == GH_VOICE_UNSUPPORTED &&
    !handle);
  C(!gh_se_voice_abort_attached_owner(voices, object));
  memcpy(row2, authored, 48);
  C(!gh_audio_commit_se(registry, 2, ses, (size_t)file.size, &token) && !observation.probes &&
    !observation.draws && model->sound_borrowers == borrowers);
  C(!gh_se_voice_request_attached(voices, object, &key, model, -1, 2, 2, 0, 0, om325_cue_probe,
                                  &observation, om325_cue_draw, &observation, &handle) &&
    !handle);
  gh_se_voice_destroy(voices);
  gh_audio_output_destroy(output);
  gh_audio_registry_destroy(registry);
  free(ses);
  puts(
      "PASS OM325 R200.SES2:2 authored disabled handle0/no PCM/probe/MT; native owner/part refusals and real neighboring sample substitution rejected");
}
