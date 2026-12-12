/* Authenticated factory/model and actual EMA2 row118's sole frame53 B4. */
{
 size_t elf_n=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_n);gh_motion_ik_globals ik={0};
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_n)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_n));free(elf);
 work.room=0x102;
 gh_enemy_request poison_req={.object_kind=0x2a2,.dependency_kind=0x2a2,.entry_number=17,
   .appearance=5,.flags=0x10000000u};
 gh_enemy_entry poison={0};int ready=0;
 memcpy((uint8_t *)&work+0x5e4,&(uint32_t){prepare_flags|0x20000000u},4);
 C(!gh_enemy_entry_prepare_2a2_002905d0(&poison,&eb,&poison_req,0,0,&ready)&&ready&&poison.published);
 memcpy((uint8_t *)&work+0x5e4,&prepare_flags,4);
 memcpy(poison.object.view.bytes+0x564,&poison_req.dependency_kind,4);
 gh_enemy_model pm={0};C(!gh_enemy2a2_model_00288da8(&pm,&poison.object.view,&poison.resource,
   &work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&ready)&&ready);
 gh_actor_model *m=&pm.model;uint8_t *a=poison.object.view.bytes;
 m->enemy_entry=&poison;poison.heavy_model=m;C(gh_enemy_entry_model_is_registered_heavy(m));
 const gh_game_mt saved_random=random;
 for(unsigned trial=0;trial<10;++trial){
  if(trial==9){m=&model.model;a=enemy.view.bytes;work.room=0x100;}
  memcpy(a+0x2f4,&(uint32_t){trial==9?0x00010102u:0x00030500u},4);memset(a+0x54a,0,2);store(a+0x5a8,1);
  /* Original 28EBF0 completed idle-effect fields; no active effect owner. */
  memcpy(a+0x570,&(uint16_t){0xffff},2);memcpy(a+0x574,&(uint32_t){2},4);
  landing_sink sink={.source=&source};gh_frame_random frame={.auxiliary_word=31,.policy=GH_FRAME_CHOP_REFERENCE},saved_frame=frame;
  gh_actor_motion motion={0};gh_actor_motion_call call={0};
  gh_actor_motion_bindings b={.model=m,.resource=resource_bytes,.resource_bytes=em_bytes,.work=&work,
    .sound=landing_consumer,.sound_context=&sink,.sequence_random=&frame,.ik_globals=&ik};
  m->motion_owner=&motion;
  gh_actor_motion_status initial=gh_actor_motion_begin_parameters_002a8578(&motion,&b,landing_word(resource_bytes+0x110),landing_word(resource_bytes+0x114),0,0,0);
  if(initial)fprintf(stderr,"poison initial status%u pc%X detail%X\n",initial,motion.frontier,motion.detail);C(!initial);
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&b,
    landing_word(resource_bytes+(trial==9?0x130:0x118)),landing_word(resource_bytes+(trial==9?0x134:0x11c)),0,trial==9?5:0,0,1));
  uint32_t pc=0;gh_actor_motion_status result=gh_actor_motion_call_step_002a8578(&call);
  if(result)fprintf(stderr,"poison bind status%u pc%X\n",result,call.frontier);
  C(!result&&motion.original_call.complete);
  memcpy(a+0x430,&(float){trial==9?9.0f:53.0f},4);memcpy(a+0x41c,&(float){-1},4);
  store(a+0x444,1);store(a+0x3a8,1);store(a+0x440,1);
  if(trial==1)motion.original_call.complete=0;
  if(trial==2)motion.original_call.release_previous=0;
  if(trial==3)motion.original_call.start_frame_bits=0x3f800000;
  if(trial==4)motion.original_call.blend_frames=1;
  if(trial==5)motion.motion.offset+=4;
  if(trial==6)a[0x54a]=1;
  if(trial==7)poison.published=0;
  if(trial==8)motion.original_call.resource_bytes--;
  C(!gh_actor_attached_sound_bind(&source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,&tables));
  gh_sound_span sd,st;C(!gh_audio_sample_at(registry,0,108,&sd,&st));
  const uint32_t sample_offset=landing_word(sd.data);
  C(sample_offset==0xe6d0&&landing_word(sd.data+4)==16000&&landing_word(sd.data+8)==0x5fc080ff);
  if(trial==0)memcpy((void *)sd.data,&(uint32_t){sample_offset+16},4);
  unsigned before=submissions;
  result=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial==0){
   C(result&&pc==0x35fc&&!sink.handle&&submissions==before&&motion.sequence_pending==4);
   memcpy((void *)sd.data,&sample_offset,4);
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc));result=0;
  }
  if(trial&&trial<9)C(result&&!sink.handle&&submissions==before);
  else{
   if(result)fprintf(stderr,"poison B4 trial%u status%u pc%X\n",trial,result,pc);
   C(!result&&sink.calls==(trial==0?2u:1u)&&sink.handle);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&info.sample_slot==108);
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&
     info.rate==16000&&submissions==before+1&&submitted[before].frames);
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&sink.calls==(trial==0?2u:1u));
  }
  C(!memcmp(&random,&saved_random,sizeof(random))&&!memcmp(&frame,&saved_frame,sizeof(frame)));
  poison.published=1;
  C(!gh_actor_attached_sound_abort(&source)&&!m->sound_borrowers);
 }
 m->motion_owner=NULL;pm.model.motion_owner=NULL;C(!gh_enemy_model_release_prefix(&pm)&&!gh_enemy_entry_abort_prefix(&poison));
 work.room=0x100;
}
