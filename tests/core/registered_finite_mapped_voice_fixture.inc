/* Authored running record, original floor mapping, real registered MD0/MD1.
 * The empty geometry and sampled frame are explicit component inputs. */
typedef struct {
 square4_sequence_sound sound;
 unsigned trial;
} finite_mapped_sound;
static gh_actor_motion_status finite_mapped_consumer(void *opaque,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *frontier)
{
 finite_mapped_sound *sink=opaque;gh_sequence_sound_proof proof;
 if(sink->trial!=6&&sink->trial!=7)C(gh_actor_motion_sequence_sound_proof(request,&proof)&&proof.source_program==0xae&&
   !proof.source_bank&&!proof.source_flags&&!proof.variations&&proof.surface==6&&
   proof.program==0xb2&&gh_actor_sequence_core_footstep_base(&proof)==0xb2);
 gh_actor_motion *motion=(gh_actor_motion *)request->sequence_owner;
 gh_motion_sound_request saved=*request,copy=*request;
 if(sink->trial==12)motion->pending_sound.sequence_surface=2;
 if(sink->trial==13)motion->pending_sound.program=0xb3;
 if(sink->trial==16)motion->pending_sound.sequence_record[2]^=1;
 if(sink->trial==17)motion->pending_sound.sequence_owner=NULL;
 if(sink->trial==19)motion->pending_sound.argument7=1;
 if(sink->trial==20)copy=(gh_motion_sound_request){.actor=request->actor,.model=request->model,.bank=0,.program=0xb2};
 const gh_actor_motion_status status=gh_actor_attached_sound_motion(sink->sound.source,
    sink->trial==18||sink->trial==20?&copy:request,handle,frontier);
 motion->pending_sound=saved;
 if(!status)sink->sound.handle=*handle;
 sink->sound.calls++;
 return status;
}
static void check_registered_finite_mapped_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *bindings)
{
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings binding=*bindings;binding.voices=voices;
 gh_se_pitch_reference expected_pitch={0};C(!gh_se_pitch_load_reference(&expected_pitch,disc));
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 const gh_model_view script=model->script;
 const gh_actor_motion *old_owner=model->motion_owner;
 const uint8_t *data=entry->resource.bytes;const size_t extent=entry->resource.file_extent;
 const size_t mtb=word(data+0x518),seq=word(data+0x51c);
 C(seq+0x20<=extent&&!memcmp(data+seq,"SEQ\0",4)&&data[seq+0x1a]==1);
 const unsigned count=data[seq+14]|(unsigned)data[seq+15]<<8;
 const size_t table=seq+(data[seq+12]|(unsigned)data[seq+13]<<8);
 C(table<=extent&&count<=(extent-table)/12);
 unsigned found=0;float sampled=0;
 for(unsigned i=0;i<count;i++){
  const uint8_t *r=data+table+i*12;
  if((r[2]|(unsigned)r[3]<<8)==0xae&&!word(r+4)&&!word(r+8)){
   sampled=(float)(r[0]|(unsigned)r[1]<<8);found++;break;
  }
 }
 C(found);
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const int16_t room=entry->b.work->room;const gh_game_mt random=*binding.random;
 gh_game_scene_tables empty_geometry={0};
 gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,107,&sample,&tail));
 uint8_t sample_header[16];memcpy(sample_header,sample.data,16);
 gh_sound_span programs,sys,samples,afd;C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+0xb2*48,row[48];memcpy(row,descriptor,48);
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames==3864&&!raw.loop_frames);
 C(pcm_hash(raw.samples,raw.frames)==UINT64_C(0x84d7dd673c88a118));gh_audio_pcm_release(&raw);
 for(unsigned trial=0;trial<21;trial++){
  memcpy(actor,saved,model->root.size);entry->b.work->room=trial?0x107:0x101;
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,sample_header,16);
  memcpy(actor+0x2f4,&(uint32_t){0x00014d00},4);memcpy(actor+0x474,&(uint32_t){6},4);
  store(actor+0x430,sampled);store(actor+0x41c,-1);store(actor+0x444,1);
  store(actor+0x3a8,1);store(actor+0x440,1);store(actor+0x5a8,1);actor[0x420]|=1;
  const uint32_t hp=word(actor+0x548);
  finite_mapped_sound sink={.sound={.source=source},.trial=trial};
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},before_frame=frame;
  gh_actor_motion motion={.b={.model=model,.resource=data,.resource_bytes=extent,.work=entry->b.work,
    .sound=finite_mapped_consumer,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=seq,.sequence_valid=1,.bound=1,.complete=1};
  C(!gh_motion_open_mtb3(data,extent,mtb,&motion.motion));model->motion_owner=&motion;
  C(!gh_actor_attached_sound_bind(source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(source,&empty_geometry));
  C(!gh_se_voice_pitch_state(voices,&expected_pitch.random_state));
  if(trial==6)model->script.bytes++;
  if(trial==7)model->native_identity=NULL;
  if(trial==8)memcpy((uint8_t *)sample.data+12,&(uint32_t){1},4);
  if(trial==9)descriptor[9]=3;
  if(trial==10)descriptor[32]=0x85;
  if(trial==11)descriptor[14]=0x30;
  if(trial==14)descriptor[30]=0xff;
  if(trial==15)descriptor[37]=0x80;
  uint32_t pc=0;const unsigned before=submissions;
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial>=6){
   if(!status||sink.sound.handle)fprintf(stderr,"MAPPED negative MD%u trial%u status%u pc%X handle%u\n",
      entry->initialize.model.occurrence,trial,status,pc,sink.sound.handle);
   C(status&&pc&&!sink.sound.handle&&submissions==before);
  }
  else{
   if(status)fprintf(stderr,"MAPPED MD%u trial%u status%u pc%X row518 frame%.0f\n",
      entry->initialize.model.occurrence,trial,status,pc,sampled);
   C(!status&&!pc&&sink.sound.calls==1&&sink.sound.handle&&submissions==before);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.sound.handle,&info)&&info.pending&&!info.native_voice&&
      info.bank==0&&info.program==0xb2&&info.sample_slot==107&&info.rate==14000);
   /* A later floor/state is not the captured normalization input. */
   memcpy(actor+0x474,&(uint32_t){2},4);memcpy(actor+0x2f4,&(uint32_t){0x0102},4);
   if(trial==1){
    memcpy((uint8_t *)sample.data,&(uint32_t){word(sample_header)+16},4);
   }
   if(trial==2)entry->resource.file_extent--;
   if(trial==3)entry->published=0;
   if(trial==4)descriptor[16]^=1;
   if(trial>=1&&trial<=4){
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    memcpy((uint8_t *)sample.data,sample_header,16);entry->resource.file_extent=extent;entry->published=1;memcpy(descriptor,row,48);
   }
   int16_t offset;uint16_t pitch;
   C(!gh_se_pitch_choose_0037d760(&expected_pitch,-256,256,&offset)&&
     !gh_se_pitch_q12_000038e4(&expected_pitch,offset,14000,&pitch));
   if(trial==5){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before&&
      !gh_se_voice_query(voices,sink.sound.handle,&info)&&info.pending&&!info.native_voice&&info.pitch_q12==pitch);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.sound.handle,&info)&&
      info.native_voice&&!info.pending&&info.pitch_q12==pitch&&submissions==before+1&&submitted[before].frames&&submitted[before].hash);
   uint16_t pitch_state;C(!gh_se_voice_pitch_state(voices,&pitch_state)&&pitch_state==expected_pitch.random_state);
   C(!gh_se_voice_update(voices)&&submissions==before+1);
   printf("FINITE MAPPED MD%u row518 frame%.0f COREAE floor6 B2 submitted%zu/%016llX retry%u\n",
      entry->initialize.model.occurrence,sampled,submitted[before].frames,
      (unsigned long long)submitted[before].hash,trial);
  }
  C(!memcmp(&random,binding.random,sizeof(random))&&!memcmp(&frame,&before_frame,sizeof(frame))&&word(actor+0x548)==hp);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(actor,saved,model->root.size);entry->b.work->room=room;model->motion_owner=old_owner;
 memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,sample_header,16);free(saved);gh_se_voice_destroy(voices);
 puts("PASS real authored AE/floor6/B2 finite PCM/SDKpitch, captured floor retention, four deferred retries and output retry once, fifteen owner/format/provenance/direct-domain rejects; no GameMT/HP change or audible claim");
}
