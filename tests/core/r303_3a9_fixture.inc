#include "game_om382.h"
/* Full R303 and R703 placement pages, including parked weapons. */
static void check_parked_page(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id)
{
 const unsigned expected=1,total=room_id==0x703?10:2;
 const unsigned weapon=room_id==0x703?0x3ab:0x3a9;
 const unsigned furniture=room_id==0x703?0x42f:0x417;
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
 size_t file_size;uint8_t *file=load(disc,room_id==0x703?"om/omab.dat":"om/oma9.dat",&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,weapon,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,weapon,file,file_size));
 size_t bench_size;uint8_t*bench=load(disc,room_id==0x703?"ol/ol2f.dat":"ol/ol17.dat",&bench_size);
 C(!gh_game_objects_add_pinned_001fece0(global,furniture,bench,bench_size,&added)&&added&&!gh_game_objects_set_file_extent(global,furniture,bench,bench_size));
 uint8_t *drums=NULL;
 if(room_id==0x703){size_t size;drums=load(disc,"ol/ol2e.dat",&size);
  C(!gh_game_objects_add_pinned_001fece0(global,0x42e,drums,size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x42e,drums,size));
 }
 gh_boot_work work={0};work.room=(int16_t)room_id;gh_game_math_globals math={0};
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
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,total));const gh_game_mt before=hitstate->random;
 C(placement.count==total&&placement.version==3);
 gh_om_scene_placements native={0};
 C(!gh_om_scene_bind_native_001c3cb8(&native,&oms,&factory,&original)&&original&&native.cursor==total&&native.created==total&&!native.skipped&&factory.count==total&&serial==total);
 const size_t stable_heap=gh_heap_used(heap);C(!gh_om_scene_bind_native_001c3cb8(&native,&oms,&factory,&original)&&original&&factory.count==total&&serial==total&&gh_heap_used(heap)==stable_heap);
 for(unsigned i=0;i+2<total;i++)C(factory.objects[i].source.type==0x42e);
 C(factory.objects[total-2].source.type==furniture&&factory.objects[total-1].source.type==weapon);
 unsigned rows[32],count=0;
 for(unsigned index=0;index<placement.count;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=weapon)continue;
  C(count<expected);rows[count]=index;
  gh_om_object *o=factory.objects+index;gh_om382_state *s=(gh_om382_state*)o->initialization;uint8_t *a=o->view.bytes;

  C(gh_om_registered_model_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==0x790&&o->view.original_vtable214==0x42aa98&&w(a+0x214)==0x42aa98&&s->common.stage==6&&s->hit_phase==6&&s->hit_owned==3&&w(a+0x2f4)==0x30000&&w(a+0x668)==(weapon==0x3ab?60u:90u)&&!w(a+0x600)&&!w(a+0x604)&&!w(a+0x630)&&!a[0x688]&&!w(a+0x68c));
  const gh_actor_part *part;C(!gh_actor_model_part_at(&s->common.model,0,&part));
  for(unsigned h=0;h<2;h++){
   const uint8_t *node,*matrix;gh_collision_pair_shape sphere;
   C(s->hit[h].group==1&&s->hit[h].bytes[0x48]==1-h&&!gh_hitarea_node_at(s->hit+h,0,&node,&sphere)&&!gh_collision_pair_shape_source_matrix(&sphere,&matrix)&&matrix==part->bytes+0x80&&w(sphere.record+0xe0)==0&&!(w(sphere.record)&2)&&w(sphere.record+0x1f0)==(h?0x3ecccccd:0x3e99999a));
  }
  C(s->hit[1].bytes[0x46]==0x2f&&w(s->hit[1].bytes+0x4c)==50&&w(s->hit[1].bytes+0x40)==UINT32_MAX);
  count++;
 }
 C(count==expected&&serial==total&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+rows[i];gh_actor_model *m=&((gh_om382_state*)o->initialization)->common.model;
  gh_object_move_request q={.handle=o->handle,.original_entry=0x1c9860,.actor=o->view};
  for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x18c370;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  const gh_title_player_view *view=&o->view;uint8_t pose[24];memcpy(pose,view->alias_f0,12);memcpy(pose+12,view->bytes+0x100,12);
  if(!i){
   o->view.bytes[0x2f6]=4;gh_om_frame_state denied={0};C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));
   C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c9af0&&!denied.complete);
   o->view.bytes[0x2f6]=3;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R%03X row%u tick%u Move%d pc%X phase%u special%u\n",room_id,rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before))&&w(view->bytes+0x2f4)==0x30000&&view->bytes[0x664]==1&&view->bytes[0x665]==1&&!memcmp(pose,view->alias_f0,12)&&!memcmp(pose+12,view->bytes+0x100,12));
   gh_om382_state *s=(gh_om382_state*)o->initialization;C(!s->hit[0].bytes[0x46]&&!s->hit[1].bytes[0x46]&&!w(s->hit[0].bytes+0x4c)&&!w(s->hit[1].bytes+0x4c));
  }
 }
 /* Exercise every companion row on the same factory and scene tables. */
 for(unsigned i=0;i+1<total;i++){
  gh_om_object *actor=factory.objects+i;
  const uint32_t entry=i+2<total?0x181ae8:room_id==0x703?0x182818:0x178cc0;
  gh_object_move_request request={.handle=actor->handle,.original_entry=entry,.actor=actor->view};
  gh_om_frame_state frame={0};
  C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;++tick){
   if(tick)C(!gh_om_frame_next_call(&frame));
   C(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   C(frame.complete&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
 }
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,
  .effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
 for(unsigned i=0;i<total;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R%03X row%u retire%d pc%X prefix%u full%u\n",room_id,i,status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(file);free(bench);free(drums);free(raw);
 printf("PASS R%03X full %u-row OMS, parked %X, native placement, retry, three moves, retirement, empty heap\n",room_id,total,weapon);
}
static void check_r303_3a9(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 check_parked_page(disc,elf,elf_size,0x303);
 check_parked_page(disc,elf,elf_size,0x703);
}
