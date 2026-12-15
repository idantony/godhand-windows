/* Original 253F04 issues 5E0/5E4 on the exchanged MD0. Queue the authored
 * frame 13 cue through the registered sequence, using recording transport. */
static void check_card_fall_b4(gh_enemy_entry *entry,gh_disc *disc,gh_audio_registry *registry,
 const gh_actor_attached_sound_bindings *input,const gh_bundle *room)
{
 gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *owner=model->motion_owner;
 const gh_motion_ik_globals *blend=model->blend_globals;
 uint8_t *p=model->root.bytes,*saved=malloc(model->root.size);C(saved);memcpy(saved,p,model->root.size);
 const gh_object_view resource=entry->resource;
 const size_t mtb=word(resource.bytes+0x5e0),seq=word(resource.bytes+0x5e4);
 C(mtb==2511552&&seq==2518080&&!memcmp(resource.bytes+seq,"SEQ\0",4));
 const uint8_t *rec=resource.bytes+seq+(resource.bytes[seq+12]|(unsigned)resource.bytes[seq+13]<<8);
 C(word(rec)==0x00b4000d&&!word(rec+4)&&!word(rec+8));
 const size_t elf_size=gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);
 gh_motion_ik_globals ik={0};
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 gh_sound_span sample,tail;
 C(!gh_audio_sample_at(registry,0,108,&sample,&tail)&&word(sample.data)==0xe6d0&&word(sample.data+4)==16000);
 const uint32_t offset=word(sample.data);
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,room));
 const gh_game_mt before_rng=*input->random;
 const gh_model_view script=model->script;
 size_t frames=0;uint64_t hash=0;
 const uint8_t phase=entry->b.work->phase569;entry->b.work->phase569=2;
 gh_se_mix mix;gh_se_voice_engine *voices;
 for(unsigned trial=0;trial<11;++trial){
  /* Recreate the voice engine with the same initial pitch cursor. */
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings binding=*input;binding.voices=voices;
  memcpy(p,saved,model->root.size);model->motion_owner=NULL;
  memcpy(p+0x2f4,&(uint32_t){0x0701},4);memcpy(p+0x548,&(uint32_t){173u<<16|322u},4);
  p[0x570]=p[0x571]=0xff;p[0x17c3]=0;
  gh_actor_attached_sound source={0};
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  square4_sequence_sound sink={.source=&source,.require_registered_proof=trial==0,.check_fixed_duplicate=trial==0};
  gh_frame_random frame={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=103},initial=frame;
  gh_actor_motion m={0};gh_actor_motion_call call={0};
  gh_actor_motion_bindings b={.model=model,.work=model->work,.resource=resource.bytes,.resource_bytes=resource.file_extent,
    .ik_globals=&ik,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame};
  C(!gh_actor_motion_begin_002a8578(&m,&b,mtb,SIZE_MAX,0)&&
    !gh_actor_motion_call_open_parameters_002a8578(&call,&m,&b,mtb,seq,0,5,0,1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete&&m.original_call.complete&&m.original_call.release_previous);
  p[0x2f6]=1;store(p+0x430,13);store(p+0x41c,12);store(p+0x444,1);store(p+0x3a8,1);store(p+0x440,1);
  const unsigned before=submissions;uint32_t pc=0;
  switch(trial){
   case 1:entry->published=0;break;
   case 2:model->script.bytes++;break;
   case 3:entry->resource.file_extent--;break;
   case 4:m.b.borrowed_resource_handle=7;break;
   case 5:entry->resource.source.generation++;break;
   case 6:m.motion.offset++;break;
  }
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial>=1&&trial<=6){
   if(!status||sink.handle)fprintf(stderr,"CARD B4 negative%u status%u pc%08X calls%u\n",trial,status,pc,sink.calls);
   C(status&&!sink.handle&&submissions==before);
  }else{
   gh_se_voice_info info;C(!status&&!pc&&sink.calls==1&&sink.handle&&
    !gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
    info.bank==0&&info.program==0xb4&&info.sample_slot==108&&submissions==before);
   if(trial==7){
    recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before);
   }
   if(trial>=8){
    memcpy(p+0x2f4,&(uint32_t){0x0d01},4);
    if(trial==8)entry->resource.source.generation++;
    if(trial==9)entry->resource.file_extent--;
    if(trial==10)memcpy((uint8_t *)sample.data,&(uint32_t){offset+16},4);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    entry->resource=resource;memcpy((uint8_t *)sample.data,&offset,4);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&
     info.native_voice&&!info.pending&&info.rate==16000&&submissions==before+1&&
     submitted[before].channels==1&&submitted[before].frames&&submitted[before].hash);
   if(!trial){frames=submitted[before].frames;hash=submitted[before].hash;}
   C(submitted[before].frames==frames&&submitted[before].hash==hash);
  }
  entry->resource=resource;entry->published=1;model->script=script;
  C(!memcmp(&before_rng,input->random,sizeof(before_rng))&&!memcmp(&initial,&frame,sizeof(frame)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);
  gh_se_voice_destroy(voices);
 }
 model->motion_owner=owner;model->blend_globals=blend;
 memcpy(p,saved,model->root.size);entry->b.work->phase569=phase;free(saved);free(elf);
 printf("PASS R101 exchanged MD0 5E0 C1 frame13 CORE B4, six rejects, source/PCM/output retries, recorded %zu/%016llX\n",
   frames,(unsigned long long)hash);
}
