/* Actual registered MD0/MD1 and original CORE AFD10 stereo ADX.
 * The recording transport has no audio device; PCM hashes are independent. */
static void check_registered_recoil_afd_voice(gh_enemy_entry *entry,gh_disc *disc,
 gh_audio_registry *registry,gh_actor_attached_sound *source,
 const gh_actor_attached_sound_bindings *bindings,gh_game_scene_tables *tables)
{
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices));
 size_t elf_bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_bytes)&&
   !gh_se_voice_bind_external_adx(voices,disc,bindings->control,elf,elf_bytes));
 const uint64_t expected_hash=core_sequence_hash(registry,disc,elf,elf_bytes,10,1,125551);free(elf);
 gh_actor_attached_sound_bindings binding=*bindings;binding.voices=voices;
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_is_registered(model));
 size_t ses_bytes;uint8_t *ses=read_file(disc,"se/core.ses",&ses_bytes);
 check_original_ses_row(registry,ses,ses_bytes,0,0x2e);free(ses);
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+0x2e*48,row[48];memcpy(row,descriptor,48);
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const gh_model_view script=model->script;const int16_t room=entry->b.work->room;
 const size_t extent=entry->resource.file_extent;
 for(unsigned trial=0;trial<14;++trial){
  memcpy(actor,saved,model->root.size);entry->b.work->room=trial?0x107:0x102;
  memcpy(actor+0x2f4,&(uint32_t){trial?0x00011500:0x00000301},4);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  memcpy(descriptor,row,48);const uint32_t hp=word(actor+0x548);const gh_game_mt random=*binding.random;
  C(!gh_actor_attached_sound_bind(source,&binding)&&!gh_actor_attached_sound_bind_scene_tables(source,tables));
  if(trial==6)model->script.bytes++;if(trial==7)model->native_identity=NULL;
  if(trial==8)entry->published=0;if(trial==9)descriptor[9]=3;
  if(trial==10)descriptor[40]=11;if(trial==11)descriptor[14]=0x23;
  gh_motion_sound_request request={.actor=&entry->object.view,.model=model,.bank=0,.program=0x2e};
  if(trial==12)request.sequence_record[0]=1;if(trial==13)request.argument7=1;
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(source,&request,&handle,&pc);
  if(trial>=6){C(status&&!handle&&pc&&submissions==before);}
  else{
   if(status)fprintf(stderr,"RECOIL AFD positive MD%u trial%u status%u pc%X\n",entry->initialize.model.occurrence,trial,status,pc);
   C(!status&&!pc&&handle&&model->sound_borrowers==1&&submissions==before);
   gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice&&
     info.bank==0&&info.program==0x2e&&info.sample_slot==10&&info.rate==48000);
   uint32_t duplicate=99;C(!gh_actor_attached_sound_motion(source,&request,&duplicate,&pc)&&!duplicate&&!pc);
   if(trial==1)model->script.bytes++;if(trial==2)entry->resource.file_extent--;
   if(trial==3)entry->published=0;if(trial==4)descriptor[16]^=1;
   if(trial>=1&&trial<=4){
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==before);
    model->script=script;entry->resource.file_extent=extent;entry->published=1;memcpy(descriptor,row,48);
   }
   if(trial==5){recorded_output_fail_once=1;
    C(gh_se_voice_update(voices)==GH_VOICE_PLATFORM&&submissions==before&&
      !gh_se_voice_query(voices,handle,&info)&&info.pending&&!info.native_voice);
   }
   C(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
     submissions==before+1&&submitted[before].channels==2&&submitted[before].frames==125551&&
     submitted[before].hash==expected_hash);
   C(!gh_se_voice_update(voices)&&submissions==before+1);
   printf("REGISTERED RECOIL AFD MD%u CORE2E row10 stereo%zu/%016llX trial%u\n",
     entry->initialize.model.occurrence,submitted[before].frames,(unsigned long long)expected_hash,trial);
  }
  C(!memcmp(&random,binding.random,sizeof(random))&&word(actor+0x548)==hp);
  model->native_identity=model;model->script=script;entry->published=1;entry->resource.file_extent=extent;
  C(!gh_actor_attached_sound_abort(source)&&!model->sound_borrowers&&stops==submissions);
 }
 memcpy(actor,saved,model->root.size);entry->b.work->room=room;memcpy(descriptor,row,48);
 free(saved);gh_se_voice_destroy(voices);
 puts("PASS registered own-resource recoil AFD10: exact stereo PCM, duplicate, four pending owner/descriptor retries, transport retry once, eight unknown/provenance rejects; 0GameMT/HP changes and no audible claim");
}
