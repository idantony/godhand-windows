/* Actual R102 stamp7, EM02 MD0, original2557F8 direct four-cue opening. */
static void check_registered_em00_parry_voices(gh_disc *disc,const gh_enemy_entry_bindings *eb,
 const gh_room_state *room,gh_audio_registry *registry,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *tables)
{
 const unsigned ledger_start=submissions,stops_start=stops,gain_start=gain_updates,
  pitch_start=pitch_updates,commands_start=command_count;
 const uint16_t target_start=latest_target,submitted_start=latest_submitted;
 gh_se_mix mix;gh_se_voice_engine *voices;gh_game_mt own_random=*binding->random;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&
   !gh_se_voice_bind_pitch_reference(voices,disc));
 gh_actor_attached_sound_bindings own_binding=*binding;
 own_binding.voices=voices;own_binding.random=&own_random;binding=&own_binding;
 gh_enemy_request request={0};unsigned slot;
 for(slot=0;slot<64;slot++){
  int spawn;int16_t saved;uint32_t pc;
  C(!gh_enemy_request_from_room_00294ca0(room,slot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
    &request,&spawn,&saved,&pc));
  if(spawn&&request.entry_number==7)break;
 }
 C(slot<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&!request.appearance);
 gh_enemy_entry entry={0};int original;
 uint8_t *work=(uint8_t *)eb->work;const uint32_t work_flags=word(work+0x5e4);
 memcpy(work+0x5e4,&(uint32_t){work_flags|0x20000000u},4);
 C(gh_enemy_entry_002905d0(&entry,eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.published);
 memcpy(work+0x5e4,&work_flags,4);
 gh_actor_model *model=&entry.initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_is_default_counter(model)&&word(actor+0x424)==0&&
   (word(actor+0x640)&0xffff)==7&&entry.initialize.model.occurrence==0);
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 unsigned passed=0;
 size_t local_bytes,core_bytes;uint8_t *local=read_file(disc,"se/em00.ses",&local_bytes),
  *core=read_file(disc,"se/core.ses",&core_bytes);
 int32_t local_bank;C(!gh_enemy_se_resolve_002cb418(eb->banks,0x200,&local_bank)&&local_bank>=1);
 static const int banks[]={1,0,0,1},programs[]={4,0xf6,0xf7,0x14};
 static const size_t frames[4][2]={{18572,14764},{34870,34870},{53438,53438},{24701,41994}};
 static const uint64_t hashes[4][2]={{UINT64_C(0x21549B8C19C708E5),UINT64_C(0x5CD3CC276A069A75)},
  {UINT64_C(0x0735246600BB4A5B),UINT64_C(0x0735246600BB4A5B)},
  {UINT64_C(0x55555BA0BC21BFB2),UINT64_C(0x55555BA0BC21BFB2)},
  {UINT64_C(0x09BD5606FC91A1DC),UINT64_C(0x65B045CEA8DC585F)}};
 for(unsigned cue_index=0;cue_index<4;cue_index++)for(unsigned seed=0;seed<2;seed++){
  memcpy(actor,saved,model->root.size);memcpy(actor+0x2f4,&(uint32_t){0x0901},4);
  memcpy(actor+0x16d0,&(uint32_t){word(actor+0x16d0)|0x1000u},4);
  memcpy(actor+0x16e8,&(uint32_t){999},4);
  gh_game_mt_seed_0030f2b0(binding->random,seed);gh_game_mt expected=*binding->random;
  unsigned variation=0;if(banks[cue_index]){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));variation=draw%2;}
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,tables));
  gh_motion_sound_request cue={.actor=&entry.object.view,.model=model,
    .bank=(int16_t)banks[cue_index],.program=(int16_t)programs[cue_index]};
  const unsigned before=submissions;uint32_t handle=0,pc=0;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  if(status){
   fprintf(stderr,"EM00 stamp7 cue%u seed%u request%d:%X status%u pc%08X\n",
     cue_index,seed,cue.bank,cue.program,(unsigned)status,pc);
  }else{
   C(handle&&!pc);actor[0x2f6]=1;
   C(!gh_se_voice_update(binding->voices));gh_se_voice_info info;
   C(!gh_se_voice_query(binding->voices,handle,&info)&&info.native_voice&&!info.pending&&
     info.program==programs[cue_index]+(int)variation&&submissions==before+1&&submitted[before].hash);
   C(info.bank==(banks[cue_index]?local_bank:0));
   C(submitted[before].frames==frames[cue_index][seed]&&submitted[before].hash==hashes[cue_index][seed]);
   check_original_ses_row(registry,banks[cue_index]?local:core,banks[cue_index]?local_bytes:core_bytes,
                         info.bank,info.program);
   printf("EM00 stamp7 cue%u seed%u bank%d program%X sample%u rate%u PCM%zu hash%016llX MT%u\n",
     cue_index,seed,info.bank,info.program,info.sample_slot,info.rate,submitted[before].frames,
     (unsigned long long)submitted[before].hash,banks[cue_index]!=0);
   passed++;
  }
  C(!memcmp(&expected,binding->random,sizeof(expected)));
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
 }
 const gh_object_view resource=entry.resource;const gh_model_view script=model->script;
 gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,120,&sample,&tail));
 const uint32_t sample_offset=word(sample.data);
 for(unsigned trial=0;trial<21;trial++){
  memcpy(actor,saved,model->root.size);memcpy(actor+0x2f4,&(uint32_t){0x0901},4);
  memcpy(actor+0x16d0,&(uint32_t){word(actor+0x16d0)|0x1000u},4);
  entry.resource=resource;model->script=script;model->native_identity=model;
  gh_actor_model copied=*model;copied.native_identity=&copied;
  if(trial==1)actor[0x2f6]=1;if(trial==2)actor[0x2f7]=1;
  if(trial==3)memcpy(actor+0x2f4,&(uint32_t){0x0801},4);
  if(trial==4)entry.resource.kind^=1;if(trial==5)entry.resource.source.generation++;
  if(trial==6)entry.resource.file_extent_known=0;if(trial==7)model->script.bytes++;
  if(trial==8)model->native_identity=NULL;
  if(trial==9)memcpy(actor+0x16d0,&(uint32_t){word(actor+0x16d0)&~0x1000u},4);
  if(trial==10)entry.resource.source.owner_identity++;
  if(trial==11)memcpy(actor+0x424,&(uint32_t){1},4); /* F6 does not use the local voice offset. */
  if(trial==16)memcpy(actor+0x564,&(uint32_t){0x203},4);
  if(trial==17)entry.resource.file_extent--;
  if(trial==20)entry.resource.source.bytes++;
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&
    !gh_actor_attached_sound_bind_scene_tables(&source,tables));
  gh_motion_sound_request cue={.actor=&entry.object.view,.model=trial==18?&copied:model,.bank=0,.program=0xf6};
  if(trial==12)memcpy((uint8_t *)sample.data,&(uint32_t){sample_offset+16},4);
  const gh_game_mt before_mt=*binding->random;const unsigned before=submissions;
  uint32_t handle=0,pc=0;gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  if(trial==12){
   C(status&&!handle&&pc==0x35fc&&model->sound_borrowers==1&&submissions==before);
   memcpy((uint8_t *)sample.data,&sample_offset,4);actor[0x2f6]=1;
   status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  }
  const int valid=trial==0||trial==11||trial==12||trial==13||trial==14||trial==15||trial==19;
  if(!valid){
   if(!status||handle||submissions!=before)fprintf(stderr,"EM00 F6 negative%u status%u pc%X handle%u submitted%u->%u\n",trial,(unsigned)status,pc,handle,before,submissions);
   C(status&&!handle&&submissions==before);
  }
  else{
   C(!status&&handle&&!pc);
   if(trial==13){entry.resource.source.generation++;C(gh_se_voice_update(voices)&&submissions==before);entry.resource=resource;}
   if(trial==14)memcpy(actor+0x2f4,&(uint32_t){0x00011500},4);
   if(trial==15)C(!gh_se_voice_detach_actor_002ce488(voices,model)&&!model->sound_borrowers);
   if(trial==19){actor[0x2f6]=1;gh_motion_sound_request fresh=cue;uint32_t other=0;
    C(gh_actor_attached_sound_motion(&source,&fresh,&other,&pc)&&!other);}
   C(!gh_se_voice_update(voices));gh_se_voice_info info;
   C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&submissions==before+1&&
     submitted[before].frames==34870&&submitted[before].hash==UINT64_C(0x0735246600BB4A5B));
   if(trial==0){ /* Real consumer reports end-of-buffer; actor borrow must retire. */
    submitted[before].live=2;C(!gh_se_voice_update(voices)&&!gh_se_voice_active_nodes(voices)&&!model->sound_borrowers);
   }
  }
  C(!memcmp(&before_mt,binding->random,sizeof(before_mt)));
  entry.resource=resource;model->script=script;model->native_identity=model;
  C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
 }
 /* Both four-key and actual serial same-address calls complete before phase0
  * increments. Overwrite a shared request only AFTER its prior call succeeds. */
 for(unsigned shared_key=0;shared_key<2;shared_key++){
 memcpy(actor,saved,model->root.size);memcpy(actor+0x2f4,&(uint32_t){0x0901},4);
 memcpy(actor+0x16d0,&(uint32_t){word(actor+0x16d0)|0x1000u},4);
 gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&
   !gh_actor_attached_sound_bind_scene_tables(&source,tables));
 gh_game_mt_seed_0030f2b0(binding->random,42);gh_game_mt expected=*binding->random;
 unsigned selected[4]={0};uint32_t handles[4]={0};gh_motion_sound_request cues[4]={0};
 const unsigned before=submissions;
 for(unsigned i=0;i<4;i++){
  gh_motion_sound_request *cue=&cues[shared_key?0:i];
  if(banks[i]){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));selected[i]=draw%2;}
  *cue=(gh_motion_sound_request){.actor=&entry.object.view,.model=model,
    .bank=(int16_t)banks[i],.program=(int16_t)programs[i]};
  uint32_t pc=0;C(!gh_actor_attached_sound_motion(&source,cue,handles+i,&pc)&&handles[i]&&!pc);
  gh_se_voice_info queued;C(!gh_se_voice_query(voices,handles[i],&queued)&&queued.pending&&
    queued.program==programs[i]+(int)selected[i]&&model->sound_borrowers==i+1&&submissions==before);
  for(unsigned prior=0;prior<i;prior++)C(handles[prior]!=handles[i]);
  C(!memcmp(&expected,binding->random,sizeof(expected)));
 }
 C(model->sound_borrowers==4&&!memcmp(&expected,binding->random,sizeof(expected)));
 actor[0x2f6]=1;C(!gh_se_voice_update(voices)&&submissions==before+4);
 for(unsigned i=0;i<4;i++){gh_se_voice_info info;C(!gh_se_voice_query(voices,handles[i],&info)&&
   info.native_voice&&!info.pending&&info.program==programs[i]+(int)selected[i]);}
 C(!memcmp(&expected,binding->random,sizeof(expected)));
 C(!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
 printf("PASS EM00 four-cue %s keys: distinct handles,4 pending/4 submitted, exactly2 MT\n",shared_key?"serial same-address":"four-address");
 }
 memcpy(actor,saved,model->root.size);free(saved);
 free(core);free(local);
 C(!gh_enemy_entry_abort_prefix(&entry));
 gh_se_voice_destroy(voices);
 for(unsigned i=ledger_start;i<submissions;i++)C(!submitted[i].live);
 /* This fixture owns a separate voice engine and closes its transport ledger. */
 submissions=ledger_start;stops=stops_start;gain_updates=gain_start;pitch_updates=pitch_start;
 command_count=commands_start;latest_target=target_start;latest_submitted=submitted_start;
 C(passed==8);
 puts("PASS real R102 stamp7 EM00 0901 four original cues, both local variants/oneMT, exact PCM; F6 typed negatives, phase/sample/source retry, retained/detached tail and EOS");
}
