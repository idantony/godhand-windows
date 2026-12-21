/* Recording output replaces only the physical device; all registered R500
 * actor, internal SES, source lifetime, MT and spatial DSP paths remain real. */
#include "game_actor_attached_sound.h"
#include "game_scene_dynamic_geometry.h"
typedef struct {uint64_t hash;size_t frames;uint16_t pitch;unsigned live;} r500_drink_pcm_record;
static r500_drink_pcm_record r500_drink_pcm[256];static unsigned r500_drink_pcm_count;
static max_align_t r500_drink_audio_identity;
static gh_voice_status r500_drink_record(gh_audio_output *o,const gh_adpcm_pcm *p,uint16_t pitch,uint32_t *handle)
{
 C(o==(gh_audio_output*)&r500_drink_audio_identity&&p&&p->samples&&p->frames&&r500_drink_pcm_count<256&&!p->loop_frames);
 uint64_t hash=UINT64_C(14695981039346656037);unsigned nonzero=0;
 for(size_t i=0;i<p->frames;i++){const uint16_t n=(uint16_t)p->samples[i];nonzero+=n!=0;hash=(hash^(n&255u))*UINT64_C(1099511628211);hash=(hash^(n>>8))*UINT64_C(1099511628211);}
 C(nonzero);r500_drink_pcm[r500_drink_pcm_count]=(r500_drink_pcm_record){hash,p->frames,pitch,1};*handle=++r500_drink_pcm_count;return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,float l,float r,uint32_t *h){C(rate&&l>=0&&r>=0);return r500_drink_record(o,p,(uint16_t)(rate*4096u/48000u),h);}
gh_voice_status __wrap_gh_audio_output_play_stereo(gh_audio_output *o,const gh_adpcm_pcm *p,uint32_t rate,float l,float r,uint32_t *h){C(rate&&l>=0&&r>=0);return r500_drink_record(o,p,(uint16_t)(rate*4096u/48000u),h);}
gh_voice_status __wrap_gh_audio_output_play_q12(gh_audio_output *o,const gh_adpcm_pcm *p,uint16_t pitch,float l,float r,uint32_t *h){C(pitch&&l>=0&&r>=0);return r500_drink_record(o,p,pitch,h);}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *o,uint32_t h,int *active,uint64_t *played){C(o==(gh_audio_output*)&r500_drink_audio_identity&&h&&h<=r500_drink_pcm_count);*active=r500_drink_pcm[h-1].live;*played=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *o,uint32_t h){C(o==(gh_audio_output*)&r500_drink_audio_identity&&h&&h<=r500_drink_pcm_count);r500_drink_pcm[h-1].live=0;return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *o,uint32_t h,float l,float r){C(o==(gh_audio_output*)&r500_drink_audio_identity&&h&&h<=r500_drink_pcm_count&&l>=0&&r>=0);return GH_VOICE_OK;}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *o,uint32_t h,uint16_t target,uint16_t pitch){C(o==(gh_audio_output*)&r500_drink_audio_identity&&h&&h<=r500_drink_pcm_count&&target&&pitch);return GH_VOICE_OK;}
typedef struct {gh_sound_scene *scene;const gh_bundle *bundle;gh_boot_work *work;gh_dvd_jobs *dvd;gh_heap *heap;gh_task_threads *threads;int done;} r500_drink_audio_loader;
static void r500_drink_load_audio(void *opaque,int32_t argument)
{r500_drink_audio_loader *l=opaque;C(!argument&&!gh_sound_scene_initialize_002cabe8(l->scene,l->bundle,l->work,l->dvd,l->heap,l->threads));l->done=1;}
typedef struct {gh_actor_attached_sound *source;gh_se_voice_engine *voices;gh_game_mt *random;unsigned requests,mask,last_slot;} r500_drink_sound_context;
static gh_actor_motion_status r500_drink_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r500_drink_sound_context *c=opaque;const gh_game_mt before=*c->random;
 if(!c->requests){
  gh_game_mt peek=before;uint32_t raw;C(!gh_game_mt_next_0030f348(&peek,&raw));
  gh_sound_span sample,tail;C(q->program==0x60&&!gh_audio_sample_at(c->source->b.scene->registry,2,4+raw%3,&sample,&tail));
  const uint32_t rate=word(sample.data+4);memcpy((uint8_t*)sample.data+4,&(uint32_t){11001},4);
  C(gh_actor_attached_sound_motion(c->source,q,handle,pc)==GH_ACTOR_MOTION_UNSUPPORTED&&*pc==0x35fc&&!*handle&&gh_se_voice_attached_reservations(c->voices)==1&&!memcmp(&peek,c->random,sizeof(peek)));
  memcpy((uint8_t*)sample.data+4,&rate,4);
 }
 gh_actor_motion_status status=gh_actor_attached_sound_motion(c->source,q,handle,pc);
 if(status)return status;
 gh_game_mt expected=before;uint32_t out;C(!gh_game_mt_next_0030f348(&expected,&out)&&!memcmp(&expected,c->random,sizeof(expected)));
 C(*handle);gh_se_voice_info info;C(!gh_se_voice_query(c->voices,*handle,&info)&&info.pending&&info.bank==2&&info.attached_model==q->model&&info.attached_part==-1);
 const int cry=q->program==0x60;C(cry?(info.program>=0x60&&info.program<=0x62):(q->program==0x51&&(info.program==0x51||info.program==0x52)));
 const unsigned index=cry?(unsigned)info.program-0x60:3u+(unsigned)info.program-0x51;
 C(info.sample_slot==(cry?4u+index:index-1u)&&info.rate==(cry?11000u:16000u));c->mask|=1u<<index;c->requests++;c->last_slot=info.sample_slot;
 return GH_ACTOR_MOTION_OK;
}
static void r500_drink_actual_voice(gh_disc *disc,gh_boot_work *work,gh_game_mt *random,
 const gh_bundle *room,gh_game_scene_tables *tables,gh_heap *heap,gh_enemy2a2_virtual_init *heavy,
 const gh_title_player_view *player,gh_enemy_other_move *pending,const gh_player_target_bindings *targets)
{
 gh_audio_registry *registry=NULL;gh_sound_control control={0};gh_sound_scene scene={0};gh_task_record32 records[4]={0};
 gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};gh_task_threads *threads=NULL;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&control,disc,registry)&&!gh_sound_scene_from_startup(&scene,&control,registry)&&!gh_task_threads_create(&manager,&threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);r500_drink_audio_loader loader={&scene,room,work,&dvd,heap,threads,0};int32_t task=-1;
 C(!gh_task_threads_start(threads,2,r500_drink_load_audio,&loader,0,&task));
 for(unsigned i=0;!loader.done&&i<32;i++)C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));C(loader.done&&scene.ready);
 gh_se_mix mix;gh_se_voice_engine *voices=NULL;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&r500_drink_audio_identity,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound source={0};const gh_actor_attached_sound_bindings binding={voices,&control,&scene,work,random};
 C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
 gh_dynamic_corner_tables corners={0};const size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes)&&!gh_dynamic_corners_from_elf(&corners,elf,elf_bytes)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff));free(elf);
 gh_actor_model *model=&heavy->prefix.model.model;uint8_t *raw=heavy->prefix.root->bytes;uint32_t pc=0,handle=0;
 const gh_game_mt before=*random;const unsigned borrowers=model->sound_borrowers;
 /* Semantic native call arguments, original C1 and due timer are the birth
  * certificate. A separate equal packet has the same original ABI. */
 gh_motion_sound_request wrong=pending->sound_request;wrong.part=model->parts;
 C(gh_actor_attached_sound_motion(&source,&wrong,&handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cbf78&&!handle&&model->sound_borrowers==borrowers&&!memcmp(&before,random,sizeof(before)));
 const uint32_t due=word(raw+0x600);put(raw+0x600,0x3f800000);wrong=pending->sound_request;
 C(gh_actor_attached_sound_motion(&source,&wrong,&handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cbf78&&!handle&&!memcmp(&before,random,sizeof(before)));put(raw+0x600,due);
 const uint8_t complete=heavy->prefix.motion.original_call.complete;heavy->prefix.motion.original_call.complete=0;
 C(gh_actor_attached_sound_motion(&source,&wrong,&handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cbf78&&!handle&&!memcmp(&before,random,sizeof(before)));heavy->prefix.motion.original_call.complete=complete;
 r500_drink_sound_context sound={&source,voices,random,0,0,0};
 gh_object_opacity_environment opacity={heavy->pose.bindings.init,NULL,player,1};C(!gh_enemy_other_move_bind_2a2_services(pending,&opacity,NULL,NULL,r500_drink_sound,&sound));
 gh_enemy_other_move later={0};unsigned delivered=0;
 for(unsigned tick=0;tick<500;tick++){
  gh_enemy_other_move *move=tick?&later:pending;
  if(tick){later=(gh_enemy_other_move){0};C(!gh_enemy_other_move_bind_targets(&later,targets)&&!gh_enemy_other_move_bind_2a2_services(&later,&opacity,NULL,NULL,r500_drink_sound,&sound));}
  const gh_game_mt move_before=*random;const unsigned requests_before=sound.requests;
  gh_actor_motion_status status=gh_enemy2a2_move_002856c0(move,heavy,player);
  if(status)fprintf(stderr,"R500 drink sound tick%u status%d pc%X stage%u\n",tick,status,move->frontier,move->stage);
  C(!status&&move->original_returned);gh_game_mt move_expected=move_before;uint32_t random_word;for(unsigned draw=0;draw<2*(sound.requests-requests_before);draw++)C(!gh_game_mt_next_0030f348(&move_expected,&random_word));C(!memcmp(&move_expected,random,sizeof(move_expected)));
  if(tick==0)C(word(raw+0x600)>0&&word(raw+0x604)>0); /* Original rearm after both real calls. */
  C(!gh_scene_dynamic_step_0012e840(tables->dynamic_native_owner,&corners,work,GH_STATIC_BINARY32_REFERENCE,&pc));
  /* Queued producer already returned and changed timers. Do not re-admit a
   * fresh call using those new fields; preserve the captured source epoch. */
  if(!tick){
   const uint64_t generation=model->enemy_entry->resource.source.generation;
   ((gh_enemy_entry*)model->enemy_entry)->resource.source.generation++;
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&!r500_drink_pcm_count);
   ((gh_enemy_entry*)model->enemy_entry)->resource.source.generation=generation;
   gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,2,sound.last_slot,&sample,&tail));const uint32_t rate=word(sample.data+4);memcpy((uint8_t*)sample.data+4,&(uint32_t){rate+1},4);
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&!r500_drink_pcm_count);memcpy((uint8_t*)sample.data+4,&rate,4);
   C(model->sound_borrowers==2&&!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);

  }
  const gh_game_mt physical_mt=*random;gh_voice_status updated=gh_se_voice_update(voices);if(updated)fprintf(stderr,"R500 drink PCM tick%u status%d pc%X\n",tick,updated,gh_se_voice_frontier(voices));C(!updated&&!memcmp(&physical_mt,random,sizeof(physical_mt)));
  if(r500_drink_pcm_count>delivered){
   for(unsigned n=delivered;n<r500_drink_pcm_count;n++){const r500_drink_pcm_record *record=&r500_drink_pcm[n];fprintf(stderr,"R500_DRINK_PCM %u frames%zu pitch%u hash%016llX\n",n,record->frames,record->pitch,(unsigned long long)record->hash);r500_drink_pcm[n].live=0;}
   delivered=r500_drink_pcm_count;
  }
 }
 fprintf(stderr,"R500_DRINK_COVERAGE requests%u mask%X pcm%u\n",sound.requests,sound.mask,delivered);
 C(sound.mask==31&&delivered==53&&r500_drink_pcm[0].frames==63032&&r500_drink_pcm[0].hash==UINT64_C(0x620b2ea7a6edabd5)&&r500_drink_pcm[1].frames==85099&&r500_drink_pcm[1].hash==UINT64_C(0xf5ac367c08b52bee)&&!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&!gh_task_threads_destroy(threads));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 puts("PASS real R500 drinking2:60/51 producer/C1/due negatives + queued source epoch + native finite PCM/MT/spatial paths, device-free");
}
