#include "se_voice.h"
#include "sound_scene.h"
typedef struct {uint64_t hash;size_t frames,loop_first,loop_frames;int live;} r508_bridge_pcm_record;
static r508_bridge_pcm_record r508_bridge_pcm[64];static unsigned r508_bridge_pcm_count;static max_align_t r508_bridge_audio_identity;
static gh_voice_status r508_bridge_record_pcm(gh_audio_output *output,const gh_adpcm_pcm *pcm,uint32_t *handle)
{
 C(output==(gh_audio_output*)&r508_bridge_audio_identity&&pcm&&pcm->samples&&pcm->frames&&r508_bridge_pcm_count<64);
 uint64_t h=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<pcm->frames;i++){const uint16_t n=(uint16_t)pcm->samples[i];nonzero+=n!=0;h=(h^(n&255))*UINT64_C(1099511628211);h=(h^(n>>8))*UINT64_C(1099511628211);}
 C(nonzero);C(!pcm->loop_first&&!pcm->loop_frames);
 r508_bridge_pcm[r508_bridge_pcm_count]=(r508_bridge_pcm_record){h,pcm->frames,pcm->loop_first,pcm->loop_frames,1};*handle=++r508_bridge_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){C(rate&&l>=0&&r>=0);return r508_bridge_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){C(rate&&l>=0&&r>=0);return r508_bridge_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output*o,const gh_adpcm_pcm*p,uint16_t pitch,float l,float r,uint32_t*h){C(pitch&&l>=0&&r>=0);return r508_bridge_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output*o,uint32_t h,int*active,uint64_t*played){C(o==(gh_audio_output*)&r508_bridge_audio_identity&&h&&h<=r508_bridge_pcm_count);*active=r508_bridge_pcm[h-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output*o,uint32_t h){C(o==(gh_audio_output*)&r508_bridge_audio_identity&&h&&h<=r508_bridge_pcm_count);r508_bridge_pcm[h-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output*o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&r508_bridge_audio_identity&&h&&h<=r508_bridge_pcm_count&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output*o,uint32_t h,uint16_t target,uint16_t pitch){C(o==(gh_audio_output*)&r508_bridge_audio_identity&&h&&h<=r508_bridge_pcm_count&&target&&pitch);return GH_VOICE_OK;}
typedef struct {gh_sound_scene *scene;const gh_bundle *bundle;gh_boot_work *work;gh_dvd_jobs *dvd;gh_heap *heap;gh_task_threads *threads;int done;} r508_bridge_audio_loader;
static void r508_bridge_load_audio(void *opaque,int32_t argument)
{r508_bridge_audio_loader*l=opaque;C(!argument&&!gh_sound_scene_initialize_002cabe8(l->scene,l->bundle,l->work,l->dvd,l->heap,l->threads));l->done=1;}
typedef struct {
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_sound_control control;gh_sound_scene scene;
 gh_task_record32 records[4];gh_task_manager manager;gh_task_threads *threads;
 gh_game_mt *random;gh_boot_work *work;unsigned requests,prepared;int16_t program[64];uint32_t handle[64];
} r508_bridge_voice_probe;
static void r508_bridge_voice_open(r508_bridge_voice_probe *p,gh_disc *disc,gh_boot_work *work,
 gh_game_mt *random,const gh_bundle *room,gh_heap *heap)
{
 C(p&&!p->registry);r508_bridge_pcm_count=0;memset(r508_bridge_pcm,0,sizeof(r508_bridge_pcm));p->random=random;p->work=work;
 C(!gh_audio_registry_create(&p->registry)&&!gh_audio_startup_load(p->registry,disc)&&
   !gh_sound_control_from_startup(&p->control,disc,p->registry)&&!gh_sound_scene_from_startup(&p->scene,&p->control,p->registry));
 p->manager=(gh_task_manager){.records=p->records,.capacity=4,.count=4,.current_index=-1};C(!gh_task_threads_create(&p->manager,&p->threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);r508_bridge_audio_loader loader={&p->scene,room,work,&dvd,heap,p->threads,0};int32_t slot=-1;
 C(!gh_task_threads_start(p->threads,2,r508_bridge_load_audio,&loader,0,&slot));
 for(unsigned i=0;!loader.done&&i<32;i++)C(!gh_tasks_run_matching_002d52a0(&p->manager).status&&!gh_dvd_pump(&dvd));C(loader.done&&p->scene.ready);
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(p->registry,(gh_audio_output*)&r508_bridge_audio_identity,&mix,&p->voices)&&!gh_se_voice_bind_pitch_reference(p->voices,disc));
 C(!gh_se_voice_bind_origin_seh(p->voices,p->scene.seh.bytes,p->scene.seh.size));
}

static gh_object_step_status r508_bridge_origin_sound(void *opaque,int16_t bank,int16_t program,uint32_t *pc)
{
 r508_bridge_voice_probe *p=opaque;C(p&&bank==2&&(program==0x1e||program==0x1f||program==0x20));
 uint32_t handle=0;gh_voice_status e=gh_se_voice_request_origin(p->voices,bank,program,-1,-1,0,0,&handle);
 if(e){*pc=gh_se_voice_frontier(p->voices);return e==GH_VOICE_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE;}
 p->requests++;if(handle){C(p->prepared<64);p->handle[p->prepared]=handle;p->program[p->prepared++]=program;
  gh_se_voice_info info;C(!gh_se_voice_query(p->voices,handle,&info)&&info.pending&&!info.attached&&!info.attached_model&&info.bank==2&&info.program==program);
 }
 *pc=0;return GH_OBJSTEP_OK;
}
static void r508_bridge_voice_flush(r508_bridge_voice_probe *p)
{
 const gh_game_mt before=*p->random;gh_voice_status e=gh_se_voice_update(p->voices);
 if(e)fprintf(stderr,"R508 voice update%d PC%X\n",e,gh_se_voice_frontier(p->voices));
 C(!e&&!memcmp(&before,p->random,sizeof(before)));
}
static void r508_bridge_voice_close(r508_bridge_voice_probe *p)
{
 C(p->requests==15&&p->prepared>=7&&r508_bridge_pcm_count>=7);
 unsigned wobble=0,start=0,complete=0;
 for(unsigned i=0;i<p->prepared;i++){gh_se_voice_info info;if(gh_se_voice_query(p->voices,p->handle[i],&info))continue;C(!info.pending&&info.native_voice&&!info.attached_model&&!info.attached);
  if(info.program==0x1e){C(info.sample_slot==2&&info.rate==16000&&info.pitch_q12);wobble++;}
  if(info.program==0x1f){C(info.frames==139403&&info.rate==48000);start++;}
  if(info.program==0x20){C(info.frames==70333&&info.rate==48000);complete++;}
 }
 C(wobble>=3&&start>=1&&complete==1);
 unsigned starts=0,completions=0;for(unsigned i=0;i<r508_bridge_pcm_count;i++){starts+=r508_bridge_pcm[i].frames==139403;completions+=r508_bridge_pcm[i].frames==70333;}C(starts==2&&completions==1);
 for(unsigned i=0;i<r508_bridge_pcm_count;i++)fprintf(stderr,"R508_PCM %u frames%zu hash%016llX\n",i,r508_bridge_pcm[i].frames,(unsigned long long)r508_bridge_pcm[i].hash);
 C(!gh_task_threads_destroy(p->threads));gh_se_voice_destroy(p->voices);gh_audio_registry_destroy(p->registry);p->registry=NULL;
 puts("PASS actual R508 global1E PCM/SDK pitch+two mono1F ADX starts+independent20 cue, queue+state continuation, no actor attachment or device");
}
