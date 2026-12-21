#include "game_actor_attached_sound.h"
#include "audio_events.h"
#include <windows.h>
static unsigned r801_record_count,r801_record_nonzero,r801_record_wet,r801_record_core;static uint64_t r801_record_hash;static size_t r801_record_frames;
/* Test-only recorder forwards the unmodified prepared PCM to real XAudio2. */
gh_voice_status r801_wait_record_play(gh_audio_output *output,const gh_adpcm_pcm *pcm,uint32_t rate,float left,float right,uint32_t *voice){
 uint64_t hash=UINT64_C(14695981039346656037);unsigned nonzero=0;for(size_t i=0;i<pcm->frames;i++){hash^=(uint16_t)pcm->samples[i]&255u;hash*=UINT64_C(1099511628211);hash^=(uint16_t)pcm->samples[i]>>8;hash*=UINT64_C(1099511628211);nonzero|=(unsigned)(uint16_t)pcm->samples[i];}
 gh_voice_status status=gh_audio_output_play(output,pcm,rate,left,right,voice);if(!status){++r801_record_count;r801_record_hash=hash;r801_record_frames=pcm->frames;r801_record_nonzero=nonzero;}return status;
}
gh_voice_status r801_wait_record_reverb(gh_audio_output *output,const gh_adpcm_pcm *pcm,unsigned core,uint32_t rate,uint16_t pitch,float left,float right,uint32_t *voice){
 uint64_t hash=UINT64_C(14695981039346656037);unsigned nonzero=0;for(size_t i=0;i<pcm->frames;i++){hash^=(uint16_t)pcm->samples[i]&255u;hash*=UINT64_C(1099511628211);hash^=(uint16_t)pcm->samples[i]>>8;hash*=UINT64_C(1099511628211);nonzero|=(unsigned)(uint16_t)pcm->samples[i];}
 gh_voice_status status=gh_audio_output_play_reverb(output,pcm,core,rate,pitch,left,right,voice);if(!status){++r801_record_count;r801_record_hash=hash;r801_record_frames=pcm->frames;r801_record_nonzero=nonzero;r801_record_wet=1;r801_record_core=core;}return status;
}
static struct {gh_audio_registry *registry;gh_audio_output *output;gh_sound_control control;gh_se_mix mix;gh_se_voice_engine *voices;gh_dvd_jobs dvd;gh_enemy_se_banks *banks;gh_actor_attached_sound adapter;gh_sound_scene scene;gh_game_scene_tables tables;int32_t bank;uint32_t handle;unsigned program;} r801_audio;
static void r801_audio_open(gh_disc *disc,gh_heap *heap,gh_game_init_state *init,gh_boot_work *work,gh_enemy_entry *entry,const void *elf,size_t bytes,const gh_bundle *room){
 memset(&r801_audio,0,sizeof(r801_audio));r801_record_count=0;r801_record_hash=0;r801_record_frames=0;r801_record_nonzero=0;r801_record_wet=0;r801_record_core=0;gh_dvd_jobs_init(&r801_audio.dvd,disc);int32_t native;
 C(!gh_audio_registry_create(&r801_audio.registry)&&!gh_audio_startup_load(r801_audio.registry,disc)&&!gh_sound_control_from_startup(&r801_audio.control,disc,r801_audio.registry)&&!gh_audio_output_create(&r801_audio.output,&native)&&!gh_audio_output_set_gain(r801_audio.output,0)&&!gh_se_mix_boot_defaults_002c9e78(&r801_audio.mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(r801_audio.registry,r801_audio.output,&r801_audio.mix,&r801_audio.voices)&&!gh_se_voice_bind_pitch_reference(r801_audio.voices,disc)&&!gh_se_voice_bind_external_adx(r801_audio.voices,disc,&r801_audio.control,elf,bytes));
 gh_enemy_se_bindings sb={.control=&r801_audio.control,.registry=r801_audio.registry,.disc=disc,.dvd=&r801_audio.dvd,.default_heap=heap,.room_heap=heap,.voices=r801_audio.voices};C(!gh_enemy_se_banks_from_startup(&sb,&r801_audio.banks));late_put((uint8_t*)work+0x5e4,late_word((uint8_t*)work+0x5e4)&~0x20000000u);
 int32_t normalized=-1;C(!gh_enemy_se_normalize_002cb3a8(r801_audio.banks,0x26a,&normalized)&&normalized==0x26a);fprintf(stderr,"R801 original26A normalization=%X\n",normalized);
 C(!gh_enemy_se_request_002cb278(r801_audio.banks,work,0x26a,&r801_audio.bank)&&r801_audio.bank>0);int ready=0;for(unsigned i=0;i<100&&!ready;i++)C(!gh_dvd_pump(&r801_audio.dvd)&&!gh_enemy_se_banks_update_002cf440(r801_audio.banks)&&!gh_enemy_se_ready_002cb778(r801_audio.banks,r801_audio.bank,&ready));C(ready);entry->b.banks=r801_audio.banks;
 size_t original_bytes=0;uint8_t *original=load(disc,"se/em6a.ses",&original_bytes);const uint8_t *registered=NULL;size_t registered_bytes=0;C(!gh_enemy_se_source_view(r801_audio.banks,r801_audio.bank,&registered,&registered_bytes)&&registered_bytes==original_bytes&&!memcmp(registered,original,original_bytes));free(original);
 C(!gh_sound_scene_from_startup(&r801_audio.scene,&r801_audio.control,r801_audio.registry));
 int seh=gh_bundle_find(room,"SEH",0,&r801_audio.scene.seh);C(seh==GH_BUNDLE_OK||seh==GH_BUNDLE_NOT_FOUND);if(!seh)C(r801_audio.scene.seh.size>=0x14&&!gh_audio_effect_select_002ca390(&r801_audio.control.effects,late_word(r801_audio.scene.seh.bytes+0x10)));C(!gh_audio_effect_publish_00374b00(&r801_audio.control.effects)&&!gh_se_voice_bind_effect_config(r801_audio.voices,&r801_audio.control.effects));gh_actor_attached_sound_bindings ab={r801_audio.voices,&r801_audio.control,&r801_audio.scene,work,&init->random};C(!gh_actor_attached_sound_bind(&r801_audio.adapter,&ab)&&!gh_actor_attached_sound_bind_scene_tables(&r801_audio.adapter,&r801_audio.tables));

}
static void r801_audio_close(void){C(!gh_actor_attached_sound_abort(&r801_audio.adapter)&&!gh_enemy_se_banks_destroy(r801_audio.banks));gh_se_voice_destroy(r801_audio.voices);gh_audio_output_destroy(r801_audio.output);gh_audio_registry_destroy(r801_audio.registry);}
static gh_voice_status r801_reject_probe(void *opaque,const float position[4],int update,gh_se_attached_environment *env,uint32_t *pc){(void)opaque;(void)position;(void)update;(void)env;*pc=0x2ce588;return GH_VOICE_UNSUPPORTED;}
static gh_actor_motion_status r801_audio_sound(gh_enemy202_move *move,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc){
 gh_actor_motion *motion=move->runtime.motion;gh_enemy_entry *entry=&move->enemy->entry;gh_motion_sound_request *issued=q->sequence_owner?&motion->pending_sound:&move->reaction_sound;C(issued==q);
 const gh_motion_sound_request saved=*issued;const gh_actor_motion_invocation call=motion->original_call;const gh_game_mt mt=entry->b.init->random;const gh_object_view resource=entry->resource;const uint8_t published=entry->published;const uint32_t sound_no=late_word(entry->object.view.bytes+0x424);
 for(unsigned bad=0;bad<8;bad++){
  gh_motion_sound_request copy=saved;const gh_motion_sound_request *request=bad?issued:&copy;
  if(bad==1)motion->original_call.release_previous=0;if(bad==2)entry->resource.source.generation++;if(bad==3)entry->published=0;if(bad==4)motion->original_call.blend_frames=9;
  if(bad==5){if(issued->sequence_owner)issued->sequence_record[0]=34;else late_put(entry->object.view.bytes+0x424,sound_no+0x40);}
  if(bad==6)issued->part=issued->sequence_owner?motion->b.model->parts+15:motion->b.model->parts;
  uint32_t rejected=0,frontier=0;gh_actor_motion_status status;
  if(bad==7){const int16_t program=issued->program==0xa?0xb:0xa;gh_voice_status voice=gh_se_voice_request_attached(r801_audio.voices,&r801_audio.adapter,issued,issued->model,issued->part?16:-1,(int16_t)r801_audio.bank,program,0,0,r801_reject_probe,NULL,NULL,NULL,&rejected);frontier=gh_se_voice_frontier(r801_audio.voices);C(voice==GH_VOICE_UNSUPPORTED&&frontier==0x2cbf78);status=GH_ACTOR_MOTION_UNSUPPORTED;}
  else status=gh_actor_attached_sound_motion(&r801_audio.adapter,request,&rejected,&frontier);
  if(!status||rejected)fprintf(stderr,"R801 birthnegative%u status%u pc%X handle%u\n",bad,status,frontier,rejected);
  C(status&&!rejected&&!r801_record_count&&!memcmp(&mt,&entry->b.init->random,sizeof(mt)));
  *issued=saved;motion->original_call=call;entry->resource=resource;entry->published=published;late_put(entry->object.view.bytes+0x424,sound_no);
  C(!gh_actor_attached_sound_cancel_request(&r801_audio.adapter,request)&&!issued->model->sound_borrowers);
 }

 gh_actor_motion_status e=gh_actor_attached_sound_motion(&r801_audio.adapter,q,handle,pc);if(e)fprintf(stderr,"R801 sound %d:%X status%u pc%X\n",q->bank,(unsigned)(uint16_t)q->program,e,*pc);C(!e&&*handle);r801_audio.handle=*handle;r801_audio.program=(unsigned)(uint16_t)q->program;
 gh_se_voice_info info={0};C(!gh_se_voice_query(r801_audio.voices,*handle,&info)&&info.pending&&!info.native_voice&&info.attached_part==(q->part?16:-1)&&info.program==q->program);return e;
}
static void r801_audio_finish(gh_actor_motion *motion,gh_enemy_entry *entry,gh_game_mt *random){
 const gh_game_mt before=*random;const gh_object_view resource=entry->resource;const uint8_t published=entry->published;gh_se_voice_info info={0};
 gh_sound_span programs={0},sys={0},samples={0},afd={0},sample={0},tail={0};uint8_t descriptor[48];
 C(!gh_audio_bank_views(r801_audio.registry,(int16_t)r801_audio.bank,&programs,&sys,&samples,&afd)&&!gh_audio_get_program(r801_audio.registry,(int16_t)r801_audio.bank,(int16_t)r801_audio.program,0,descriptor)&&!gh_audio_sample_at(r801_audio.registry,(int16_t)r801_audio.bank,(int16_t)r801_test_half(descriptor+4),&sample,&tail));
 uint8_t *raw_descriptor=(uint8_t *)programs.data+late_word(programs.data+4)+48u*r801_audio.program;uint8_t saved_descriptor[48],saved_sample[16];memcpy(saved_descriptor,raw_descriptor,48);memcpy(saved_sample,sample.data,16);
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)entry->resource.source.generation++;if(bad==1)entry->published=0;if(bad==2)entry->resource.file_extent--;if(bad==3)raw_descriptor[16]^=1;if(bad==4)late_put((uint8_t *)sample.data+4,999);
  for(unsigned retry=0;retry<2;retry++)C(gh_se_voice_update(r801_audio.voices)==GH_VOICE_UNSUPPORTED&&!memcmp(&before,random,sizeof(before))&&!gh_se_voice_query(r801_audio.voices,r801_audio.handle,&info)&&info.pending&&!info.native_voice&&!r801_record_count);
  entry->resource=resource;entry->published=published;memcpy(raw_descriptor,saved_descriptor,48);memcpy((uint8_t *)sample.data,saved_sample,16);
 }

 /* Controlled authorized C1 replacement after the natural end proves that
  * pending PCM does not reread the old AI/clip after its certified birth. */
 const size_t row=motion->motion.offset==late_word(motion->b.resource+0x3d54)?0x3d5c:0x3d54;
 gh_actor_motion_call replacement={0};C(!gh_actor_motion_call_open_parameters_002a8578(&replacement,motion,&motion->b,late_word(motion->b.resource+row),late_word(motion->b.resource+row+4),0,10,(uint16_t)(2u*motion->b.model->root.bytes[0x17c3]),1)&&!gh_actor_motion_call_step_002a8578(&replacement));
 gh_voice_status update=gh_se_voice_update(r801_audio.voices);fprintf(stderr,"R801 PCM p%X update%u pc%X\n",r801_audio.program,update,gh_se_voice_frontier(r801_audio.voices));
 C(!update&&!gh_se_voice_query(r801_audio.voices,r801_audio.handle,&info)&&!info.pending&&info.native_voice&&info.frames&&info.rate&&!memcmp(&before,random,sizeof(before)));
 C(r801_record_count==1&&r801_record_frames==info.frames&&r801_record_nonzero);
 const unsigned index=r801_audio.program==7?0:r801_audio.program==0xa?1:r801_audio.program==0xb?2:3;
 static const uint64_t hashes[]={UINT64_C(0x951181c0533346f0),UINT64_C(0x8578bcb39d1a1ff5),UINT64_C(0xf5d482ff2af6d44f),UINT64_C(0x7b85228add31a00a)};
 static const unsigned frames[]={63744,102639,122722,110928};C(r801_record_hash==hashes[index]&&r801_record_frames==frames[index]&&info.pitch_q12==(index?1342:1380));
 C(r801_record_wet&&r801_record_core==1);if(r801_record_wet){gh_audio_reverb_observation wet={0};const ULONGLONG deadline=GetTickCount64()+2000;do{C(!gh_audio_output_reverb_observe(r801_audio.output,r801_record_core,&wet));if(wet.input_nonzero&&wet.wet_nonzero)break;Sleep(1);}while(GetTickCount64()<deadline);C(wet.input_nonzero&&wet.wet_nonzero&&wet.preset_type==1);fprintf(stderr,"R801 actualSEH wetcore%u type%u input%llu wet%llu\n",r801_record_core,wet.preset_type,(unsigned long long)wet.input_nonzero,(unsigned long long)wet.wet_nonzero);}
 float master=1;C(!gh_audio_output_get_gain(r801_audio.output,&master)&&master==0);
 fprintf(stderr,"PASS R801 actual p%X nativePCM frames%zu rate%u pitch%u hash%016llX 8birth+5pendingRejects/rebind/nativeMuted/master0/noMT\n",r801_audio.program,r801_record_frames,info.rate,info.pitch_q12,(unsigned long long)r801_record_hash);
}
