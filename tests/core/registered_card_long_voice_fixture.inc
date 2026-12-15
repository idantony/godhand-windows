/* 21ADA0/A8 selects 6B8/6C0. Its eighth and ninth records are not sorted
 * by frame. Drive the original sequence, including subsequent CORE steps. */
static void check_card_long_voice(gh_enemy_entry *entry,gh_disc *disc,gh_audio_registry *registry,
 const gh_actor_attached_sound_bindings *input,const gh_bundle *room,gh_dvd_jobs *dvd)
{
 gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *owner=model->motion_owner;
 const gh_motion_ik_globals *blend=model->blend_globals;
 uint8_t *p=model->root.bytes,*saved=malloc(model->root.size);C(saved);memcpy(saved,p,model->root.size);
 const gh_object_view resource=entry->resource;
 const size_t mtb=word(resource.bytes+0x6b8),seq=word(resource.bytes+0x6c0);
 C(mtb==0x297400&&seq==0x29b780&&resource.bytes[seq+14]==14);
 const uint8_t *rec=resource.bytes+seq+(resource.bytes[seq+12]|(unsigned)resource.bytes[seq+13]<<8)+8*12;
 C(word(rec)==0x00230042&&!word(rec+4)&&word(rec+8)==1);
 const size_t elf_size=gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);
 gh_motion_ik_globals ik={0};
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,room));
 int32_t bank=-1;int ready=0;
 C(!gh_enemy_se_request_002cb278(entry->b.banks,entry->b.work,0x227,&bank)&&bank>0);
 for(unsigned i=0;i<16&&!ready;i++)
  C(!gh_dvd_pump(dvd)&&!gh_enemy_se_banks_update_002cf440(entry->b.banks)&&
    !gh_enemy_se_ready_002cb778(entry->b.banks,bank,&ready));
 C(ready);
 size_t bytes;uint8_t *ses=read_file(disc,"se/em27.ses",&bytes);
 check_original_ses_row(registry,ses,bytes,(int16_t)bank,0x23);free(ses);
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,(int16_t)bank,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(registry,(int16_t)bank,15,&sample,&tail));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+0x23*48;
 C(word(descriptor+32)==0x003c0085&&!word(sample.data)&&word(sample.data+4)==16000);
 const uint8_t phase=entry->b.work->phase569;entry->b.work->phase569=2;
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_game_mt rng=*input->random;
 gh_actor_attached_sound_bindings binding=*input;binding.voices=voices;binding.random=&rng;
 for(unsigned trial=0;trial<13;++trial){
  memcpy(p,saved,model->root.size);model->motion_owner=NULL;
  memcpy(p+0x2f4,&(uint32_t){0x1500},4);memcpy(p+0x548,&(uint32_t){0x01420142},4);
  p[0x570]=p[0x571]=0xff;p[0x17c3]=0;
  gh_actor_attached_sound source={0};
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  square4_sequence_sound sink={.source=&source,.require_registered_proof=trial==0,.check_fixed_duplicate=trial==0};
  gh_frame_random frame={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=103},initial=frame;
  gh_actor_motion m={0};gh_actor_motion_call call={0};
  gh_actor_motion_bindings b={.model=model,.work=model->work,.resource=resource.bytes,.resource_bytes=resource.file_extent,
    .ik_globals=&ik,.sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame};
  const size_t candidate=trial==3?word(resource.bytes+0x6bc):seq;
  C(!gh_actor_motion_begin_002a8578(&m,&b,mtb,SIZE_MAX,0)&&
    !gh_actor_motion_call_open_parameters_002a8578(&call,&m,&b,mtb,candidate,0,10,0,1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete&&m.original_call.complete&&m.original_call.release_previous);
  p[0x2f6]=1;store(p+0x430,66);store(p+0x41c,65);store(p+0x444,1);store(p+0x3a8,1);store(p+0x440,1);store(p+0x5a8,1);
  const unsigned before=submissions;uint32_t pc=0;
  const gh_game_mt prior=rng;
  switch(trial){
   case 1:m.original_call.release_previous=0;break;
   case 2:m.original_call.candidate_offset++;break;
   case 4:m.b.borrowed_resource_handle=7;break;
   case 5:entry->resource.source.generation++;break;
   case 6:descriptor[34]++;break;
   case 7:m.original_call.blend_frames=3;break;
   case 8:memcpy((uint8_t *)sample.data,&(uint32_t){16},4);break;
  }
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if((status!=0)!=(trial>=1&&trial<=8))fprintf(stderr,"CARD23 trial%u status%u pc%X calls%u handle%u\n",trial,status,pc,sink.calls,sink.handle);
  C(!memcmp(&prior,&rng,sizeof(rng))&&!memcmp(&initial,&frame,sizeof(frame)));
  if(trial>=1&&trial<=8){
   C(status&&!sink.handle&&submissions==before);
   descriptor[34]=60;memcpy((uint8_t *)sample.data,&(uint32_t){0},4);
  }else{
   gh_se_voice_info info;
   C(!status&&!pc&&sink.calls==1&&sink.handle&&sink.request.sequence_record_index==8&&
    !gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
    info.bank==bank&&info.program==0x23&&info.sample_slot==15&&submissions==before);
   if(trial){
    memcpy(p+0x2f4,&(uint32_t){0x101},4);
    if(trial==9)entry->resource.source.generation++;
    if(trial==10)descriptor[34]++;
    if(trial==11)memcpy((uint8_t *)sample.data,&(uint32_t){16},4);
    if(trial==12)recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==(trial==12?GH_VOICE_PLATFORM:GH_VOICE_UNSUPPORTED)&&submissions==before);
    entry->resource=resource;descriptor[34]=60;memcpy((uint8_t *)sample.data,&(uint32_t){0},4);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&
     info.native_voice&&!info.pending&&info.rate==16000&&submissions==before+1&&
     submitted[before].channels==1&&submitted[before].frames&&submitted[before].hash);
   C(!memcmp(&prior,&rng,sizeof(rng))&&!memcmp(&initial,&frame,sizeof(frame)));
   if(!trial){
    printf("PASS EM27 6C0 local 1:23 at 66, bank%d PCM%zu/%016llX\n",bank,submitted[before].frames,(unsigned long long)submitted[before].hash);
    sink.check_fixed_duplicate=0;memcpy(p+0x474,&(uint32_t){4},4);
    for(unsigned i=67;i<m.motion.frames;++i){
     store(p+0x430,(float)i);
     C(!gh_actor_motion_sequence_002c7fd0(&m,1,GH_STATIC_BINARY32_REFERENCE,&pc));
    }
    C(sink.calls==7&&sink.request.program==0xb6&&sink.request.sequence_record_index==13);
   }
  }
  entry->resource=resource;
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers&&stops==submissions);
 }
 gh_se_voice_destroy(voices);model->motion_owner=owner;model->blend_globals=blend;
 memcpy(p,saved,model->root.size);entry->b.work->phase569=phase;free(saved);free(elf);
 C(!gh_enemy_se_release_002cf310(entry->b.banks,bank));
 puts("PASS R101 EM27 6B8/6C0 age60 queue and duplicate, 8 guards, 4 retries and all 6 mapped steps");
}
