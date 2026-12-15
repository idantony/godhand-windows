/* 230F20 uses 1B8/1BC on both default models. Exercise the registered
 * sequence producer at frame 9 with the same CORE 70 that R101 queues. */
static void check_registered_linked_turn_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *bindings,gh_game_scene_tables *tables)
{
 gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *p=model->root.bytes,*saved=malloc(model->root.size);C(saved);
 memcpy(saved,p,model->root.size);
 const gh_actor_motion *owner=model->motion_owner;
 const uint8_t *r=entry->resource.bytes;
 const size_t extent=entry->resource.file_extent;
 const int16_t room=entry->b.work->room;
 const uint8_t phase=entry->b.work->phase569;
 gh_se_voice_engine *voices=NULL;gh_se_mix mix;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings binding=*bindings;binding.voices=voices;
 gh_sound_span sample,tail;
 C(!gh_audio_sample_at(registry,0,74,&sample,&tail)&&sample.size==16&&word(sample.data)==0x78450&&
   word(sample.data+4)==22050&&word(r+0x1b8)==0x1ab440&&word(r+0x1bc)==0x1ad180);
 uint8_t header[16];memcpy(header,sample.data,16);
 gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames==7392&&
   pcm_hash(pcm.samples,pcm.frames)==UINT64_C(0x6147101015f85842));
 gh_audio_pcm_release(&pcm);
 gh_se_pitch_reference pitch_reference={0};C(!gh_se_pitch_load_reference(&pitch_reference,disc));
 for(unsigned trial=0;trial<4;++trial){
  memcpy(p,saved,model->root.size);entry->b.work->room=0x101;entry->b.work->phase569=2;
  memcpy(p+0x2f4,&(uint32_t){0x00014200},4);
  store(p+0x430,9);store(p+0x41c,-1);store(p+0x444,1);store(p+0x3a8,1);
  store(p+0x440,1);store(p+0x5a8,1);p[0x420]|=1;
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},original=frame;
  const gh_game_mt random=*binding.random;
  square4_sequence_sound sink={.source=source,.require_registered_proof=1};
  gh_actor_motion motion={.b={.model=model,.resource=r,.resource_bytes=extent,.work=entry->b.work,
    .sound=square4_sequence_consumer,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=word(r+0x1bc),.sequence_valid=1,.bound=1,.complete=1};
  C(!gh_motion_open_mtb3(r,extent,word(r+0x1b8),&motion.motion));model->motion_owner=&motion;
  C(!gh_actor_attached_sound_bind(source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  const unsigned before=submissions;uint32_t pc=0;gh_se_voice_info info;
  C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    sink.calls==1&&sink.handle&&!sink.request.bank&&sink.request.program==0x70&&
    !gh_se_voice_query(voices,sink.handle,&info)&&info.pending&&!info.native_voice&&
    info.sample_slot==74&&info.rate==22050&&!info.position_mode);
  if(trial==1)entry->published=0;
  if(trial==2)entry->resource.file_extent--;
  if(trial==3)memcpy((uint8_t *)sample.data,&(uint32_t){word(header)+16},4);
  if(trial){
   C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
   entry->published=1;entry->resource.file_extent=extent;memcpy((uint8_t *)sample.data,header,16);
  }
  int16_t offset;uint16_t pitch;
  C(!gh_se_pitch_choose_0037d760(&pitch_reference,0,128,&offset)&&
    !gh_se_pitch_q12_000038e4(&pitch_reference,offset,22050,&pitch));
  C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.handle,&info)&&info.native_voice&&
    !info.pending&&submissions==before+1&&submitted[before].frames&&submitted[before].hash);
  C(info.pitch_q12==pitch&&!memcmp(&frame,&original,sizeof(frame))&&
    !memcmp(&random,binding.random,sizeof(random)));
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 model->motion_owner=owner;entry->b.work->room=room;entry->b.work->phase569=phase;
 memcpy(p,saved,model->root.size);free(saved);gh_se_voice_destroy(voices);
 printf("PASS MD%u 1BC frame9 CORE70 mode0 occlusion, registered retries and original pitch/PCM\n",
   entry->initialize.model.occurrence);
}
