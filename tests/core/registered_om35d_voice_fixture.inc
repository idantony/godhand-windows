/* Host registry fixture uses original OMS record/OM resource/CORE SES;
 * real factory initialization and original controls are exercised by CPU replay. */
static void check_om35d_direction(gh_disc *disc,gh_audio_registry *registry,
 gh_sound_control *control,gh_sound_scene *scene,gh_boot_work *work,const gh_bundle *room,int down){
 gh_heap *heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};
 C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
 gh_bundle_entry oms;C(!gh_bundle_find(room,"OMS",0,&oms));gh_om_scene_placements placements={0};int original;
 C(gh_om_scene_bind_001c3cb8(&placements,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_om_object object={0};C(!gh_om_scene_record_at(&placements,66,&object.source)&&object.source.type==0x35d);
 size_t bytes;uint8_t *resource=read_file(disc,"om/om5d.dat",&bytes);uint8_t raw[0xb00]={0};
 C(!gh_om35d_construct_001ae798(raw,sizeof(raw),&object.view));
 memcpy(raw+0x2fe,&(uint16_t){0x35d},2);memcpy(raw+0x2f4,&(uint32_t){down?0x00010200:0x00020000},4);raw[0xaf0]=1;
 memcpy(object.view.alias_f0,object.source.bytes,12);store(raw+0x5a8,1);
 object.resource=(gh_object_view){.kind=0x35d,.bytes=resource,.size=bytes,.file_extent=bytes,.file_extent_known=1};
 gh_om35d_state state={0};object.initialization=(gh_om_init_state *)&state;
 gh_actor_model *model=&state.common.model;
 *model=(gh_actor_model){.root=object.view,.work=work,.pools=&pools,.native_identity=model,.bound=1,.parts_ready=1,.ready=1};
 gh_om_factory factory={.bindings={.pools=&pools,.work=work},.objects=&object,.capacity=1,.count=1,.bound=1};
 C(!gh_room_object_register(&pools,&object,&factory,GH_ROOM_OBJECT_OM,9,&object.handle));object.registered=1;object.stage=7;
 const gh_om_factory *borrow=NULL;C(gh_om_registered_model_owner(model,&borrow)==&object&&borrow==&factory);
 gh_se_mix mix;gh_se_voice_engine *voices;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 C(!gh_se_voice_create(registry,(gh_audio_output *)&transport,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);const gh_game_mt before=random;
 gh_actor_attached_sound sound={.b={.voices=voices,.control=control,.scene=scene,.work=work,.random=&random},.bound=1};
 gh_motion_sound_request request={.model=model,.actor=&object.view,.bank=0,.program=down?0x107:0x106};uint32_t voice=0,pc=0;
 request.program^=1;
 C(registry_motion(&sound,&request,&voice,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!voice);
 C(!gh_se_voice_abort_attached_owner(voices,&sound));request.program^=1;
 const uint32_t old_handle=object.handle;object.registered=0;
 C(registry_motion(&sound,&request,&voice,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!voice);
 C(!gh_se_voice_abort_attached_owner(voices,&sound));object.registered=1;
 gh_sound_span descriptor,tail;C(!gh_audio_sample_at(registry,0,0,&descriptor,&tail)&&descriptor.size==16);
 const uint32_t rate=word(descriptor.data+4);memcpy((uint8_t *)descriptor.data+4,&(uint32_t){18001},4);
 C(registry_motion(&sound,&request,&voice,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!voice&&gh_se_voice_attached_reservations(voices)==1);
 memcpy((uint8_t *)descriptor.data+4,&rate,4);
 C(!registry_motion(&sound,&request,&voice,&pc)&&voice&&!pc&&model->sound_borrowers==1);
 C(!memcmp(&before,&random,sizeof(before)));
 const unsigned emitted=submissions;C(!gh_se_voice_update(voices));gh_se_voice_info info;
 C(!gh_se_voice_query(voices,voice,&info)&&!info.pending&&info.native_voice&&info.position_mode==2&&
   info.bank==0&&info.program==request.program&&info.sample_slot==0&&info.channel==48&&submissions==emitted+1);
 C(info.source_position[0]==((float *)object.view.alias_f0)[0]&&info.source_position[2]==((float *)object.view.alias_f0)[2]);
 C(!gh_se_voice_update(voices)&&submissions==emitted+1);
 C(!gh_room_object_unregister(&pools,old_handle,&factory));object.registered=0;
 C(gh_se_voice_update(voices)!=GH_VOICE_OK); /* no stale-position continuation */
 C(!gh_room_object_register(&pools,&object,&factory,GH_ROOM_OBJECT_OM,9,&object.handle));object.registered=1;
 C(object.handle!=old_handle&&gh_se_voice_update(voices)!=GH_VOICE_OK); /* same address, different registration */
 C(!gh_room_object_unregister(&pools,object.handle,&factory));object.registered=0;
 gh_se_voice_destroy(voices);C(!model->sound_borrowers);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(resource);
}
static void check_registered_om35d_voice(gh_disc *disc,gh_audio_registry *registry,
 gh_sound_control *control,gh_sound_scene *scene,gh_boot_work *work,const gh_bundle *room){
 for(int down=0;down<=1;down++)check_om35d_direction(disc,registry,control,scene,work,room,down);
 puts("PASS registered OM35D CORE106/107 direction, original PCM0 queued once at actual owner coordinates; sample-descriptor retry/no duplicate and unregistered source rejection; recording transport has no audible device");
}
