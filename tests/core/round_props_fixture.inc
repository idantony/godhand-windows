/* Actual OL10/19/1A/1F/2E placements, including all eight R703 drums. */
static void check_round_props_room(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id,unsigned kind,unsigned expected)
{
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
 unsigned rows[32],count=0;
 for(unsigned index=0;index<placement.count;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=kind)continue;
  C(count<expected);rows[count]=index;
  if(!count){init.shapes=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==(kind!=0x419?0x1fdc00:0x1fdaf0));
   gh_om303_state *pending=(gh_om303_state*)factory.objects[0].initialization;
   C(pending->stage==1&&pending->common.stage==3&&pending->common.hitarea_created);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==(kind!=0x419?0x1fdc00:0x1fdaf0)&&pending->stage==1&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&before,&hitstate->random,sizeof(before)));
   init.shapes=&shapes;
  }
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R%03X OL11 row%u Init%d pc%X detail%X\n",room_id,index,status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==count+1);gh_om_object *o=factory.objects+count;gh_om303_state *s=(gh_om303_state*)o->initialization;uint8_t *a=o->view.bytes;
  const unsigned parts=kind==0x41a?9:6;
  const uint32_t vt=kind==0x410?0x420fe0:kind==0x41a?0x421938:kind==0x42e?0x422858:kind==0x41f?0x421d68:0x421848;
  C(gh_om_registered_model_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==(kind==0x41a?0x9c0u:0x8a0u)&&o->view.original_vtable214==vt&&w(a+0x214)==vt&&s->stage==5&&s->common.stage==3&&s->common.model.part_count==parts&&s->common.model.script.mesh_count==2&&w(a+0x548)==0x10001&&s->segments==a+0x660&&s->common.hitarea_created&&!w(a+0x650));
  for(unsigned n=0;n<parts;n++){C(!a[0x660+n*0x60+0x54]);for(unsigned v=0;v<5;v++)C(w(a+0x660+n*0x60+v*16+12)==0x3f800000);}
  for(unsigned n=0;n<s->common.model.script.mesh_count;n++){const gh_actor_node_packets *node;C(!gh_actor_model_packet_at(&s->common.model,n,&node));if(node->node[0x40c]==0)C(!(w(node->node+0x380)&1));else if(node->node[0x40c]==0x40)C(w(node->node+0x380)&1);}
  for(unsigned n=1;n<parts;n++){const gh_actor_part *part;C(!gh_actor_model_part_at(&s->common.model,n,&part)&&(w(part->bytes+0x154)&0x18)==0x18);}
  const uint8_t *node,*matrix;gh_collision_pair_shape shape;
  C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==a+0x80);
  if(kind!=0x419)C(w(shape.record+0xe0)==2&&w(shape.record+0x1f0)==(kind==0x42e?0x3fa66666:kind==0x41a?0x3f800000:0x3fa4dd2f)&&w(shape.record+0x1f4)==(kind==0x42e?0x3f000000:kind==0x41a?0x3f19999a:0x3f028f5c));
  else C(w(shape.record+0xe0)==0&&w(shape.record+0x1f0)==0x3f000000);
  count++;
 }
 C(count==expected&&serial==count&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&((gh_om303_state*)o->initialization)->common.model;
  gh_object_move_request q={.handle=o->handle,.original_entry=kind==0x410?0x173cb0:kind==0x41a?0x179fd0:kind==0x42e?0x181ae8:kind==0x41f?0x17c8e0:0x179220,.actor=o->view};
  for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x18c370;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  if(!i){
   const uint32_t *entries;static const uint32_t a[]={0,0x173e60,0x173ec0,0x1741e8},b[]={0,0x1793d0,0x179470,0x179798},c[]={0,0x17a180,0x17a1e0,0x17a508};static const uint32_t d[]={0,0x17ca90,0x17caf0,0x17ce18};static const uint32_t e[]={0,0x181c98,0x181cf8,0x182020};entries=kind==0x42e?e:kind==0x410?a:kind==0x41a?c:kind==0x41f?d:b;
   C(!o->view.bytes[0x2f4]);
   check_prop_hit_wait(&factory,o,&q,&work,&runtime,&env,0x654,kind==0x419);
   for(unsigned state=2;state<=3;state++){
    gh_om_frame_state denied={0};o->view.bytes[0x2f4]=(uint8_t)state;
    C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));
    /* The fixture omits effect and sound callbacks. A real 42E must
     * enter those callbacks only with a registered owner. */
    uint32_t boundary = entries[state];
    if (kind == 0x42e) {
      C(gh_om42e_r703_break_factory(m) == (state >= 2 ? &factory : NULL));
      if (state == 2)
        boundary = 0x306838;
      if (state == 3)
        boundary = 0x2cbe18;
    }
    C(gh_om_frame_move(&denied, &factory, &q, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
          GH_OBJSTEP_UNSUPPORTED &&
      frontier == boundary && !denied.complete && denied.phase == 2);
   }
   o->view.bytes[0x2f4]=0;
   const uint32_t saved=w(o->view.bytes+0x5b0),physics=saved|4u;memcpy(o->view.bytes+0x5b0,&physics,4);
   gh_om_frame_state denied={0};C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c7e30&&!denied.complete);
   memcpy(o->view.bytes+0x5b0,&saved,4);
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  if(!i){C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&frame.phase==4&&!frame.complete);}
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R300 row%u tick%u Move%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R300 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 printf("PASS R%03X actual%u OL%X:originalrecords/realBshape/layers,2shape retries,3coldMove/object,6owner refusals/object,4unrecoveredstate refusals/missingactiveenv resume/fullmode3/zeroheap\n",room_id,count,kind&255);
}

static void check_round_props(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{check_round_props_room(disc,elf,elf_size,0x703,0x42e,8);check_round_props_room(disc,elf,elf_size,0x506,0x41f,12);check_round_props_room(disc,elf,elf_size,0x406,0x410,8);check_round_props_room(disc,elf,elf_size,0x800,0x410,6);check_round_props_room(disc,elf,elf_size,0x302,0x419,5);check_round_props_room(disc,elf,elf_size,0x305,0x419,3);check_round_props_room(disc,elf,elf_size,0x302,0x41a,3);check_round_props_room(disc,elf,elf_size,0x305,0x41a,2);}
