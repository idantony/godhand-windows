/* Real registered EMS/MD and original local SEQ/SES/ADPCM. The existing
 * recording transport proves a native submission, never device/audibility. */
typedef struct {square4_sequence_sound normal;unsigned flags;int delay;} finite_sequence_test_sink;
static gh_actor_motion_status finite_sequence_test_sound(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *frontier)
{
 finite_sequence_test_sink *sink=opaque;
 if(!sink->flags&&!sink->delay)return square4_sequence_consumer(&sink->normal,r,handle,frontier);
 gh_actor_attached_sound *source=sink->normal.source;int32_t bank=-1;
 const gh_enemy_entry *entry=r->model->enemy_entry;
 C(!gh_enemy_se_resolve_002cb418(entry->b.banks,word(r->model->root.bytes+0x564),&bank));
 gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(source->b.voices,source,r,r->model,-1,
  (int16_t)bank,r->program,sink->flags,sink->delay,registry_probe,source,registry_random,source,handle,r,entry->b.banks);
 *frontier=gh_se_voice_frontier(source->b.voices);
 return status?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static void check_registered_finite_sequence_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_se_voice_engine *voices,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *binding,gh_game_scene_tables *tables,gh_dvd_jobs *dvd)
{
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model)&&word(actor+0x564)==0x20a);
 int32_t bank=-1;int ready=0;
 C(!gh_enemy_se_request_002cb278(entry->b.banks,entry->b.work,0x20a,&bank)&&bank==8);
 for(unsigned i=0;i<16&&!ready;++i)C(!gh_dvd_pump(dvd)&&!gh_enemy_se_banks_update_002cf440(entry->b.banks)&&
   !gh_enemy_se_ready_002cb778(entry->b.banks,bank,&ready));
 C(ready);
 const gh_actor_motion *old_owner=model->motion_owner;const gh_model_view script=model->script;
 const size_t extent=entry->resource.file_extent;const uint8_t *data=entry->resource.bytes;
 const int16_t room=entry->b.work->room;const uint8_t phase=entry->b.work->phase569;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 size_t ses_bytes;uint8_t *ses=read_file(disc,"se/em0a.ses",&ses_bytes);
 for(int16_t program=4;program<=6;program++)check_original_ses_row(registry,ses,ses_bytes,(int16_t)bank,program);
 check_original_ses_row(registry,ses,ses_bytes,(int16_t)bank,13);free(ses);
 check_md2_local_melee(entry,registry,voices,source,binding,tables,(int16_t)bank);
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,(int16_t)bank,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(registry,(int16_t)bank,11,&sample,&tail));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+13u*48,original_descriptor[48],sample_descriptor[16];
 memcpy(original_descriptor,descriptor,48);memcpy(sample_descriptor,sample.data,16);
 uint8_t resolved_descriptor[48];C(!gh_audio_get_program(registry,(int16_t)bank,13,0,resolved_descriptor));
 C(word(resolved_descriptor)==0x000d0008&&word(descriptor+4)==0x022b000b&&word(descriptor+32)==0x00010005&&
   word(descriptor+36)==0x400&&word(sample.data)==0x175b0&&word(sample.data+4)==11025&&word(sample.data+8)==0x5fcb80ff);
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);
 const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 const size_t mtb=word(data+0xc20),seq=word(data+0xc24);const uint8_t *header=data+seq;
 C(mtb==0x3a8d00&&seq==0x3aba40&&!memcmp(header,"SEQ\0",4)&&header[14]==9);
 uint8_t *record=(uint8_t *)header+(header[12]|(unsigned)header[13]<<8)+7*12,original_record[12];
 memcpy(original_record,record,12);C(!memcmp(record,(uint32_t[]){0x000d000d,0,1},12));
 const gh_game_mt random=*binding->random;size_t reference_frames=0;uint64_t reference_hash=0;
 for(unsigned trial=0;trial<19;++trial){
  memcpy(actor,saved,model->root.size);model->native_identity=model;entry->published=1;model->script=script;
  entry->resource.file_extent=extent;memcpy(descriptor,original_descriptor,48);memcpy((uint8_t *)sample.data,sample_descriptor,16);
  memcpy(record,original_record,12);entry->b.work->room=trial==1?0x107:0x102;entry->b.work->phase569=2;
  memcpy(actor+0x2f4,&(uint32_t){trial==1?0x03021400:0x01016600},4);
  store(actor+0x430,13);store(actor+0x41c,-1);store(actor+0x444,1);store(actor+0x3a8,1);store(actor+0x440,1);
  store(actor+0x5a8,1);actor[0x420]|=1; /* Independent sound consumer, original no-FX gate. */
  const uint32_t hp=word(actor+0x548);
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},before_frame=frame;
  finite_sequence_test_sink sink={.normal={.source=source,.require_registered_proof=trial<6,
    .check_fixed_duplicate=trial<2},.flags=trial==10,.delay=trial==9};
  gh_actor_motion motion={.b={.model=model,.resource=data,.resource_bytes=extent,.work=entry->b.work,
    .sound=finite_sequence_test_sound,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=seq,.sequence_valid=1,.bound=1,.complete=1};
  C(!gh_motion_open_mtb3(data,extent,mtb,&motion.motion));model->motion_owner=&motion;
  if(trial==6)entry->published=0;if(trial==7)model->script.bytes++;
  if(trial==8)descriptor[0x20]=0x85;if(trial==11)record[6]=0x80;if(trial==12)record[4]=1;
  if(trial==13)memcpy((uint8_t *)sample.data+12,&(uint32_t){1},4);
  if(trial==14)descriptor[0x25]=0x80;if(trial==15)descriptor[6]=48;
  if(trial==16)memcpy((uint8_t *)sample.data+4,&(uint32_t){999},4);
  if(trial==17)descriptor[16]=129;if(trial==18)entry->resource.file_extent--;
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  const unsigned before=submissions;uint32_t pc=0;
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial>=6){
   if(!status)fprintf(stderr,"FINITE trial%u unexpectedly passed handle%u\n",trial,sink.normal.handle);
   C(status&&!sink.normal.handle&&submissions==before);
   const gh_frame_random paused=frame;
   C(gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
     !memcmp(&paused,&frame,sizeof(frame))&&submissions==before);
  }else{
   if(status)fprintf(stderr,"FINITE trial%u status%u pc%08X calls%u\n",trial,status,pc,sink.normal.calls);
   C(!status&&!pc&&sink.normal.calls==1&&sink.normal.handle);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,sink.normal.handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==8&&info.program==13&&info.sample_slot==11&&info.rate==11025&&submissions==before);
   const int16_t *prepared;size_t frames;
   C(!gh_se_voice_pcm_view(voices,sink.normal.handle,&prepared,&frames)&&frames);
   const uint64_t hash=pcm_hash(prepared,frames);
   if(!trial){reference_frames=frames;reference_hash=hash;}else C(frames==reference_frames&&hash==reference_hash);
   memcpy(actor+0x2f4,&(uint32_t){0x0102},4);
   if(trial==2)memcpy((uint8_t *)sample.data,&(uint32_t){word(sample_descriptor)+16},4);
   if(trial==3)entry->resource.file_extent--;if(trial==4)entry->published=0;if(trial==5)descriptor[16]^=1;
   if(trial>=2){C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    memcpy((uint8_t *)sample.data,sample_descriptor,16);entry->resource.file_extent=extent;
    entry->published=1;memcpy(descriptor,original_descriptor,48);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.normal.handle,&info)&&info.native_voice&&!info.pending&&
     submissions==before+1&&submitted[before].frames==frames&&submitted[before].hash==hash&&submitted[before].channels==1);
   printf("FINITE registeredMD%u C24/frame13 logical1:D physical8:D raw%zu/%016llX prepared+submitted%zu/%016llX trial%u\n",
     entry->initialize.model.occurrence,raw_frames,(unsigned long long)raw_hash,frames,(unsigned long long)hash,trial);
  }
  C(!memcmp(&random,binding->random,sizeof(random))&&word(actor+0x548)==hp);
  if(trial!=12)C(!memcmp(&frame,&before_frame,sizeof(frame)));
  model->native_identity=model;entry->published=1;model->script=script;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 /* The same unmodified C24 also authors CORE B4 at frame23. Its already
  * implemented SEH/flags1C3 domain shares the finite capability, not a newcue. */
 gh_sound_span cp,cs,cv,ca,core_sample,core_tail;
 C(!gh_audio_bank_views(registry,0,&cp,&cs,&cv,&ca)&&!gh_audio_sample_at(registry,0,108,&core_sample,&core_tail));
 uint8_t *core_descriptor=(uint8_t *)cp.data+word(cp.data+4)+180u*48,core_row[48],core_header[16];
 memcpy(core_row,core_descriptor,48);memcpy(core_header,core_sample.data,16);
 gh_adpcm_pcm core_pcm={0};C(!gh_audio_decode_ps_adpcm(core_tail.data,core_tail.size,&core_pcm)&&core_pcm.frames==14196);
 C(pcm_hash(core_pcm.samples,core_pcm.frames)==UINT64_C(0xa119887eef77306e));gh_audio_pcm_release(&core_pcm);
 for(unsigned trial=0;trial<5;++trial){
  memcpy(actor,saved,model->root.size);entry->b.work->room=0x102;entry->b.work->phase569=2;
  memcpy(actor+0x2f4,&(uint32_t){0x01016600},4);store(actor+0x430,23);store(actor+0x41c,-1);
  store(actor+0x444,1);store(actor+0x3a8,1);store(actor+0x440,1);store(actor+0x5a8,1);actor[0x420]|=1;
  gh_frame_random frame={.auxiliary_word=103,.policy=GH_FRAME_CHOP_REFERENCE},before_frame=frame;
  finite_sequence_test_sink sink={.normal={.source=source,.require_registered_proof=1,.check_fixed_duplicate=trial==0}};
  gh_actor_motion motion={.b={.model=model,.resource=data,.resource_bytes=extent,.work=entry->b.work,
    .sound=finite_sequence_test_sound,.sound_context=&sink,.sequence_random=&frame},
    .sequence_offset=seq,.sequence_valid=1,.bound=1,.complete=1};
  C(!gh_motion_open_mtb3(data,extent,mtb,&motion.motion));model->motion_owner=&motion;
  memcpy(core_descriptor,core_row,48);memcpy((uint8_t *)core_sample.data,core_header,16);
  if(trial==4)core_descriptor[0x24]=2; /* Unknown occlusion/loop flag stays guarded. */
  C(!gh_actor_attached_sound_bind(source,binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  uint32_t pc=0;const unsigned before=submissions;const uint32_t hp=word(actor+0x548);
  gh_actor_motion_status status=gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(trial==4)C(status&&!sink.normal.handle&&submissions==before);
  else{
   if(status)fprintf(stderr,"FINITE CORE trial%u status%u pc%08X\n",trial,status,pc);
   C(!status&&sink.normal.handle);gh_se_voice_info info;
   C(!gh_se_voice_query(voices,sink.normal.handle,&info)&&info.pending&&!info.native_voice&&info.sample_slot==108);
   memcpy(actor+0x2f4,&(uint32_t){0x0102},4);
   if(trial==1)memcpy((uint8_t *)core_sample.data,&(uint32_t){word(core_header)+16},4);
   if(trial==2)entry->resource.file_extent--;if(trial==3)entry->published=0;
   if(trial){C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    memcpy((uint8_t *)core_sample.data,core_header,16);entry->resource.file_extent=extent;entry->published=1;
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,sink.normal.handle,&info)&&info.native_voice&&!info.pending&&
     submissions==before+1&&submitted[before].frames&&submitted[before].hash);
   printf("FINITE registered C24/frame23 CORE0:B4 prepared+submitted%zu/%016llX trial%u\n",
    submitted[before].frames,(unsigned long long)submitted[before].hash,trial);
  }
  C(!memcmp(&random,binding->random,sizeof(random))&&!memcmp(&frame,&before_frame,sizeof(frame))&&word(actor+0x548)==hp);
  entry->published=1;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(core_descriptor,core_row,48);memcpy((uint8_t *)core_sample.data,core_header,16);
 memcpy(actor,saved,model->root.size);model->motion_owner=old_owner;entry->b.work->room=room;entry->b.work->phase569=phase;
 memcpy(descriptor,original_descriptor,48);memcpy((uint8_t *)sample.data,sample_descriptor,16);memcpy(record,original_record,12);free(saved);
 puts("PASS common registered finite literalSEQ nativePCM, same-position duplicate, sample/extent/owner/descriptor deferred retry,14 guarded domain/owner rejections; no gameMT/HP/new algorithm/audible claim");
}
