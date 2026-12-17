/* Issued own220 recipient of271D5C: real CORE01 descriptor/AFD/ADX and the
 * existing recorded transport. No gameplay, synthetic PCM or audible claim. */
static void transform_critical_voice_cases(const transform_spawn_voice_fixture *fixture,
 gh_enemy_entry *entry,const gh_actor_attached_sound_bindings *binding,const uint8_t *elf,size_t elf_size)
{
 gh_actor_model *model=&entry->initialize.model.model;uint8_t *actor=model->root.bytes;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 const gh_object_view resource=entry->resource;const gh_model_view script=model->script;
 const gh_enemy_devil_entry *owner=entry->transform_owner;gh_enemy_entry *parent=(gh_enemy_entry *)owner->parent;
 const uint8_t published=parent->published;const gh_game_mt random=*binding->random;
 gh_game_objects *global=entry->b.global_objects;
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(fixture->registry,0,&programs,&sys,&samples,&afd));
 uint8_t *descriptor=(uint8_t *)programs.data+word(programs.data+4)+48,saved_descriptor[48];
 memcpy(saved_descriptor,descriptor,48);
 const uint64_t hash=core_sequence_hash(fixture->registry,fixture->disc,elf,elf_size,26,3,130514);
 gh_game_init_state *init=entry->b.init;
 const uint8_t heat=init->heat[0x10];const uint32_t manager=word(init->enemies+0x514);
 const gh_boot_work original_work=*entry->b.work;
 unsigned accepted=0,rejected=0;
 const int street=entry->request.dependency_kind==0x221;
 for(unsigned lethal=0;lethal<(street?1u:2u);lethal++)for(unsigned trial=0;trial<(street?23u:lethal?43u:20u);trial++){
  memcpy(actor,saved,model->root.size);entry->resource=resource;model->script=script;model->native_identity=model;
  entry->transform_owner=owner;entry->b.global_objects=global;parent->published=published;
  memcpy(descriptor,saved_descriptor,48);
  memcpy(actor+0x2f4,&(uint32_t){0x0101},4);memcpy(actor+0x3ac,&(uint16_t){0x940},2);
  memcpy(actor+0x17b4,&(uint32_t){8},4);memcpy(actor+0x17ac,&(uint32_t){330},4);
  memcpy(actor+0x54a,&(uint16_t){322},2);
  if(street){
   memcpy(actor+0x3ac,&(uint16_t){0x9c0},2);
   memcpy(actor+0x17ac,&(uint32_t){312},4);memcpy(actor+0x17b4,&(uint32_t){24},4);
   memcpy(actor+0x54a,&(uint16_t){288},2);
   if(trial==20)actor[0x17ac]--;
   if(trial==21)actor[0x17b4]--;
   if(trial==22)actor[0x1647]=0;
  }
  if(lethal){
   memcpy(actor+0x2f4,&(uint32_t){0x0202},4);memcpy(actor+0x16d4,&(uint32_t){0x08100400},4);
   memcpy(actor+0x548,&(uint32_t){330},4);memcpy(actor+0x17ac,&(uint32_t){5},4);
   if(trial==1||trial==2)memcpy(actor+0x17b4,&(uint32_t){trial==1?6u:12u},4);
   if(trial==20)actor[0x54a]=1;
   if(trial==21)memcpy(actor+0x16d4,&(uint32_t){0x08000400},4);
   if(trial==22)actor[0x17b4]=5;
   if(trial==23)actor[0x17ac]=0;
   if(trial==24)actor[0x17ac]=9;
   if(trial==25)actor[0x16d5]|=0x80;
   if(trial>=26){
    /* Match the registered Give7/4 Take fixture at the direct 271D5C
     * boundary. 17B4 remains 8 for both 12 and 16 actual Heat damage. */
    entry->b.work->room=0x100;init->heat[0x10]=trial==31?0:trial==32?2:1;
    memcpy(init->enemies+0x514,&(uint32_t){trial==38},4);
    memcpy((uint8_t *)entry->b.work+0x590,&(uint32_t){trial==37?0x800u:0u},4);
    actor[0x622]=trial!=28&&trial!=30;
    actor[0x17ac]=trial==27?12:trial==28?16:trial==29?13:trial==30?17:9;
    actor[0x17b0]=trial==33?14:15;
    memcpy(actor+0x54c,&(uint32_t){trial==34?0x40000000u:0x40400000u},4);
    memcpy(actor+0x17ca,&(uint16_t){trial==35?9:10},2);
    if(trial==36)actor[0x16d5]|=0x80;
    if(trial==39)entry->resource.source.generation++;
    if(trial==40)actor[0x3ac]|=8;
    if(trial==41)memcpy(actor+0x548,&(uint16_t){8},2);
   }
  }
  gh_stage_slots slots={0};gh_game_objects *replacement=NULL;
  if(trial==19){int added=0;
   C(!gh_game_objects_create(&slots,1,&replacement)&&!gh_stage_slots_reset(&slots,NULL)&&
     !gh_game_objects_add_pinned_001fece0(replacement,0x220,resource.bytes,resource.file_extent,&added)&&added&&
     !gh_game_objects_capture_source(replacement,0x220,resource.bytes,resource.file_extent,&entry->resource.source));
   entry->b.global_objects=replacement;
  }
  if(trial==6)entry->resource.source.generation++;
  if(trial==7)memcpy(actor+0x3ac,&(uint16_t){0x40},2);
  if(trial==8)memcpy(actor+0x2f4,&(uint32_t){1},4);
  if(trial==9)actor[0x2f6]=1;
  if(trial==10)actor[0x640]=0xfe;
  if(trial==11)model->script.bytes++;
  if(trial==12)entry->transform_owner=NULL;
  if(trial==13)model->native_identity=NULL;
  if(trial==14)entry->resource.file_extent=0;
  if(trial==15)descriptor[16]^=1;
  if(trial==17)memcpy(actor+0x2fe,&(uint16_t){0x221},2);
  if(trial==18)memcpy(actor+0x564,&(uint32_t){street?0x220:0x221},4);
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding));
  /* Use the same canonical no-SEH frame binding as the enclosing fixture. */
  gh_game_scene_tables geometry={0};C(!gh_actor_attached_sound_bind_scene_tables(&source,&geometry));
  gh_actor_motion claimed={0};gh_motion_sound_request request={.model=model,.actor=&entry->object.view,.bank=0,.program=1};
  if(trial==16||trial==42)request.sequence_owner=&claimed;
  uint32_t handle=0,pc=0;const unsigned before=submissions;
  gh_actor_motion_status result=gh_actor_attached_sound_motion(&source,&request,&handle,&pc);
  if((trial>=6&&trial<=18)||(trial>=20&&trial<=25)||trial>=29){
   if(!result||handle)fprintf(stderr,"TRANSFORM_CORE01 negative%u status%u pc%08X handle%u\n",trial,result,pc,handle);
   C(result&&!handle&&pc&&submissions==before);++rejected;
  }else{
   if(result)fprintf(stderr,"TRANSFORM_CORE01 positive%u status%u pc%08X\n",trial,result,pc);
   C(!result&&handle&&!pc);gh_se_voice_info info;
   C(!gh_se_voice_query(binding->voices,handle,&info)&&info.pending&&info.sample_slot==26&&info.rate==48000&&!info.native_voice);
   if(trial==2)parent->published=0;
   if(trial==3)actor[0x2f6]=1; /* Next Move may run before voice submission. */
   if(trial==26){actor[0x2f6]=1;actor[0x17b0]--;init->heat[0x10]=0;}
   if(trial==4){entry->resource.source.generation++;
    C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&submissions==before);entry->resource=resource;}
   if(trial==5)C(!gh_se_voice_detach_actor_002ce488(binding->voices,model)&&!model->sound_borrowers);
   if(trial==19){int added=0;
    C(!gh_game_objects_add_pinned_001fece0(replacement,0x220,resource.bytes,resource.file_extent,&added)&&added&&
      !gh_game_objects_capture_source(replacement,0x220,resource.bytes,resource.file_extent,&entry->resource.source));
    C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&submissions==before);++rejected;
   }else{
    if(trial==1){recorded_output_fail_once=1;C(gh_se_voice_update(binding->voices)==GH_VOICE_PLATFORM&&submissions==before);}
    C(!gh_se_voice_update(binding->voices)&&submissions==before+1&&
      submitted[before].channels==2&&submitted[before].rate==48000&&submitted[before].frames==130514&&submitted[before].hash==hash);
    C(!gh_se_voice_update(binding->voices)&&submissions==before+1);++accepted;
   }
  }
  if(trial>=26){
   *entry->b.work=original_work;init->heat[0x10]=heat;memcpy(init->enemies+0x514,&manager,4);
  }
  model->native_identity=model;entry->transform_owner=owner;model->script=script;entry->resource=resource;
  entry->b.global_objects=global;parent->published=published;memcpy(descriptor,saved_descriptor,48);
  C(!memcmp(&random,binding->random,sizeof(random))&&!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
  if(replacement)gh_game_objects_destroy(replacement);
 }
 memcpy(actor,saved,model->root.size);free(saved);
 printf("PASS issued own220 flags%08X CORE01/AFD26: %u exact stereo ADX PCM, %u owner/state/tuple/claimedSEQ/source-generation rejects, output retry/detach, fullMT unchanged\n",entry->request.flags,accepted,rejected);
}
