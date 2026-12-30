#include "se_voice.h"
#include "audio_startup.h"
#include "game_om_frame.h"
static uint32_t om33f_cue_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static void om33f_cue_put(uint8_t *p, uint32_t v)
{
  memcpy(p, &v, 4);
}
typedef struct {
  unsigned probes, draws, pause, effects, calls;
  gh_se_voice_engine *voices;
  gh_om_object *object;
  gh_voice_status status;
  uint32_t handle;
  uint32_t gain;
} om33f_cue_env;
static gh_voice_status om33f_cue_probe(void *raw, const float position[4], int update,
                                       gh_se_attached_environment *env, uint32_t *pc)
{
  om33f_cue_env *state = raw;
  (void)update;
  state->probes++;
  if (state->pause) {
    *pc = 0x2cbf78;
    return GH_VOICE_UNSUPPORTED;
  }
  *env =
      (gh_se_attached_environment){.output_mode = 1,
                                   .gain64_bits = state->gain,
                                   .se_level_q8 = 0x5a00,
                                   .listener_matrix_d0 = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
  memcpy(env->listener_position_c0, position, 16);
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_voice_status om33f_cue_draw(void *raw, uint32_t *word, uint32_t *pc)
{
  ((om33f_cue_env *)raw)->draws++;
  *word = 0;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_object_step_status om33f_break_effect(void *raw, const gh_actor_model *model,
                                                const uint32_t position[3], uint32_t yaw, uint32_t *pc)
{
  om33f_cue_env *env = raw;
  C(model == &env->object->initialization->model && !yaw && !memcmp(position, model->root.alias_f0, 12));
  ++env->effects;
  *pc = 0;
  return GH_OBJSTEP_OK;
}

static gh_actor_motion_status om33f_break_sound(void *raw, const gh_motion_sound_request *r,
                                                uint32_t *handle, uint32_t *pc)
{
  om33f_cue_env *env = raw;
  ++env->calls;
  C(gh_om_prop_break_sound_request(r->model, r) && r->bank == 2 && !r->program);
  env->status = gh_se_voice_request_attached(env->voices, env->object, r, r->model, -1, r->bank, r->program,
                                             0, 0, om33f_cue_probe, env, om33f_cue_draw, env, handle);
  env->handle = *handle;
  /* Stop after the real voice call. This test borrows the live scene and
   * must leave its mesh and random state untouched for the fade check. */
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

static void check_om33f_r203_break_audio(gh_disc *disc, gh_actor_model *model)
{
  C(model && model->work && model->work->room == 0x203);
  const gh_om_factory *factory = NULL;
  gh_om_object *object = (gh_om_object *)gh_om_registered_model_owner(model, &factory);
  C(object && factory);
  uint8_t *actor = model->root.bytes;
  const uint32_t state = om33f_cue_word(actor + 0x2f4), speed = om33f_cue_word(actor + 0x5a8);
  om33f_cue_put(actor + 0x2f4, 2);
  om33f_cue_put(actor + 0x5a8, 0x3f800000);
  C(gh_om33f_break_factory(model) == factory);
  const gh_object_view resource = object->resource;
  size_t index;
  gh_disc_entry file;
  C(!gh_disc_find(disc, "se/r203.ses", &index) && !gh_disc_entry_at(disc, index, &file));
  uint8_t *ses = malloc((size_t)file.size);
  C(ses && !gh_disc_read(disc, index, 0, ses, (size_t)file.size));
  gh_sound_bank bank;
  C(!gh_sound_bank_open(ses, (size_t)file.size, &bank));
  C(bank.sections[0].size >= 0x20 + 48 && om33f_cue_word(bank.sections[0].data) == 0x11 &&
    om33f_cue_word(bank.sections[0].data + 4) == 0x20);
  uint8_t *row = (uint8_t *)bank.sections[0].data + 0x20;
  /* Raw SES rows omit the runtime BANK/INDEX identity word.
  * 374CB8 writes bank2/index0 into the returned descriptor only. */
  C((size_t)(row - ses) == 0x60 && om33f_cue_word(row) == 0 && om33f_cue_word(row + 32) == 0x00030005 &&
    (size_t)(bank.sections[2].data - ses) == 0x4c0);
  gh_audio_output *output;
  int32_t native_error;
  C(!gh_audio_output_create(&output, &native_error) && !gh_audio_output_set_gain(output, 0));
  for (unsigned variant = 0; variant < 11; variant++) {
    gh_audio_registry *registry;
    gh_audio_token token;
    C(!gh_audio_registry_create(&registry) && !gh_audio_startup_load(registry, disc));
    uint8_t *copy = malloc((size_t)file.size);
    C(copy);
    memcpy(copy, ses, (size_t)file.size);
    const size_t offset = (size_t)(row - ses);
    if (variant == 1)
      om33f_cue_put(copy + offset + 32, 0x00030004);
    /* Keep real ADPCM bytes: change only the claimed offset to R103's
   * different5570. The R203 certificate must reject this substitution. */
    if (variant == 2)
      om33f_cue_put(copy + 0x4c0, 0x5570);
    /* Reject a different slot, unequal channels and a changed pitch
     * floor before any random draw or queued playback. */
    if (variant == 5)
      copy[offset + 4] ^= 1;
    if (variant == 6)
      copy[offset + 18] ^= 1;
    if (variant == 7)
      copy[offset + 24] ^= 1;
    /* A repacked room program can select a different valid ADPCM block
     * and a lower stereo gain. Bare bank registration cannot establish
     * a room owner, and a different room must not supply this cue. */
    if (variant == 9) {
      om33f_cue_put(copy + offset + 16, 0x00780078);
      om33f_cue_put(copy + 0x4c0, 0x57f0);
    }
    if (variant >= 8)
      C(!gh_audio_commit_room_se(registry, variant == 8 ? 0x103 : 0x203, copy, (size_t)file.size, disc,
                                 &token));
    else
      C(!gh_audio_commit_se(registry, 2, copy, (size_t)file.size, &token));
    uint8_t normalized[48];
    C(!gh_audio_get_program(registry, 2, 0, 0, normalized) && om33f_cue_word(normalized) == 2 &&
      !memcmp(normalized + 4, copy + offset + 4, 44));
    free(copy);
    gh_sound_span sample, tail;
    C(!gh_audio_sample_at(registry, 2, 0, &sample, &tail) && sample.size == 16);
    C(om33f_cue_word(sample.data) == (variant == 2 ? 0x5570u : variant == 9 ? 0x57f0u : 0x57e0u) &&
      om33f_cue_word(sample.data + 4) == 16000 && om33f_cue_word(sample.data + 8) == 0x5fc080ff &&
      !om33f_cue_word(sample.data + 12));
    gh_se_mix mix;
    gh_se_voice_engine *voices;
    C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
      !gh_se_voice_create(registry, output, &mix, &voices) &&
      !gh_se_voice_bind_pitch_reference(voices, disc));
    om33f_cue_env env = {.gain = 0x3f800000, .voices = voices, .object = object};
    gh_om_frame_state frame = {.phase = 2, .opacity_complete = 1};
    const gh_object_move_request request = {
        .handle = object->handle, .actor = object->view, .original_entry = 0x19f378};
    const float rate = 1;
    gh_game_collision_solids solids = {0};
    const gh_om_frame_runtime runtime = {.init = object->initialization->bindings->init,
                                         .canonical_rate = &rate,
                                         .solids = &solids,
                                         .context = &env,
                                         .break_effect = om33f_break_effect,
                                         .break_sound = om33f_break_sound};
    uint32_t pc = 0;
    if (variant >= 8)
      C(!gh_om_frame_bind_runtime(&frame, &runtime));
    uint32_t handle = 0;
    int key = 0;
    if (variant == 3)
      object->resource.source.generation++;
    if (variant == 10) {
      env.pause = 1;
      C(gh_om_frame_move(&frame,factory,&request,model->work,GH_STATIC_BINARY32_REFERENCE,&pc)==
        GH_OBJSTEP_UNSUPPORTED && pc==0x2cba48 && env.status==GH_VOICE_UNSUPPORTED &&
        !env.handle && env.probes==1 && !env.draws && env.effects==1 && env.calls==1);
      env.pause = 0;
      gh_audio_token prior = token;
      C(!gh_audio_commit_room_se(registry, 0x203, ses, (size_t)file.size, disc, &token) &&
        !gh_audio_token_complete(registry, prior) && gh_audio_token_complete(registry, token));
    }
    gh_voice_status result;
    if (variant >= 8) {
      C(gh_om_frame_move(&frame, factory, &request, model->work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
            GH_OBJSTEP_UNSUPPORTED &&
        pc == 0x2cba48 && env.effects == 1 && env.calls == (variant == 10 ? 2u : 1u));
      C(!gh_om_prop_break_sound_request(model, &frame.break_sound));
      result = env.status;
      handle = env.handle;
    } else {
      result = gh_se_voice_request_attached(voices, object, &key, model, variant == 4 ? 0 : -1, 2, 0, 0, 0,
                                            om33f_cue_probe, &env, om33f_cue_draw, &env, &handle);
    }
    object->resource = resource;
    if (variant && variant != 9) {
      C(result != GH_VOICE_OK && !handle && !env.draws);
      if (variant == 10) C(env.probes == 1);
      C(!gh_se_voice_abort_attached_owner(voices, object));
    } else {
      gh_se_voice_info info;
      C(!result && handle && !env.draws && !gh_se_voice_query(voices, handle, &info) && info.pending &&
        info.bank == 2 && !info.program && !info.sample_slot && info.rate == 16000 &&
        info.adsr1 == 0x80ff && info.adsr2 == 0x5fc0 && info.position_mode == 2);
      /* SES +18/+1A is the authored pitch range. Request leaves the
       * same voice unresolved until37D760; PCM inspection must refuse it. */
      const int16_t *pcm = NULL;
      size_t frames = 0;
      C(!info.pitch_q12 && gh_se_voice_pcm_view(voices, handle, &pcm, &frames) == GH_VOICE_UNSUPPORTED);
      gh_adpcm_pcm reference = {0};
      C(!gh_audio_decode_ps_adpcm(tail.data, tail.size, &reference) && reference.frames && reference.samples);
      const size_t source_frames = reference.frames;
      unsigned nonzero = 0;
      for (size_t i = 0; i < source_frames; i++) nonzero += reference.samples[i] != 0;
      C(nonzero);
      gh_audio_pcm_release(&reference);
      C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, handle, &info) && !info.pending &&
        info.native_voice && info.pitch_q12 &&
        info.frames == ((uint64_t)source_frames * 4096u + info.pitch_q12 - 1u) / info.pitch_q12);
      const uint32_t voice = info.native_voice;
      float left, right, after;
      C(!gh_audio_output_voice_gain_query(output, voice, &left, &right) && left >= 0 && right >= 0 &&
        left + right > 0);
      env.gain = 0x3f000000;
      C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, handle, &info) &&
        info.native_voice == voice && !env.draws);
      C(!gh_audio_output_voice_gain_query(output, voice, &after, &right) && after >= 0 && after <= left);
      C(!gh_se_voice_detach_actor_002ce488(voices, model) && !gh_se_voice_update(voices));
    }
    gh_se_voice_destroy(voices);
    C(!model->sound_borrowers);
    gh_audio_registry_destroy(registry);
  }
  gh_audio_output_destroy(output);
  free(ses);
  object->resource = resource;
  om33f_cue_put(actor + 0x2f4, state);
  om33f_cue_put(actor + 0x5a8, speed);
  puts(
      "PASS originalR203 SES2:0 flags5/sample57E0 realPCM+native spatial gain and detach; flags4/wrong5570/stale owner/part negatives");
}
