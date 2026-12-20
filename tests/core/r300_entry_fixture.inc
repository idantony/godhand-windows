/* Actual R300 OMS0/1/2/7/8: original354 prefix and three distinct30F doors. */
static void check_r300_entry(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 size_t rn;uint8_t *raw=load(disc,"st3/r300.dat",&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==30);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x300,&state)&&!gh_room_state_select_002bebc8(&prepare,0x300,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x354,0x30f};const char *paths[]={"om/om54.dat","om/om0f.dat"};uint8_t *files[2];size_t sizes[2];
 for(unsigned i=0;i<2;i++){int added;files[i]=load(disc,paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],sizes[i]));}
 gh_boot_work work={0};work.room=0x300;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,5));const gh_game_mt before=hitstate->random;
 const unsigned rows[]={0,1,2,7,8};
 for(unsigned i=0;i<5;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,rows[i],&row)&&row.type==kinds[i>=2]);
  if(i==2){init.dynamic=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bd228);
   gh_om_object *o=factory.objects+2;C(o->initialization->stage==5&&o->initialization->hitarea_created);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bd228&&o->initialization->stage==5&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&before,&hitstate->random,sizeof(before)));
   init.dynamic=&dynamic;
  }
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R300 row%u Init%d pc%X detail%X\n",rows[i],status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==i+1);gh_om_object *o=factory.objects+i;
  C(gh_om_registered_model_owner(&o->initialization->model,NULL)==o&&o->initialization->geometry_state.box&&o->stage==7);
  if(i>=2){uint8_t *a=o->view.bytes;const uint32_t size[]={0x3fc00000,0x4019999a,0x3e4ccccd};
   C(o->view.size==0x8f0&&o->view.original_vtable214==0x423d40&&w(a+0x214)==0x423d40&&o->initialization->stage==7&&w(a+0x548)==0x10001&&a[0x624]==7&&o->initialization->door_segments==a+0x650&&!memcmp(a+0x610,size,12)&&!w(a+0x628)&&(w(a+0x5b8)&4)&&o->initialization->hitarea_created);
   C(w(o->initialization->hitarea.bytes)&1);
   for(unsigned n=0;n<7;n++){C(!a[0x650+n*0x60+0x54]);for(unsigned v=0;v<5;v++)C(w(a+0x650+n*0x60+v*16+12)==0x3f800000);}
   for(unsigned n=1;n<7&&n<o->initialization->model.part_count;n++){const gh_actor_part *part;C(!gh_actor_model_part_at(&o->initialization->model,n,&part)&&(w(part->bytes+0x154)&0x18)==0x18);}
  }
 }
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<5;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&o->initialization->model;
  gh_object_move_request q={.handle=o->handle,.original_entry=i<2?0x1a82d8:0x18f0a0,.actor=o->view};
  if(i>=2)for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x186928;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R300 row%u tick%u Move%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<5;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R300 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(files[0]);free(files[1]);free(raw);
 puts("PASS R300 actualOMS0/1 354 +2/7/8 30F: exactdoorInit, 2missingdynamic retries,15coldMove,18owner negatives,5fullmode3 retirements; no game/render/damage claim");
}
