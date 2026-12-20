#include "game_om31f.h"
#include "game_room_death_dispatch.h"
static uint32_t r404_31f_effect_clock(void *raw){uint32_t *clock=raw;return ++*clock;}
static void check_r404_31f(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 for(unsigned cohort=0;cohort<2;cohort++){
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
 /* Full original FX frames, including the actual R404 region/ambient path.
  * The five real root26 creations draw5; the independent ambient stream
  * starts after those same5 draws, without an artificial Work skip flag. */
 work.canonical_rate574=1;C(!gh_effects_frame_set_speed_00292f38(&globals,hitstate,&globals.canonical_ratio_754c48,0x3f800000));
 gh_game_effects *baseline=calloc(1,sizeof(*baseline));uint8_t *baseline_esp=calloc(1,0x100180),*baseline_emitters=calloc(1,0x26060);gh_game_init_state *baseline_init=malloc(sizeof(*baseline_init));C(baseline&&baseline_esp&&baseline_emitters&&baseline_init);memcpy(baseline_init,hitstate,sizeof(*baseline_init));gh_game_mt root_expected=init_expected;for(unsigned i=0;i<5;i++)C(!gh_game_mt_next_0030f348(&root_expected,&word));baseline_init->random=root_expected;
 C(!gh_game_effects_initialize_00305a68(baseline,baseline_esp,0x100180,baseline_emitters,0x26060,core,core_size,&room));
 gh_effect_release_bindings baseline_storage={.effects=baseline,.esp=baseline_esp,.emitters=baseline_emitters,.esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=baseline};
 gh_effects_frame_globals baseline_globals=globals;gh_game_scene_aux baseline_profile={0},profile={0};uint32_t clock=0,baseline_clock=0;gh_game_effects_frame frame={0},baseline_frame={0};
 const gh_effects_frame_bindings frame_bind={.storage=storage,.work=&work,.init=hitstate,.current_player=&player,.globals=&globals,.profile=&profile,.clock=r404_31f_effect_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 gh_effects_frame_bindings baseline_bind=frame_bind;baseline_bind.storage=baseline_storage;baseline_bind.init=baseline_init;baseline_bind.globals=&baseline_globals;baseline_bind.profile=&baseline_profile;baseline_bind.clock_context=&baseline_clock;
 for(unsigned age=0;age<(cohort?6u:1u);age++){
  gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&frame_bind);if(e)fprintf(stderr,"31Fcleanup FX%u e%d pc%X stage%u emitter%u esp%u\n",age,e,frame.frontier,frame.stage,frame.emitter_index,frame.esp_index);C(!e);
  e=gh_game_effects_frame_update_0030f228(&baseline_frame,&baseline_bind);if(e)fprintf(stderr,"31Fbaseline FX%u e%d pc%X\n",age,e,baseline_frame.frontier);C(!e&&!memcmp(&hitstate->random,&baseline_init->random,sizeof(hitstate->random)));
 }
 unsigned root_slot[5];uint32_t root_serial[5],source_slot[5],source_serial[5];unsigned roots=0;
 for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||v.type!=0x26)continue;
  C(roots<5&&v.initialized&&v.actor&&v.actor==v.selector&&v.parent_emitter==-1&&gh_effect_registered_object_esp_is_bound(effects,&v)&&w(v.payload+0x2b4)==2&&w(v.payload+0x2b0)==0x41f00000&&w(v.payload+0x2b8)==0x40400000&&w(v.payload+0x2bc)==0x42200000);
  float position[3];C(!gh_effect_create_esp26_draw_source_002f9e80(effects,slot,v.serial,position,&frontier));
  root_slot[roots]=slot;root_serial[roots]=v.serial;source_slot[roots]=v.emitter_slot;source_serial[roots++]=v.emitter_serial;
 }C(roots==5);
 const gh_game_mt child_expected=hitstate->random;
 /* Actual State5 stop -> repeated death visits -> original193FD8.
  * No shutdown shortcut: paused root26s outlive their own emitter slots. */
 gh_audio_registry *registry=NULL;C(!gh_audio_registry_create(&registry));max_align_t audio_identity={0};gh_se_mix mix;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));gh_se_voice_engine *voices=NULL;C(!gh_se_voice_create(registry,(gh_audio_output*)&audio_identity,&mix,&voices));
 gh_scene_meshes meshes={.pools=&pools};gh_collision_scroll_mutation scroll={0};
 gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=storage};
 gh_room_death_bindings death_bind={.scroll_meshes=&meshes,.door=rb,.hitarea=hitstate,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.voices=voices,.enemy={.effects=effects}};
 gh_room_death_dispatch death={0};
 for(unsigned pass=0;pass<2;pass++)C(!gh_room_death_dispatch_0030f8b0(&death,&death_bind));
 C(gh_room_death_dispatch_0030f8b0(&death,&death_bind)==GH_POOL_UNSUPPORTED&&death.frontier==0x305b90&&factory.objects[0].registered);
 gh_om31f_state *first_state=(gh_om31f_state*)factory.objects[0].initialization;
 C(first_state->bank_registered&&first_state->attack_created&&first_state->common.hitarea_created&&!memcmp(&child_expected,&hitstate->random,sizeof(child_expected)));
 const uint32_t occupied=w(esp+0x100000);unsigned cursor=0;C(!gh_game_effect_sweep_003062a8(&storage,&cursor,0,-1,0,&frontier)&&!cursor&&w(esp+0x100000)==occupied);
 for(unsigned i=0;i<5;i++){gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,root_slot[i],&v)&&v.serial==root_serial[i]&&v.parent_emitter==-1&&(w(esp+0x100080+(root_slot[i]>>5)*4)&(UINT32_C(0x80000000)>>(root_slot[i]&31))));}
 unsigned expired=0,reused=0;
 for(unsigned i=0;i<5;i++){gh_effect_emitter_view source;const gh_effect_status e=gh_effect_create_emitter_at(effects,source_slot[i],&source);if(e||source.serial!=source_serial[i])expired++;if(!e&&source.serial!=source_serial[i])reused++;
  gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,root_slot[i],&v)&&v.serial==root_serial[i]&&gh_effect_registered_object_esp_is_bound(effects,&v));
 }C(expired==(cohort?5u:0u));printf("31F paused root26 source expired%u/reused%u through actual R404ambient\n",expired,reused);
 int live=0;C(!gh_effect_create_actor_has_live_refs(effects,&first->view,&live)&&live);
 /* Neither a stale receiver nor a linked/unknown native child can be swept. */
 first->resource.source.generation++;C(gh_effect_create_quiesce_actor_room_exit(effects,&first->view)==GH_EFFECT_UNSUPPORTED&&!gh_effect_create_actor_has_live_refs(effects,&first->view,&live)&&live);first->resource.source.generation--;
 gh_effect_esp_view badroot;C(!gh_effect_create_esp_at(effects,root_slot[0],&badroot));uint32_t token=1;memcpy(badroot.payload+4,&token,4);C(gh_effect_create_quiesce_actor_room_exit(effects,&first->view)==GH_EFFECT_UNSUPPORTED&&!gh_effect_create_actor_has_live_refs(effects,&first->view,&live)&&live);memset(badroot.payload+4,0,4);
 /* The genuine default614 isNULL; an unbound future collapse box stays strict. */
 memcpy(first->view.bytes+0x614,&token,4);C(gh_room_death_dispatch_0030f8b0(&death,&death_bind)==GH_POOL_UNSUPPORTED&&death.frontier==0x12ec58&&death.door.prefix.stage==2&&first_state->bank_registered&&!first_state->attack_created&&!first_state->common.hitarea_created);
 C(!gh_effect_create_actor_has_live_refs(effects,&first->view,&live)&&!live&&w(esp+0x100000)==occupied);memset(first->view.bytes+0x614,0,4);
 tables.actors_ready=0;C(gh_room_death_dispatch_0030f8b0(&death,&death_bind)==GH_POOL_UNSUPPORTED&&death.frontier==0x1331b8&&death.door.prefix.stage==3&&!first_state->bank_registered&&w(first->view.bytes+0x214)==0x428a20);
 unsigned bank_refs=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0x177)bank_refs=effects->resources[i].references;C(bank_refs==4);
 const size_t pause_heap=gh_heap_used(heap);const gh_game_mt pause_mt=hitstate->random;C(!gh_om31f_registered_owner(&first_state->common.model,NULL));
 first->resource.source.generation++;C(gh_room_death_dispatch_0030f8b0(&death,&death_bind)==GH_POOL_UNSUPPORTED&&death.door.prefix.stage==3&&gh_heap_used(heap)==pause_heap&&!memcmp(&pause_mt,&hitstate->random,sizeof(pause_mt)));first->resource.source.generation--;
 tables.actors_ready=1;gh_room_pool_status done=gh_room_death_dispatch_0030f8b0(&death,&death_bind);if(done)fprintf(stderr,"31F death%d pc%X handle%u prefix%u\n",done,death.frontier,death.blocked_handle,death.door.prefix.stage);C(!done&&!pools.vectors[0].count&&!pools.vectors[3].count&&gh_collision_solid_units_empty(&solids));
 for(unsigned i=0;i<5;i++){C(!factory.objects[i].registered&&!factory.objects[i].view.bytes);gh_effect_esp_view v;C(gh_effect_create_esp_at(effects,root_slot[i],&v)==GH_EFFECT_UNSUPPORTED);}
 for(unsigned i=0;i<64;i++)C(effects->resources[i].kind!=0x177||!effects->resources[i].references);
 C(w(esp+0x100000)==occupied&&!memcmp(&pause_mt,&hitstate->random,sizeof(pause_mt))&&!gh_room_death_dispatch_0030f8b0(&death,&death_bind));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 gh_effect_create_forget_on_owner_destroy(baseline);free(baseline);free(baseline_esp);free(baseline_emitters);free(baseline_init);
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(file);free(raw);
 puts("PASS R404 five real31F Init120/part2 dualboxes/solid/layers/177bank/trueEST1,3coldMove each/owner negatives/state1frontier,5ESP38InitMoveDrawsource/10ownMT+matchedAmbient/borrow-blocked/originalStop/expiredRoot/dispatch193FD8retry/fullretire/zeroheap");
 }
}
