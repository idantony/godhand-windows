#ifndef GODHAND_PLATFORM_AUDIO_EVENTS_H
#define GODHAND_PLATFORM_AUDIO_EVENTS_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum gh_voice_status {GH_VOICE_OK,GH_VOICE_ARGUMENT,GH_VOICE_BOUNDS,GH_VOICE_UNSUPPORTED,GH_VOICE_MEMORY,GH_VOICE_PLATFORM,GH_VOICE_CAPACITY} gh_voice_status;
typedef struct gh_adpcm_pcm {int16_t *samples;size_t frames,source_bytes,loop_first,loop_frames;} gh_adpcm_pcm;
/* One bounded mono PS2 ADPCM one-shot, zero predictor history. Stops after
 * END block. Loop/repeat/unknown coefficients/flags return UNSUPPORTED, not a
 * shortened successful voice. Caller owns returned memory; release below. */
gh_voice_status gh_audio_decode_ps_adpcm(const void *,size_t,gh_adpcm_pcm *);
/* A bounded repeat sample. Output contains intro plus a complete first
 * pass and a predictor-stable repeat segment. Unsupported histories fail. */
gh_voice_status gh_audio_decode_ps_adpcm_loop(const void *,size_t,gh_adpcm_pcm *);
void gh_audio_pcm_release(gh_adpcm_pcm *);
typedef struct gh_audio_output gh_audio_output;
/* Real XAudio2.9 device, one owner thread. No device => PLATFORM, never a dummy
 * output. Platform PCM transport only; not the game's SeCall/ADSR interpreter. */
gh_voice_status gh_audio_output_create(gh_audio_output **,int32_t *native_error);
void gh_audio_output_destroy(gh_audio_output *);
/* Native user/output gain; zero still processes real source buffers. */
gh_voice_status gh_audio_output_set_gain(gh_audio_output *,float gain);
/* Actual mastering gain; the test cap is a separate OS session control. */
gh_voice_status gh_audio_output_get_gain(gh_audio_output *,float *gain);
/* Copies PCM until actual XAudio2 buffer completion; L/R gains0..1 explicit.
 * Successful submit/start is real voice consumption, not proof of audibility. */
gh_voice_status gh_audio_output_play(gh_audio_output *,const gh_adpcm_pcm *,
 uint32_t rate,float left,float right,uint32_t *voice);
/* Interleaved signed PCM16, left then right. Frames count sample pairs.
 * Each input channel is routed exclusively to its matching output. */
gh_voice_status gh_audio_output_play_stereo(gh_audio_output *,const gh_adpcm_pcm *,
 uint32_t rate,float left,float right,uint32_t *voice);
/* Original SPU2 pitch register units (4096 = 48000Hz). Host resampling replaces
 * hardware interpolation; preserves the original quantized playback rate. */
gh_voice_status gh_audio_output_play_q12(gh_audio_output *,const gh_adpcm_pcm *,
 uint16_t pitch_q12,float left,float right,uint32_t *voice);
gh_voice_status gh_audio_output_active(gh_audio_output *,uint32_t voice,int *active,uint64_t *played);
/* Absolute native per-source output matrix; does not touch master mute.
 * Original integer gain computation stays in core, transport accepts0..1. */
gh_voice_status gh_audio_output_voice_gain(gh_audio_output *,uint32_t voice,float left,float right);
/* Absolute pitch relative to the ratio already baked into the submitted PCM.
 * Preserves the same source and sample cursor during live SE parameter writes. */
gh_voice_status gh_audio_output_voice_pitch_ratio(gh_audio_output *,uint32_t voice,
 uint16_t target_q12,uint16_t submitted_q12);
gh_voice_status gh_audio_output_voice_gain_query(gh_audio_output *,uint32_t voice,float *left,float *right);
gh_voice_status gh_audio_output_stop(gh_audio_output *,uint32_t voice);
void gh_audio_output_reap(gh_audio_output *);
struct gh_audio_effect_config;struct gh_audio_spu2_reverb_preset;
/* Read-only callback evidence: independent wet frames continue after source
 * EOS/stop. These counters never participate in gameplay or DSP decisions. */
typedef struct {uint64_t frames,input_nonzero,wet_nonzero;uint8_t initialized,preset_type;} gh_audio_reverb_observation;
gh_voice_status gh_audio_output_reverb_observe(const gh_audio_output *,unsigned,gh_audio_reverb_observation *);
/* Lazy shared wet-only buses. The existing dry APIs/matrices remain direct to
 * mastering. Presets are the actual imported fixed SPU2 registers; see native
 * 24k/48k adaptation policy in audio_spu2_reverb.h. */
gh_voice_status gh_audio_output_reverb_publish(gh_audio_output *,const struct gh_audio_effect_config *,const struct gh_audio_spu2_reverb_preset *);
gh_voice_status gh_audio_output_play_reverb(gh_audio_output *,const gh_adpcm_pcm *,unsigned core,uint32_t rate,uint16_t pitch_q12,float left,float right,uint32_t *voice);
#ifdef GH_NATIVE_STARTUP_QA
#include "startup_qa_finite_audio_wait.h"
gh_voice_status gh_audio_output_qa_wait_finite_title(gh_audio_output *,uint32_t deadline_ms,gh_qa_finite_audio_wait *);
#endif
#ifdef __cplusplus
}
#endif
#endif
