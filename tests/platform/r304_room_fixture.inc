/* R304 actual complete EMS/OMS and original REL Init/first Move. */
static uint8_t *load(gh_disc*d,const char*p,size_t*n){return r206_load(d,p,n);}
static uint64_t r304_source_hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
typedef struct{gh_game_services*s;int returned;gh_room_module_status result;}r304_loader;
static void r304_load_task(void*p,int32_t arg){r304_loader*c=p;C(!arg);c->result=gh_room_module_load_002be708(&c->s->module,0x304);c->returned=1;}
static void check_r304_room(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned branch)
{
 const uint16_t target=0x304;const int completed=0;gh_game_cockpit *cockpit=NULL;
 gh_game_services *s=calloc(1,sizeof(*s));C(s);

 char room_path[24];snprintf(room_path,sizeof(room_path),"st3/r%03x.dat",target);
 size_t rn,en,hn,an,xn,cn;uint8_t *rd=load(disc,room_path,&rn),*em=load(disc,"em/em0b.dat",&en),
  *heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn);
 C(rd&&em&&heavy&&scenery&&aux&&core);const uint64_t rh=r304_source_hash(rd,rn),eh=r304_source_hash(em,en),ah=r304_source_hash(scenery,an);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&ems.bytes[4]==(target==0x300?23:24));
 gh_heap *heap=NULL;C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};C(!gh_core_save_system_init(save));
 uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 /* The previous R204 completion bit must not hide this room's actor. */
 memcpy(saved+0x14,&(uint32_t){u32(saved+0x14)|0x1000u|(completed?0x800u:0)},4);
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={0x20b,0x2a2,0x2ad,0x220};const uint8_t *bytes[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],bytes[i],sizes[i],&added)&&added&&
   !gh_game_objects_set_file_extent(objects,kinds[i],bytes[i],sizes[i]));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room_bundle));
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};gh_enemy2a2_node_names heavy_names={0};
 C(!gh_scene_actors_0012e670(&actors,&room_bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes)&&
   !gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes)&&
   !gh_enemy2a2_node_names_from_elf(&heavy_names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 size_t language_size;uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);
 gh_bundle language;gh_bundle_entry idd;gh_id_state *id=calloc(1,sizeof(*id));gh_id_runtime *runtime;
 C(id&&!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd)&&
   !gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime)&&
   !gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&s->pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
 gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&heavy_names,.effects_2ad={.storage=storage,.work=&work,
   .random=&init->random,.atan_coeff=camera.atan_coeff}};
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail=0;

 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 gh_scene_placement_status spawned=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(spawned)fprintf(stderr,"R304 EMS status%d pc%X detail%X cursor%u serial%u\n",spawned,pc,detail,prefix.spawn_cursor,serial);
 C(!spawned&&owner&&prefix.spawn_cursor==24&&serial==10);
 s->enemies=owner;s->b.init=init;s->b.work=&work;s->room_state=room;s->objects=global;s->room_objects=objects;
 gh_game_assets assets={.work=&work,.heap=heap};s->b.assets=&assets;
 const gh_game_mt random=init->random;
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_om_door_shared doors={0};C(!gh_om_door_shared_from_elf(&doors,elf,elf_bytes));
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_om_initializer_bindings obi={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&b.shapes,
  .dynamic=&dynamic,.door_shared=&doors,.player=&player,.solids=&solids,.elf=elf,.elf_bytes=elf_bytes};
 gh_object_resource_bindings ores={0};gh_om_factory_bindings ob={.pools=&s->pools,.work=&work,.room_state=&room,
  .objects=global,.room_objects=objects,.factory_serial=&serial,.initializer=&obi,.resources=&ores};
 C(!gh_om_factory_bind(&s->om_factory,&ob,40));
 gh_bundle_entry oms;gh_om_scene_placements op={0};int ret;
 C(!gh_bundle_find(&room_bundle,"OMS",0,&oms)&&gh_om_scene_bind_001c3cb8(&op,&oms,&ret)==GH_PLACE_UNSUPPORTED&&op.count==26);
 uint8_t *omdata[32]={0};unsigned omcount=0;uint16_t omkinds[32]={0};
 for(unsigned row=0;row<op.count;row++){
  gh_om_placement_record record;C(!gh_om_scene_record_at(&op,row,&record));unsigned n=0;
  while(n<omcount&&omkinds[n]!=record.type)n++;
  if(n==omcount){char path[32];snprintf(path,sizeof(path),"%s/%s%02x.dat",record.type<0x400?"om":"ol",record.type<0x400?"om":"ol",record.type&255);
   size_t bytes;omdata[n]=load(disc,path,&bytes);omkinds[n]=(uint16_t)record.type;omcount++;
   C(!gh_game_objects_add_pinned_001fece0(objects,record.type,omdata[n],bytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,record.type,omdata[n],bytes));
  }
 }
 gh_scene_placement_status placed=gh_om_scene_bind_native_001c3cb8(&op,&oms,&s->om_factory,&ret);
 fprintf(stderr,"R304 OMS status%d pc%X detail%X cursor%u created%u skipped%u serial%u\n",placed,op.frontier,s->om_factory.detail,op.cursor,op.created,op.skipped,serial);
 C(!placed&&ret&&op.cursor==26&&op.created==26&&serial==36);
 s->scenario=(gh_task_manager){.records=s->scenario_records,.capacity=16,.count=16,.current_index=-1};C(!gh_task_threads_create(&s->scenario,&s->scenario_threads));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);s->module.input=(gh_room_pack){.dvd=&dvd,.heap=heap,.threads=s->scenario_threads};
 r304_loader loader={s,0,0};int32_t slot;C(!gh_task_threads_start(s->scenario_threads,1,r304_load_task,&loader,0,&slot));
 for(unsigned n=0;!loader.returned&&n<8;n++){r206_visits(s,1);C(!gh_dvd_pump(&dvd));}C(loader.returned&&!loader.result&&!r206_running(s));
 C(!gh_scene_at_initialize_units_002c0f90(&s->scene_at,&room_bundle,heap,0x304,1));
 const size_t used=gh_heap_used(heap);work.room=0x300;C(room_r304_init(s,&pc)==GH_SCENE_ARGUMENT&&!s->r304_work.pointer&&gh_heap_used(heap)==used);work.room=0x304;
 C(room_r304_init(s,&pc)==GH_SCENE_UNSUPPORTED&&s->r304_work.pointer&&!s->r304_init_stage&&s->r304_mount.object&&serial==37&&!r206_running(s));
 const size_t paused_used=gh_heap_used(heap);const uint32_t stopped=pc;
 C(room_r304_init(s,&pc)==GH_SCENE_UNSUPPORTED&&pc==stopped&&gh_heap_used(heap)==paused_used&&serial==37&&!r206_running(s));
 size_t mount_bytes;uint8_t *mount_data=load(disc,"om/om53.dat",&mount_bytes);
 C(!gh_game_objects_add_pinned_001fece0(objects,0x353,mount_data,mount_bytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x353,mount_data,mount_bytes));
 gh_om_object *yane2=s->om_factory.objects+12;const size_t yane_size=yane2->view.size;
 yane2->view.size=0x5f0;
 C(room_r304_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x14fd98&&s->r304_init_stage==7&&r206_running(s)==2&&serial==37);
 const size_t room_used=gh_heap_used(heap);
 C(room_r304_init(s,&pc)==GH_SCENE_CALLEE&&pc==0x14fd98&&s->r304_init_stage==7&&r206_running(s)==2&&serial==37&&gh_heap_used(heap)==room_used);
 yane2->view.size=yane_size;
 C(!room_r304_init(s,&pc)&&!pc&&s->r304_init_stage==8&&r206_running(s)==2&&serial==37&&!room_r304_move(s,&pc));
 gh_om_object *mount=s->r304_mount.object;
 C(mount&&mount->runtime_kind==0x353&&mount->registered&&mount->stage==4&&!mount->initialization&&u32(s->r304_work.pointer)==mount->handle);
 gh_object_move_request mq={.handle=mount->handle,.original_entry=0x1a7880,.actor=mount->view};
 gh_om_frame_state mf={0};
 C(u32(mount->view.bytes+0x5b8)==0x10);
 gh_game_camera other={0},identity={1,16,&other};uint8_t depth_shift=0;
 C(!gh_game_camera_construct_pl_00139bc8(&s->camera,&identity,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;
 gh_game_actor_render_provider provider={.camera=&s->camera,.depth_shift=&depth_shift};
 gh_object_trans_request tq={.kind=GH_OBJECT_TRANS_NORMAL,.handle=mount->handle,.original_entry=0x14a3e8,
    .original_vtable=0x4275c8,.actor=mount->view};
 mount->view.bytes[0x615]=1;
 C(gh_om_frame_move(&mf,&s->om_factory,&mq,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_ARGUMENT&&pc==0x30f15c);
 mount->view.bytes[0x615]=0;
 mf=(gh_om_frame_state){0};
 for(unsigned i=0;i<3;i++){
  C(!gh_om_frame_move(&mf,&s->om_factory,&mq,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&mf.complete&&!pc);
  C(!u32(mount->view.bytes+0x5b8)&&!memcmp(mount->view.bytes+0x110,mount->view.bytes+0x120,12));
  w32(mount->view.bytes+0x250,(u32(mount->view.bytes+0x250)|0x210000u)&~2u);
  C(!gh_game_services_trans_actor(s,&tq,&work,&provider,&pc)&&!pc&&!s->om_renders&&
    !(u32(mount->view.bytes+0x250)&0x200000u));
  C(!gh_om_frame_next_call(&mf)&&!mount->initialization&&mount->stage==4&&serial==37);
 }
 for(unsigned i=0;i<2;i++){gh_om_object *o=s->om_factory.objects+11+i;C(u32(o->view.bytes+0x5ec)==i+1&&u32(o->view.bytes+0x5f0)==1);}
 for(unsigned j=1;j<=2;j++){gh_at_native_unit jump;C(!gh_scene_at_get_jump_002c2ae0(&s->scene_at,j,&jump)&&jump.bytes&&(jump.bytes[0x34]&1));
  if(j==1)C(jump.bytes[0x35]==1&&jump.bytes[0x44]==0xff&&u32(jump.bytes+0x3c)==0x1788&&!u32(jump.bytes+0x40));}
 C(!room_r304_init(s,&pc)&&r206_running(s)==2&&serial==37&&gh_heap_used(heap)==room_used&&!memcmp(&random,&init->random,sizeof(random)));
 uint32_t expected;C(!room_live_enemy_count(s,&expected)&&expected==8);
 r206_visits(s,1);C(r206_running(s)==2&&!s->r304_task_frontier&&!u32((uint8_t*)s->r304_work.pointer+4));
 r206_visits(s,2);C(r206_running(s)==2&&!s->r304_task_frontier&&u32((uint8_t*)s->r304_work.pointer+4)==expected&&!u32(room.active+0x1610));
 for(unsigned i=0;i<3;i++){gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,(unsigned[]){8,9,5}[i],&area)&&area.bytes&&(area.bytes[0x34]&1));}
 C(!room_r304_move(s,&pc)&&!pc&&!memcmp(&random,&init->random,sizeof(random)));
 /* Authentic GetEm/list owner, with the original614 exclusion independently exercised. */
 gh_game_title_player *ordinary=NULL;
 for(unsigned i=0;i<64&&!ordinary;i++){gh_game_title_player *candidate=init->enemy_actors[i];if(candidate&&(u32(candidate->view.bytes+0x2fc)>>16)<0x2a0)ordinary=candidate;}
 gh_game_title_player *same=NULL;C(ordinary&&!gh_enemy_manager_get_00290868(init,(uint8_t)u32(ordinary->view.bytes+0x640),&same)&&same==ordinary);const uint8_t old614=ordinary->view.bytes[0x614];ordinary->view.bytes[0x614]=1;
 C(!room_live_enemy_count(s,&expected)&&expected==7);ordinary->view.bytes[0x614]=old614;
 const gh_scene_scenario_view scene={s->scenario_scalar,sizeof(s->scenario_scalar),&s->scenario};C(!gh_scenario_quit_002c32c0(scene,s->scenario_threads,&pc)&&!r206_running(s));
 check_r304_exit(s,disc,&room_bundle,save,&player,elf,elf_bytes);
 /* Every encounter starts with a fresh EMS, OMS, scenario and room save. */
 {
  for(unsigned i=0;i<3;i++){gh_at_native_unit area;C(!gh_scene_at_find_id_002c3118(&s->scene_at,(unsigned[]){8,9,5}[i],&area));w32(area.bytes+0x50,i>=branch?0x80000000u:0);}
  w32((uint8_t*)&work+0x5ec,0);s->r304_task_frontier=0;
  C(!gh_scenario_exec_002c3890(scene,s->scenario_threads,-1,room_r304_watch,s,0,&slot,&pc));
  if (branch < 2) {
    /* Observe the original delayed1A7820 completion boundary itself.
    * C20 is now a complete task: branch1 skips its1610 wait and can
    * leave the three-task startup state after the following five-frame sleep.
    * Its full soft/camera/audio encounter belongs to a separate fixture. */
    unsigned mount_visits = 0;
    for (; mount_visits < 10; mount_visits++) {
      r206_visits(s, 1);
      if (mount->initialization && mount->initialization->stage == 4)
        break;
    }
    C(mount_visits < 10);
  } else
    r206_visits(s, 10);
  if(s->r304_task_frontier)fprintf(stderr,"R304 branch%u pc%X live%u serial%u\n",branch,s->r304_task_frontier,r206_running(s),serial);
  C((!s->r304_task_frontier&&u32((uint8_t*)&work+0x5ec)==(uint32_t[]){0x80000000u,0x40000000u,0x20000000u}[branch]));
  for(unsigned i=0;i<3;i++){
   gh_at_native_unit area;
   C(!gh_scene_at_find_id_002c3118(&s->scene_at,(unsigned[]){8,9,5}[i],&area)&&area.bytes&&!(area.bytes[0x34]&1));
  }
  for(unsigned i=15;i<19;i++){
   gh_om_object *door=s->om_factory.objects+i;
   C(door->source.type==0x354&&(u32(door->view.bytes+0x620)&3u)==(branch==2?3u:2u));
  }
  for(unsigned i=0;i<2;i++){
   gh_game_title_player *actor=NULL;float center[4];
   C(!gh_enemy_manager_get_00290868(init,i?15:9,&actor)&&actor&&!room_r304_center(s,6+i,center));
   C(!memcmp(center,branch==1&&!i?actor->view.alias_f0:actor->view.bytes+0x1590,12));
   if(branch==1&&i)C(u32(actor->view.bytes+0x15b0)&8u);
  }
  if(branch<2){
   C(r206_running(s)==3&&mount->initialization&&mount->initialization->stage==4);
   C(u32(mount->view.alias_f0)==0x419d999a&&u32(mount->view.alias_f0+4)==0x41200000&&
      u32(mount->view.alias_f0+8)==0xc2c80000&&u32(mount->view.bytes+0x104)==0x4096cbe4);
   C(serial==37&&!memcmp(&random,&init->random,sizeof(random)));
   C(!gh_scenario_quit_002c32c0(scene,s->scenario_threads,&pc)&&!r206_running(s));
  }else{
   C(!mount->initialization&&!r206_running(s)&&u32((uint8_t*)s->r304_work.pointer+4)==10);
   /* Area 5 can leave through JMP1 without ever calling 1A7820. */
   const uint32_t pending_handle = mount->handle, prior_flags = u32(mount->view.bytes + 0x250);
   mount->view.bytes[0x615] = 1;
   C(gh_om_retire_mark_00312708(&s->om_factory, pending_handle, NULL, &pc) == GH_POOL_ARGUMENT);
   C(u32(mount->view.bytes + 0x250) == prior_flags && mount->registered && mount->acquired);
   mount->view.bytes[0x615] = 0;
   C(!gh_om_retire_mark_00312708(&s->om_factory, pending_handle, NULL, &pc) && !pc);
   C(u32(mount->view.bytes + 0x250) == (prior_flags | 0x80000002u));
   w32(mount->view.bytes + 0x250, prior_flags | 0xe0000002u);
   gh_om300_retire_bindings rb_mount = {.factory = &s->om_factory,
                                        .tables = &actors,
                                        .scroll = &scroll,
                                        .solids = &solids,
                                        .effects = storage};
   gh_om300_full_retirement end_mount = {0};
   C(!gh_om_retire_0030f8b0(&end_mount, &rb_mount, pending_handle) && end_mount.stage == 5);
   C(!mount->registered && !mount->acquired && !mount->view.bytes && !mount->initialization);
   C(!gh_om_retire_0030f8b0(&end_mount, &rb_mount, pending_handle));
   C(gh_om_retire_mark_00312708(&s->om_factory, pending_handle, NULL, &pc) == GH_POOL_ARGUMENT);
   for(unsigned i=21;i<=22;i++){gh_game_title_player *actor=NULL;C(!gh_enemy_manager_get_00290868(init,i,&actor)&&actor);}
  }
 }
 C(!gh_task_threads_destroy(s->scenario_threads));s->scenario_threads=NULL;
 C(!gh_heap_release(heap,s->r304_work));s->r304_work=(gh_r207_allocation){0};
 C(!gh_room_module_release(&s->module)&&!gh_scene_at_quit_002c1270(&s->scene_at,&pc));
 C(!gh_om_factory_release(&s->om_factory)&&!gh_scene_dynamic_release(&dynamic));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(rh==r304_source_hash(rd,rn)&&eh==r304_source_hash(em,en)&&ah==r304_source_hash(scenery,an));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(id);free(language_data);
 for(unsigned i=0;i<omcount;i++)free(omdata[i]);free(mount_data);free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(heavy);free(scenery);free(aux);free(core);free(s);
 puts("PASS R304 true24row EMS/26row OMS, moduleInit/Move,353 constructor-only retry,roof-bounds retry,AT priority/encounter/doors/escape/cleanup/sourceimmutable");
}
