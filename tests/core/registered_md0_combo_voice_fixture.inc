/* Use the registered MD0 in a different room and an occupied bank map.
 * Both SEQs produce four literal 5s, only the first before 16D4:400 clears. */
static void check_md0_combo5(gh_enemy_entry *entry,gh_audio_registry *registry,
 gh_se_voice_engine *voices,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,int16_t bank)
{
 gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *owner=model->motion_owner;
 uint8_t *p=model->root.bytes,*saved=malloc(model->root.size);C(saved);
 memcpy(saved,p,model->root.size);
 const gh_game_mt random=*binding->random;
 const uint8_t *r=entry->resource.bytes;const size_t n=entry->resource.file_extent;
 const unsigned samples[]={15,23,29,36};
 const uint8_t phase=entry->b.work->phase569;entry->b.work->phase569=2;
 check_program(registry,bank,5,4,11025,3388);
 C(word(r+0x138)==0x195ec0&&word(r+0x13c)==0x198980&&word(r+0x140)==0x198ac0);
 for(unsigned i=0;i<16;i++){
  memcpy(p,saved,model->root.size);
  const unsigned t=samples[i%4],mirror=i%2;
  memcpy(p+0x2f4,&(uint32_t){0x11600},4);p[0x17c3]=(uint8_t)mirror;
  memcpy(p+0x16d4,&(uint32_t){t==15?0x08000400:0x08000000},4);
  store(p+0x430,(float)t);store(p+0x41c,(float)t-1);
  store(p+0x444,1);store(p+0x3a8,1);store(p+0x440,1);store(p+0x5a8,1);p[0x420]|=1;
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},initial=frame;
  square4_sequence_sound sink={.source=source,.require_registered_proof=1,.check_fixed_duplicate=1};
  gh_actor_motion motion={.b={.model=model,.resource=r,.resource_bytes=n,.work=entry->b.work,
    .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=word(r+(i<4?0x13c:0x140)),.sequence_valid=1,.bound=1,.complete=1,
    .blend_frames=10,.flags=(uint16_t)(mirror*2)};
  C(!gh_motion_open_mtb3(r,n,word(r+0x138),&motion.motion));model->motion_owner=&motion;
  motion.original_call=(gh_actor_motion_invocation){.model=model,.work=entry->b.work,.resource=r,
    .resource_bytes=n,.motion_offset=motion.motion.offset,.candidate_offset=motion.sequence_offset,
    .blend_frames=10,.flags=motion.flags,.complete=1,.release_previous=1};
  switch(i){
   case 8:motion.original_call.complete=0;break;
   case 9:motion.original_call.release_previous=0;break;
   case 10:motion.original_call.candidate_offset=word(r+0x13c);break;
   case 11:p[0x2f6]=0;break;
   case 12:motion.original_call.blend_frames=1;break;
   case 13:motion.original_call.resource_bytes--;break;
   case 14:p[0x17c3]^=1;break;
   case 15:motion.original_call.motion_offset=word(r+0x12c);break;
  }
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  uint32_t pc=0;const unsigned before=submissions;
  const gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if((i<8&&status)||(i>=8&&!status))fprintf(stderr,"MD0 combo5 trial%u status%u pc%X handle%u\n",i,status,pc,sink.handle);
  C(sink.calls==1&&sink.request.bank==1&&sink.request.program==5&&submissions==before);
  if(i>=8)C(status&&pc==0x2cbf78&&!sink.handle);
  else{
   gh_se_voice_info info;
   C(!status&&!pc&&sink.handle&&!gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&
     info.bank==bank&&info.program==5&&info.sample_slot==4&&info.rate==11025);
   /* Pitch and PCM are prepared during update, after the selector has changed. */
   memset(p+0x2f4,0,4);motion.original_call.complete=0;
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&
     info.native_voice&&!info.pending&&info.pitch_q12&&submissions==before+1&&
     submitted[before].frames>3388&&submitted[before].channels==1&&submitted[before].hash);
  }
  C(!memcmp(&random,binding->random,sizeof(random))&&!memcmp(&initial,&frame,sizeof(frame)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(p,saved,model->root.size);free(saved);entry->b.work->phase569=phase;model->motion_owner=owner;
 puts("PASS MD0 138/13C and 138/140 local 5, four records each, issued motion, PCM after transition, no MT");
}
