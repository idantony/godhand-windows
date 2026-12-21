#ifdef GH_TEST_R202_OPENING_PCM
#include "game_actor_attached_sound.h"
#include "game_actor_sequence.h"
#include "enemy_se_banks.h"
typedef struct{uint64_t hash;size_t frames,loop_first,loop_frames;uint16_t pitch;int live;} r202_pcm_record;
static r202_pcm_record r202_pcm[16];static unsigned r202_pcm_count;static max_align_t r202_audio_identity;
static gh_voice_status r202_record_pcm(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint16_t pitch,uint32_t *handle)
{
 C(out==(gh_audio_output*)&r202_audio_identity&&pcm&&pcm->samples&&pcm->frames&&r202_pcm_count<16);
 uint64_t digest=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<pcm->frames;++i){const uint16_t sample=(uint16_t)pcm->samples[i];nonzero+=sample!=0;
  digest=(digest^(sample&255u))*UINT64_C(1099511628211);digest=(digest^(sample>>8))*UINT64_C(1099511628211);}
 C(nonzero);r202_pcm[r202_pcm_count]=(r202_pcm_record){digest,pcm->frames,pcm->loop_first,pcm->loop_frames,pitch,1};*handle=++r202_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{C(rate&&left>=0&&right>=0);return r202_record_pcm(out,pcm,(uint16_t)((uint64_t)rate*4096/48000),handle);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *handle)
{return __wrap_gh_audio_output_play(out,pcm,rate,left,right,handle);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *out,const gh_adpcm_pcm *pcm,uint16_t pitch,float left,float right,uint32_t *handle)
{C(pitch&&left>=0&&right>=0);return r202_record_pcm(out,pcm,pitch,handle);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out,uint32_t handle,int *active,uint64_t *played)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);*active=r202_pcm[handle-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out,uint32_t handle)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count);r202_pcm[handle-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *out,uint32_t handle,float left,float right)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&left>=0&&right>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *out,uint32_t handle,uint16_t target,uint16_t pitch)
{C(out==(gh_audio_output*)&r202_audio_identity&&handle&&handle<=r202_pcm_count&&target&&pitch);return GH_VOICE_OK;}
typedef struct{
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_sound_control control;gh_sound_scene scene;gh_enemy_se_banks *banks;
 gh_actor_attached_sound adapter;gh_game_mt *random;gh_boot_work *work;gh_dvd_jobs dvd;
 gh_task_record32 records[4];gh_task_manager manager;gh_task_threads *threads;
 unsigned requests,prepared;uint32_t handle[7];gh_actor_model *model[7];uint8_t source_record[7][12];
} r202_opening_audio;
static r202_opening_audio r202_audio;
typedef struct{r202_opening_audio *audio;const gh_bundle *room;gh_heap *heap;int done;}r202_audio_load;
static void r202_audio_load_scene(void *opaque,int32_t argument)
{
 r202_audio_load *load_state=opaque;r202_opening_audio *audio=load_state->audio;
 C(!argument&&!gh_sound_scene_initialize_002cabe8(&audio->scene,load_state->room,audio->work,&audio->dvd,load_state->heap,audio->threads));load_state->done=1;
}
static gh_actor_motion_status r202_opening_pcm_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r202_opening_audio *audio=opaque;C(q&&audio==&r202_audio&&audio->requests<7&&gh_actor_motion_r202_entry_owner(&q->sequence_owner->b));
 static const uint8_t records[7][12]={{1,0,0x8d,0,0,0,0,0,0,0,0,0},{7,0,4,0,0,0,0,0,1,0,0,0},{8,0,0x8e,0,0,0,0,0,0,0,0,0},{24,0,0xae,0,0,0,0,0,0,0,0,0},{6,0,4,0,0,0,0,0,1,0,0,0},{18,0,0x8e,0,0,0,0,0,0,0,0,0},{1,0,0xae,0,0,0,0,0,0,0,0,0}};
 const unsigned ordinal=audio->requests;C(!memcmp(q->sequence_record,records[ordinal],12)&&q->sequence_record_index==(ordinal<4?ordinal:ordinal==4?0:ordinal==5?1:0));
 C(q->bank==(ordinal==1||ordinal==3||ordinal==4||ordinal==6?1:0)&&q->program==(ordinal==0?0x8d:ordinal==1||ordinal==4?4:ordinal==2||ordinal==5?0x8e:0x11));
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(audio->control.listener_position_c0,listener,16);
 const gh_game_mt random=*audio->random;const unsigned before=r202_pcm_count;
 gh_motion_sound_request copied=*q;uint32_t refused=0;
 C(gh_actor_attached_sound_motion(&audio->adapter,&copied,&refused,pc)&&!refused&&!memcmp(&random,audio->random,sizeof(random))&&r202_pcm_count==before);
 /* Optional independent variant coverage; default preserves the live prefix RNG. */
#ifdef GH_TEST_R202_PCM_SEED
 if(ordinal==1)gh_game_mt_seed_0030f2b0(audio->random,GH_TEST_R202_PCM_SEED);
#endif
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&audio->adapter,q,handle,pc);
 if(status)fprintf(stderr,"R202 real sound%u q%d:%X status%u pc%X\n",ordinal,q->bank,(unsigned)(uint16_t)q->program,status,*pc);
 if(status)return status;
 gh_se_voice_info info={0};C(*handle&&!gh_se_voice_query(audio->voices,*handle,&info)&&info.pending&&info.attached_model==q->model);
 fprintf(stderr,"R202 SOUND %u source%d:%X selected%d:%X flags? frames%u rate%u slot%u pitch%u\n",ordinal,q->bank,(unsigned)(uint16_t)q->program,info.bank,(unsigned)(uint16_t)info.program,info.frames,info.rate,info.sample_slot,info.pitch_q12);
 audio->handle[ordinal]=*handle;audio->model[ordinal]=q->model;memcpy(audio->source_record[ordinal],q->sequence_record,12);++audio->requests;return GH_ACTOR_MOTION_OK;
}
static void r202_opening_pcm_open(gh_disc *disc,const gh_enemy_actor_bindings *b,const gh_bundle *room,const void *elf,size_t elf_size)
{
 r202_opening_audio *audio=&r202_audio;C(!audio->registry);*audio=(r202_opening_audio){0};r202_pcm_count=0;memset(r202_pcm,0,sizeof(r202_pcm));
 audio->work=b->entry.work;audio->random=&b->entry.init->random;
 gh_dvd_jobs_init(&audio->dvd,disc);
 C(!gh_audio_registry_create(&audio->registry)&&!gh_audio_startup_load(audio->registry,disc)&&
  !gh_sound_control_from_startup(&audio->control,disc,audio->registry)&&!gh_sound_scene_from_startup(&audio->scene,&audio->control,audio->registry));
 audio->manager=(gh_task_manager){.records=audio->records,.capacity=4,.count=4,.current_index=-1};C(!gh_task_threads_create(&audio->manager,&audio->threads));
 r202_audio_load loader={audio,room,b->entry.room_heap,0};int32_t slot=-1;
 C(!gh_task_threads_start(audio->threads,2,r202_audio_load_scene,&loader,0,&slot));
 for(unsigned i=0;!loader.done&&i<64;++i)C(!gh_tasks_run_matching_002d52a0(&audio->manager).status&&!gh_dvd_pump(&audio->dvd));C(loader.done&&audio->scene.ready&&!audio->scene.seh.bytes);
 gh_se_mix mix={0};C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(audio->registry,(gh_audio_output*)&r202_audio_identity,&mix,&audio->voices)&&
  !gh_se_voice_bind_pitch_reference(audio->voices,disc)&&!gh_se_voice_bind_external_adx(audio->voices,disc,&audio->control,elf,elf_size));
 const gh_enemy_se_bindings sb={.control=&audio->control,.registry=audio->registry,.disc=disc,.dvd=&audio->dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap,.voices=audio->voices};
 C(!gh_enemy_se_banks_from_startup(&sb,&audio->banks));int32_t key=0,bank=-1;int ready=0;
 const uint32_t preload_flags=word((const uint8_t*)audio->work+0x5e4);put((uint8_t*)audio->work+0x5e4,preload_flags&~0x20000000u);
 C(!gh_enemy_se_normalize_002cb3a8(audio->banks,0x251,&key)&&key==0x250&&
  !gh_enemy_se_request_002cb278(audio->banks,b->entry.work,0x251,&bank)&&bank==1);
 for(unsigned i=0;!ready&&i<100;++i)C(!gh_dvd_pump(&audio->dvd)&&!gh_enemy_se_banks_update_002cf440(audio->banks)&&!gh_enemy_se_ready_002cb778(audio->banks,bank,&ready));C(ready);
 int32_t resolved=-1;C(!gh_enemy_se_resolve_002cb418(audio->banks,0x251,&resolved)&&resolved==bank);
 put((uint8_t*)audio->work+0x5e4,preload_flags);
 const gh_actor_attached_sound_bindings sound={audio->voices,&audio->control,&audio->scene,b->entry.work,audio->random};
 C(!gh_actor_attached_sound_bind(&audio->adapter,&sound)&&!gh_actor_attached_sound_bind_scene_tables(&audio->adapter,b->actors));
 r202_opening_real_sound=r202_opening_pcm_sound;r202_opening_real_context=audio;
}
static void r202_opening_pcm_flush(void)
{
 r202_opening_audio *audio=&r202_audio;const gh_game_mt random=*audio->random;
 gh_voice_status status=gh_se_voice_update(audio->voices);if(status)fprintf(stderr,"R202 PCM flush e%u pc%X req%u prepared%u\n",status,gh_se_voice_frontier(audio->voices),audio->requests,audio->prepared);C(!status);
 C(!memcmp(&random,audio->random,sizeof(random)));
 for(;audio->prepared<audio->requests;++audio->prepared){gh_se_voice_info info={0};C(!gh_se_voice_query(audio->voices,audio->handle[audio->prepared],&info)&&!info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count);
  const r202_pcm_record *record=r202_pcm+info.native_voice-1;C(record->frames==info.frames&&record->hash&&!record->loop_frames&&!record->loop_first);
  const uint64_t digest=info.bank==0?(info.program==0x8d?UINT64_C(0xEEB9500B2504EBC8):UINT64_C(0x438D4F606E6B799B)):
   info.program==4?UINT64_C(0x3B989267BD687B92):info.program==5?UINT64_C(0xE70B51B153505688):
   info.program==6?UINT64_C(0x7BCC16A4D49AACDB):UINT64_C(0xD947FD403BFD8481);
  const size_t decoded_frames=info.bank==0?(info.program==0x8d?30060u:30854u):
   info.program==4?16522u:info.program==5?19899u:info.program==6?30873u:18827u;
  if(audio->prepared<4)C(record->hash==digest&&record->frames==decoded_frames);

  fprintf(stderr,"R202 PCM %u bank%d program%X sample%u frames%u pitch%u hash%016llX\n",audio->prepared,info.bank,(unsigned)(uint16_t)info.program,info.sample_slot,info.frames,info.pitch_q12,(unsigned long long)record->hash);
 }
}
static void r202_opening_pcm_close(void)
{
 r202_opening_audio *audio=&r202_audio;C(audio->requests==7&&audio->prepared==7&&r202_pcm_count==7);
 C(!gh_actor_attached_sound_abort(&audio->adapter));
 for(unsigned i=0;i<7;++i)C(!r202_pcm[i].live);
}
static void r202_opening_pcm_dispose(void)
{
 r202_opening_audio *audio=&r202_audio;
 C(!gh_enemy_se_banks_destroy(audio->banks)&&!gh_task_threads_destroy(audio->threads));
 gh_se_voice_destroy(audio->voices);gh_audio_registry_destroy(audio->registry);audio->registry=NULL;
 for(unsigned i=0;i<7;++i)C(!r202_pcm[i].live);
}
static void r202_opening_configure_pcm(void)
{
 r202_opening_voice_open=r202_opening_pcm_open;r202_opening_voice_flush=r202_opening_pcm_flush;r202_opening_voice_close=r202_opening_pcm_close;
}
#endif
