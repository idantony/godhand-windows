/* jmp123/17454: started CORE1E variation1F, PL00 state02010000,
 * normal rate1, mode0, flags5/3; scene fade+64=.9 reaches2CEA00. */
static gh_voice_status walk_choice(void *ctx,uint32_t *word,uint32_t *pc)
{
 ++random_calls;*word=*(const unsigned *)ctx;*pc=0;return GH_VOICE_OK;
}

static void check_live_walk(gh_audio_registry *registry,gh_disc *disc,
 unsigned room,unsigned request,unsigned variant)
{
 const int slope=request==0x52,direct=request==0x1d;
 const unsigned program=request+variant,slot=(direct?22:slope?57:request==0x46?47:23)+variant;
 const unsigned authored=direct?90:slope?50:25,faded=direct?84:slope?45:22;
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint32_t table;memcpy(&table,programs.data+4,4);
 uint8_t *row=(uint8_t*)programs.data+table+program*48,saved_row[48];memcpy(saved_row,row,48);
 unsigned accepted=0,rejected=0;
 const int door=room==0x100&&request==0x1e;
 for(unsigned trial=0;trial<(door?18u:14u);trial++){
  if(trial==12&&!variant)continue;
  defaults();memcpy(row,saved_row,48);
  environment.game_flags_5d8=0xfed50000u; /* Actual jmp123 policy snapshot. */
  gh_boot_work work={.room=room};uint8_t raw[OBS_ROOT_SIZE]={0};observed_actor(raw,sizeof(raw));
  memcpy(raw+0x214,&(uint32_t){OBS_VTABLE},4);memcpy(raw+0x2f4,&(uint32_t){(room==0x101||room==0x102)&&variant?0x02010000:0x00010000},4);
  gh_actor_model model={.bound=1,.parts_ready=1,.work=&work,.root={.bytes=raw,.size=sizeof(raw),
      .alias_f0=raw+OBS_ALIAS_OFFSET,.original_vtable214=OBS_VTABLE}};
  model.native_identity=&model;
  gh_se_mix mix;gh_se_voice_engine *engine;
  C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(registry,(gh_audio_output*)&rec,&mix,&engine)&&!gh_se_voice_bind_pitch_reference(engine,disc));
  if(trial==11)row[8]^=1; /* Still playable priority, not the original descriptor. */
  int owner=0,key=0;uint32_t handle=0;
  C(!gh_se_voice_request_attached(engine,&owner,&key,&model,-1,0,trial==12?program:request,0,0,
       probe,NULL,walk_choice,&variant,&handle)&&handle);
  gh_se_voice_info info;C(!gh_se_voice_query(engine,handle,&info)&&info.pending&&info.bank==0&&
       info.program==(int)program&&info.sample_slot==slot&&random_calls==((direct||trial==12)?0u:1u));
  if(trial>=16){
   /* The fourth equal-priority request loses the three-channel contest.
    * At 49 requests the final start also falls outside the 48-slot queue. */
   const unsigned count=trial==16?4:49;
   uint32_t handles[49]={handle};int keys[48]={0};
   for(unsigned i=1;i<count;i++)
    C(!gh_se_voice_request_attached(engine,&owner,keys+i-1,&model,-1,0,request,0,0,
        probe,NULL,walk_choice,&variant,handles+i)&&handles[i]);
   rec.extra_channels=2;
   environment.system_flags_5e4=0x0a000000;environment.gain68_known=1;
   environment.gain68_bits=0x3f666666;
   C(!gh_se_voice_update(engine)&&rec.plays==3&&model.sound_borrowers==count);
   unsigned missing=0;
   for(unsigned i=0;i<count;i++){
    C(!gh_se_voice_query(engine,handles[i],&info)&&!info.pending);
    if(info.native_voice)handles[i]=0;
    else{C(!info.pitch_q12);missing++;}
   }
   C(missing==count-3&&random_calls==count);
   C(!gh_se_voice_update(engine));
   for(unsigned i=0;i<count;i++)if(handles[i])
    C(gh_se_voice_query(engine,handles[i],&info)==GH_VOICE_BOUNDS);
   C(rec.plays==3&&rec.live==7&&!rec.gains&&!rec.pitches&&!rec.stops&&
     model.sound_borrowers==3&&random_calls==count);
   C(!gh_se_voice_abort_attached_owner(engine,&owner)&&!model.sound_borrowers&&rec.stops==3&&!rec.live);
   gh_se_voice_destroy(engine);accepted++;
   continue;
  }
  if(trial>=14){
   /* Both PL00 walk variations can start while the R100 door is fading.
    * Reject unknown and invalid +68 before consuming a pitch or a slot. */
   environment.system_flags_5e4=0x0a000000;
   environment.gain64_bits=0;
   environment.gain68_known=1;
   environment.gain68_bits=0x7fc00000;
   C(gh_se_voice_update(engine)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(engine)==0x2ce588&&
     !rec.plays&&random_calls==1);
   environment.gain68_bits=trial==14?0x3f666666u:0x3f000000u;
   const unsigned level=command_level(trial==14?22u:12u);
   C(!gh_se_voice_update(engine)&&!gh_se_voice_query(engine,handle,&info)&&info.native_voice&&
     !info.pending&&info.pitch_q12&&info.sample_slot==slot&&rec.frames==info.frames&&rec.hash);
   same_voice(engine,handle,&info,level);
   environment.gain68_bits=environment.gain64_bits=0x3f800000;
   C(!gh_se_voice_update(engine));
   same_voice(engine,handle,&info,level);
   C(!gh_se_voice_detach_actor_002ce488(engine,&model)&&!model.sound_borrowers);
   environment.system_flags_5e4=0;
   C(!gh_se_voice_update(engine));
   same_voice(engine,handle,&info,level);
   C(!rec.gains&&random_calls==1&&!gh_se_voice_abort_attached_owner(engine,&owner)&&rec.stops==1);
   gh_se_voice_destroy(engine);accepted++;
   continue;
  }
  if(trial==1){
   environment.system_flags_5e4=0x0a000000;environment.gain64_bits=0x3f666666;
   C(gh_se_voice_update(engine)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(engine)==0x2ce588&&!rec.plays);
   environment.system_flags_5e4=0;environment.gain64_bits=0x3f800000;rejected++;
  }
  C(!gh_se_voice_update(engine)&&!gh_se_voice_query(engine,handle,&info)&&!info.pending&&info.native_voice&&
       info.level_q14==command_level(authored)&&rec.plays==1&&rec.frames==info.frames&&rec.hash);
  const uint64_t pcm_hash=rec.hash;
  environment.system_flags_5e4=0x0a000000;environment.gain64_bits=0x3f666666;
  if(trial==2)model.native_identity=NULL;
  if(trial==3)model.bound=0;
  if(trial==4)model.parts_ready=0;
  if(trial==5)memcpy(raw+0x214,&(uint32_t){0x4479c8},4);
  if(trial==6)model.root.original_vtable214=0x4479c8;
  if(trial==7)memcpy(raw+0x2fe,&(uint16_t){0x202},2);
  if(trial==8)work.room=room==0x508?0x102:slope?0x100:0x103;
  if(trial==9)memcpy(raw+0x5a8,&(float){.75f},4);
  if(trial==10)environment.output_mode=2;
  if(trial==13)environment.game_flags_5d8|=0x40;
  if(trial>=2){
   const gh_voice_status rejected_status=gh_se_voice_update(engine);
   const gh_voice_status expected_status=(trial==2||trial==3)?GH_VOICE_ARGUMENT:GH_VOICE_UNSUPPORTED;
   if(rejected_status!=expected_status||rec.gains||rec.plays!=1||rec.pitches||rec.hash!=pcm_hash)
    fprintf(stderr,"R102 walk negative trial%u status%u frontier%X gains%u plays%u pitches%u\n",trial,rejected_status,gh_se_voice_frontier(engine),rec.gains,rec.plays,rec.pitches);
   C(rejected_status==expected_status&&!rec.gains&&rec.plays==1&&!rec.pitches&&rec.hash==pcm_hash);
   C(gh_se_voice_frontier(engine)==((trial==2||trial==3)?0x2cea00u:trial==10?0x37d680u:trial==13?0x2cda80u:0x2ce588u));rejected++;
  }else{
   rec.fail_gain=1;C(gh_se_voice_update(engine)==GH_VOICE_PLATFORM&&gh_se_voice_frontier(engine)==0x374f30&&rec.gains==1);
   gh_se_voice_info unchanged;C(!gh_se_voice_query(engine,handle,&unchanged)&&
       unchanged.native_voice==info.native_voice&&unchanged.pitch_q12==info.pitch_q12&&
       unchanged.level_q14==info.level_q14&&unchanged.left_q14==info.left_q14&&unchanged.right_q14==info.right_q14);
   C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(faded));
   C(!gh_se_voice_detach_actor_002ce488(engine,&model)&&!model.sound_borrowers);
   environment.gain64_bits=0;
   for(unsigned level=faded;level;){
    level=level>6?level-6:0;
    C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(level));
   }
   environment.gain64_bits=0x3f800000;
   for(unsigned level=0;level<authored;){
    level=level+6<authored?level+6:authored;
    C(!gh_se_voice_update(engine));same_voice(engine,handle,&info,command_level(level));
   }
   C(rec.hash==pcm_hash&&rec.plays==1&&!rec.pitches&&random_calls==(direct?0u:1u));accepted++;
  }
  model.native_identity=&model;model.bound=1;
  C(!gh_se_voice_abort_attached_owner(engine,&owner)&&!model.sound_borrowers&&rec.stops==1);
  gh_se_voice_destroy(engine);memcpy(row,saved_row,48);
 }
 printf("PASS R%X started CORE%X->%X real sample%u PCM: %u full fade/retry/detach lifetimes, %u pending/identity/descriptor/origin guards; exact6-step gain, no replay/pitch/extra MT\n",room,request,program,slot,accepted,rejected);
}

static void check_r102_live_walk_variant(gh_audio_registry *registry,gh_disc *disc)
{
 /* R100 west exit at 21510 retained the same CORE1E -> 1F as jmp123. */
 for(unsigned variation=0;variation<2;variation++){
  check_live_walk(registry,disc,0x100,0x1e,variation);
  check_live_walk(registry,disc,0x102,0x1e,variation);
  /* R101 original gate camera consumes an already submitted CORE1E/1F. */
  check_live_walk(registry,disc,0x101,0x1e,variation);
  check_live_walk(registry,disc,0x100,0x46,variation);
  check_live_walk(registry,disc,0x102,0x46,variation);
 }
 /* R102 JMP1 at 9041 and 9043 retains both floor-four variants. */
 check_live_walk(registry,disc,0x102,0x52,0);
 check_live_walk(registry,disc,0x102,0x52,1);
 check_live_walk(registry,disc,0x508,0x52,0);
 check_live_walk(registry,disc,0x508,0x52,1);
 check_live_walk(registry,disc,0x200,0x52,0);
 check_live_walk(registry,disc,0x200,0x52,1);
 check_live_walk(registry,disc,0x200,0x1d,0);
}
