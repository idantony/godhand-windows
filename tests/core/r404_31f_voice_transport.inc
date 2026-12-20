/* Device-free true31F B5 transport. Included only by the dedicated press
 * component; the state machine supplies the actual retained direct request. */
#ifdef GH_TEST_R404_PCM_TRANSPORT
#include "game_actor_attached_sound.h"
#include "game_scene_dynamic_geometry.h"
typedef struct {uint64_t hash;size_t frames,loop_first,loop_frames;int live;} r404_press_pcm_record;
static r404_press_pcm_record r404_press_pcm[64];static unsigned r404_press_pcm_count;static max_align_t r404_press_audio_identity;
static gh_voice_status r404_press_record_pcm(gh_audio_output *output,const gh_adpcm_pcm *pcm,uint32_t *handle)
{
 C(output==(gh_audio_output*)&r404_press_audio_identity&&pcm&&pcm->samples&&pcm->frames&&r404_press_pcm_count<64);
 uint64_t h=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<pcm->frames;i++){const uint16_t n=(uint16_t)pcm->samples[i];nonzero+=n!=0;h=(h^(n&255))*UINT64_C(1099511628211);h=(h^(n>>8))*UINT64_C(1099511628211);}
 C(nonzero);if(pcm->frames==14084)C(pcm->loop_first==8120&&pcm->loop_frames==5964&&h==UINT64_C(0xA46FE354F47CE0C6));else C(!pcm->loop_first&&!pcm->loop_frames);
 r404_press_pcm[r404_press_pcm_count]=(r404_press_pcm_record){h,pcm->frames,pcm->loop_first,pcm->loop_frames,1};*handle=++r404_press_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){C(rate&&l>=0&&r>=0);return r404_press_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output*o,const gh_adpcm_pcm*p,uint32_t rate,float l,float r,uint32_t*h){C(rate&&l>=0&&r>=0);return r404_press_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output*o,const gh_adpcm_pcm*p,uint16_t pitch,float l,float r,uint32_t*h){C(pitch&&l>=0&&r>=0);return r404_press_record_pcm(o,p,h);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output*o,uint32_t h,int*active,uint64_t*played){C(o==(gh_audio_output*)&r404_press_audio_identity&&h&&h<=r404_press_pcm_count);*active=r404_press_pcm[h-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output*o,uint32_t h){C(o==(gh_audio_output*)&r404_press_audio_identity&&h&&h<=r404_press_pcm_count);r404_press_pcm[h-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output*o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&r404_press_audio_identity&&h&&h<=r404_press_pcm_count&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output*o,uint32_t h,uint16_t target,uint16_t pitch){C(o==(gh_audio_output*)&r404_press_audio_identity&&h&&h<=r404_press_pcm_count&&target&&pitch);return GH_VOICE_OK;}
typedef struct {gh_sound_scene *scene;const gh_bundle *bundle;gh_boot_work *work;gh_dvd_jobs *dvd;gh_heap *heap;gh_task_threads *threads;int done;} r404_press_audio_loader;
static void r404_press_load_audio(void *opaque,int32_t argument)
{r404_press_audio_loader*l=opaque;C(!argument&&!gh_sound_scene_initialize_002cabe8(l->scene,l->bundle,l->work,l->dvd,l->heap,l->threads));l->done=1;}
typedef struct {
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_sound_control control;gh_sound_scene scene;
 gh_actor_attached_sound source;gh_task_record32 records[4];gh_task_manager manager;gh_task_threads *threads;
 gh_dynamic_corner_tables corners;const gh_dynamic_corner_tables *world_corners;gh_game_scene_tables *tables;
 gh_game_mt *random;gh_boot_work *work;unsigned requests,prepared;uint8_t checked_pcm;int16_t program[64];uint8_t checked_program;uint32_t handle[64];gh_actor_model *model[64];
} r404_press_voice_probe;
static void r404_press_voice_open(r404_press_voice_probe *p,gh_disc *disc,gh_boot_work *work,
 gh_game_mt *random,const gh_bundle *room,gh_game_scene_tables *tables,gh_heap *heap)
{
 C(p&&!p->registry);r404_press_pcm_count=0;memset(r404_press_pcm,0,sizeof(r404_press_pcm));p->random=random;p->work=work;
 C(!gh_audio_registry_create(&p->registry)&&!gh_audio_startup_load(p->registry,disc)&&
   !gh_sound_control_from_startup(&p->control,disc,p->registry)&&!gh_sound_scene_from_startup(&p->scene,&p->control,p->registry));
 p->manager=(gh_task_manager){.records=p->records,.capacity=4,.count=4,.current_index=-1};C(!gh_task_threads_create(&p->manager,&p->threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);r404_press_audio_loader loader={&p->scene,room,work,&dvd,heap,p->threads,0};int32_t slot=-1;
 C(!gh_task_threads_start(p->threads,2,r404_press_load_audio,&loader,0,&slot));
 for(unsigned i=0;!loader.done&&i<32;i++)C(!gh_tasks_run_matching_002d52a0(&p->manager).status&&!gh_dvd_pump(&dvd));C(loader.done&&p->scene.ready);
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(p->registry,(gh_audio_output*)&r404_press_audio_identity,&mix,&p->voices)&&!gh_se_voice_bind_pitch_reference(p->voices,disc));
 const gh_actor_attached_sound_bindings b={p->voices,&p->control,&p->scene,work,random};
 C(!gh_actor_attached_sound_bind(&p->source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&p->source,tables));
 p->tables=tables;C(tables->dynamic_native_owner);
 if(tables->dynamic_native_owner->world_tables)p->world_corners=tables->dynamic_native_owner->world_tables;
 else{const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes)&&
   !gh_dynamic_corners_from_elf(&p->corners,elf,elf_bytes)&&!gh_dynamic_corners_initialize_00133670(&p->corners,1,0xffff));free(elf);p->world_corners=&p->corners;}

}
static gh_object_step_status r404_press_voice_sound(r404_press_voice_probe *p,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 C(p&&request&&request->program>=0xb5&&request->program<=0xb7&&request->bank==2&&request->part==request->model->parts+1&&gh_om31f_direct_sound_request(request->model,request));
 const gh_game_mt before=*p->random;
 /* A real near-field listener, rather than the startup origin behind the
  * room's authored occluders. This exercises the original bit100 ray. */
 float listener[4];memcpy(listener,request->part->alias_f0,16);listener[1]+=1.3f;listener[2]+=.1f;
 memcpy(p->control.listener_position_c0,listener,16);
 const unsigned program_bit=1u<<(request->program-0xb5);
 if(!(p->checked_program&program_bit)){
  gh_motion_sound_request copied=*request;uint32_t refused=0;
  C(gh_actor_attached_sound_motion(&p->source,&copied,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(p->voices));
  gh_motion_sound_request *issued=(gh_motion_sound_request*)request;const gh_actor_part *part=issued->part;issued->part=issued->model->parts;
  C(gh_actor_attached_sound_motion(&p->source,request,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(p->voices));issued->part=part;
  gh_om_object *object=(gh_om_object*)gh_om31f_registered_owner(request->model,NULL);C(object);
  gh_om31f_state *state=(gh_om31f_state*)object->initialization;const uint32_t site=state->direct_sound_site;
  state->direct_sound_site^=4;C(gh_actor_attached_sound_motion(&p->source,request,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(p->voices));state->direct_sound_site=site;
  const uint8_t phase=object->view.bytes[0x2f6];object->view.bytes[0x2f6]^=1;
  C(gh_actor_attached_sound_motion(&p->source,request,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(p->voices));object->view.bytes[0x2f6]=phase;
  if(request->program!=0xb5){const uint8_t complete=state->cycle_effect.complete;state->cycle_effect.complete=0;
   C(gh_actor_attached_sound_motion(&p->source,request,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x2cbf78&&!refused&&!gh_se_voice_attached_reservations(p->voices));state->cycle_effect.complete=complete;
   const int16_t program=issued->program;issued->program=0xb8;C(!gh_om31f_direct_sound_request(request->model,request));issued->program=program;
  }
  gh_sound_span descriptor,tail;C(!gh_audio_sample_at(p->registry,2,(unsigned)request->program-0xb0,&descriptor,&tail));const uint32_t rate=u32(descriptor.data+4),wrong_rate=16001;
  memcpy((uint8_t*)descriptor.data+4,&wrong_rate,4);
  C(gh_actor_attached_sound_motion(&p->source,request,&refused,frontier)==GH_ACTOR_MOTION_UNSUPPORTED&&*frontier==0x35fc&&!refused&&gh_se_voice_attached_reservations(p->voices)==1);
  memcpy((uint8_t*)descriptor.data+4,&rate,4);
 }
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&p->source,request,handle,frontier);
 if(status)fprintf(stderr,"R404 B5 native voice status%d pc%X\n",status,*frontier);
 C(!status&&!memcmp(&before,p->random,sizeof(before)));p->requests++;p->checked_program|=program_bit;
 if(*handle){C(p->prepared<64);p->handle[p->prepared]=*handle;p->program[p->prepared]=request->program;p->model[p->prepared++]=(gh_actor_model*)request->model;
  gh_se_voice_info info;C(!gh_se_voice_query(p->voices,*handle,&info));C(info.pending&&info.bank==2&&info.program==request->program&&info.sample_slot==(unsigned)request->program-0xb0&&info.rate==16000&&info.frames==(request->program==0xb5?14084u:request->program==0xb6?105446u:70494u)&&info.attached_model==request->model&&info.attached_part==1);
  float position[4];memcpy(position,request->part->alias_f0,16);volatile float y=position[1]+1.3f;position[1]=y;C(!memcmp(position,info.source_position,16));}
 return GH_OBJSTEP_OK;
}
static void r404_press_voice_flush(r404_press_voice_probe *p)
{
 if(!p->prepared)return;const gh_game_mt mt=*p->random;
 /* Original12E840 precedes the audio occlusion consumer in the complete
  * scene frame. Drive the genuine registered box/quad update in this fixture. */
 uint32_t world_pc=0;C(!gh_scene_dynamic_step_0012e840(p->tables->dynamic_native_owner,p->world_corners,p->work,GH_STATIC_BINARY32_REFERENCE,&world_pc));
 /* The real machine returned, cleared the producer and moved into phase1.
  * Deferred PCM uses the captured registration, not that old FSM state. */
 unsigned pending_mask=0;gh_om_object *pending_owner=NULL;
 for(unsigned i=0;i<p->prepared;i++){gh_se_voice_info info;if(gh_se_voice_query(p->voices,p->handle[i],&info)||!info.pending)continue;
  pending_mask|=1u<<(p->program[i]-0xb5);pending_owner=(gh_om_object*)gh_om31f_registered_owner(p->model[i],NULL);C(pending_owner);}
 if(pending_mask&~p->checked_pcm){
  C(pending_owner&&u32(pending_owner->view.bytes+0x2f4)!=1);const uint64_t generation=pending_owner->resource.source.generation;const unsigned count=r404_press_pcm_count;pending_owner->resource.source.generation++;
  C(gh_se_voice_update(p->voices)!=GH_VOICE_OK&&gh_se_voice_frontier(p->voices)==0x2ce588&&r404_press_pcm_count==count);
  pending_owner->resource.source.generation=generation;
 }
 gh_voice_status status=gh_se_voice_update(p->voices);if(status)fprintf(stderr,"R404 B5 flush status%d pc%X\n",status,gh_se_voice_frontier(p->voices));
 C(!status&&r404_press_pcm_count&&!memcmp(&mt,p->random,sizeof(mt)));p->checked_pcm|=(uint8_t)pending_mask;
 for(unsigned i=0;i<p->prepared;i++){gh_se_voice_info info;if(gh_se_voice_query(p->voices,p->handle[i],&info))continue;
  C(!info.pending&&info.native_voice&&info.bank==2&&info.program==p->program[i]&&info.rate==16000&&info.sample_slot==(unsigned)p->program[i]-0xb0);
  const r404_press_pcm_record *record=r404_press_pcm+info.native_voice-1;C(info.native_voice<=r404_press_pcm_count&&record->frames==info.frames);
  if(info.program!=0xb5){const uint64_t raw_frames=info.program==0xb6?35140u:23492u;C(info.pitch_q12&&info.frames==(raw_frames*4096+info.pitch_q12-1)/info.pitch_q12&&!record->loop_frames&&!record->loop_first);}}
}
gh_object_step_status r404_press_voice_stop(r404_press_voice_probe *p,uint32_t handle,uint32_t *frontier)
{if(frontier)*frontier=0;return gh_se_voice_stop_actor_002cbba0(p->voices,handle)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static void r404_press_voice_close(r404_press_voice_probe *p)
{
 for(unsigned i=0;i<r404_press_pcm_count;i++)fprintf(stderr,"R404_PRESS_PCM %u frames%zu loop%zu/%zu hash%016llX\n",i,r404_press_pcm[i].frames,r404_press_pcm[i].loop_first,r404_press_pcm[i].loop_frames,(unsigned long long)r404_press_pcm[i].hash);
 C(p->checked_program==7&&p->checked_pcm==7&&r404_press_pcm_count==22);C(!gh_actor_attached_sound_abort(&p->source));for(unsigned i=0;i<p->prepared;i++)C(!p->model[i]->sound_borrowers);
 C(!gh_task_threads_destroy(p->threads));gh_se_voice_destroy(p->voices);gh_audio_registry_destroy(p->registry);p->registry=NULL;
 puts("PASS actual R40431F directB5 B6 B7/part1 strictproducer + copiedrequest/sample/epoch negatives, native loopPCM queued after FSM change, no extraMT/no device");
}
static r404_press_voice_probe r404_press_real_voice;
static void r404_press_voice_open_adapter(gh_disc *disc,gh_boot_work *work,gh_game_mt *random,
 const gh_bundle *room,gh_game_scene_tables *tables,gh_heap *heap)
{C(!r404_press_real_voice.registry);memset(&r404_press_real_voice,0,sizeof(r404_press_real_voice));r404_press_voice_open(&r404_press_real_voice,disc,work,random,room,tables,heap);}
static gh_actor_motion_status r404_press_voice_sound_adapter(void *opaque,const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{C(opaque==&r404_press_real_voice);return (gh_actor_motion_status)r404_press_voice_sound(opaque,request,handle,frontier);}
static void r404_press_voice_flush_adapter(void){r404_press_voice_flush(&r404_press_real_voice);}
static void r404_press_voice_close_adapter(void){r404_press_voice_close(&r404_press_real_voice);}
static void r404_press_configure_real_voice(void)
{
 r404_press_real_sound=r404_press_voice_sound_adapter;r404_press_real_context=&r404_press_real_voice;
 r404_press_voice_open_hook=r404_press_voice_open_adapter;r404_press_voice_flush_hook=r404_press_voice_flush_adapter;
 r404_press_voice_close_hook=r404_press_voice_close_adapter;
}
#endif
