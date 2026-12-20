#include "game_om31f.h"
static void check_r404_31f(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 const unsigned room_id=0x404,expected=5;
 char path[32];snprintf(path,sizeof(path),"st4/r%03x.dat",room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size;uint8_t *file=load(disc,"om/om1f.dat",&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x31f,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x31f,file,file_size));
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
 size_t core_size;uint8_t*core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&frontier));
 gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&hitstate->random,.atan_coeff=envelope.atan_coeff};
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;

 unsigned count=0;
 for(unsigned row=0;row<placement.count;++row){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,row,&record));if(record.type!=0x31f)continue;C(row==16+count&&count<expected);
  if(!count){gh_om_placement_record bad=record;bad.type=0x41f;const size_t used=gh_heap_used(heap);C(gh_om_factory_create_record(&factory,&bad,&original)==GH_PLACE_UNSUPPORTED&&!factory.count&&!serial&&gh_heap_used(heap)==used);}
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);
  if(!count){C(status==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&factory.count==1&&factory.placement_pending==factory.objects);
   gh_om31f_state*pending=(gh_om31f_state*)factory.objects->initialization;C(pending->stage==9&&pending->common.stage==3&&pending->common.hitarea_created&&pending->attack_created&&pending->solid&&!pending->bank_registered);
   const size_t used=gh_heap_used(heap);const gh_game_mt mt=hitstate->random;for(unsigned retry=0;retry<2;++retry)C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x305758&&factory.count==1&&serial==1&&gh_heap_used(heap)==used&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
   init.effects=&fx;fx.random=NULL;C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x306528&&pending->stage==10&&pending->bank_registered&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
   const size_t at_fx=gh_heap_used(heap);for(unsigned retry=0;retry<2;++retry)C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x306528&&pending->stage==10&&gh_heap_used(heap)==at_fx&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
   fx.random=&hitstate->random;status=gh_om_factory_create_record(&factory,&record,&original);
  }
  if(status)fprintf(stderr,"R40431F row%u Init%d pc%X stage%u fxpc%X\n",row,status,factory.frontier,((gh_om31f_state*)factory.objects[count].initialization)->stage,((gh_om31f_state*)factory.objects[count].initialization)->init_effect.frontier);
  C(!status&&original&&!factory.placement_pending&&factory.count==count+1);gh_om_object*o=factory.objects+count;gh_om31f_state*t=(gh_om31f_state*)o->initialization;uint8_t*a=o->view.bytes;
  C(o->stage==7&&o->registered&&o->view.size==0xb30&&o->view.original_vtable214==0x424b68&&w(a+0x214)==0x424b68&&w(a+0x548)==0x00780078&&!w(a+0x2f4)&&t->stage==12&&t->bank_registered&&t->init_effect.complete&&t->init_effect.count==1&&gh_om31f_registered_owner(&t->common.model,NULL)==o);
  C(!w(a+0x600)&&!w(a+0x604)&&!w(a+0x608)&&!w(a+0x614)&&(w(a+0x250)&0x10000)&&(w(a+0x5b8)&0x1188)==0x1188&&!(w(a+0x5b8)&0x40));
  const gh_actor_part*p2,*p1;C(!gh_actor_model_part_at(&t->common.model,2,&p2)&&!gh_actor_model_part_at(&t->common.model,1,&p1)&&(w(p1->bytes+0x154)&0x18)==0x18);
  const uint8_t*node,*matrix;gh_collision_pair_shape shape;const uint32_t extent[]={0x40066667,0x40200000,0x40066667};
  for(unsigned k=0;k<2;++k){gh_hitarea_object*h=k?&t->common.hitarea:&t->attack;C(h->group==(k?2u:1u)&&h->bytes[0x48]==2&&!gh_hitarea_node_at(h,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==p2->bytes+0x80&&w(shape.record+0xe0)==4&&!memcmp(shape.record+0x1f0,extent,12));}
  C(t->attack.bytes[0x46]==0x54&&w(t->attack.bytes+0x4c)==9999&&(w(t->attack.bytes)&1));
  gh_actor_model*model=NULL;C(!gh_om_factory_model_at(&factory,o->handle,&model)&&model==&t->common.model);count++;
 }
 C(count==expected&&serial==5);gh_game_mt init_expected=before;uint32_t word;for(unsigned i=0;i<5;++i)C(!gh_game_mt_next_0030f348(&init_expected,&word));C(!memcmp(&init_expected,&hitstate->random,sizeof(init_expected)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<5;++i){gh_om_object*o=factory.objects+i;gh_om31f_state*t=(gh_om31f_state*)o->initialization;gh_actor_model*m=&t->common.model;gh_object_move_request q={.handle=o->handle,.original_entry=0x194480,.actor=o->view};
  for(unsigned neg=0;neg<6;++neg){gh_om_frame_state denied={0};gh_object_move_request bad=q;if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x194550;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;}
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;++tick){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status status=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(status)fprintf(stderr,"31F Move%u/%u status%d pc%X phase%u\n",i,tick,status,frontier,frame.phase);C(!status&&frame.complete&&!memcmp(&init_expected,&hitstate->random,sizeof(init_expected)));}
  /* State 1 now runs horizontal motion, a hold and the press. Reject
   * the first unassigned selector before movement or an MT draw. */
  const uint32_t saved=w(o->view.bytes+0x2f4);
  o->view.bytes[0x2f4]=1;o->view.bytes[0x2f5]=3;
  C(!gh_om_frame_next_call(&frame)&&gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1946e0&&!frame.complete);
  C(!memcmp(&init_expected,&hitstate->random,sizeof(init_expected)));
  memcpy(o->view.bytes+0x2f4,&saved,4);
 }
 /* A matching packet from a fresh invocation is not the retained Init producer. */
 gh_effect_create_call forged={0};gh_om_object*first=factory.objects;const gh_effect_create_request rq={1,1,&first->view,1,-1};C(!gh_effect_create_begin(&forged,&rq));gh_effect_create_bindings forged_fx=fx;forged_fx.model=&first->initialization->model;const uint32_t mask=w(emitters+0x26000);C(gh_game_effect_create_00306528(&forged,&forged_fx)==GH_EFFECT_UNSUPPORTED&&forged.frontier==0x303a30&&w(emitters+0x26000)==mask&&!memcmp(&init_expected,&hitstate->random,sizeof(init_expected)));
 const gh_esp_create_bindings children={.storage=storage,.random=&hitstate->random,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff,.actors=&tables};
 for(unsigned i=0;i<5;++i){gh_om_object*o=factory.objects+i;gh_effect_emitter_view source;C(!gh_effect_create_emitter_at(effects,i,&source)&&source.actor==&o->view&&gh_effect_registered_object_root_emitter_is_bound(effects,&source));
  gh_esp_create_call child={0};gh_effect_esp_view v;gh_effect_status status=gh_esp_create_begin_00300e30(&child,i,source.serial);if(!status)status=gh_game_esp_create_00300e30(&child,&children);if(status)fprintf(stderr,"31F ESP%u status%d pc%X stage%u\n",i,status,child.frontier,child.stage);
  C(!status&&child.complete&&child.allocated&&!gh_effect_create_esp_at(effects,child.slot,&v)&&v.type==0x26&&gh_effect_registered_object_esp_is_bound(effects,&v)&&w(v.payload+0x2b4)==2&&w(v.payload+0x2b0)==0x41f00000&&w(v.payload+0x2b8)==0x40400000&&w(v.payload+0x2bc)==0x42200000);
  gh_esp_update_call update={0};const gh_esp_update_bindings step={.storage=storage,.work=&work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.random=&hitstate->random};C(!gh_game_esp_update_002fbed0(&update,&step,child.slot,child.serial)&&update.complete);
  float position[3];C(!gh_effect_create_esp26_draw_source_002f9e80(effects,child.slot,child.serial,position,&frontier));
 }
 gh_game_mt child_expected=init_expected;for(unsigned i=0;i<5;++i)C(!gh_game_mt_next_0030f348(&child_expected,&word));C(!memcmp(&child_expected,&hitstate->random,sizeof(child_expected)));
 /* Host abort may not discard live original FX consumers. This does not
  * claim the as-yet unrecovered193FD8 gameplay destructor. */
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=storage};gh_om_object*retained=factory.objects;const uint32_t old_flags=w(retained->view.bytes+0x250),marked=old_flags|0xa0000002u;memcpy(retained->view.bytes+0x250,&marked,4);gh_om300_full_retirement frontier_only={0};C(gh_om_retire_entry(0x31f)==0x193fd8&&gh_om_retire_0030f8b0(&frontier_only,&rb,retained->handle)==GH_POOL_UNSUPPORTED&&frontier_only.frontier==0x193fd8&&retained->registered&&w(retained->view.bytes+0x214)==0x424b68);memcpy(retained->view.bytes+0x250,&old_flags,4);
 C(gh_om_factory_release(&factory)==GH_PLACE_BUSY&&factory.count==5&&factory.objects[0].registered);
 C(!gh_effect_create_begin_native_shutdown(effects)&&!gh_om_factory_release(&factory)&&gh_collision_solid_units_empty(&solids));
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(file);free(raw);
 puts("PASS R404 five real31F Init120/part2 dualboxes/solid/layers/177bank/trueEST1,3coldMove each/owner negatives/state1frontier,5ESP38InitMoveDrawsource/10MT/borrow-blockedhostcleanup/zeroheap");
}
