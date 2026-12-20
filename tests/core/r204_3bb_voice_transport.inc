/* This component test hashes real decoded PCM; it never opens a device. */
#include "game_actor_attached_sound.h"
#ifdef GH_TEST_R204_PCM_TRANSPORT
typedef struct {uint64_t hash;size_t frames,loop_first,loop_frames;int live;} r204_pcm_record;
static r204_pcm_record r204_pcm[8];static unsigned r204_pcm_count;static max_align_t r204_audio_identity;
static gh_voice_status r204_record_pcm(gh_audio_output *output,const gh_adpcm_pcm *pcm,uint32_t *handle)
{
 C(output==(gh_audio_output *)&r204_audio_identity&&pcm&&pcm->samples&&pcm->frames&&r204_pcm_count<8);
 uint64_t hash=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<pcm->frames;i++){const uint16_t n=(uint16_t)pcm->samples[i];nonzero+=n!=0;
  hash=(hash^(n&255u))*UINT64_C(1099511628211);hash=(hash^(n>>8))*UINT64_C(1099511628211);}
 C(nonzero);r204_pcm[r204_pcm_count]=(r204_pcm_record){hash,pcm->frames,pcm->loop_first,pcm->loop_frames,1};
 *handle=++r204_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,
 float left,float right,uint32_t *h){C(rate&&left>=0&&right>=0);return r204_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,
 float left,float right,uint32_t *h){C(rate&&left>=0&&right>=0);return r204_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *o,const gh_adpcm_pcm *p,uint16_t pitch,
 float left,float right,uint32_t *h){C(pitch&&left>=0&&right>=0);return r204_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *o,uint32_t h,int *active,uint64_t *played)
{C(o==(gh_audio_output *)&r204_audio_identity&&h&&h<=r204_pcm_count);*active=r204_pcm[h-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *o,uint32_t h)
{C(o==(gh_audio_output *)&r204_audio_identity&&h&&h<=r204_pcm_count);r204_pcm[h-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *o,uint32_t h,float left,float right)
{C(o==(gh_audio_output *)&r204_audio_identity&&h&&h<=r204_pcm_count&&left>=0&&right>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *o,uint32_t h,uint16_t target,uint16_t pitch)
{C(o==(gh_audio_output *)&r204_audio_identity&&h&&h<=r204_pcm_count&&target&&pitch);return GH_VOICE_OK;}
typedef struct {gh_sound_scene *scene;gh_bundle *bundle;gh_boot_work *work;
 gh_dvd_jobs *dvd;gh_heap *heap;gh_task_threads *threads;int done;} r204_audio_loader;
static void r204_load_scene(void *raw,int32_t unused)
{(void)unused;r204_audio_loader *s=raw;C(!gh_sound_scene_initialize_002cabe8(s->scene,s->bundle,s->work,s->dvd,s->heap,s->threads));s->done=1;}
#endif
