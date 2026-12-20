static void check_r507_laundry(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 const unsigned room_id=0x507,kind=0x430,expected=8;
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 char object_path[32];snprintf(object_path,sizeof(object_path),"ol/ol%02x.dat",kind&255);
 size_t file_size;uint8_t *file=load(disc,object_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;work.canonical_rate574=1;gh_game_math_globals math={0};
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
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;

 unsigned count=0;
 for(unsigned i=0;i<placement.count;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,i,&row));if(row.type!=kind)continue;
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);if(e)fprintf(stderr,"OL30 row%u Init%d PC%X detail%X\n",i,e,factory.frontier,factory.detail);C(!e&&original&&factory.count==++count);
  gh_om_object*o=factory.objects+count-1;gh_om041c_state*state=(gh_om041c_state*)o->initialization;gh_actor_model*m=&state->common.model;uint8_t*p=o->view.bytes;
  C(i==27+count&&o->view.size==GH_OL30_BYTES&&o->view.original_vtable214==0x422a80&&w(p+0x214)==0x422a80&&gh_om_registered_model_owner(m,NULL)==o&&state->initialized&&state->common.stage==3&&m->part_count==15&&!state->common.hitarea_created&&w(p+0xb10)==6&&w(p+0xb14)==1&&w(p+0xb18)==7);
  C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(p+0x100,row.bytes+0x10,12));
  float mass=0;for(unsigned n=0;n<14;n++){uint8_t*point=p+0x600+0x50*n;float v;memcpy(&v,point+0x40,4);mass+=v;C(isfinite(v)&&v>0&&point[0x48]==(n<7)&&w(point+12)==0x3f800000);}
  C(fabsf(mass-5)<.00001f);for(unsigned n=0;n<7;n++){C(state->part_bases[n]==1+2*n);const gh_actor_part*part=m->parts+1+2*n;C((w(part->bytes+0x154)&0x18)==0x18);const gh_actor_part*tip=part+1;C(!tip->parent_is_model&&tip->parent==(int)(1+2*n));}
  if(count==1)fprintf(stderr,"OL30 first topology parent0=%d parent1=%d model1=%u\n",m->parts[0].parent,m->parts[1].parent,m->parts[1].parent_is_model);
 }
 C(count==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));const float rate=1;
 gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.ik_globals=&ik};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int initial_round=fegetround();
 for(unsigned i=0;i<count;i++){
  gh_om_object*o=factory.objects+i;gh_actor_model*m=&o->initialization->model;gh_object_move_request q={.handle=o->handle,.original_entry=0x182a18,.actor=o->view};
  for(unsigned n=0;n<6;n++){gh_om_frame_state frame={0};gh_object_move_request bad=q;if(!n)o->resource.source.generation++;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=NULL;if(n==3)o->view.bytes[0x2fe]^=1;if(n==4)bad.original_entry+=8;if(n==5)bad.handle++;
   C(gh_om_frame_move(&frame,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!frame.bound);if(!n)o->resource.source.generation--;if(n==1)o->view.bytes[0x214]^=1;if(n==2)m->native_identity=m;if(n==3)o->view.bytes[0x2fe]^=1;
  }
  uint8_t paused_points[14*0x50];memcpy(paused_points,o->view.bytes+0x600,sizeof(paused_points));gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&env));
  C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x15a190&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points)));
  C(!gh_om_frame_bind_runtime(&frame,&runtime));
  for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned tick=0;tick<4;tick++){
   if(n||tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"OL30 row%u Move%d pc%X phase%u special%u\n",i,e,frontier,frame.phase,frame.special_phase);C(!e&&frame.complete&&frame.phase==8&&frame.special_phase==2&&frame.opacity_complete&&fegetround()==modes[n]&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }}C(!fesetround(initial_round));
  C(memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points))); /* real gravity/spring evolution */
  gh_om_frame_state late={0};C(!gh_om_frame_bind_runtime(&late,&runtime));C(gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&late.special_phase==2);
  memcpy(paused_points,o->view.bytes+0x600,sizeof(paused_points));for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points))&&!memcmp(&before,&hitstate->random,sizeof(before)));
  C(!gh_om_frame_bind_environment(&late,&env)&&!gh_om_frame_move(&late,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&late.complete&&!memcmp(paused_points,o->view.bytes+0x600,sizeof(paused_points)));
  gh_om_frame_state denied={0};o->view.bytes[0x2f4]=2;C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x182a18&&!denied.complete);o->view.bytes[0x2f4]=0;
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(e)fprintf(stderr,"OL30 retire%d pc%X prefix%u full%u\n",e,retired.frontier,retired.prefix.stage,retired.stage);C(!e&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);}
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);puts("PASS R507 original8 OL30 constructor/Init/14points7springs/15parts7chains/16full4FEnvMove/noMT/owner negatives/IK+lateopacity resume/fullmode3/heap0");
}
