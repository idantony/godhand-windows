static gh_object_step_status r205_b5_detach(void *raw,gh_actor_model *model,uint32_t *pc)
{*pc=0;gh_voice_status e=gh_se_voice_detach_actor_002ce488(raw,model);if(e){*pc=gh_se_voice_frontier(raw);return GH_OBJSTEP_CALLEE;}return GH_OBJSTEP_OK;}
static void check_r205_3b5(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 size_t rn;uint8_t *raw=load(disc,"st2/r205.dat",&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x205,&state)&&!gh_room_state_select_002bebc8(&prepare,0x205,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x3b5};const char *paths[]={"om/omb5.dat"};
 uint8_t *files[4];size_t sizes[4];for(unsigned i=0;i<1;i++){int added;files[i]=load(disc,paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],sizes[i]));}
 gh_boot_work work={0};work.room=0x205;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&nonnull,&frontier)&&nonnull);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 uint32_t fog=0x123456;uint8_t serial=0;gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,9));
 const gh_game_mt before=hitstate->random;
 for(unsigned i=0;i<3;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,15+i,&row)&&row.type==0x3b5);
  if(!i){
   C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.placement_pending==factory.objects&&factory.count==1);
   gh_om3b5_state *pending=(gh_om3b5_state*)factory.objects[0].initialization;C(pending&&pending->stage==1&&factory.runtime_pending==pending->create&&pending->create[0].object&&pending->create[0].object->stage==2);
   const size_t used=gh_heap_used(heap);const uint8_t serial_before=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.count==1&&gh_heap_used(heap)==used&&serial==serial_before&&!memcmp(&before,&hitstate->random,sizeof(before)));
   int added;files[1]=load(disc,"om/omb6.dat",sizes+1);C(!gh_game_objects_add_pinned_001fece0(global,0x3b6,files[1],sizes[1],&added)&&added&&!gh_game_objects_set_file_extent(global,0x3b6,files[1],sizes[1]));
  }
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R205 B5 row%u Init%d pc%X count%zu detail%X\n",15+i,status,factory.frontier,factory.count,factory.detail);
  C(!status&&original&&factory.count==3*(i+1)&&!factory.placement_pending&&!factory.runtime_pending);
  gh_om_object *o=factory.objects+3*i;gh_om3b5_state *s=(gh_om3b5_state*)o->initialization;
  C(o->stage==7&&o->view.size==0x860&&s->stage==8&&s->common.stage==3&&w(o->view.bytes+0x548)==0xa000au&&gh_om3b5_registered_owner(&s->common.model,NULL)==o&&s->common.hitarea_created);
  for(unsigned j=0;j<2;j++){gh_om_object *child=s->children[j];C(child==factory.objects+3*i+j+1&&child->stage==4&&child->runtime_kind==0x3b6&&child->view.size==0x630&&((gh_om3b5_state*)child->initialization)->stage==8&&gh_om3b5_registered_owner(&child->initialization->model,NULL)==child);
   C(child->initialization->catapult_attack_created&&child->initialization->catapult_attack.bytes[0x46]==0x41&&w(child->initialization->catapult_attack.bytes+0x4c)==20&&!w(child->view.bytes+0x62c));}
 }
 C(serial==9&&!memcmp(&before,&hitstate->random,sizeof(before)));
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;gh_se_voice_engine *voices=NULL;int32_t audio_error=0;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_output_create(&output,&audio_error)&&!gh_audio_output_set_gain(output,0));
 const gh_se_mix mix={.se_level_q8=0x7f00,.dsp_policy=GH_SE_DSP_NATIVE_LINEAR_REFERENCE};C(!gh_se_voice_create(registry,output,&mix,&voices));
 const float rate=1;gh_om_frame_runtime runtime={.context=voices,.remove_sound=r205_b5_detach,.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
 for(unsigned i=0;i<9;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&o->initialization->model;
  gh_object_move_request q={.handle=o->handle,.original_entry=o->runtime_created?0x1b6968:0x1b5a58,.actor=o->view};
  for(unsigned neg=0;neg<5;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  if(!i){C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&o->view.bytes[0x2f7]==1);}
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){
   if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R205 B%X object%u tick%u Move%d pc%X phase%u special%u\n",o->runtime_created?0x6:0x5,i,tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
  if(o->runtime_created)C(o->view.bytes[0x2f5]==1&&w(o->view.bytes+0x628)%65536==40&&!memcmp(o->view.alias_f0,o->view.bytes+0x600,12));
  else C(o->view.bytes[0x2f7]==1);
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,
  .effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
 for(unsigned i=0;i<9;i++){
  gh_om_object *o=factory.objects+i;
  if(o->runtime_created){gh_om_frame_state removal={0};gh_object_move_request q={.handle=o->handle,.original_entry=0x1b6968,.actor=o->view};
   C(o->view.bytes[0x2f4]==1&&!gh_om_frame_bind_runtime(&removal,&runtime)&&!gh_om_frame_bind_environment(&removal,&env));
   C(!gh_om_frame_move(&removal,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&removal.complete&&(w(o->view.bytes+0x250)&0x80000002u)==0x80000002u);
  }
  const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);
  if(status)fprintf(stderr,"R205 object%u retire%d pc%X prefix%u full%u\n",i,status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
  if(i%3==0)C(factory.objects[i+1].view.bytes[0x2f4]==1&&factory.objects[i+2].view.bytes[0x2f4]==1);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&foreign.bytes[0x4a]);
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(files[0]);free(files[1]);free(raw);
 puts("PASS R205 actual3 B5 OMS+6 realB6 children: nestedmissingresource retries/completeInit,27 coldMove calls/45 owner refusals,original parent-child release/fullmode3; no combat/effect claim");
}
