/* Real own220 factory and original CORE5 tuple, using the existing recorded
 * PCM transport. This is a component, not live Init or audible playback. */
#include "game_enemy_entry_tail.h"
#define load read_file
#include "transform_factory_fixture.h"
#undef load
typedef struct {
 gh_disc *disc;
 gh_audio_registry *registry;
 const gh_actor_attached_sound_bindings *bindings;
 uint32_t construction_flags,playback_flags;
} transform_spawn_voice_fixture;
#include "registered_transform_critical_voice_fixture.inc"
/* 25F980 queues the external burst and the local effect in a single
 * update. Use the original factory registration and the recorder above. */
static void transform_fade_voice_cases(const transform_spawn_voice_fixture *fixture,
 gh_enemy_entry *entry,const gh_actor_attached_sound_bindings *binding,
 const uint8_t *elf,size_t elf_size)
{
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *actor=model->root.bytes,*saved=malloc(model->root.size);C(saved);
 memcpy(saved,actor,model->root.size);
 const gh_game_mt random=*binding->random;
 const gh_object_view resource=entry->resource;
 gh_sound_span programs,sys,samples,afd,sample,tail,external;
 uint64_t offset,bytes;
 C(!gh_audio_bank_views(fixture->registry,0,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(fixture->registry,0,2,&sample,&tail)&&sample.size==16&&
   word(sample.data)==0x25fd0&&word(sample.data+4)==20000&&
   !gh_audio_external_sample(fixture->registry,0,2,&external,&offset,&bytes)&&bytes==80734);
 const uint64_t adx=core_sequence_hash_at_rate(fixture->registry,fixture->disc,elf,elf_size,2,0,71689,24000);
 gh_adpcm_pcm pcm={0};
 C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);
 const uint64_t raw_hash=pcm_hash(pcm.samples,pcm.frames);
 uint64_t local=0;
 const size_t frames=pcm.frames;
 gh_audio_pcm_release(&pcm);
 gh_game_scene_tables geometry={0};
 for(unsigned trial=0;trial<15;++trial){
  memcpy(actor,saved,model->root.size);
  memcpy(actor+0x2f4,&(uint32_t){0x00010202},4);
  memcpy(actor+0x16d4,&(uint32_t){0x08100000},4);
  memset(actor+0x54a,0,2);memset(actor+0x608,0,4);
  if(trial==1)actor[0x54a]=1;
  if(trial==2)actor[0x2f6]=0;
  if(trial==3)store(actor+0x608,1);
  if(trial==4)actor[0x16d6]&=~0x10u;
  if (trial == 11)
    actor[0x564] ^= 1;
  if (trial == 12)
    actor[0x1647] ^= 1;
  if (trial == 13)
    actor[0x16d5] |= 0x10;
  if (trial == 14)
    actor[0x640] ^= 1;
  if(trial==5)entry->resource.source.generation++;
  gh_actor_attached_sound source={0};
  C(!gh_actor_attached_sound_bind(&source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  gh_actor_motion claimed={0};
  gh_motion_sound_request cue={.model=model,.actor=&entry->object.view,.bank=0,.program=6};
  if(trial==6)cue.sequence_owner=&claimed;
  if(trial==8)cue.program=3;
  uint8_t *desc=(uint8_t *)programs.data+word(programs.data+4)+48*cue.program;
  if(trial==7)desc[40]^=2; /* AFD0 points into the same ADX, with a different control word. */
  if(trial==8)((uint8_t *)sample.data)[4]^=1;
  uint32_t handle=0,other=0,pc=0;const unsigned before=submissions;
  gh_actor_motion_status result=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  if(trial==7)desc[40]^=2;
  if(trial==8)((uint8_t *)sample.data)[4]^=1;
  if((trial>=1&&trial<=8)||trial>=11){
   if(!result||handle)fprintf(stderr,"FADE_SOUND negative%u result%u handle%u\n",trial,result,handle);
   C(result&&!handle&&pc&&submissions==before);
  }else{
   if(result)fprintf(stderr,"FADE_SOUND CORE6 result%u pc%08x\n",result,pc);
   gh_se_voice_info info;
   C(!result&&handle&&!pc&&!gh_se_voice_query(binding->voices,handle,&info)&&
     info.pending&&info.sample_slot==2&&info.program==6&&info.rate==24000&&!info.frames);
   if(!trial){
    cue.program=3;
    result=gh_actor_attached_sound_motion(&source,&cue,&other,&pc);
    if(result)fprintf(stderr,"FADE_SOUND CORE3 result%u pc%08x\n",result,pc);
    const int16_t *prepared=NULL;size_t count=0;
    C(!result&&other&&other!=handle&&!pc&&!gh_se_voice_query(binding->voices,other,&info)&&
      info.pending&&info.sample_slot==2&&info.program==3&&info.rate==20000&&info.pitch_q12==1706&&
      info.frames==(frames*4096+1705)/1706&&
      !gh_se_voice_pcm_view(binding->voices,other,&prepared,&count)&&count==info.frames);
    local=pcm_hash(prepared,count);
   }else if(trial==9){
    ((uint8_t *)external.data)[16]^=1;
    C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&
      gh_se_voice_frontier(binding->voices)==0x373298&&submissions==before);
    ((uint8_t *)external.data)[16]^=1;
    recorded_output_fail_once=1;
    C(gh_se_voice_update(binding->voices)==GH_VOICE_PLATFORM&&submissions==before);
   }else{
    entry->resource.source.generation++;
    C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    entry->resource=resource;
   }
   actor[0x2f6]=2;
   gh_voice_status updated=gh_se_voice_update(binding->voices);
   if(updated)fprintf(stderr,"FADE_SOUND update%u result%u pc%08x\n",trial,updated,gh_se_voice_frontier(binding->voices));
   C(!updated&&submissions==before+1+!trial&&!gh_se_voice_query(binding->voices,handle,&info)&&
     !info.pending&&info.native_voice&&submitted[info.native_voice-1].hash==adx&&
     submitted[info.native_voice-1].channels==2&&submitted[info.native_voice-1].rate==24000);
   if(!trial)C(!gh_se_voice_query(binding->voices,other,&info)&&!info.pending&&info.native_voice&&
     submitted[info.native_voice-1].hash==local&&submitted[info.native_voice-1].channels==1);
   C(!gh_se_voice_update(binding->voices)&&submissions==before+1+!trial);
  }
  entry->resource=resource;
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions&&
    !memcmp(&random,binding->random,sizeof(random)));
 }
 memcpy(actor,saved,model->root.size);free(saved);
 printf("PASS transform fade CORE6/3 AFD2 71689 stereo + SPU2 %zu mono %016llX -> %016llX, retries, MT unchanged\n",
   frames,(unsigned long long)raw_hash,(unsigned long long)local);
}
static void transform_spawn_voice_hook(gh_enemy_devil_entry *call,
 gh_enemy_entry_tail *tail,void *opaque)
{
 transform_spawn_voice_fixture *fixture=opaque;
 gh_enemy_entry *entry=&call->entry;
 gh_actor_model *model=&entry->initialize.model.model;
 gh_enemy_entry *parent=(gh_enemy_entry *)call->parent;
 C(tail->frontier==0x2abbe8&&gh_enemy_entry_has_registered_transform_resource(entry));
 memcpy((uint8_t *)entry->b.work+0x5e4,&fixture->playback_flags,4);
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(fixture->registry,(gh_audio_output *)&transport,&mix,&voices));
 gh_actor_attached_sound_bindings binding=*fixture->bindings;binding.voices=voices;
 const size_t elf_size=(size_t)gh_disc_boot_elf_size(fixture->disc);
 uint8_t *elf=malloc(elf_size);C(elf&&
   !gh_disc_read_boot_elf(fixture->disc,0,elf,elf_size)&&
   !gh_se_voice_bind_external_adx(voices,fixture->disc,binding.control,elf,elf_size));
 const uint64_t adx_hash=core_sequence_hash_at_rate(fixture->registry,fixture->disc,
   elf,elf_size,0,0,71689,24000);
 gh_game_scene_tables geometry={0};
 const gh_game_mt random=*binding.random,entry_random=entry->b.init->random;
 const gh_object_view resource=entry->resource;
 const gh_model_view script=model->script;
 const gh_enemy_devil_entry *transform_owner=entry->transform_owner;
 gh_game_objects *original_global=entry->b.global_objects;
 gh_sound_span programs,sys,samples,afd,sample,data;
 C(!gh_audio_bank_views(fixture->registry,0,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(fixture->registry,0,0,&sample,&data)&&sample.size==16&&
   word(sample.data)==0x40b70&&word(sample.data+4)==18000&&
   word(sample.data+8)==0x5fc080ff&&!word(sample.data+12));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+5*48;
 gh_sound_span adx_record;uint64_t adx_offset,adx_bytes;
 C(!gh_audio_external_sample(fixture->registry,0,0,&adx_record,&adx_offset,&adx_bytes)&&
   adx_record.size==32&&adx_bytes==80734);
 uint8_t saved_descriptor[48],saved_sample[16];
 memcpy(saved_descriptor,descriptor,48);memcpy(saved_sample,sample.data,16);
 uint8_t *actor=model->root.bytes,*saved_actor=malloc(model->root.size);C(saved_actor);
 memcpy(saved_actor,actor,model->root.size);
 gh_sound_control *control=binding.control;
 uint32_t matrix[16],position[4];
 memcpy(matrix,control->listener_matrix_d0,sizeof(matrix));
 memcpy(position,control->listener_position_c0,sizeof(position));
 const int32_t listener_mode=control->listener_mode110;
 const uint16_t room=entry->b.work->room;
 float xyz[3];memcpy(xyz,entry->object.view.alias_f0,12);
 float listener[4]={xyz[0]-10,xyz[1]+1.3f,xyz[2],1};
 float transform[16]={1,0,0,0,0,1,0,0,0,0,1,0,-listener[0],-listener[1],-listener[2],1};
 memcpy(control->listener_matrix_d0,transform,sizeof(transform));
 memcpy(control->listener_position_c0,listener,sizeof(listener));control->listener_mode110=1;
 unsigned accepted=0,rejected=0;
 const int street=entry->request.dependency_kind==0x221;
 for(unsigned trial=0;trial<26;++trial){
  if(street&&trial>=18&&trial<=23)continue; /* Unregistered R100 only. */
  memcpy(actor,saved_actor,model->root.size);entry->resource=resource;
  model->script=script;model->native_identity=model;model->enemy_entry=entry;
  entry->published=1;entry->transform_owner=transform_owner;parent->published=1;
  entry->b.work->room=room;
  gh_stage_slots reused_slots={0};gh_game_objects *reused_source=NULL;
  if(trial>=24){
   int registered=0;
   C(!gh_game_objects_create(&reused_slots,1,&reused_source)&&
     !gh_stage_slots_reset(&reused_slots,NULL)&&
     !gh_game_objects_add_pinned_001fece0(reused_source,resource.kind,
       resource.bytes,resource.file_extent,&registered)&&registered&&
     !gh_game_objects_capture_source(reused_source,resource.kind,
       resource.bytes,resource.file_extent,&entry->resource.source));
   entry->b.global_objects=reused_source;
   C(gh_enemy_entry_has_registered_transform_resource(entry));
  }
  memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)sample.data,saved_sample,16);
  /* Original2042E0 publishes this status bit before the unconditional cue. */
  const uint32_t status=word(actor+0x16d4)|0x00100000u;memcpy(actor+0x16d4,&status,4);
  gh_actor_attached_sound source={0};
  C(!gh_actor_attached_sound_bind(&source,&binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  gh_motion_sound_request request={.model=model,.actor=&entry->object.view,.bank=0,.program=5};
  gh_actor_motion claimed={0};
  /* The original flag8 path consumes AFD0, not this SPU placeholder. */
  if(trial==1)memcpy((uint8_t *)sample.data,&(uint32_t){0x40b80},4);
  if(trial==17)descriptor[16]^=1;
  if(trial==6)model->native_identity=NULL;
  if(trial==7)model->script.bytes++;
  if(trial==8)entry->resource.source.generation++;
  if(trial==9)entry->resource.file_extent=0;
  if(trial==10)entry->transform_owner=NULL;
  if(trial==11)descriptor[16]^=1;
  if(trial==12)memcpy((uint8_t *)sample.data+4,&(uint32_t){18001},4);
  if(trial==13)request.part=model->parts;
  if(trial==14)request.argument7=1;
  if(trial==15)request.argument8=1;
  if(trial==16)request.sequence_owner=&claimed;
  if(trial>=18&&trial<=23){
   /* Preserve the prior non-entry R100 model contract independently of the
    * typed factory proof. This is a synthetic compatibility view only. */
   model->enemy_entry=NULL;entry->b.work->room=0x100;
   memcpy(actor+0x1644,&(uint32_t){0x00400000},4);actor[0x1651]=0xff;
   if(trial==19)memcpy(actor+0x1644,&(uint32_t){0},4);
   if(trial==20)entry->b.work->room=0x102;
   if(trial==21)descriptor[16]^=1;
   if(trial==22)request.sequence_owner=&claimed;
  }
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  gh_actor_motion_status result=gh_actor_attached_sound_motion(&source,&request,&handle,&pc);
  if(trial==17){
   C(result&&!handle&&pc&&submissions==before&&model->sound_borrowers==1);
   memcpy(descriptor,saved_descriptor,48);
   if(trial==17){
    model->enemy_entry=NULL;entry->b.work->room=0x100;
    memcpy(actor+0x1644,&(uint32_t){0x00400000},4);actor[0x1651]=0xff;
    C(gh_actor_attached_sound_motion(&source,&request,&handle,&pc)&&!handle&&pc&&submissions==before);
    model->enemy_entry=entry;entry->b.work->room=room;
   }
   result=gh_actor_attached_sound_motion(&source,&request,&handle,&pc);
  }
  if((trial>=6&&trial<=17&&trial!=12)||(trial>=19&&trial<=22)){
   if(!result||handle)fprintf(stderr,"TRANSFORM_CORE5 negative%u status%u pc%X handle%u\n",trial,result,pc,handle);
   C(result&&!handle&&pc&&submissions==before);++rejected;
  }else{
   if(result)fprintf(stderr,"TRANSFORM_CORE5 positive%u status%u pc%X\n",trial,result,pc);
   C(!result&&handle&&!pc);gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     !info.bank&&info.program==5&&!info.sample_slot&&info.rate==24000&&!info.frames);
   if(trial>=24){
    const gh_object_source_witness first=entry->resource.source;
    if(trial==25)C(!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);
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
      gh_enemy_entry_has_registered_transform_resource(entry));
   }
   if(trial==24){
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before&&
      !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    ++rejected;
   }else{
   if(trial==23){
    ((uint8_t *)adx_record.data)[12]^=1;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&
      gh_se_voice_frontier(voices)==0x373298&&submissions==before);
    ((uint8_t *)adx_record.data)[12]^=1;
   }
   if(trial==2){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before&&
      !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
   }
   if(trial==3)parent->published=0;
   if(street&&trial==0){
    C(word(actor+0x564)==0x221);
    tf_put(actor+0x564,0x220);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    tf_put(actor+0x564,0x221);
   }
   if(trial==4){entry->resource.source.generation++;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    entry->resource=resource;
   }
   if(trial==5)C(!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);
   C(!gh_se_voice_update(voices)&&submissions==before+1&&
     !gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice&&
     submitted[before].channels==2&&submitted[before].rate==24000&&
     submitted[before].frames==71689&&submitted[before].hash==adx_hash);
   C(!gh_se_voice_update(voices)&&submissions==before+1);++accepted;
   }
  }
  model->native_identity=model;model->enemy_entry=entry;model->script=script;
  entry->resource=resource;entry->published=1;entry->transform_owner=transform_owner;
  entry->b.global_objects=original_global;
  parent->published=1;entry->b.work->room=room;
  C(!memcmp(&random,binding.random,sizeof(random))&&
    !memcmp(&entry_random,&entry->b.init->random,sizeof(entry_random)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);
  if(reused_source)gh_game_objects_destroy(reused_source);
 }
 memcpy(descriptor,saved_descriptor,48);memcpy((uint8_t *)sample.data,saved_sample,16);
 memcpy(actor,saved_actor,model->root.size);
 transform_critical_voice_cases(fixture,entry,&binding,elf,elf_size);
 transform_fade_voice_cases(fixture,entry,&binding,elf,elf_size);
 free(saved_actor);
 memcpy(control->listener_matrix_d0,matrix,sizeof(matrix));
 memcpy(control->listener_position_c0,position,sizeof(position));control->listener_mode110=listener_mode;
 gh_se_voice_destroy(voices);
 free(elf);
 memcpy((uint8_t *)entry->b.work+0x5e4,&fixture->construction_flags,4);
 printf("PASS own220 flags%08X direct CORE5: %u recorded PCM, %u owner/tuple/claimedSEQ rejects, sample/output retry, pending source check and actual detach; fullMT unchanged, not audible/live\n",entry->request.flags,accepted,rejected);
}
static void verify_registered_transform_spawn_voice(gh_disc *disc,
 const gh_enemy_entry_bindings *entry,gh_audio_registry *registry,
 const gh_actor_attached_sound_bindings *bindings)
{
 (void)&check_transform_factory;
 transform_spawn_voice_fixture fixture={.disc=disc,.registry=registry,.bindings=bindings,
   .playback_flags=word((uint8_t *)entry->work+0x5e4)};
 fixture.construction_flags=fixture.playback_flags|0x20000000u;
 memcpy((uint8_t *)entry->work+0x5e4,&fixture.construction_flags,4);
 check_transform_factory_vectors(disc,entry,transform_spawn_voice_hook,&fixture,0,0,transform_spawn_voice_hook,NULL);
 memcpy((uint8_t *)entry->work+0x5e4,&fixture.playback_flags,4);
}
