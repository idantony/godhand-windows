/* Both faces use CORE 7 on the wall and B4 on the subsequent ground clip.
 * Drive the resource's first SEQ record through the normal attached consumer. */
static void check_r103_wall_audio(gh_disc *disc,gh_audio_registry *registry,const gh_se_mix *mix,
 const gh_actor_attached_sound_bindings *template,gh_game_scene_tables *tables,gh_enemy_entry *entry)
{
 gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *previous=model->motion_owner;
 gh_boot_work *work=entry->b.work;
 const uint8_t saved_phase=work->phase569;
 const size_t n=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 const uint64_t wall_hash=core_sequence_hash(registry,disc,elf,n,20,2,225044);
 recorded_voice landing={0};
 uint8_t *raw=model->root.bytes,*saved=malloc(model->root.size);C(saved);
 memcpy(saved,raw,model->root.size);
 work->phase569=2;
 for(unsigned test=0;test<8;test++){
  const unsigned face=test&1,ground=(test>>1)&1;
  const size_t row=(face?0x59c:0x578)+(ground?12:0);
  const gh_object_view *r=&entry->resource;
  memcpy(raw,saved,model->root.size);memcpy(raw+0x2f4,&(uint32_t){0x0401},4);
  raw[0x2f6]=ground?5:3;raw[0x2f7]=(uint8_t)face;
  memset(raw+0x54a,0,2);memcpy(raw+0x17b4,&(uint32_t){80},4);
  store(raw+0x430,1);store(raw+0x41c,-1);store(raw+0x444,1);store(raw+0x3a8,1);
  store(raw+0x440,1);store(raw+0x5a8,1);memset(raw+0x418,0,4);memset(raw+0x424,0,4);
  gh_actor_attached_sound source={0};
  square4_sequence_sound sink={.source=&source,.require_registered_proof=1};
  gh_frame_random fr={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE};
  gh_actor_motion seq={.b={.model=model,.resource=r->bytes,.resource_bytes=r->file_extent,.work=work,
   .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&fr},
   .sequence_offset=word(r->bytes+row+4),.bound=1,.complete=1,.sequence_valid=1};
  C(!gh_motion_open_mtb3(r->bytes,r->file_extent,word(r->bytes+row),&seq.motion));
  model->motion_owner=&seq;
  C(gh_actor_motion_bound_arena_wall(&seq));
  gh_se_voice_engine *voices;
  C(!gh_se_voice_create(registry,(gh_audio_output*)&transport,mix,&voices)&&
    !gh_se_voice_bind_pitch_reference(voices,disc)&&
    !gh_se_voice_bind_external_adx(voices,disc,template->control,elf,n));
  gh_actor_attached_sound_bindings b=*template;b.voices=voices;b.work=work;b.random=&entry->b.init->random;
  C(!gh_actor_attached_sound_bind(&source,&b)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
  uint32_t pc=0;const unsigned before=submissions;
  const gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&seq,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status||!sink.calls)fprintf(stderr,"wall test%u status%d calls%u pc%X\n",test,status,sink.calls,pc);
  C(!status&&!pc&&sink.calls==1&&sink.handle&&!sink.request.bank&&sink.request.program==(ground?180:7));
  if(test>=4){
   memcpy(raw+0x2f4,&(uint32_t){0x0102},4);
   ++entry->resource.source.generation;
   C(gh_se_voice_update(voices)&&submissions==before);
   --entry->resource.source.generation;
  }
  C(!gh_se_voice_update(voices)&&submissions==before+1);
  const recorded_voice out=submitted[before];
  if(!ground)C(out.channels==2&&out.frames==225044&&out.hash==wall_hash);
  else{
   C(out.channels==1&&out.hash&&out.frames);
   if(!landing.hash)landing=out;
   C(out.hash==landing.hash&&out.frames==landing.frames);
  }
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
  gh_se_voice_destroy(voices);model->motion_owner=previous;
 }
 C(landing.hash==UINT64_C(0xFB281A1FCB4DEEB8)&&landing.frames==42289);
 work->phase569=saved_phase;memcpy(raw,saved,model->root.size);free(saved);free(elf);
 printf("PASS R103 MD1 real two-face SEQ wall CORE7 %016llX landing B4 %016llX frames%zu and source retry\n",
   (unsigned long long)wall_hash,(unsigned long long)landing.hash,landing.frames);
}
