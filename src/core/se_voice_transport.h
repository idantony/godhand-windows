#ifndef GODHAND_CORE_SE_VOICE_TRANSPORT_H
#define GODHAND_CORE_SE_VOICE_TRANSPORT_H
#include "../platform/audio_startup.h"
#include "../platform/audio_events.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Fixed external-call boundary for se_voice.c. Ordinary builds link the
 * forwarding module from the shared archive; recorder tests link their own
 * macro-compiled forwarding object first. No runtime dispatch or ownership. */
gh_voice_status gh_se_voice_transport_output_play(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                  uint32_t rate, float left, float right, uint32_t *voice);
gh_voice_status gh_se_voice_transport_output_active(gh_audio_output *output, uint32_t voice, int *active,
                                                    uint64_t *played);
gh_voice_status gh_se_voice_transport_output_stop(gh_audio_output *output, uint32_t voice);
gh_voice_status gh_se_voice_transport_output_voice_gain(gh_audio_output *output, uint32_t voice, float left,
                                                        float right);
gh_voice_status gh_se_voice_transport_output_voice_pitch_ratio(gh_audio_output *output, uint32_t voice,
                                                               uint16_t target, uint16_t submitted);
gh_voice_status gh_se_voice_transport_output_play_stereo(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                         uint32_t rate, float left, float right,
                                                         uint32_t *voice);
gh_voice_status gh_se_voice_transport_output_play_q12(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                      uint16_t pitch, float left, float right,
                                                      uint32_t *voice);
gh_voice_status gh_se_voice_transport_output_play_reverb(gh_audio_output *output, const gh_adpcm_pcm *pcm,
                                                         unsigned core, uint32_t rate, uint16_t pitch,
                                                         float left, float right, uint32_t *voice);
gh_audio_status gh_se_voice_transport_get_program(const gh_audio_registry *registry, int16_t bank,
                                                  int32_t index, int event_table, uint8_t descriptor[48]);
gh_audio_status gh_se_voice_transport_sample_at(const gh_audio_registry *registry, int16_t bank,
                                                uint32_t slot, gh_sound_span *descriptor,
                                                gh_sound_span *tail);
gh_voice_status gh_se_voice_transport_decode_ps_adpcm(const void *bytes, size_t count, gh_adpcm_pcm *pcm);
gh_voice_status gh_se_voice_transport_decode_ps_adpcm_loop(const void *bytes, size_t count,
                                                           gh_adpcm_pcm *pcm);
#ifdef __cplusplus
}
#endif
#endif
