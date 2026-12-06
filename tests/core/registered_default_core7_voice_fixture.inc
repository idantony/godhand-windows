/* Authored MD0 528/52C frame37, true completed C1 and existing CORE AFD20.
 * A bounded consumer stops at the next cue rather than acknowledging it. */
#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
typedef struct {gh_actor_attached_sound *source;unsigned trial,calls;uint32_t handle;} default_core7_sink;
static gh_actor_motion_status default_core7_consumer(void *opaque,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 default_core7_sink *sink=opaque;
 if(request->program!=7){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(request,&proof)&&!proof.source_bank&&
   proof.source_program==7&&!proof.variations&&!proof.source_flags);
 ++sink->calls;
 gh_motion_sound_request copy=*request;
 gh_actor_motion *motion=(gh_actor_motion *)request->sequence_owner;
 if(sink->trial==13)motion->pending_sound.sequence_record[2]^=1;
 gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->source,
    sink->trial==12?&copy:request,handle,frontier);
 motion->pending_sound=copy;
 if(!status&&*handle){
  sink->handle=*handle;
  if(sink->trial==1){
   uint32_t duplicate=0,pc=0;
   C(!gh_actor_attached_sound_motion(sink->source,request,&duplicate,&pc)&&!duplicate&&!pc);
  }
 }
 return status;
}
static void verify_registered_default_core7(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,const gh_actor_attached_sound_bindings *input)
{
 gh_actor_model *model=&entry->initialize.model.model;
 const gh_object_view resource=entry->resource;const gh_model_view script=model->script;
 const gh_actor_motion *old_owner=model->motion_owner;
 const gh_motion_ik_globals *old_blend=model->blend_globals;
 uint8_t *actor=model->root.bytes,*saved_actor=malloc(model->root.size);C(saved_actor);
 memcpy(saved_actor,actor,model->root.size);
 const size_t mtb=word(resource.bytes+0x528),seq=word(resource.bytes+0x52c);
 C(mtb==2385024&&seq==2395840&&!memcmp(resource.bytes+seq,"SEQ\0",4));
 const size_t table=seq+(resource.bytes[seq+12]|(unsigned)resource.bytes[seq+13]<<8);
 C(word(resource.bytes+table+2*12)==0x00070025&&!word(resource.bytes+table+2*12+4)&&
   !word(resource.bytes+table+2*12+8));
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 const uint64_t expected_hash=core_sequence_hash(registry,disc,elf,elf_bytes,20,2,225044);
 gh_sound_span programs,sys,samples,bank_afd,afd;uint64_t offset,bytes;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&bank_afd)&&
   !gh_audio_external_sample(registry,0,20,&afd,&offset,&bytes)&&afd.size==32);
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+7*48;
 uint8_t saved_descriptor[48],saved_afd[32];
 memcpy(saved_descriptor,descriptor,48);memcpy(saved_afd,afd.data,32);
 C(word(descriptor+32)==0x00060004&&word(descriptor+40)==20);
 const int16_t room=entry->b.work->room;const uint8_t phase=entry->b.work->phase569;
 const gh_game_mt global_random=*input->random,entry_random=entry->b.init->random;
 unsigned positives=0,negatives=0;
 for(unsigned trial=0;trial<18;++trial){
  memcpy(actor,saved_actor,model->root.size);entry->resource=resource;model->script=script;
  model->native_identity=model;model->motion_owner=NULL;
  memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)afd.data,saved_afd,32);
  entry->b.work->room=trial==16?0x105:room;entry->b.work->phase569=2;
  gh_stage_slots reused_slots={0};gh_game_objects *reused_source=NULL;
  if(trial==17){
   int registered=0;
   C(!gh_game_objects_create(&reused_slots,1,&reused_source)&&
     !gh_stage_slots_reset(&reused_slots,NULL)&&
     !gh_game_objects_add_pinned_001fece0(reused_source,resource.kind,
       resource.bytes,resource.file_extent,&registered)&&registered&&
     !gh_game_objects_capture_source(reused_source,resource.kind,
       resource.bytes,resource.file_extent,&entry->resource.source)&&
     !gh_game_objects_validate_source(reused_source,&entry->resource.source,
       resource.bytes,resource.file_extent));
  }
  memcpy(actor+0x2f4,&(uint32_t){0x01011d01},4);
  /* Original28EBF0 base initialization supplies the no-current-effect
   * sentinel before any motion. No FX consumer is mocked by this fixture. */
  actor[0x570]=actor[0x571]=0xff;memcpy(actor+0x574,&(uint32_t){2},4);
  gh_se_mix mix;gh_se_voice_engine *voices;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
  if(trial!=2)C(!gh_se_voice_bind_external_adx(voices,disc,input->control,elf,elf_bytes));
  gh_game_mt random=global_random,expected=random;
  gh_actor_attached_sound_bindings binding=*input;binding.voices=voices;binding.random=&random;
  gh_actor_attached_sound source={0};gh_game_scene_tables geometry={0};
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  default_core7_sink sink={.source=&source,.trial=trial};
  gh_actor_motion motion={0};
  gh_actor_motion_bindings b={.model=model,.work=entry->b.work,.resource=resource.bytes,
    .resource_bytes=resource.file_extent,.sound=default_core7_consumer,.sound_context=&sink,.ik_globals=&ik};
  gh_actor_motion_status initial=gh_actor_motion_begin_002a8578(&motion,&b,mtb,SIZE_MAX,0);
  if(initial)fprintf(stderr,"CORE7 initial%u status%u pc%X stage%u detail%u\n",trial,initial,motion.frontier,motion.stage,motion.detail);
  C(!initial);
  gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,mtb,seq,0,0,0,1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion.original_call.complete&&
    motion.original_call.release_previous&&motion.sequence_valid);
  store(actor+0x430,37);store(actor+0x41c,-1);store(actor+0x444,1);store(actor+0x3a8,1);
  store(actor+0x440,1);store(actor+0x5a8,1);memcpy(actor+0x418,&(uint32_t){0},4);
  actor[0x420]|=1; /* Sound-only component; no acknowledgement of authored FX. */
  if(trial==7)motion.original_call.release_previous=0;
  if(trial==8)motion.original_call.complete=0;
  if(trial==9)motion.original_call.resource_bytes--;
  if(trial==10)model->script.bytes++;
  if(trial==11)entry->resource.source.generation++;
  if(trial==14)descriptor[40]^=1;
  if(trial==15){descriptor[33]=1;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));}
  const unsigned before=submissions;uint32_t pc=0;
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial>=7&&trial<=15){
   if(!status||sink.handle)fprintf(stderr,"CORE7 negative%u status%u pc%X calls%u handle%u\n",trial,status,pc,sink.calls,sink.handle);
   C(status&&!sink.handle&&submissions==before);++negatives;
   C(gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!sink.handle&&
     !memcmp(&random,&expected,sizeof(random)));
  }else{
   if(trial==2){
    C(status&&pc==0x2ca34c&&!sink.handle&&model->sound_borrowers==1);
    C(!gh_se_voice_bind_external_adx(voices,disc,input->control,elf,elf_bytes));
    status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
   }
   if(!sink.handle)fprintf(stderr,"CORE7 positive%u status%u pc%X calls%u\n",trial,status,pc,sink.calls);
   C(status&&pc==0x2cba48&&sink.handle);gh_se_voice_info info;
   C(!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
     !info.bank&&info.program==7&&info.sample_slot==20&&info.rate==48000);
   if(trial==17){
    const gh_object_source_witness first=entry->resource.source;
    int registered=0;
    C(!gh_game_objects_add_pinned_001fece0(reused_source,resource.kind,
      resource.bytes,resource.file_extent,&registered)&&registered&&
      !gh_game_objects_capture_source(reused_source,resource.kind,
        resource.bytes,resource.file_extent,&entry->resource.source));
    const gh_object_source_witness *next=&entry->resource.source;
    C(first.owner==next->owner&&first.owner_identity==next->owner_identity&&
      first.bytes==next->bytes&&first.size==next->size&&first.kind==next->kind&&
      first.generation!=next->generation&&
      !gh_game_objects_validate_source(reused_source,next,resource.bytes,resource.file_extent)&&
      gh_game_objects_validate_source(reused_source,&first,resource.bytes,resource.file_extent)&&
      gh_enemy_entry_model_is_default_counter(model));
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
      !gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
      !memcmp(&random,&expected,sizeof(random)));
    ++negatives;
   }else{
   if(trial==3){((uint8_t *)afd.data)[12]^=1;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    memcpy((uint8_t *)afd.data,saved_afd,32);
   }
   if(trial==4){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before);
   }
   if(trial==5){entry->resource.source.generation++;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);entry->resource=resource;
   }
   if(trial==6)C(!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);
   C(!gh_se_voice_update(voices)&&submissions==before+1&&
     submitted[before].channels==2&&submitted[before].frames==225044&&submitted[before].hash==expected_hash);
   C(!gh_se_voice_update(voices)&&submissions==before+1);++positives;
   }
  }
  model->native_identity=model;model->script=script;entry->resource=resource;
  C(!memcmp(&random,&expected,sizeof(random))&&!memcmp(&entry_random,&entry->b.init->random,sizeof(entry_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);
  model->motion_owner=NULL;gh_se_voice_destroy(voices);
  if(reused_source)gh_game_objects_destroy(reused_source);
 }
 memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)afd.data,saved_afd,32);
 memcpy(actor,saved_actor,model->root.size);model->script=script;model->motion_owner=old_owner;model->blend_globals=old_blend;
 entry->b.work->room=room;entry->b.work->phase569=phase;
 C(!memcmp(input->random,&global_random,sizeof(global_random)));
 free(saved_actor);free(elf);
 printf("PASS registered default literalSEQ7 C1: %u original AFD20 stereo recordings/%u source/descriptor rejects, duplicate suppression, bind/AFD/output/source retries and detach; original zeroMT plus one committed altered-variant prefix, no audible/live claim\n",positives,negatives);
}
