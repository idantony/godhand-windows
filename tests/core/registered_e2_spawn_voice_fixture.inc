/* Real E2 CreateObj/Init and original CORE FA data; only output is recorded. */
static void check_registered_e2_spawn_voice(gh_disc *disc,gh_audio_registry *registry,
 gh_sound_control *control,gh_sound_scene *scene,const gh_bundle *room)
{
 gh_heap *heap;C(!gh_heap_create(4*1024*1024,&heap));
 gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_boot_work work={.room=0x102};uint8_t serial=0,state=0,save_bytes[GH_CORE_SAVE_BYTES]={0};
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save));
 gh_game_prepare prepare={0};gh_room_state selected={0};
 C(!gh_game_prepare_002a5d40(&prepare,save,0x102,&state)&&!gh_room_state_select_002bebc8(&prepare,0x102,0,&selected));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_stage_slots_reset(&global_slots,NULL));
 C(!gh_game_objects_create(&room_slots,1,&local)&&!gh_stage_slots_reset(&room_slots,NULL));
 size_t bytes;uint8_t *resource=read_file(disc,"om/ome2.dat",&bytes);C(bytes==5472);int added;
 C(!gh_game_objects_add_pinned_001fece0(local,0x3e2,resource,bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(local,0x3e2,resource,bytes));
 uint32_t fog=0;gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);
 gh_om_initializer_bindings initializer={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.save=save};
 gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&selected,
  .objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&initializer};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&bindings,1));
 gh_om_runtime_create create={0};gh_om_object *item=NULL;int original=0;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x3e2,UINT16_MAX,&item)&&item);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,item,&original)&&original);
 const float position[4]={2,1,-3,1};
 C(!gh_om_r101_item_position_001c2630(item->initialization,(const uint8_t *)position)&&
   !gh_actor_model_update_hierarchy_00149eb8(&item->initialization->model,GH_STATIC_BINARY32_REFERENCE));
 const gh_om_object *owned=NULL;C(gh_om_factory_runtime_item_owner(&factory,&item->view,0x3e2,&owned)&&owned==item);
 gh_se_mix mix;gh_se_voice_engine *voices;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt before=random;
 gh_actor_attached_sound sound={0};
 gh_actor_attached_sound_bindings sound_bindings={voices,control,scene,&work,&random};
 C(!gh_actor_attached_sound_bind(&sound,&sound_bindings));
 gh_motion_sound_request request={.model=&item->initialization->model,.actor=&item->view,.bank=0,.program=0xfa};
 uint32_t handle=0,pc=0;const unsigned submitted_before=submissions;
 gh_actor_motion_status result=gh_actor_attached_sound_motion(&sound,&request,&handle,&pc);
 printf("E2 real factory CORE0:FA status=%d pc=%08X handle=%u\n",result,pc,handle);fflush(stdout);
 C(!result&&handle&&!pc&&!memcmp(&before,&random,sizeof(before)));
 C(!gh_se_voice_update(voices)&&submissions==submitted_before+1);
 gh_se_voice_info info;C(!gh_se_voice_query(voices,handle,&info)&&info.native_voice&&!info.pending&&
   info.program==0xfa&&info.bank==0&&info.sample_slot==122&&info.rate==16000&&
   info.source_position[0]==2.0f&&info.source_position[1]==2.3f&&info.source_position[2]==-3.0f);
 printf("E2 COREFA PCM frames=%zu hash=%016llX output_rate=%u source_rate=%u\n",
  submitted[submitted_before].frames,(unsigned long long)submitted[submitted_before].hash,
  submitted[submitted_before].rate,info.rate);
 C(!gh_actor_attached_sound_abort(&sound));
 /* Claims fail before playback, without variant MT or a successful handle. */
 gh_sound_span programs,sys,samples,afd;
 C(!gh_audio_bank_views(registry,0,&programs,&sys,&samples,&afd));
 uint8_t *row=(uint8_t *)programs.data+word(programs.data+4)+0xfa*48;
 uint8_t original_row[48];memcpy(original_row,row,48);
 for(unsigned bad=0;bad<9;++bad){
  C(!gh_actor_attached_sound_bind(&sound,&sound_bindings));
  const gh_object_source_witness saved_source=item->resource.source;
  const gh_om_factory *saved_factory=item->item_factory;
  const uint32_t saved_creator=item->item_creator,saved_handle=item->handle;
  if(bad==0)item->resource.source.generation++;
  gh_om_factory other=factory;
  if(bad==1)item->item_factory=&other;
  if(bad==2)item->item_creator=0x3165b0;
  if(bad==3)item->handle++;
  if(bad==4)row[12]^=1;
  if(bad==5)memcpy(row+40,&(uint32_t){0},4); /* Different SPU/AFD branch. */
  if(bad==6)request.program=0xfc; /* E2 birth is not the DF collection event. */
  if(bad==7)request.part=item->initialization->model.parts;
  gh_actor_motion fake_sequence={0};if(bad==8)request.sequence_owner=&fake_sequence;
  handle=pc=0;const unsigned prior=submissions;const gh_game_mt expected=random;
  result=gh_actor_attached_sound_motion(&sound,&request,&handle,&pc);
  C(result&&!handle&&pc&&submissions==prior&&!memcmp(&random,&expected,sizeof(random)));
  memcpy(row,original_row,48);request.program=0xfa;request.part=NULL;request.sequence_owner=NULL;
  item->resource.source=saved_source;item->item_factory=saved_factory;
  item->item_creator=saved_creator;item->handle=saved_handle;
  C(!gh_actor_attached_sound_abort(&sound)&&!item->initialization->model.sound_borrowers);
 }
 /* Genuine sample failure preserves the original reservation; retry reads the
  * restored descriptor without rebuilding the voice or consuming MT. */
 C(!gh_actor_attached_sound_bind(&sound,&sound_bindings));
 gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,122,&sample,&tail)&&sample.size==16);
 const uint32_t offset=word(sample.data);memcpy((uint8_t *)sample.data,&(uint32_t){offset+16},4);
 handle=pc=0;const gh_game_mt retry_mt=random;const unsigned retry_before=submissions;
 result=gh_actor_attached_sound_motion(&sound,&request,&handle,&pc);
 printf("E2 retry failure status%d pc%08X handle%u reservations%zu borrowers%u\n",result,pc,handle,
  (size_t)gh_se_voice_attached_reservations(voices),(unsigned)item->initialization->model.sound_borrowers);fflush(stdout);
 C(result==GH_ACTOR_MOTION_UNSUPPORTED&&!handle&&pc==0x35fc&&
   gh_se_voice_attached_reservations(voices)==1&&item->initialization->model.sound_borrowers==1);

 /* Two real valid registrations at the SAME resource bytes cannot replace a
  * pending birth's captured source, even when its current class proof passes. */
 gh_stage_slots replacement_slots={0};gh_game_objects *replacement;
 C(!gh_game_objects_create(&replacement_slots,1,&replacement)&&!gh_stage_slots_reset(&replacement_slots,NULL));
 C(!gh_game_objects_add_pinned_001fece0(replacement,0x3e2,resource,bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(replacement,0x3e2,resource,bytes));
 gh_object_view next_resource;C(!gh_game_objects_acquire_001fea48(replacement,0x3e2,&next_resource));
 const gh_object_view old_resource=item->resource;
 item->resource=next_resource;item->resource_manager=replacement;factory.bindings.room_objects=replacement;
 C(gh_om_runtime_item_resource(item)&&next_resource.source.owner_identity!=old_resource.source.owner_identity);
 uint32_t duplicate=0;
 C(gh_actor_attached_sound_motion(&sound,&request,&duplicate,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!duplicate&&
   !memcmp(&random,&retry_mt,sizeof(random)));
 item->resource=old_resource;item->resource_manager=local;factory.bindings.room_objects=local;
 memcpy((uint8_t *)sample.data,&offset,4);
 C(!gh_actor_attached_sound_motion(&sound,&request,&handle,&pc)&&handle&&!pc&&
   !memcmp(&random,&retry_mt,sizeof(random))&&submissions==retry_before);
 item->resource=next_resource;item->resource_manager=replacement;factory.bindings.room_objects=replacement;
 C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&submissions==retry_before);
 item->resource=old_resource;item->resource_manager=local;factory.bindings.room_objects=local;
 C(!gh_se_voice_update(voices)&&submissions==retry_before+1);
 C(!gh_se_voice_query(voices,handle,&info)&&!info.pending&&info.native_voice);
 C(!gh_actor_attached_sound_motion(&sound,&request,&duplicate,&pc)&&!duplicate&&!pc&&submissions==retry_before+1);
 C(!gh_actor_attached_sound_abort(&sound)&&!item->initialization->model.sound_borrowers);
 gh_game_objects_destroy(replacement);
 gh_se_voice_destroy(voices);

 C(!item->initialization->model.sound_borrowers&&!gh_om_factory_release(&factory));
 gh_game_objects_destroy(global);gh_game_objects_destroy(local);free(resource);free(init);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
 puts("PASS genuine E2 CORE0:FA decoded PCM, 9 owner/source/descriptor/event/claimed-SEQ negatives, retained sample retry, same-byte valid replacement-source rejection; recording output is not audible playback");
}
