/* Exercise CORE 0:25 during R101 Retry and R003 Door exit. Shared pinned
 * player data, allocator and sound engine stay live throughout the check. */
static void test_player_heat_retirement(context *shared,gh_player_factory_bindings fb,
 const gh_room_death_bindings *services,uint16_t room_id)
{
 size_t room_size,core_size;
 uint8_t *room=load(fb.disc,room_id==0x607?"st6/r607.dat":room_id==3?"st0/r003.dat":"st1/r101.dat",&room_size),*core=load(fb.disc,"etc/core.dat",&core_size);
 gh_bundle bundle;
 gh_room_pools pools={0};
 C(!gh_bundle_open(room,room_size,&bundle)&&
   !gh_game_room_pools_initialize_002a5d80(&pools,&bundle,shared->heap));
 gh_boot_work work={.room=room_id};
 gh_game_player_factory factory={0};
 gh_game_title_player player={0};
 uint8_t serial=0;
 fb.player=&player;fb.work=&work;fb.pools=&pools;fb.factory_serial=&serial;
 context c={.factory=&factory,.heap=shared->heap,.light=shared->light};
 int original;
 C(!gh_game_player_factory_create_0030fa98(&factory,&fb,&original)&&original&&
   !gh_actor_model_bind_packet_inputs(&c.model,c.heap,c.light->scalar+4));
 gh_game_player_init prefix={0};
 gh_player_init_bindings pb={.factory=&factory,.work=&work,.current_player=&player,
  .model_initialize_00149738=model_init,.model_context=&c};
 C(gh_game_player_initialize_00107f58(&prefix,&pb)==GH_PLAYER_INIT_UNSUPPORTED&&
   prefix.frontier==0x30fa98&&c.model.ready&&factory.global_reference);
 const uint32_t handle=factory.handle;
 gh_title_player_view *actor=&player.view;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,
   emit,0x26060,core,core_size,&bundle));
 gh_game_mt random;
 gh_game_mt_seed_0030f2b0(&random,123);
 const gh_effect_create_bindings eb={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
  .emitters=emit,.emitter_bytes=0x26060},.model=&c.model,.work=&work,.random=&random};
 const int stun=room_id==0x607;
 const gh_effect_create_request request={.index=stun?4:0x25,.mode=stun?4:3,.selector=-1,.actor=actor};
 gh_effect_create_call create={0};
 C(!(stun ? gh_effect_create_player_stun_part4_00306900(&create, actor)
          : gh_effect_create_begin(&create, &request)) &&
   !gh_game_effect_create_00306528(&create, &eb) && create.complete && create.count == (stun ? 2u : 11u) &&
   create.original_return);
 C(!gh_effect_create_bind_trail_pools(effects, &pools));
 gh_effects_frame_globals globals={0};
 gh_camera_envelope envelope={0};
 uint32_t pc=0;
 C(!gh_effects_frame_globals_from_elf(&globals,shared->elf,shared->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,shared->elf,shared->elf_size,&pc));
 const gh_esp_create_bindings children={.storage=eb.storage,.random=&random,.work=&work,
   .policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
 /* The three last emitter records are the type-0 sprites on parts 10/8/7. */
 const unsigned parts[]={10,8,7};
 for(unsigned i=0;i<(stun?2u:3u);i++){
  gh_effect_emitter_view source;
  C(!gh_effect_create_emitter_at(effects,stun?i:8+i,&source)&&source.initialized&&
    source.part==c.model.parts+(stun?4u:parts[i])&&gh_effect_player_attachment_emitter_is_bound(&source));
  gh_esp_create_call particle={0};
  gh_effect_esp_view view;
  C(!gh_esp_create_begin_00300e30(&particle,stun?i:8+i,source.serial)&&
    !gh_game_esp_create_00300e30(&particle,&children)&&particle.complete&&particle.allocated&&
    particle.slot==i&&!gh_effect_create_esp_at(effects,i,&view)&&view.type==(stun&&i?9u:0u)&&
    view.actor==actor&&view.emitter_serial==source.serial&&
    gh_effect_player_attachment_esp_is_bound(effects,&view));
 }
 const gh_game_mt before=random;
 gh_scene_meshes meshes={.pools=&pools};
 gh_player_child_attachment attachment={0};
 gh_room_death_bindings b={.scroll_meshes=&meshes,.hitarea=services->hitarea,.pairs=services->pairs,
  .player={&factory,&c.model,services->player.solids,&attachment,services->player.resources},
  .dynamic=services->dynamic,.voices=services->voices,.effects=effects,.enemy={.effects=effects}};
 gh_room_death_dispatch death={0};
 int borrowed=0;
 C(!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed&&
   gh_effect_create_quiesce_actor_room_exit(effects,actor)==GH_EFFECT_ARGUMENT);
 /* Drive the actual stop, then stop at the unbound scenario hook. */
 gh_game_loop loop={.work=&work,.game_state={5,1}};
 gh_game_scene_exit exit_call={.phase=1,.operation=4};
 gh_game_scene_exit_bindings exit_bind={.loop=&loop,.save=fb.save,.effects=effects,
  .scene_buffer_a=esp,.scene_buffer_a_size=0x100180,.scene_buffer_b=emit,.scene_buffer_b_size=0x26060};
 C(gh_game_scene_exit_002a67d0(&exit_call,&exit_bind)==GH_SCENE_EXIT_ARGUMENT&&
   exit_call.operation==5&&exit_call.frontier==0x2c3858&&w(esp+0x100080)==(stun?0xc0000000u:0xe0000000u));
 for(unsigned i=0;i<2;i++){
  C(!gh_room_death_dispatch_0030f8b0(&death,&b)&&
    (w(actor->bytes+0x250)&0xe0000000u)==(i?0xe0000000u:0xc0000000u)&&
    !gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
 }
 gh_actor_model copy=c.model;
 gh_boot_work wrong_work={.room=room_id};
 for(unsigned i=0;i<5;i++){
  if(i==0)b.player.model=&copy;
  if(i==1)b.enemy.effects=services->effects;
  if(i==2)emit[(stun?1:10)*0x260+0x117]^=0x40; /* final emitter not stopped */
  if(i==3)esp[0x100083]^=(stun?0x40:0x20);         /* final particle not paused */
  if(i==4)factory.b.work=&wrong_work;
  C(gh_room_death_dispatch_0030f8b0(&death,&b)==GH_POOL_UNSUPPORTED&&
    death.frontier==0x305b90&&death.blocked_handle==handle&&!death.retiring_handle&&
    c.model.ready&&factory.global_reference&&pools.vectors[0].count==1&&pools.vectors[3].count==1&&
    !gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
  gh_effect_emitter_view source;
  gh_effect_esp_view particle;
  C(!gh_effect_create_emitter_at(effects,0,&source)&&!gh_effect_create_esp_at(effects,0,&particle));
  b.player.model=&c.model;b.enemy.effects=effects;factory.b.work=&work;
  if(i==2)emit[(stun?1:10)*0x260+0x117]^=0x40;
  if(i==3)esp[0x100083]^=(stun?0x40:0x20);
 }
 C(!gh_room_death_dispatch_0030f8b0(&death,&b)&&!death.frontier&&death.player.stage==5&&
   !actor->bytes&&!factory.handle&&!c.model.ready&&!pools.vectors[0].count&&!pools.vectors[3].count&&
   !pools.blocks[0].used_count&&!pools.blocks[1].used_count);
 gh_effect_emitter_view source;
 gh_effect_esp_view particle;
 C(gh_effect_create_emitter_at(effects,stun?0:8,&source)==GH_EFFECT_UNSUPPORTED&&
   gh_effect_create_esp_at(effects,stun?1:2,&particle)==GH_EFFECT_UNSUPPORTED&&
   !gh_room_death_dispatch_0030f8b0(&death,&b)&&!memcmp(&before,&random,sizeof(before)));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_game_room_pools_release(&pools));
 free(effects);free(esp);free(emit);free(core);free(room);
 printf("PASS R%03X registered PL00, stopped CORE 0:%X, paused native sprites/trails and 30F8B0 owner retirement\n",(unsigned)room_id,stun?4:0x25);
}
