#include "se_voice.h"
#include "audio_startup.h"
#include "audio_events.h"
/* This fixture is called only by the explicit hardware-audio test path. */
typedef struct {
  prop_break_probe base;
  gh_se_voice_engine *voices;
  const gh_motion_sound_request *key;
  uint32_t handle;
  unsigned probes, draws, pause;
} round_prop_voice;
static gh_voice_status round_prop_voice_env(void *raw, const float position[4], int update,
                                            gh_se_attached_environment *env, uint32_t *pc)
{
  round_prop_voice *s = raw;
  (void)update;
  ++s->probes;
  if (s->pause) {
    *pc = 0x2cbf78;
    return GH_VOICE_UNSUPPORTED;
  }
  *env = (gh_se_attached_environment){.gain64_bits = 0x3f800000, .se_level_q8 = 0x5a00, .output_mode = 1};
  memcpy(env->listener_position_c0, position, 16);
  env->listener_position_c0[3] = 0x3f800000;
  for (unsigned i = 0; i < 4; ++i)
    env->listener_matrix_d0[5 * i] = 0x3f800000;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_voice_status round_prop_voice_draw(void *raw, uint32_t *word, uint32_t *pc)
{
  ++((round_prop_voice *)raw)->draws;
  *word = 0;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_actor_motion_status round_prop_live_sound(void *raw, const gh_motion_sound_request *request,
                                                    uint32_t *handle, uint32_t *pc)
{
  round_prop_voice *s = raw;
  (void)prop_break_sound(&s->base, request, handle, pc);
  C(gh_om_prop_break_sound_request(request->model, request));
  if (s->key)
    C(s->key == request);
  else
    s->key = request;
  if (s->base.sounds == 1) {
    gh_motion_sound_request copied = *request;
    gh_actor_model model_copy = *request->model;
    C(!gh_om_prop_break_sound_request(request->model, &copied) &&
      !gh_om_prop_break_sound_request(&model_copy, request));
    uint32_t rejected = 0;
    C(gh_se_voice_request_attached(s->voices, s->base.object, &copied, request->model, -1, 2, 1, 0, 0,
                                   round_prop_voice_env, s, round_prop_voice_draw, s,
                                   &rejected) == GH_VOICE_UNSUPPORTED &&
      !rejected);
    C(!gh_se_voice_abort_attached_owner(s->voices, s->base.object));
    C(gh_se_voice_request_attached(s->voices, s->base.object, request, request->model, 0, 2, 1, 0, 0,
                                   round_prop_voice_env, s, round_prop_voice_draw, s,
                                   &rejected) == GH_VOICE_UNSUPPORTED &&
      !rejected);
    C(!gh_se_voice_abort_attached_owner(s->voices, s->base.object) && !s->probes && !s->draws);
    C(gh_se_voice_request_attached(s->voices, s->base.object, request, request->model, -1, 2, 0, 0, 0,
                                   round_prop_voice_env, s, round_prop_voice_draw, s,
                                   &rejected) == GH_VOICE_UNSUPPORTED &&
      !rejected);
    C(!gh_se_voice_abort_attached_owner(s->voices, s->base.object) && !s->probes && !s->draws);
  }
  const gh_voice_status status = gh_se_voice_request_attached(
      s->voices, s->base.object, request, request->model, -1, request->bank, request->program, 0, 0,
      round_prop_voice_env, s, round_prop_voice_draw, s, handle);
  s->handle = *handle;
  *pc = status ? gh_se_voice_frontier(s->voices) : 0;
  return status ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_OK;
}
static void check_round_prop_live_voice(gh_disc *disc, gh_om_factory *factory, gh_om_object *object,
                                        const gh_object_move_request *request, gh_boot_work *work,
                                        const gh_om_frame_runtime *runtime,
                                        const gh_object_opacity_environment *env)
{
  C(object->source.type == 0x419 && work->room == 0x302);
  gh_actor_model *model = &object->initialization->model;
  const unsigned borrowers = model->sound_borrowers;
  size_t bytes;
  uint8_t *ses = load(disc, "se/r302.ses", &bytes);
  gh_audio_registry *registry = NULL;
  gh_audio_output *output = NULL;
  gh_audio_token token, published;
  uint16_t room_id = 0;
  int32_t native;
  C(!gh_audio_registry_create(&registry) &&
    !gh_audio_commit_room_se(registry, work->room, ses, bytes, disc, &token) &&
    gh_audio_room_source(registry, &published, &room_id) && room_id == work->room &&
    gh_audio_token_complete(registry, token));
  C(!gh_audio_output_create(&output, &native) && !gh_audio_output_set_gain(output, 0));
  float gain = 1;
  C(!gh_audio_output_get_gain(output, &gain) && gain == 0);
  gh_se_mix mix;
  gh_se_voice_engine *voices = NULL;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, output, &mix, &voices) &&
    !gh_se_voice_bind_pitch_reference(voices, disc));
  round_prop_voice probe = {.base = {.object = object, .model = model, .effect = 0xcc, .program = 1},
                            .voices = voices,
                            .pause = 1};
  gh_om_frame_runtime rt = *runtime;
  rt.context = &probe;
  rt.create_effect = prop_break_effect;
  rt.break_sound = round_prop_live_sound;
  memcpy(object->view.bytes + 0x2f4, &(uint32_t){2}, 4);
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_runtime(&frame, &rt) && !gh_om_frame_bind_environment(&frame, env));
  uint32_t pc = 0;
  const gh_game_mt before = runtime->init->random;
  C(gh_om_frame_move(&frame, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_UNSUPPORTED &&
    pc == 0x2cbf78 && probe.base.effects == 1 && probe.base.sounds == 1 && probe.probes == 1 &&
    !probe.handle && !memcmp(&before, &runtime->init->random, sizeof(before)));
  C(!gh_om_prop_break_sound_request(model, probe.key));
  const gh_audio_token previous = token;
  C(!gh_audio_commit_room_se(registry, work->room, ses, bytes, disc, &token) &&
    !gh_audio_token_complete(registry, previous) && gh_audio_token_complete(registry, token));
  probe.pause = 0;
  C(gh_om_frame_move(&frame, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_UNSUPPORTED &&
    !probe.handle && probe.base.effects == 1 && probe.base.sounds == 2 && probe.probes == 1 &&
    !memcmp(&before, &runtime->init->random, sizeof(before)));
  C(!gh_se_voice_abort_attached_owner(voices, object) && model->sound_borrowers == borrowers);
  const gh_object_step_status result =
      gh_om_frame_move(&frame, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &pc);
  C(probe.handle && probe.base.effects == 1 && probe.base.sounds == 3 &&
    !gh_om_prop_break_sound_request(model, probe.key));
  gh_se_voice_info info;
  C(!gh_se_voice_query(voices, probe.handle, &info) && info.bank == 2 && info.program == 1 &&
    info.rate == 16000);
  gh_sound_span descriptor, tail;
  gh_adpcm_pcm decoded = {0};
  C(!gh_audio_sample_at(registry, 2, info.sample_slot, &descriptor, &tail) && descriptor.size == 16 &&
    !gh_audio_decode_ps_adpcm(tail.data, tail.size, &decoded) && decoded.frames);
  size_t nonzero = 0;
  for (size_t i = 0; i < decoded.frames; ++i)
    nonzero += decoded.samples[i] != 0;
  C(nonzero);
  gh_audio_pcm_release(&decoded);
  C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, probe.handle, &info) && info.native_voice &&
    info.pitch_q12 && !info.pending && !gh_audio_output_get_gain(output, &gain) && gain == 0);
  const gh_game_mt committed = runtime->init->random;
  const uint32_t frontier = pc;
  C(gh_om_frame_move(&frame, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &pc) == result &&
    pc == frontier && probe.base.effects == 1 && probe.base.sounds == 3 &&
    !memcmp(&committed, &runtime->init->random, sizeof(committed)));
  C(!gh_se_voice_abort_attached_owner(voices, object) && model->sound_borrowers == borrowers);
  gh_se_voice_destroy(voices);
  gh_audio_output_destroy(output);
  gh_audio_registry_destroy(registry);
  free(ses);
  puts(
      "PASS realOL19 break2:1 from live callback; room generation retry, copiedkey/part refusal, native16000Hz PCM gain0, no duplicate effect/sound/MT");
}
