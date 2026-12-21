#include "game_om382.h"
#include "game_room_death_dispatch.h"
#include "game_effect_node.h"
static uint32_t r600_3ae_clock(void*p){return ++*(uint32_t*)p;}
static void check_r600_3ae_room(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id,int late_exit)
{
 const unsigned kind=0x3ae,expected=2;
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
 char object_path[32];snprintf(object_path,sizeof(object_path),"om/om%02x.dat",kind&255);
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
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));


 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);C(effects&&esp&&emitters);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,&room));
 /* Isolated object-effect component: no room SSD groups requested. */effects->cached408=0;
 gh_effect_create_bindings fx={.storage={effects,esp,emitters,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&hitstate->random};
 const uint32_t one=0x3f800000;memcpy((uint8_t*)&work+0x574,&one,4);gh_game_mt expected_random=hitstate->random;unsigned count=0;gh_om_placement_record row;
 for(unsigned i=0;i<placement.count;i++){
  C(!gh_om_scene_record_at(&placement,i,&row));if(row.type!=kind)continue;
  if(!count){
   gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);fprintf(stderr,"OM3AE first room%X Init%d PC%X detail%X count%zu\n",room_id,e,factory.frontier,factory.detail,factory.count);C(e==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&!factory.count);
   gh_om_object *o=factory.objects;gh_om382_state *state=(gh_om382_state*)o->initialization;C(o->stage==4&&o->registered&&state->common.stage==5&&state->pod_stage==1&&!state->pod_registered&&state->hit_phase==6&&state->hit_owned==3);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&state->common.stage==5&&state->hit_phase==6&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&expected_random,&hitstate->random,sizeof(expected_random)));
  }
  init.effects=&fx;gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);
  if(e)fprintf(stderr,"OM3AE room%X row%u Init%d pc%X detail%X\n",room_id,i,e,factory.frontier,factory.detail);
  C(!e&&original&&factory.count==++count);gh_om_object*o=factory.objects+count-1;gh_om382_state *state=(gh_om382_state*)o->initialization;gh_actor_model*m=&state->common.model;uint8_t *p=o->view.bytes;
  uint32_t draw;C(!gh_game_mt_next_0030f348(&expected_random,&draw)&&!gh_game_mt_next_0030f348(&expected_random,&draw)&&!memcmp(&expected_random,&hitstate->random,sizeof(expected_random)));
  C(o->source.index==(room_id==0x600?count-1:count+13)&&o->view.size==0x790&&o->view.original_vtable214==0x42aa98&&w(p+0x214)==0x42aa98&&m->part_count>4&&m->ready&&m->parts_ready&&gh_om_registered_model_owner(m,NULL)==o&&state->common.stage==6&&state->pod_stage==3&&state->pod_registered&&state->pod_effect.complete&&state->pod_effect.count==2&&state->pod_effect.row==2&&state->pod_effect.request.mode==8&&w(p+0x668)==60&&w(p+0x2f4)==0x00030000&&!w(p+0x600)&&!w(p+0x604)&&!w(p+0x630)&&!p[0x688]&&!w(p+0x68c)&&!(w(p+0x5b8)&0x40));
  for(unsigned n=0;n<2;n++){const uint8_t*node,*matrix;gh_collision_pair_shape shape;C(state->hit[n].bytes&&!gh_hitarea_node_at(state->hit+n,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==m->parts[0].bytes+0x80&&w(shape.record+0x1f0)==(n?0x3ecccccd:0x3e99999a));}
  fprintf(stderr,"OM3AE real room%X row%u parts%u meshes%u two206 emitters MT%u\n",room_id,i,m->part_count,m->script.mesh_count,hitstate->random.index);
 }
 C(count==2);const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned n=0;n<count;n++){
  gh_om_object *o=factory.objects+n;gh_actor_model*m=&o->initialization->model;gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1c9860};
  for(unsigned bad=0;bad<6;bad++){gh_om_frame_state denied={0};gh_object_move_request changed=q;
   if(!bad)o->resource.source.generation++;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)m->native_identity=NULL;if(bad==3)o->view.bytes[0x2fe]^=1;if(bad==4)changed.original_entry+=8;if(bad==5)changed.handle++;
   C(gh_om_frame_move(&denied,&factory,&changed,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(!bad)o->resource.source.generation--;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)m->native_identity=m;if(bad==3)o->view.bytes[0x2fe]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"OM3AE coldMove%d PC%X phase%u special%u\n",e,frontier,frame.phase,frame.special_phase);C(!e&&frame.complete&&o->view.bytes[0x664]==1&&o->view.bytes[0x665]==1&&w(o->view.bytes+0x2f4)==0x00030000&&!memcmp(&expected_random,&hitstate->random,sizeof(expected_random)));}
 }
 gh_game_world_light *world_light=calloc(1,sizeof(*world_light));C(world_light&&!gh_game_world_light_construct_002d6d80(world_light)&&!gh_game_world_light_initialize_with_heap_002d6f40(world_light,&room,heap));gh_effects_frame_globals globals={0};gh_camera_envelope angles={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&angles,elf,elf_size,&frontier));
 globals.world_light=world_light;gh_effects_frame_bindings update={.storage=fx.storage,.work=&work,.init=hitstate,.current_player=&player,.globals=&globals,.atan_coeff=angles.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 gh_game_scene_aux profile={0};uint32_t clock=0;update.profile=&profile;update.clock=r600_3ae_clock;update.clock_context=&clock;
 gh_game_effects_frame frame={0};gh_effect_status effect_status=GH_EFFECT_OK;unsigned saw_sprite=0,saw_light=0,light_pause=0;
 globals.world_light=NULL;
 for(unsigned tick=0;tick<40;tick++){
  effect_status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(effect_status){
   C(!light_pause&&effect_status==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2e7750);
   const gh_game_mt paused=hitstate->random;const gh_esp_create_call pending=frame.esp_call;
   for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&update)==effect_status&&frame.frontier==0x2e7750&&!memcmp(&paused,&hitstate->random,sizeof(paused))&&!memcmp(&pending,&frame.esp_call,sizeof(pending)));
   globals.world_light=world_light;light_pause=1;
   C(!gh_game_effects_frame_update_0030f228(&frame,&update));effect_status=GH_EFFECT_OK;
  }
  for(unsigned slot=0;slot<1024;slot++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||!v.initialized||w(v.payload+0x23a)!=0x00010206)continue;
   C(gh_effect_registered_object_esp_is_bound(effects,&v));
   gh_effect_esp_view wrong=v;wrong.serial++;C(!gh_effect_registered_object_esp_is_bound(effects,&wrong));
   if(!v.type)saw_sprite++;
   if(v.type==5){
    saw_light++;const uint8_t *light=gh_game_world_light_find_owned_002d9038(world_light,200,v.actor->bytes);
    C(light&&w(light)==0x00c80001&&w(light+0x58)==0xc0000000&&!v.payload[0x2ca]&&v.payload[0x2cd]==1&&v.payload[0x2c4]==1&&v.payload[0x2c5]==1&&v.payload[0x2cf]==0xff&&w(v.payload+0x2b8)==0x3df5c28f);
    float position[4];C(!gh_effect_node_world_position_native(effects,0,slot,v.serial,position,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!memcmp(light+0x10,position,12)&&!memcmp(v.payload+0x370,position,12));
   }
  }
 }
 C(light_pause&&saw_sprite&&saw_light);
 fprintf(stderr,"OM3AE FXframe status%d PC%X stage%u emitter%u/%u esp%u MT%u\n",effect_status,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,hitstate->random.index);C(!effect_status&&!frame.stage);
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=fx.storage};
 if(late_exit){
  gh_om_object *a=factory.objects,*b=a+1;
  const void *first=a->view.bytes,*second=b->view.bytes;
  C(gh_game_world_light_find_owned_002d9038(world_light,200,first)&&
    gh_game_world_light_find_owned_002d9038(world_light,200,second));
  for(unsigned n=0;n<count;n++){
   uint8_t *p=factory.objects[n].view.bytes+0x250;
   const uint32_t flags=w(p)|0xe0000002u;memcpy(p,&flags,4);
  }
  C(gh_effect_create_quiesce_actor_room_exit(effects,&a->view)==GH_EFFECT_UNSUPPORTED);
  unsigned sweep=0;C(!gh_game_effect_sweep_003062a8(&fx.storage,&sweep,0,-1,0,&frontier));
  const gh_game_mt mt=hitstate->random;
  int live=0;
  a->resource.source.generation++;
  C(gh_effect_create_quiesce_actor_room_exit(effects,&a->view)==GH_EFFECT_UNSUPPORTED&&
    !gh_effect_create_actor_has_live_refs(effects,&a->view,&live)&&live&&
    gh_game_world_light_find_owned_002d9038(world_light,200,first));
  a->resource.source.generation--;
  C(!gh_effect_create_quiesce_actor_room_exit(effects,&a->view)&&
    !gh_effect_create_actor_has_live_refs(effects,&a->view,&live)&&!live&&
    !gh_game_world_light_find_owned_002d9038(world_light,200,first)&&
    gh_game_world_light_find_owned_002d9038(world_light,200,second));
  gh_scene_meshes meshes={.pools=&pools,.heap=heap,.tables=&tables,.work=&work};
  gh_room_death_bindings death={.scroll_meshes=&meshes,.door=rb,.hitarea=hitstate,
   .pairs=&pairs,.dynamic=&dynamic,.effects=effects,.enemy={.effects=effects}};
  gh_room_death_dispatch retired={0};
  gh_room_pool_status status=gh_room_death_dispatch_0030f8b0(&retired,&death);
  if(status)fprintf(stderr,"OM3AE late quit %d pc %X kind %X\n",status,retired.frontier,retired.retiring_kind);
  C(!status&&!a->view.bytes&&!b->view.bytes&&!a->registered&&!b->registered&&
    !gh_game_world_light_find_owned_002d9038(world_light,200,second)&&
    !memcmp(&mt,&hitstate->random,sizeof(mt)));
 }else for(unsigned n=0;n<count;n++){
  gh_om_object*o=factory.objects+n;const void *identity=o->view.bytes;gh_om382_state *state=(gh_om382_state*)o->initialization;
  const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);
  C(e==GH_POOL_UNSUPPORTED&&retired.frontier==0x306200&&state->pod_registered&&state->common.model.ready);
  const gh_game_mt paused=hitstate->random;const size_t used=gh_heap_used(heap);const uint8_t cursor=retired.prefix.stage;
  for(unsigned retry=0;retry<2;retry++)C(gh_om_retire_0030f8b0(&retired,&rb,o->handle)==e&&retired.frontier==0x306200&&retired.prefix.stage==cursor&&state->pod_registered&&state->common.model.ready&&gh_heap_used(heap)==used&&!memcmp(&paused,&hitstate->random,sizeof(paused)));
  unsigned drain=0;
  while(e&&drain++<100){
   effect_status=gh_game_effects_frame_update_0030f228(&frame,&update);
   if(effect_status)fprintf(stderr,"OM3AE drainFX%d PC%X\n",effect_status,frame.frontier);
   C(!effect_status);e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);
   if(e)C(retired.frontier==0x306200&&state->pod_registered&&state->common.model.ready);
  }
  if(e)fprintf(stderr,"OM3AE retire%d PC%X prefix%u stage%u\n",e,retired.frontier,retired.prefix.stage,retired.stage);
  C(!e&&drain<100&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&!gh_game_world_light_find_owned_002d9038(world_light,200,identity));
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_world_light_release_presets(world_light));free(world_light);C(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);puts("PASS true OM3AE constructors/shared2sphere/60durability/206Init/two rooms coldMove/FX/mode3/heap0");
}
static void check_r600_3ae(gh_disc*disc,const uint8_t*elf,size_t bytes){
 for(int quit=0;quit<2;quit++){
  check_r600_3ae_room(disc,elf,bytes,0x600,quit);
  check_r600_3ae_room(disc,elf,bytes,0x604,quit);
 }
}
