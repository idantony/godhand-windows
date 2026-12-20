#include "game_room_death_dispatch.h"
static uint32_t r409_clock(void *p){return ++*(uint32_t*)p;}
static void r409_put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
/* Genuine R409 all sixteen original OMS, including the two OL25 owners.
 * Active27D:1 uses original part0 sprites and the real360-frame or8-frame
 * room update before actual Quit mode2 and the registered30F8B0 dispatcher. */
static void check_r409_425_case(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned duration)
{
 const unsigned room_id=0x409,kind=0x425,expected=16;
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
 size_t a_bytes,b_bytes;uint8_t *om0a=load(disc,"om/om0a.dat",&a_bytes),*om3f=load(disc,"om/om3f.dat",&b_bytes);
 C(!gh_game_objects_add_pinned_001fece0(global,0x30a,om0a,a_bytes,&added)&&added&&!gh_game_objects_set_file_extent(global,0x30a,om0a,a_bytes)&&
   !gh_game_objects_add_pinned_001fece0(global,0x33f,om3f,b_bytes,&added)&&added&&!gh_game_objects_set_file_extent(global,0x33f,om3f,b_bytes));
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
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);C(effects&&esp&&emitters);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,&room));
 gh_effect_create_bindings fx={.storage={effects,esp,emitters,0x100180,0x26060,NULL,NULL},.work=&work,.random=&hitstate->random};
 gh_om_placement_record row;
 for(unsigned j=0;j<14;j++){C(!gh_om_scene_record_at(&placement,j,&row)&&row.type==(j<9?0x30au:0x33fu)&&!gh_om_factory_create_record(&factory,&row,&original)&&original);}
 C(!gh_om_scene_record_at(&placement,14,&row)&&row.type==kind);
 gh_scene_placement_status first=gh_om_factory_create_record(&factory,&row,&original);fprintf(stderr,"OL25 first st%d pc%X detail%X count%zu pending%p\n",first,factory.frontier,factory.detail,factory.count,(void*)factory.placement_pending);C(first==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758);
 gh_om_object *o=factory.placement_pending;C(o&&o->source.index==14&&o->view.size==0x600&&o->view.original_vtable214==0x422240);
 gh_ol25_state *s=(gh_ol25_state*)o->initialization;C(s->stage==1&&s->common.stage==3&&s->common.model.ready&&!s->bank_registered);
 for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&s->stage==1);
 init.effects=&fx;
 gh_game_mt foreign_random=hitstate->random;fx.random=&foreign_random;
 C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&!s->bank_registered);fx.random=&hitstate->random;
 gh_scene_placement_status active=gh_om_factory_create_record(&factory,&row,&original);
 fprintf(stderr,"OL25 active Init status%d PC%X stage%u row%u count%u effectStage%u MT%u\n",active,factory.frontier,s->stage,s->effect.row,s->effect.count,s->effect.stage,hitstate->random.index);
 C(!active&&original&&s->bank_registered&&s->stage==3&&s->effect.complete&&s->effect.count==15&&s->effect.row==15);
 const gh_game_mt once=hitstate->random;const size_t used=gh_heap_used(heap);const uint8_t used_serial=serial;
 C(!gh_ol25_initialize_0017ec98(s,o,&init,&original)&&original&&gh_heap_used(heap)==used&&serial==used_serial&&!memcmp(&once,&hitstate->random,sizeof(once)));
 /* The actual active Init is followed by complete original Move invocations,
  * before the independent effects-frame frontier is inspected. */
 gh_object_move_request actual_move={.handle=o->handle,.actor=o->view,.original_entry=0x17ed00};
 for(unsigned bad=0;bad<7;bad++){
  gh_om_frame_state denied={0};gh_object_move_request altered=actual_move;gh_actor_model *model=&s->common.model;
  if(!bad)o->resource.source.generation++;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)model->native_identity=NULL;
  if(bad==3)o->view.bytes[0x2fe]^=1;if(bad==4)altered.original_entry+=8;if(bad==5)altered.handle++;if(bad==6)s->resource.source.generation++;
  C(gh_om_frame_move(&denied,&factory,&altered,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
  if(!bad)o->resource.source.generation--;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)model->native_identity=model;if(bad==3)o->view.bytes[0x2fe]^=1;if(bad==6)s->resource.source.generation--;
 }
 gh_om_frame_state actual_frame={0};C(!gh_om_frame_bind_environment(&actual_frame,&env));
 for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&actual_frame));C(!gh_om_frame_move(&actual_frame,&factory,&actual_move,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&actual_frame.complete&&actual_frame.opacity_complete);}
 gh_effects_frame_globals globals={0};gh_camera_envelope angles={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&angles,elf,elf_size,&frontier));
 gh_effects_frame_bindings update={.storage=fx.storage,.work=&work,.init=hitstate,.current_player=&player,.globals=&globals,.atan_coeff=angles.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 gh_game_scene_aux profile={0};uint32_t clock=0;update.profile=&profile;update.clock=r409_clock;update.clock_context=&clock;
 /* Complete both original OL25 placements before continuously updating the
  * same real room/effect owners. No effects-disabled/system shortcut. */
 C(!gh_om_scene_record_at(&placement,15,&row)&&row.type==kind&&
   !gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==16);
 gh_effect_emitter_view origin;C(!gh_effect_create_emitter_at(effects,0,&origin)&&gh_effect_registered_object_emitter_is_bound(effects,&origin)&&origin.part==origin.model->parts);
 for(unsigned bad=0;bad<6;bad++){
  gh_effect_emitter_view changed=origin;gh_title_player_view copied=*origin.actor;
  if(!bad)changed.serial++;if(bad==1)changed.part=NULL;if(bad==2)changed.record.bytes++;if(bad==3)changed.model=NULL;
  if(bad==4)changed.actor=&copied;if(bad==5)changed.selector=&copied;
  C(!gh_effect_registered_object_emitter_is_bound(effects,&changed));
 }
 gh_effect_create_call rogue={0};C(!gh_effect_create_begin(&rogue,&s->effect.request));gh_effect_create_bindings forged=fx;forged.model=&s->common.model;
 const gh_game_mt unchanged=hitstate->random;C(gh_game_effect_create_00306528(&rogue,&forged)==GH_EFFECT_UNSUPPORTED&&rogue.frontier==0x303a30&&!memcmp(&unchanged,&hitstate->random,sizeof(unchanged)));
 gh_game_effects_frame frame={0};
 unsigned max_particles=0;
 for(unsigned tick=0;tick<duration;tick++){
  for(unsigned j=0;j<factory.count;j++){gh_om_object *object=factory.objects+j;gh_object_move_request q={.handle=object->handle,.original_entry=object->source.type==0x30a?0x18c370:object->source.type==0x33f?0x19f378:0x17ed00,.actor=object->view};gh_om_frame_state move={0};
   C(!gh_om_frame_bind_environment(&move,&env)&&!gh_om_frame_move(&move,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&move.complete);}
  if(!tick){
   /* The real first FX call pauses after its once-only elapsed-clock prefix.
    * Invalidating source ownership may not replay that prefix on retry. */
   gh_om_object *producer=factory.objects+14;producer->resource.source.generation++;
   C(!gh_effect_registered_object_emitter_is_bound(effects,&origin)&&gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&frame.emitter_stage==2);
   uint8_t *before_emit=malloc(0x26060),*before_esp=malloc(0x100180);C(before_emit&&before_esp);memcpy(before_emit,emitters,0x26060);memcpy(before_esp,esp,0x100180);const gh_game_mt paused=hitstate->random;
   for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&frame.emitter_stage==2&&
    !memcmp(before_emit,emitters,0x26060)&&!memcmp(before_esp,esp,0x100180)&&!memcmp(&paused,&hitstate->random,sizeof(paused)));
   producer->resource.source.generation--;free(before_emit);free(before_esp);C(gh_effect_registered_object_emitter_is_bound(effects,&origin));
  }
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(status)fprintf(stderr,"OL25 tick%u FX status%d PC%X stage%u emitter%u/%u ESP%u MT%u\n",tick,status,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,hitstate->random.index);
  C(!status&&!frame.stage);unsigned alive=0;for(unsigned k=0;k<1024;k++){gh_effect_esp_view particle;if(!gh_effect_create_esp_at(effects,k,&particle)&&particle.initialized)alive++;}if(alive>max_particles)max_particles=alive;
 }
 fprintf(stderr,"OL25 maxParticles%u MT%u\n",max_particles,hitstate->random.index);C(max_particles>0);
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=fx.storage};
 /* Actual Quit mode2 stops all producers before the late30F8B0 pass.
  * Exercise that registered dispatch while stopped particles still borrow
  * their original actor; do not wait for arbitrary natural expiry. */
 o=factory.objects+14;C(gh_effect_create_quiesce_actor_room_exit(effects,&o->view)==GH_EFFECT_ARGUMENT);
 const uint32_t flags=w(o->view.bytes+0x250);r409_put(o->view.bytes+0x250,flags|0xe0000002u);
 C(gh_effect_create_quiesce_actor_room_exit(effects,&o->view)==GH_EFFECT_UNSUPPORTED);r409_put(o->view.bytes+0x250,flags);
 unsigned sweep=0;C(!gh_game_effect_sweep_003062a8(&fx.storage,&sweep,0,-1,0,&frontier));
 gh_scene_meshes meshes={.pools=&pools,.heap=heap,.tables=&tables,.work=&work};
 gh_room_death_bindings death={.scroll_meshes=&meshes,.door=rb,.hitarea=hitstate,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.enemy={.effects=effects}};
 for(unsigned j=0;j<factory.count;j++){o=factory.objects+j;r409_put(o->view.bytes+0x250,w(o->view.bytes+0x250)|0xe0000002u);}
 gh_title_player_view short_view=factory.objects[14].view;short_view.size=0x5ff;
 C(gh_effect_create_quiesce_actor_room_exit(effects,&short_view)==GH_EFFECT_ARGUMENT);
 const uint32_t tag=w(emitters+0x18c);r409_put(emitters+0x18c,tag+0x10000);
 C(gh_effect_create_quiesce_actor_room_exit(effects,&factory.objects[14].view)==GH_EFFECT_UNSUPPORTED);r409_put(emitters+0x18c,tag);
 gh_room_death_dispatch retired={0};gh_room_pool_status status=gh_room_death_dispatch_0030f8b0(&retired,&death);
 if(status)fprintf(stderr,"OL25 lateQuit status%d PC%X kind%X cursor%u\n",status,retired.frontier,retired.retiring_kind,retired.scan.cursor);
 C(!status&&!pools.vectors[0].count&&!pools.vectors[3].count);
 for(unsigned j=0;j<factory.count;j++)C(!factory.objects[j].view.bytes&&!factory.objects[j].registered);
 C(!gh_om_factory_release_retired(&factory));gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));
 free(hitstate);free(effects);free(esp);free(emitters);free(core);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(om0a);free(om3f);free(raw);
 printf("PASS R409 real all16 OMS/2OL25 active27D:1/30emitters, %u complete room/effects frames, mode2 stop + registered lateQuit fullmode3/zeroheap\n",duration);
}

static void check_r409_425(gh_disc *disc,const uint8_t *elf,size_t bytes){check_r409_425_case(disc,elf,bytes,360);check_r409_425_case(disc,elf,bytes,8);}
