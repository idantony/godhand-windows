/* Real registered MD0/MD1, original CORE43 SES/sample and existing fixed spatial pan DSP.
 * Recording transport proves PCM submission, never audible playback. */
static void check_registered_finite_fixed_spatial_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *bindings,gh_game_scene_tables *tables)
{
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_se_pitch_reference pitch_reference={0};C(!gh_se_pitch_load_reference(&pitch_reference,disc));
 gh_actor_attached_sound_bindings binding=*bindings;binding.voices=voices;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model));
 size_t ses_size;uint8_t *ses=read_file(disc,"se/core.ses",&ses_size);
 check_original_ses_row(registry,ses,ses_size,0,0x2b);free(ses);
 gh_sound_span programs,sys,samples,afd,sample,tail;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd)&&
   !gh_audio_sample_at(registry,0,32,&sample,&tail)&&sample.size==16&&
   word(sample.data)==0xbddd0&&word(sample.data+4)==22050&&word(sample.data+8)==0x5fc080ff&&!word(sample.data+12));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+0x2b*48,row[48],header[16];
 memcpy(row,descriptor,48);memcpy(header,sample.data,16);
 C(word(row+4)==0x020e0020&&word(row+8)==0x266&&
   word(row+12)==0x00210000&&word(row+28)==0x00ff0000&&word(row+32)==0x00060004);
 gh_adpcm_pcm raw={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&raw)&&raw.frames);
 const size_t raw_frames=raw.frames;const uint64_t raw_hash=pcm_hash(raw.samples,raw.frames);gh_audio_pcm_release(&raw);
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const gh_model_view script=model->script;const int16_t room=entry->b.work->room;
 const size_t extent=entry->resource.file_extent;const gh_game_mt original_random=*binding.random;
 for(unsigned trial=0;trial<14;++trial){
  memcpy(actor,saved,model->root.size);entry->b.work->room=trial?0x107:0x101;
  memcpy(actor+0x2f4,&(uint32_t){0x00010101},4);memcpy(actor+0x16d4,&(uint32_t){0x08000400},4);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
  const uint32_t hp=word(actor+0x548);const gh_game_mt random=*binding.random;
  C(!gh_actor_attached_sound_bind(source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  if(trial==6)model->script.bytes++;
  if(trial==7)model->native_identity=NULL;
  if(trial==8)memcpy((uint8_t *)sample.data+12,&(uint32_t){1},4);
  if(trial==9)descriptor[9]=3;
  if(trial==10)descriptor[32]=0x85;
  if(trial==11)descriptor[14]=0x22;
  gh_motion_sound_request request={.actor=&entry->object.view,.model=model,.bank=0,.program=0x2b};
  if(trial==12)request.sequence_record[0]=1; /* A failed claimed SEQ cannot become direct. */
  if(trial==13)request.argument7=1;
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(source,&request,&handle,&pc);
  if(trial>=6){
   if(!status||handle)fprintf(stderr,"CENTERED negative MD%u trial%u status%u pc%X handle%u\n",entry->initialize.model.occurrence,trial,status,pc,handle);
   C(status&&!handle&&pc&&submissions==before);
  }else{
   if(status)fprintf(stderr,"CENTERED positive MD%u trial%u status%u pc%X\n",entry->initialize.model.occurrence,trial,status,pc);
   C(!status&&!pc&&handle&&model->sound_borrowers==1&&submissions==before);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==0&&info.program==0x2b&&info.sample_slot==32&&info.rate==22050&&info.adsr2==0x5fc0&&info.position_mode==2);
   uint32_t duplicate=99;C(!gh_actor_attached_sound_motion(source,&request,&duplicate,&pc)&&!duplicate&&!pc);
   if(trial==1)memcpy((uint8_t *)sample.data,&(uint32_t){word(header)+16},4);
   if(trial==2)entry->resource.file_extent--;
   if(trial==3)entry->published=0;
   if(trial==4)descriptor[16]^=1;
   if(trial>=1&&trial<=4){
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    memcpy((uint8_t *)sample.data,header,16);entry->resource.file_extent=extent;entry->published=1;memcpy(descriptor,row,48);
   }
   int16_t offset;uint16_t pitch;
   C(!gh_se_pitch_choose_0037d760(&pitch_reference,256,256,&offset)&&
     !gh_se_pitch_q12_000038e4(&pitch_reference,offset,22050,&pitch));
   if(trial==5){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before&&
      !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&info.pitch_q12==pitch);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
     info.pitch_q12==pitch&&submissions==before+1&&submitted[before].channels==1&&submitted[before].frames>raw_frames&&submitted[before].hash);
   C(!gh_se_voice_update(voices)&&submissions==before+1);
   printf("FINITE FIXED SPATIAL registeredMD%u CORE43 sample32 raw%zu/%016llX submitted%zu/%016llX pitch%u trial%u\n",
      entry->initialize.model.occurrence,raw_frames,(unsigned long long)raw_hash,submitted[before].frames,
      (unsigned long long)submitted[before].hash,pitch,trial);
  }
  C(!memcmp(&random,binding.random,sizeof(random))&&word(actor+0x548)==hp);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(actor,saved,model->root.size);entry->b.work->room=room;memcpy(descriptor,row,48);memcpy((uint8_t *)sample.data,header,16);
 *binding.random=original_random;free(saved);gh_se_voice_destroy(voices);
 puts("PASS registered MD0/MD1 common fixed spatial finite CORE43 original PCM, duplicate, four deferred identity/extent/sample retries, transport retry once; unknown format/AE/flags/fakeSEQ rejected, no GameMT/HP changes or audible claim");
}
