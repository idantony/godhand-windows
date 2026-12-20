/* Actual runtime 3165B0 -> 1B87A8/1B8868, CORE00:13 and State5 stop. */
static void test_r200_catapult_retirement(context *shared,gh_player_factory_bindings fb,
 const gh_room_death_bindings *services,const gh_om_factory_bindings *source,int model_root)
{
 size_t rn,cn,on;
 uint8_t *room=load(fb.disc,"st2/r200.dat",&rn),*core=load(fb.disc,"etc/core.dat",&cn),
   *om=load(fb.disc,"om/ombd.dat",&on);
 gh_bundle bundle;
 gh_room_pools pools={0};
 C(!gh_bundle_open(room,rn,&bundle)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,shared->heap));
 gh_boot_work work={.room=0x200};
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x3bd,om,on,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x3bd,om,on));
 gh_object_view original_resource;C(!gh_game_objects_find(objects,0x3bd,&original_resource));
 uint8_t serial=0;
 gh_om_initializer_bindings init=*source->initializer;init.work=&work;
 gh_om_factory_bindings ob=*source;ob.pools=&pools;ob.work=&work;ob.room_objects=objects;
 ob.factory_serial=&serial;ob.initializer=&init;
 gh_om_factory factory={0};gh_om_runtime_create create={0};gh_om_object *object=NULL;
 C(!gh_om_factory_bind(&factory,&ob,1)&&
   !gh_om_factory_create_0030fa98(&factory,&create,0x3bd,0xffff,&object)&&create.complete&&object&&
   !gh_om_factory_initialize_runtime_3bd(&factory,object));
 gh_actor_model *model=&object->initialization->model;
 const uint32_t handle=object->handle;
 /* The live frame emits from the model root. The factory also owns a
  * distinct view of the same registered allocation. */
 C(model->root.bytes==object->view.bytes);
 gh_title_player_view *actor=model_root?&model->root:&object->view;
 C(model->ready&&object->initialization->hitarea_created&&object->initialization->catapult_attack_created);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);
 gh_effect_create_bindings eb={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060},.model=model,.work=&work,.random=&random};
 gh_effect_create_request request={.index=0x13,.mode=0,.selector=-1,.actor=actor};
 gh_effect_create_call effect={0};
 C(!gh_effect_create_begin(&effect,&request)&&!gh_game_effect_create_00306528(&effect,&eb)&&
   effect.complete&&effect.count==3&&effect.original_return);
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0;
 C(!gh_effects_frame_globals_from_elf(&globals,shared->elf,shared->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,shared->elf,shared->elf_size,&pc));
 gh_esp_create_bindings children={.storage=eb.storage,.random=&random,.work=&work,
   .policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
 for(unsigned i=0;i<3;i++){
  gh_effect_emitter_view emitter;gh_effect_esp_view particle;gh_esp_create_call child={0};
  C(!gh_effect_create_emitter_at(effects,i,&emitter)&&emitter.initialized&&emitter.part==model->parts&&
    !gh_esp_create_begin_00300e30(&child,i,emitter.serial)&&
    !gh_game_esp_create_00300e30(&child,&children)&&child.complete&&child.allocated&&child.slot==i&&
    !gh_effect_create_esp_at(effects,i,&particle)&&particle.type==1&&particle.actor==actor&&
    particle.emitter_serial==emitter.serial);
 }
 const gh_game_mt before=random;
 gh_scene_meshes meshes={.pools=&pools};gh_room_death_bindings b=*services;
 b.scroll_meshes=&meshes;b.player=(gh_player_death_bindings){0};b.child=NULL;b.child_tail=NULL;
 b.door.factory=&factory;b.effects=effects;b.enemy.effects=effects;
 gh_room_death_dispatch death={0};int borrowed=0;
 C(!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
 for(unsigned i=0;i<2;i++)C(!gh_room_death_dispatch_0030f8b0(&death,&b));
 C((w(actor->bytes+0x250)&0xe0000000u)==0xe0000000u&&
   gh_room_death_dispatch_0030f8b0(&death,&b)==GH_POOL_UNSUPPORTED&&death.frontier==0x305b90);
 gh_game_loop loop={.work=&work,.game_state={5,1}};
 gh_game_scene_exit exit_call={.phase=1,.operation=4};
 gh_game_scene_exit_bindings exit_bind={.loop=&loop,.save=fb.save,.effects=effects,
   .scene_buffer_a=esp,.scene_buffer_a_size=0x100180,.scene_buffer_b=emit,.scene_buffer_b_size=0x26060};
 C(gh_game_scene_exit_002a67d0(&exit_call,&exit_bind)==GH_SCENE_EXIT_ARGUMENT&&
   exit_call.operation==5&&exit_call.frontier==0x2c3858&&w(esp+0x100080)==0xe0000000u);
 gh_effect_emitter_view last;C(!gh_effect_create_emitter_at(effects,2,&last));
 const uint32_t part=last.part->handle;
 for(unsigned bad=0;bad<7;bad++){
  if(bad==0)emit[2*0x260+0x117]^=0x40;
  if(bad==1)esp[0x100083]^=0x20;
  if(bad==2)object->runtime_kind=0x3be;
  if(bad==3)object->acquired=0;
  if(bad==4)factory.bindings.work=NULL;
  if(bad==5)model->native_identity=NULL;
  if(bad==6)emit[2*0x260+0x18e]^=1;
  C(gh_room_death_dispatch_0030f8b0(&death,&b)==GH_POOL_UNSUPPORTED&&
    death.frontier==0x305b90&&death.blocked_handle==handle&&!death.retiring_handle&&
    object->registered&&model->ready&&object->initialization->hitarea_created&&
    object->initialization->catapult_attack_created&&
    !gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
  gh_effect_emitter_view source_view;gh_effect_esp_view particle;
  C(!gh_effect_create_emitter_at(effects,0,&source_view)&&source_view.model==model&&
    !gh_effect_create_esp_at(effects,0,&particle)&&particle.actor==actor);
  if(bad==0)emit[2*0x260+0x117]^=0x40;
  if(bad==1)esp[0x100083]^=0x20;
  object->runtime_kind=0x3bd;object->acquired=1;factory.bindings.work=&work;model->native_identity=model;
  if(bad==6)emit[2*0x260+0x18e]^=1;
 }
 C(part&& !memcmp(&before,&random,sizeof(before)));
 C(!gh_room_death_dispatch_0030f8b0(&death,&b)&&!death.frontier&&!object->registered&&
   !object->handle&&!object->allocation.pointer&&!pools.vectors[0].count&&!pools.vectors[3].count);
 gh_effect_emitter_view source_view;gh_effect_esp_view particle;gh_object_view resource;
 C(gh_effect_create_emitter_at(effects,2,&source_view)==GH_EFFECT_UNSUPPORTED&&
   gh_effect_create_esp_at(effects,2,&particle)==GH_EFFECT_UNSUPPORTED&&
   !gh_game_objects_find(objects,0x3bd,&resource)&&resource.use_count==original_resource.use_count&&
   !gh_room_death_dispatch_0030f8b0(&death,&b)&&!memcmp(&before,&random,sizeof(before)));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_om_factory_release_retired(&factory)&&!gh_game_room_pools_release(&pools));
 gh_game_objects_destroy(objects);free(effects);free(emit);free(esp);free(core);free(om);free(room);
 puts("PASS R200 actual runtime3BD CORE13 three live emitters/type1 particles: real305B90 stop, seven atomic refusals, 1B87F0 release and duplicate30F8B0, MT0");
}
