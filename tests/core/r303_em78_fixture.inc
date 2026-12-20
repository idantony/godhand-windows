/* Original R303 whole EMS: row0 EM78 boss; row1 remains deferred EM78/20F. */
static gh_id_error r303_hud_resolve(void *context,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 gh_enemy_ems_live live={0};
 if(gh_enemy_ems_live_at(context,handle,&live)||!live.enemy202){*frontier=0x143d20;return GH_ID_NOT_FOUND;}
 *view=live.enemy202->entry.object.view;return GH_ID_OK;
}
static unsigned r303_bank_refs(const gh_game_effects *effects,int bank)
{for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==bank)return effects->resources[i].references;return 0;}
static void check_r303_em78_case(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned live_case)
{
 size_t rn,en,xn,cn,ln;uint8_t *rd=load(disc,"st3/r303.dat",&rn),*em=load(disc,"em/em78.dat",&en),
  *aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn),*language_data=load(disc,"etc/core_usa.bin",&ln);
 const uint64_t rh=hash(rd,rn),eh=hash(em,en);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&word(ems.bytes+4)==2);
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=0x303,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0,state=0;gh_core_save_view save={saved,sizeof(saved)};float rate=1;
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 if(live_case)put(init->heat+4,1119538378u); /* Both real traces: currentHeat. */
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded;
 C(!gh_game_prepare_002a5d40(&prepare,save,0x303,&state)&&!gh_room_state_select_002bebc8(&prepare,0x303,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x278,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x278,em,en)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x220,aux,xn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,xn));
 gh_object_sound_load sounds={0};C(!gh_game_object_sounds_001feaa0(&sounds,objects,0x278,0x278,0,&work,NULL,NULL,&pc)&&
   sounds.count==2&&sounds.requests[0]==0x278&&sounds.requests[1]==0x20f);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room_bundle));
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&room_bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes)&&
   !gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_bundle language;gh_bundle_entry idd;gh_id_state *id=calloc(1,sizeof(*id));gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(id&&!gh_bundle_open(language_data,ln,&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&
   !gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save)&&
   !gh_game_cockpit_room_reset_00140de0(cockpit,save,&work,init->heat)&&!gh_game_cockpit_bind_frame_elf(cockpit,elf,elf_bytes));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_enemy_request request;int spawn;int16_t saved_hp;
 C(!gh_enemy_request_from_room_00294ca0(&room,0,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&gh_enemy278_is_r303_entry(&request,0x303));
 /* Init admission must not reuse EM0B Move qualification/pair98. */
 C(gh_enemy_is_cem00_placement(&request,0x303)&&!gh_enemy_stage3_is_cem00_entry(&request,0x303));
 const gh_game_mt initial=init->random;const size_t before=gh_heap_used(heap);
 for(unsigned bad=0;bad<8;bad++){
  gh_enemy_request changed=request;if(!bad)changed.entry_number=1;if(bad==1)changed.appearance=1;if(bad==2)changed.flags=1;
  if(bad==3)changed.dependency_flags=1;if(bad==4)changed.dependency_kind=0x20f;if(bad==5)changed.object_kind=0x279;
  if(bad==6)work.room=0x304;if(bad==7)changed.flags=0x80000000u;
  C(!gh_enemy278_is_r303_entry(&changed,work.room));gh_enemy_entry denied={0};int ready=1;
  C(gh_enemy_entry_002905d0(&denied,&b.entry,&changed,0,0,&ready)==GH_ACTOR_MODEL_UNSUPPORTED&&!ready&&!denied.published&&
    !denied.object.allocation.pointer&&!serial&&gh_heap_used(heap)==before&&!memcmp(&initial,&init->random,sizeof(initial)));
  work.room=0x303;
 }
 gh_object_view resource;gh_bundle_entry banks[2];C(!gh_game_objects_find(objects,0x278,&resource)&&
   !gh_enemy_resource_directory_entry(&resource,0x1fac,"EFF",banks)&&!gh_enemy_resource_directory_entry(&resource,0x3bf8,"EFF",banks+1));
 const gh_effect_view d0={banks[0].bytes,banks[0].size},n9e={banks[1].bytes,banks[1].size};
 C(d0.size==42816&&n9e.size==11904&&!gh_game_effects_register_278_00305758(effects,1,d0));
 gh_enemy_ems_bindings eb={.actor=b};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail;
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&owner&&!prefix.spawn_cursor&&serial==1);
 gh_game_title_player *pending;C(!gh_enemy_manager_get_00290868(init,0,&pending)&&pending&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 const size_t paused=gh_heap_used(heap);uint8_t *copy=malloc(pending->view.size);C(copy);memcpy(copy,pending->view.bytes,pending->view.size);
 C(gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)==GH_PLACE_UNSUPPORTED&&pc==0x305908&&serial==1&&
   gh_heap_used(heap)==paused&&r303_bank_refs(effects,0xd0)==1&&!memcmp(copy,pending->view.bytes,pending->view.size)&&!memcmp(&initial,&init->random,sizeof(initial)));
 C(!gh_game_effects_release_278_00305778(effects,1,d0)&&!r303_bank_refs(effects,0x9e));
 /* The original reads the live system flag again at HUD registration.
  * Sound registration was already completed before this suspended bank call. */
 put((uint8_t*)&work+0x5e4,word((uint8_t*)&work+0x5e4)&~0x20000000u);
 gh_scene_placement_status entered=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(entered)fprintf(stderr,"R303 EM78 status%d pc%X detail%X cursor%u serial%u\n",entered,pc,detail,prefix.spawn_cursor,serial);
 C(!entered&&prefix.spawn_cursor==2&&prefix.stage==9&&serial==1);
 gh_game_title_player *actor;uint32_t handle;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor);int got_handle=gh_enemy_ems_handle_for_actor(owner,actor,&handle);int got_live=got_handle?9:gh_enemy_ems_live_at(owner,handle,&live);
 fprintf(stderr,"R303 complete actorSame%d handleStatus%d handle%u liveStatus%d stage%u row%u cert%d parts%u occurrence%u\n",actor==pending,got_handle,handle,got_live,live.enemy202?live.enemy202->stage:0,live.physical_row,live.model?gh_enemy_entry_model_has_registered_resource(live.model):0,live.model?live.model->part_count:0,live.enemy202?live.enemy202->entry.initialize.model.occurrence:99);
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor==pending&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.enemy202->stage==13&&live.physical_row==0&&
   gh_enemy_entry_model_has_registered_resource(live.model)&&live.model->part_count==30&&live.enemy202->entry.initialize.model.occurrence==0);
 uint8_t *p=actor->view.bytes;size_t fields_size;const uint8_t *fields=gh_game_cockpit_fields(cockpit,&fields_size);
 C(fields&&fields_size>0x21e8&&fields[0x21e8]==1&&p[0x616]==1&&p[0x622]==1&&p[0x17c1]==1&&p[0x531]==6&&!p[0x1868]&&
   word(p+0x548)==(live_case?1356u:1300u)*0x10001u&&word(p+0x110)==0x3f99999a&&word(p+0x114)==0x3f99999a&&word(p+0x118)==0x3f99999a&&
   word(p+0x2f4)==0x100&&word(p+0x430)==0x3f800000&&word(p+0x76c)==0x40333333&&word(p+0x560)==0xffff&&
   !memcmp(p+0x17b8,(const uint8_t[]){2,3,0,1,0,1},6)&&r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1);
 C(live.enemy202->motion.motion_offset==word(em+0x1fb0)&&live.enemy202->motion.sequence_offset==word(em+0x1fb4)&&
   live.enemy202->solids.sphere&&live.enemy202->solids.sphere->radius_bits==0x3f333333);
 gh_game_mt expected=initial;uint32_t drawn[4];for(unsigned i=0;i<4;i++)C(!gh_game_mt_next_0030f348(&expected,drawn+i));
 C(!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(drawn,live.enemy202->timers.words,3*sizeof(*drawn))&&live.enemy202->final.final_random==drawn[3]);
 const gh_game_mt stable=init->random;memcpy(copy,p,actor->view.size);const size_t complete_used=gh_heap_used(heap);
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==1&&fields[0x21e8]==1&&
   r303_bank_refs(effects,0xd0)==1&&r303_bank_refs(effects,0x9e)==1&&gh_heap_used(heap)==complete_used&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 gh_enemy_request changed=request;changed.flags=1;gh_game_title_player *refused=NULL;
 C(gh_enemy_actor_enter_002905d0(live.enemy202,&b,&changed,0,0,&refused)==GH_ACTOR_MOTION_BUSY&&!refused&&
   !memcmp(copy,p,actor->view.size)&&!memcmp(&stable,&init->random,sizeof(stable)));
 live.enemy202->entry.resource.source.generation++;C(!gh_enemy_entry_model_has_registered_resource(live.model));
 live.enemy202->entry.resource.source.generation--;C(gh_enemy_entry_model_has_registered_resource(live.model));
 /* Numeric expectations from203454 fixed1250 and2035A0 signedhalf bonus.
  * Uneven rank4/rank6 sums distinguish integer /2 and float rounding. */
 static const uint16_t normal[]={1403,1445,1472,1513,1547,1582,1631,1682};
 uint8_t original_save[GH_CORE_SAVE_BYTES];memcpy(original_save,saved,sizeof(saved));saved[0x156]=6;memset(saved+0xa8,1,6);
 const uint32_t old_heat=word(init->heat+4);put(init->heat+4,0x42f00000);
 for(unsigned rank=1;rank<=8;rank++)for(unsigned difficulty=0;difficulty<3;difficulty++){
  p[0x186b]=(uint8_t)rank;saved[0x1f]=(uint8_t)difficulty;gh_enemy_hp hp={0};
  C(gh_enemy_hp_initialize_00202b88(&hp,&live.enemy202->tail,b.numeric_policy)==GH_ACTOR_MODEL_UNSUPPORTED&&hp.stage==1);
  const unsigned value=difficulty==0?(unsigned)(((uint64_t)normal[rank-1]*13421773u)>>24):normal[rank-1]+(difficulty==2?20u:0u);
  C(hp.hp==value&&word(p+0x548)==value*0x10001u&&!memcmp(&stable,&init->random,sizeof(stable)));
 }
 memcpy(saved,original_save,sizeof(saved));put(init->heat+4,old_heat);memcpy(p,copy,actor->view.size);free(copy);
 if(live_case){
  /* Enemy Move runs after PL00: actual stopped-frame positions, plus
   * the preceding QA snapshot for original630/target prediction. */
  static const uint32_t poses[2][4]={{1119158281u,1077936128u,3251109817u,3225647636u},
   {1119092746u,1077936128u,3256507398u,3225428023u}};
  static const uint32_t previous[2][3]={{1119158272u,1077936128u,3251109888u},
   {1119092736u,1077936128u,3256507433u}};
  static const uint32_t distances[]={1139585478u,1116025238u};const uint32_t *xyz=poses[(live_case-1)%2];
  const uint32_t actual_boss[3]={1119086182u,1077936128u,3258646528u};
  memcpy(actor->view.alias_f0,actual_boss,12);memcpy(p+0x630,actual_boss,12);put(p+0x104,3171875381u);
  gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
  put(player.view.bytes+0x548,0x00330064);put(player.view.bytes+0x574,2);put(player.view.bytes+0x104,xyz[3]);
  put(player.view.bytes+0x15f4,32);memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,previous[(live_case-1)%2],12);
  gh_bundle_entry pfd;gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};
  C(!gh_bundle_find(&room_bundle,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&
    !gh_scene_at_initialize_units_002c0f90(&at,&room_bundle,heap,0x303,1));
  gh_game_pl_camera pl_camera={0};gh_game_camera *prior=init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&pl_camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl_camera.identity;
  memcpy(pl_camera.fields+0x200,actor->view.alias_f0,12);memcpy(pl_camera.fields+0x210,xyz,12);
  gh_object_opacity_environment opacity={init,&pl_camera,&player.view,1};
  if(live_case<=2){
  const gh_game_mt mt=init->random;
  /* New species admission checks the owner before headings/timers or C1. */
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy_entry *entry=&live.enemy202->entry;gh_actor_motion *m=&live.enemy202->motion.motion;gh_actor_model *identity=live.model->native_identity;
   const uint8_t *data=m->b.resource;const uint32_t flags=entry->request.flags,spawn_flags=word(p+0x1644),dependency=word(p+0x564);
   const uint8_t appearance=p[0x1650],mirror=p[0x17c3];
   if(!bad)entry->request.flags=1;if(bad==1)put(p+0x1644,1);if(bad==2)live.model->native_identity=NULL;
   if(bad==3)entry->resource.source.generation++;if(bad==4)m->b.resource=data+16;if(bad==5)p[0x17c3]=2;
   if(bad==6)p[0x1650]=1;if(bad==7)put(p+0x564,0x279);
   const uint64_t unchanged=hash(p,actor->view.size);gh_enemy202_move denied={0};
   C(gh_enemy202_move_00208be0(&denied,live.enemy202,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x208be0&&
     !denied.original_returned&&unchanged==hash(p,actor->view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
   entry->request.flags=flags;put(p+0x1644,spawn_flags);live.model->native_identity=identity;
   if(bad==3)entry->resource.source.generation--;m->b.resource=data;p[0x17c3]=mirror;p[0x1650]=appearance;put(p+0x564,dependency);
  }
  gh_enemy202_move move={0};
  C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  /* Original271410 skips278 entirely. A nonzero unowned1860 must stop
   * at2714E8, and restoring it resumes the same frame without replaying C1. */
  put(p+0x1860,1);gh_actor_motion_status paused_move=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
  if(paused_move!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x2714e8)fprintf(stderr,"R303 Move case%u pause status%d pc%X stage%u sub%u\n",live_case,paused_move,move.frontier,move.stage,move.substate67_stage);
  C(paused_move==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!move.original_returned&&word(p+0x618)==distances[live_case-1]);
  const uint32_t sample=word(p+0x430),timer=word(p+0x16e4);const size_t move_used=gh_heap_used(heap);
  put(p+0x1860,0);gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
  if(moved)fprintf(stderr,"R303 Move case%u resume status%d pc%X stage%u sub%u\n",live_case,moved,move.frontier,move.stage,move.substate67_stage);
  C(!moved&&move.original_returned&&p[0x2f6]==1&&word(p+0x430)==sample&&word(p+0x16e4)==timer&&
    gh_heap_used(heap)==move_used&&word(p+0x548)==1356u*0x10001u&&!memcmp(&mt,&init->random,sizeof(mt)));
  const uint64_t returned=hash(p,actor->view.size);C(!gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes)&&hash(p,actor->view.size)==returned);
  for(unsigned frame=1;frame<=2;frame++){
   move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&room_bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   moved=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elf_bytes);
   if(moved)fprintf(stderr,"R303 Move case%u frame%u status%d pc%X stage%u sub%u\n",live_case,frame,moved,move.frontier,move.stage,move.substate67_stage);
   C(!moved&&move.original_returned&&word(p+0x430)==(frame==1?0x40000000u:0x40400000u)&&word(p+0x5f0)==29u-frame&&
     word(p+0x548)==1356u*0x10001u&&!memcmp(&mt,&init->random,sizeof(mt)));
  }
  } /* Also test the real first HUD call with Boss Move frozen. */
  gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
  C(!gh_game_cockpit_load_middle_boss_0013f330(cockpit,id,&dvd,heap));
  const gh_cockpit_gameplay_bindings hud={.init=init,.player=&player.view,.pools=&pools,.camera=&pl_camera,
   .resolve_handle=r303_hud_resolve,.context=owner,.player_known=1,.room=&room};
  C(!gh_game_cockpit_bind_gameplay(cockpit,&hud));
  const gh_cockpit_frame_callbacks callbacks={.save=save,.scenario_mode14=&scenario};
  const uint32_t real_dependency=word(p+0x564);put(p+0x564,0x279);
  C(gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)==GH_ID_UNSUPPORTED&&
    gh_game_cockpit_frontier(cockpit)==0x13ffd0&&!word(fields+0x1f38));put(p+0x564,real_dependency);
  gh_id_error hud_status=gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks);
  if(hud_status)fprintf(stderr,"R303 HUD case%u status%d pc%X\n",live_case,hud_status,gh_game_cockpit_frontier(cockpit));
  C(!hud_status&&fields[0x21e8]==1&&word(fields+0x1f38)==0x40000000u&&
    word(fields+0x219c)==0x3f65a1cbu&&word(fields+0x21a4)==0x3f6ef9dbu);
  gh_id_base *bar=NULL;gh_id_entry *fill=NULL;int fallback;
  C(!gh_game_cockpit_base(cockpit,0x1f50,&bar)&&!gh_id_base_get_work_002aa410(runtime,bar,1,&fill,&fallback)&&!fallback&&fill->scale_x==1.0f);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&fields[0x21e8]==1);
  gh_id_entry *name=NULL;gh_id_texture expected_name={0};
  gh_id_base *root=NULL;C(!gh_game_cockpit_base(cockpit,0x1e90,&root)&&
   !gh_id_base_get_work_002aa410(runtime,root,1,&name,&fallback)&&!fallback&&
   !gh_id_texture_open(id,0xd,12,&expected_name)&&name->texture.bytes==expected_name.source.bytes&&name->texture.size==expected_name.source.size);
  put(p+0x548,(1355u<<16)|1356u);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&fill->scale_x==(float)1355/(float)1356&&
    fields[0x218c]==29&&fields[0x21e8]==1);
  /* The existing original clear-all path removes the borrowed bar in-place. */
  const uint32_t flags5e4=word((uint8_t*)&work+0x5e4);put((uint8_t*)&work+0x5e4,flags5e4|0x20000000u);
  C(!gh_game_cockpit_move_00140e58(cockpit,&work,&callbacks)&&!fields[0x21e8]);
  put((uint8_t*)&work+0x5e4,flags5e4);put(p+0x548,1356u*0x10001u);
  C(!gh_game_cockpit_abort_middle_boss(cockpit));
  init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 }
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!r303_bank_refs(effects,0xd0)&&!r303_bank_refs(effects,0x9e)&&
   !effects->emd_tables[0xd0].bytes&&!effects->emd_tables[0x9e].bytes&&!init->enemy_top&&!init->enemy_last&&
   gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&
   !gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(id);
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(rh==hash(rd,rn)&&eh==hash(em,en));free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(aux);free(core);free(language_data);
 puts("PASS R303 full2row EMS/real EM78 Init, originaldualD0/9E bank collision retry,30parts/HP/motion/scale/AI/HUD/4MT,24rankdifficulty HP cases,scope nativecleanup/sourceimmutable");
}
static void check_r303_em78(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 for(unsigned variant=0;variant<5;variant++)check_r303_em78_case(disc,elf,elf_bytes,variant);
 puts("PASS R303 actual qa7254/go303 +qa7255/save300 HP1356/poses, full3Moves,8owner negatives/case,2714E8 pause/resume/idempotence/noMT, original1FB0 wait pair; realEM78 HUD both moving/frozen, unknown-profile retry, texture12/UV, HPshadow/clearall");
}
