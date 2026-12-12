/* east-sidestep114/16029: actual EMS stamp8 MD1, HP3->0, power6,
 * SEQ09C0, state0002;208F88 forwards the body's CORE01 hit sound. */
static void check_registered_md1_lethal_core01(gh_disc *disc,const gh_enemy_entry_bindings *eb,
 const gh_room_state *room,gh_audio_registry *registry,const gh_actor_attached_sound_bindings *binding,
 gh_game_scene_tables *tables)
{
 gh_enemy_request request={0};unsigned slot;
 for(slot=0;slot<64;slot++){int spawn;int16_t saved;uint32_t pc;
  C(!gh_enemy_request_from_room_00294ca0(room,slot,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&saved,&pc));
  if(spawn&&request.entry_number==8)break;
 }
 C(slot<64&&request.object_kind==0x202&&request.dependency_kind==0x203&&!request.appearance);
 gh_enemy_entry entry={0};int original;uint8_t *work=(uint8_t*)eb->work;
 const uint32_t work_flags=word(work+0x5e4);const uint16_t original_room=eb->work->room;
 memcpy(work+0x5e4,&(uint32_t){work_flags|0x20000000u},4);
 C(gh_enemy_entry_002905d0(&entry,eb,&request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&entry.published);
 memcpy(work+0x5e4,&work_flags,4);
 gh_actor_model *model=&entry.initialize.model.model;uint8_t *actor=model->root.bytes;
 C(gh_enemy_entry_model_has_registered_resource(model)&&entry.initialize.model.occurrence==1);
 const gh_object_view resource=entry.resource;const gh_model_view script=model->script;
 uint8_t *saved=malloc(model->root.size);C(saved);memcpy(saved,actor,model->root.size);
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(elf_size);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 const uint64_t pcm_hash=core_sequence_hash(registry,disc,elf,elf_size,26,3,130514);free(elf);
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint8_t *descriptor=(uint8_t*)programs.data+word(programs.data+4)+48,original_descriptor[48];memcpy(original_descriptor,descriptor,48);
 gh_sound_span row;uint64_t offset,bytes;C(!gh_audio_external_sample(registry,0,26,&row,&offset,&bytes));
 const uint8_t member=row.data[2];const gh_game_mt random=*binding->random;
 unsigned accepted=0,rejected=0;
 for(unsigned trial=0;trial<23;trial++){
  memcpy(actor,saved,model->root.size);entry.resource=resource;model->script=script;model->native_identity=model;entry.published=1;eb->work->room=original_room;
  memcpy(descriptor,original_descriptor,48);memcpy(actor+0x2f4,&(uint32_t){2},4);
  memcpy(actor+0x3ac,&(uint16_t){0x09c0},2);memcpy(actor+0x548,&(uint32_t){74},4);
  memcpy(actor+0x17ac,&(uint32_t){3},4);memcpy(actor+0x17b4,&(uint32_t){6},4);
  memcpy(actor+0x17c4,&(uint32_t){UINT32_MAX},4);
  if(trial==6)eb->work->room=0x101; /* The original recipient path has no room-number gate. */
  if(trial==7)entry.resource.source.generation++;
  if(trial==8)model->native_identity=NULL;
  if(trial==9)entry.published=0;
  if(trial==10)actor[0x2f6]=1;
  if(trial==11)actor[0x2f7]=1;
  if(trial==12)memcpy(actor+0x54a,&(uint16_t){1},2);
  if(trial==13)memcpy(actor+0x3ac,&(uint16_t){0x08c0},2);
  if(trial==14)memcpy(actor+0x17b4,&(uint32_t){5},4);
  if(trial==15)memcpy(actor+0x17ac,&(uint32_t){0},4);
  if(trial==16)memcpy(actor+0x17ac,&(uint32_t){7},4);
  if(trial==17)model->script.bytes++;
  if(trial==18)entry.resource.file_extent--;
  if(trial==19)descriptor[16]^=1;
  if(trial==20)memcpy(actor+0x17c4,&(uint32_t){0},4);
  if(trial==21)actor[0x1650]=1;
  gh_actor_attached_sound source={0};C(!gh_actor_attached_sound_bind(&source,binding)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
  gh_actor_motion claim={0};gh_motion_sound_request cue={.model=model,.actor=&entry.object.view,.bank=0,.program=1};
  if(trial==22)cue.sequence_owner=&claim;
  const unsigned before=submissions;uint32_t handle=0,pc=0;
  gh_actor_motion_status status=gh_actor_attached_sound_motion(&source,&cue,&handle,&pc);
  if(trial>=7){C(status&&!handle&&pc&&submissions==before);rejected++;}
  else{
   if(status)fprintf(stderr,"MD1 lethal CORE01 trial%u status%d pc%X\n",trial,status,pc);
   C(!status&&handle&&!pc);gh_se_voice_info info;
   C(!gh_se_voice_query(binding->voices,handle,&info)&&info.pending&&info.sample_slot==26&&!info.native_voice);
   if(trial==1)memcpy(actor+0x2f4,&(uint32_t){0x00010202},4);
   if(trial==2){recorded_output_fail_once=1;C(gh_se_voice_update(binding->voices)==GH_VOICE_PLATFORM&&submissions==before);}
   if(trial==3){((uint8_t*)row.data)[2]^=1;C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&submissions==before);((uint8_t*)row.data)[2]=member;}
   if(trial==4){entry.resource.source.generation++;C(gh_se_voice_update(binding->voices)==GH_VOICE_UNSUPPORTED&&submissions==before);entry.resource=resource;}
   if(trial==5)C(!gh_se_voice_detach_actor_002ce488(binding->voices,model)&&!model->sound_borrowers);
   C(!gh_se_voice_update(binding->voices)&&submissions==before+1&&submitted[before].channels==2&&submitted[before].rate==48000&&submitted[before].frames==130514&&submitted[before].hash==pcm_hash);
   C(!gh_se_voice_update(binding->voices)&&submissions==before+1);accepted++;
  }
  entry.resource=resource;model->script=script;model->native_identity=model;entry.published=1;
  memcpy(descriptor,original_descriptor,48);eb->work->room=original_room;
  C(!memcmp(&random,binding->random,sizeof(random))&&!gh_actor_attached_sound_abort(&source)&&!model->sound_borrowers);
 }
 memcpy(actor,saved,model->root.size);free(saved);C(!gh_enemy_entry_abort_prefix(&entry));
 printf("PASS actual MD1 lethal CORE01: %u exact AFD26 stereo PCM, %u resource/HP/power/state/SEQ guards, pending generation/AFD/transport retry, retained/detached and cross-room, zeroMT\n",accepted,rejected);
}
