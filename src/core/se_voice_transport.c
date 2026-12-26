#include "se_voice_transport.h"
/* Keep this TU small: test -D options rename only the platform callees.
 * Every adapter defines the complete fixed ABI, so a recorder linked before
 * native-modules.a satisfies it without extracting the ordinary adapter. */
gh_voice_status gh_se_voice_transport_output_play(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                  uint32_t rate, float left, float right, uint32_t *voice)
{
  return gh_audio_output_play(output, pcm, rate, left, right, voice);
}
gh_voice_status gh_se_voice_transport_output_active(gh_audio_output *output, uint32_t voice, int *active,
                                                    uint64_t *played)
{
  return gh_audio_output_active(output, voice, active, played);
}
gh_voice_status gh_se_voice_transport_output_stop(gh_audio_output *output, uint32_t voice)
{
  return gh_audio_output_stop(output, voice);
}
gh_voice_status gh_se_voice_transport_output_voice_gain(gh_audio_output *output, uint32_t voice, float left,
                                                        float right)
{
  return gh_audio_output_voice_gain(output, voice, left, right);
}
gh_voice_status gh_se_voice_transport_output_voice_pitch_ratio(gh_audio_output *output, uint32_t voice,
                                                               uint16_t target, uint16_t submitted)
{
  return gh_audio_output_voice_pitch_ratio(output, voice, target, submitted);
}
gh_voice_status gh_se_voice_transport_output_play_stereo(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                         uint32_t rate, float left, float right,
                                                         uint32_t *voice)
{
  return gh_audio_output_play_stereo(output, pcm, rate, left, right, voice);
}
gh_voice_status gh_se_voice_transport_output_play_q12(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                      uint16_t pitch, float left, float right,
                                                      uint32_t *voice)
{
  return gh_audio_output_play_q12(output, pcm, pitch, left, right, voice);
}
gh_voice_status gh_se_voice_transport_output_play_reverb(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                         unsigned core, uint32_t rate, uint16_t pitch,
                                                         float left, float right, uint32_t *voice)
{
  return gh_audio_output_play_reverb(output, pcm, core, rate, pitch, left, right, voice);
}
gh_audio_status gh_se_voice_transport_get_program(const gh_audio_registry *registry, int16_t bank,
                                                  int32_t index, int event_table, uint8_t descriptor[48])
{
  return gh_audio_get_program(registry, bank, index, event_table, descriptor);
}
gh_audio_status gh_se_voice_transport_sample_at(const gh_audio_registry *registry, int16_t bank,
                                                uint32_t slot, gh_sound_span *descriptor,
                                                gh_sound_span *tail)
{
  return gh_audio_sample_at(registry, bank, slot, descriptor, tail);
}
gh_voice_status gh_se_voice_transport_decode_ps_adpcm(const void *bytes, size_t count, gh_adpcm_pcm *pcm)
{
  return gh_audio_decode_ps_adpcm(bytes, count, pcm);
}
gh_voice_status gh_se_voice_transport_decode_ps_adpcm_loop(const void *bytes, size_t count,
                                                           gh_adpcm_pcm *pcm)
{
  return gh_audio_decode_ps_adpcm_loop(bytes, count, pcm);
}
