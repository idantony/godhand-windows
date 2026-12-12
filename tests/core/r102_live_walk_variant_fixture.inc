/* jmp123/17454: started CORE1E variation1F, PL00 state02010000,
 * normal rate1, mode0, flags5/3; scene fade+64=.9 reaches2CEA00. */
static void check_r102_live_walk_variant(gh_audio_registry *registry,gh_disc *disc)
{
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint32_t table;memcpy(&table,programs.data+4,4);
 uint8_t *row=(uint8_t*)programs.data+table+31*48,saved_row[48];memcpy(saved_row,row,48);
 unsigned accepted=0,rejected=0;
 for(unsigned trial=0;trial<14;trial++){
  defaults();memcpy(row,saved_row,48);
  environment.game_flags_5d8=0xfed50000u; /* Actual jmp123 policy snapshot. */
  gh_boot_work work={.room=0x102};uint8_t raw[OBS_ROOT_SIZE]={0};observed_actor(raw,sizeof(raw));
  memcpy(raw+0x214,&(uint32_t){OBS_VTABLE},4);memcpy(raw+0x2f4,&(uint32_t){0x02010000},4);
  gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,.root={.bytes=raw,.size=sizeof(raw),
      .alias_f0=raw+OBS_ALIAS_OFFSET,.original_vtable214=OBS_VTABLE}};
  model.native_identity=&model;
  gh_se_mix mix;gh_se_voice_engine *engine;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(registry,(gh_audio_output*)&rec,&mix,&engine)&&!gh_se_voice_bind_pitch_reference(engine,disc));
  if(trial==11)row[8]^=1; /* Still playable priority, not the original descriptor. */
  int owner=0,key=0;uint32_t handle=0;
  C(!gh_se_voice_request_attached(engine,&owner,&key,&model,-1,0,trial==12?0x1f:0x1e,0,0,
       probe,NULL,random_word,NULL,&handle)&&handle);
  gh_se_voice_info info;C(!gh_se_voice_query(engine,handle,&info)&&info.pending&&info.bank==0&&
       info.program==31&&info.sample_slot==24&&random_calls==(trial==12?0u:1u));
  if(trial==1){
   environment.system_flags_5e4=0x0a000000;environment.gain64_bits=0x3f666666;
   C(gh_se_voice_update(engine)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(engine)==0x2ce588&&!rec.plays);
   environment.system_flags_5e4=0;environment.gain64_bits=0x3f800000;rejected++;
  }
  C(!gh_se_voice_update(engine)&&!gh_se_voice_query(engine,handle,&info)&&!info.pending&&info.native_voice&&
       info.level_q14==command_level(25)&&rec.plays==1&&rec.frames==info.frames&&rec.hash);
  const uint64_t pcm_hash=rec.hash;
  environment.system_flags_5e4=0x0a000000;environment.gain64_bits=0x3f666666;
  if(trial==2)model.native_identity=NULL;
  if(trial==3)model.bound=0;
  if(trial==4)model.parts_ready=0;
  if(trial==5)memcpy(raw+0x214,&(uint32_t){0x4479c8},4);
  if(trial==6)model.root.original_vtable214=0x4479c8;
  if(trial==7)memcpy(raw+0x2fe,&(uint16_t){0x202},2);
  if(trial==8)work.room=0x100;
  if(trial==9)memcpy(raw+0x5a8,&(float){.75f},4);
  if(trial==10)environment.output_mode=2;
  if(trial==13)environment.game_flags_5d8|=0x40;
  if(trial>=2){
   const gh_voice_status rejected_status=gh_se_voice_update(engine);
   const gh_voice_status expected_status=(trial==2||trial==3)?GH_VOICE_ARGUMENT:GH_VOICE_UNSUPPORTED;
   if(rejected_status!=expected_status||rec.gains||rec.plays!=1||rec.pitches||rec.hash!=pcm_hash)
    fprintf(stderr,"R102 CORE1F negative trial%u status%u frontier%X gains%u plays%u pitches%u\n",trial,rejected_status,gh_se_voice_frontier(engine),rec.gains,rec.plays,rec.pitches);
   C(rejected_status==expected_status&&!rec.gains&&rec.plays==1&&!rec.pitches&&rec.hash==pcm_hash);
   C(gh_se_voice_frontier(engine)==((trial==2||trial==3)?0x2cea00u:trial==10?0x37d680u:trial==13?0x2cda80u:0x2ce588u));rejected++;
  }else{
   rec.fail_gain=1;C(gh_se_voice_update(engine)==GH_VOICE_PLATFORM&&gh_se_voice_frontier(engine)==0x374f30&&rec.gains==1);
   gh_se_voice_info unchanged;C(!gh_se_voice_query(engine,handle,&unchanged)&&
       unchanged.native_voice==info.native_voice&&unchanged.pitch_q12==info.pitch_q12&&
       unchanged.level_q14==info.level_q14&&unchanged.left_q14==info.left_q14&&unchanged.right_q14==info.right_q14);
   C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(22));
   C(!gh_se_voice_detach_actor_002ce488(engine,&model)&&!model.sound_borrowers);
   environment.gain64_bits=0;
   const unsigned down[]={16,10,4,0};
   for(unsigned j=0;j<4;j++){C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(down[j]));}
   environment.gain64_bits=0x3f800000;
   const unsigned up[]={6,12,18,24,25};
   for(unsigned j=0;j<5;j++){C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(up[j]));}
   C(rec.hash==pcm_hash&&rec.plays==1&&!rec.pitches&&random_calls==1);accepted++;
  }
  model.native_identity=&model;model.bound=1;
  C(!gh_se_voice_abort_attached_owner(engine,&owner)&&!model.sound_borrowers&&rec.stops==1);
  gh_se_voice_destroy(engine);memcpy(row,saved_row,48);
 }
 printf("PASS R102 started CORE1E->1F real sample24 PCM: %u full fade/retry/detach lifetimes, %u pending/identity/descriptor/origin guards; exact6-step gain, no replay/pitch/extra MT\n",accepted,rejected);
}
