static void check_ev26_release_roster(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 const authored_actor_case ec={0x26,0x602,13,9,1427488,15,"st6/r602.dat",
 {0x600,0x601,0x602,0x615,0x616,0x617,0x618,0x634,0x636,0x637,0x638,0x380,0x380},
 {0x600,0x601,0x602,0x615,0x616,0x617,0x618,0x634,0x636,0x637,0x638,0x380,0x253,0x100,0x101},
 {"el/el00.dat","el/el01.dat","el/el02.dat","el/el15.dat","el/el16.dat","el/el17.dat","el/el18.dat","el/el34.dat","el/el36.dat","el/el37.dat","el/el38.dat","om/om80.dat","em/em53.dat","pl/pl00.dat","pl/pl01.dat"}};
 const authored_actor_case *e=&ec;
 gh_heap *heap;CHECK(!gh_heap_create(64*1024*1024,&heap));
 gh_boot_work work={0};work.room=e->room;gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 size_t rn;uint8_t *room_data=load(disc,e->room_path,&rn);gh_bundle room;CHECK(!gh_bundle_open(room_data,rn,&room));
 gh_room_pools pools={0};CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 CHECK(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 uint8_t *files[20]={0};size_t sizes[20]={0};
 for(unsigned i=0;i<e->resource_count;i++){files[i]=load(disc,e->paths[i],sizes+i);int added=0;
  CHECK(!gh_game_objects_add_pinned_001fece0(global,e->kinds[i],files[i],sizes[i],&added)&&added&&
   !gh_game_objects_set_file_extent(global,e->kinds[i],files[i],sizes[i]));}
 gh_task_record32 records[4]={{0}};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads;CHECK(!gh_task_threads_create(&manager,&threads));
 uint8_t save[GH_CORE_SAVE_BYTES]={0},serial=0;uint32_t fog=0x123456;
 gh_event_actor_factory_bindings fb={.pools=&pools,.global_objects=global,.room_objects=local,.work=&work,.factory_serial=&serial,
  .resources={.dvd=&dvd,.heap=heap,.threads=threads},.packet_heap=heap,.fog_rgb=&fog};
 gh_game_title_player canonical={0};gh_game_player_factory parent={0};
 gh_player_factory_bindings pfb={.player=&canonical,.pools=&pools,.global_objects=global,.room_objects=local,
  .work=&work,.disc=disc,.save={save,sizeof(save)},.factory_serial=&serial};int original=0;
 CHECK(!gh_game_player_factory_create_0030fa98(&parent,&pfb,&original)&&original);
 gh_actor_model parent_model={0};gh_bundle pl;gh_bundle_entry md,tm;
 CHECK(!gh_bundle_open(files[e->resource_count-2],sizes[e->resource_count-2],&pl)&&!gh_bundle_find(&pl,"MD",0,&md)&&!gh_bundle_find(&pl,"TM3",0,&tm));
 CHECK(!gh_actor_model_bind_packet_inputs(&parent_model,heap,&fog)&&
  !gh_actor_model_initialize_00149738(&parent_model,&canonical.view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)&&original);
 gh_game_player_child child={0};gh_player_child_bindings jfb={.pools=&pools,.global_objects=global,.room_objects=local,
  .work=&work,.factory_serial=&serial,.resources=fb.resources};
 CHECK(!gh_game_player_child_create_0030fa98(&child,&jfb,&original)&&original);
 CHECK(!gh_actor_model_bind_packet_inputs(&child.model,heap,&fog));
 CHECK(gh_game_player_child_initialize_00100378(&child,&original)==GH_PLAYER_UNSUPPORTED&&child.frontier==0x100420&&child.model.ready);
 gh_player_child_attachment jacket_attachment={0};
 CHECK(!gh_game_player_child_attach_00100ed8(&jacket_attachment,&child,&parent,&parent_model,17,pfb.save));
 CHECK(jacket_attachment.attached&&parent_model.external_borrowers==1);
 const gh_title_player_view *player=&canonical.view;gh_game_player_child *jacket=&child;
 gh_player_child_attachment *attachment=&jacket_attachment;const uint8_t serial_before=serial;
 gh_game_event event={0};gh_game_event_config config={0};
 CHECK(!gh_game_event_from_elf(&event,elf,elf_bytes)&&!gh_game_event_config_from_elf(&config,elf,elf_bytes));
 gh_display_state display={0};gh_screen_fade fade={0};
 CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_event_play_start_bindings launch={.display=&display,.fade=&fade,.event=&event,.config=&config,.work=&work,.player=player,.elf=elf,.elf_bytes=elf_bytes};
 uint32_t frontier=0;gh_game_event_status launched=gh_game_event_play_start_00296458(&launch,e->event,&frontier);
 if(launched)fprintf(stderr,"EV2A PlayStart status%d pc%X config%X\n",launched,frontier,config.flags);
 CHECK(!launched&&!frontier&&event.fields.data_number==(int32_t)e->event);
 gh_event_module module={0};CHECK(!gh_game_event_module_begin_00297378(&module,&event,&work,&dvd,heap));
 int ready=0;for(unsigned i=0;i<64&&!ready;i++){CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&module,&ready));}CHECK(ready);
 gh_event_components components={0};CHECK(!gh_event_components_bind(&components,&module,elf,elf_bytes)&&!gh_event_components_construct_00297680(&components,e->event));
 gh_event_resource resource={0};CHECK(!gh_game_event_resource_begin_00297540(&resource,&event,&dvd,heap));
 ready=0;for(unsigned i=0;i<256&&!ready;i++){CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_resource_poll_002975d0(&resource,&ready));}
 CHECK(ready&&resource.loaded&&resource.file_bytes==e->bytes);
 gh_event_data_prefix data={0};CHECK(!gh_event_data_bind_prefix_002977e8(&data,&components,&resource,&frontier)&&!gh_event_actor_cuts_bind_00297864(&data,&frontier));
 CHECK(data.actor_count==e->actors&&data.camera_count==e->cuts);
 gh_event_actor_factory rows[14]={{0}};gh_event_actor_roster roster={0};CHECK(!gh_event_actor_roster_bind(&roster,&fb,rows,e->actors));
 gh_game_math_globals math={0};CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 authored_views views={&roster,&parent,&child};
 gh_event_actor_create creation={0};gh_event_weapon_slot weapon={.known=1};
 gh_event_actor_extra extra={0};gh_event_actor_extra_bindings eb={.factory=rows,.player=player,.child=jacket,.attachment=attachment,.weapon_slot=&weapon,
   .save={save,sizeof(save)},.roster=&roster,.creation=&creation,.math=&math,.boot_elf=elf,.boot_elf_size=elf_bytes};CHECK(!gh_event_actor_extra_bind(&extra,&eb));
 gh_event_actor_create_bindings cb={.components=&components,.data=&data,.heap=heap,.pools=&pools,.objects=global,.global_threads=threads,
  .save={save,sizeof(save)},.object_view=authored_view,.context=&views,.factory=gh_event_actor_roster_run,.factory_context=&roster,
  .initialize=gh_event_actor_roster_initialize,.extra=gh_event_actor_extra_run,.extra_context=&extra,.row_limit=e->actors,.finish=gh_event_actor_extra_finish,.room_enemy_slots=&rs};
 CHECK(!gh_event_actor_create_start_002979f0(&creation,&cb,&frontier));ready=0;
 for(unsigned i=0;i<256&&!ready;i++){
  CHECK(!gh_dvd_pump(&dvd)&&!gh_tasks_run_matching_002d52a0(&manager).status);
  gh_game_event_status status=gh_event_actor_create_task_status(&creation,&frontier);
  if(status)fprintf(stderr,"EV2A row%zu status%d pc%X REL%X\n",creation.actor_cursor,status,frontier,creation.frontier_rel);
  CHECK(!status&&!gh_event_actor_creation_poll_00297a68(&components,&ready));
 }
 fprintf(stderr,"EV26 create ready%d cursor%zu task%u serial%u before%u extra%u\n",ready,creation.actor_cursor,creation.task_live,serial,serial_before,extra.finish_stage);
 CHECK(ready&&creation.actor_cursor==e->actors&&!creation.task_live&&serial==serial_before+e->actors+1&&extra.finish_stage==2);
 for(unsigned i=0;i<e->actors;i++){
  gh_event_actor_factory *r=rows+i;const unsigned source=e->source[i];
  CHECK(r->kind==source&&r->handle==creation.actor_handles[i]&&r->init_stage==4&&r->model.ready&&r->model.native_identity==&r->model);
  CHECK((word(r->object.view.bytes+0x2fc)>>16)==source&&word(r->object.view.bytes+0x2d0)==(source>=0x300&&source<0x500?0x20000000u:0x800000u));
  const uint8_t *row;size_t cut;CHECK(!gh_event_actor_create_work_at(&creation,i,&row,&cut)&&word(row+0x40)==source&&word(row+4)==source);
  CHECK(row[8]==(i==12));
  unsigned index=0;while(index<e->resource_count&&e->kinds[index]!=source)index++;
  CHECK(index<e->resource_count&&r->resource.kind==source&&r->resource.bytes==files[index]);
  if(source==0x605)CHECK(word(row+0x30)==0x102&&jacket->model.external_parent==&r->model);
  if(source==0x63b)CHECK(r->object.view.bytes[0x4d8]&&word(r->object.view.bytes+0x4dc)==3);
  if(source==0x460)for(unsigned j=0;j<r->model.script.mesh_count;j++){const uint8_t *node;size_t mesh;CHECK(!gh_actor_model_node_at(&r->model,j,&node,&mesh));if(node[0x40c]>=0x40)CHECK(word(node+0x380)&1);}
 }
 gh_actor_motion motions[14]={{0}};const float rate=1;
 gh_event_actor_play play={0};gh_event_actor_play_bindings pb={.creation=&creation,.roster=&roster,.extra=&extra,.motions=motions,.motion_capacity=14,.rate=&rate};
 CHECK(!gh_event_actor_play_init_00001468(&play,&pb,&frontier));gh_event_component_view env;CHECK(!gh_event_component_at(&components,0,&env));
 for(unsigned frame=0;frame<3;frame++){
  float value=(float)frame;memcpy(env.bytes+0x14,&value,4);gh_game_event_status status=gh_event_actor_play_move_000014c8(&play,&pb,&frontier);
  if(status)fprintf(stderr,"EV2A frame%u row%zu status%d pc%X\n",frame,play.row,status,frontier);CHECK(!status);
 }
 CHECK(jacket->model.external_parent==&rows[0].model);
 size_t core_bytes;uint8_t*core=load(disc,"etc/core.dat",&core_bytes);gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(effects&&esp&&emit);
 CHECK(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,&room));
 CHECK(!gh_event_data_bind_tail_00297880(&data,&components,r202_nested_register,effects,&frontier));
 put_word(env.bytes+0x10,8);put_word(env.bytes+0x14,0);put_word(env.bytes+0x28,word(env.bytes+0x28)|1u);
 CHECK(!gh_event_actor_play_move_000014c8(&play,&pb,&frontier));
 gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);put_word((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_effects_frame_globals globals={0};gh_game_scene_tables scene={0};gh_camera_envelope envelope={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_scene_actors_0012e670(&scene,&room)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&frontier));
 const gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};shake_event_actors lookup={rows,e->actors,&creation};
 const gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&init->random,.event_actor=shake_event_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
 gh_effect_create_call call={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&call,8));gh_effect_status born=gh_game_effect_create_00306528(&call,&producer);if(born)fprintf(stderr,"EV26 create%d pc%X row%u\n",born,call.frontier,call.row);CHECK(!born&&call.complete&&!gh_effect_create_bind_trail_pools(effects,&pools));
 gh_game_scene_aux profile={0};uint32_t clock=0;const gh_effects_frame_bindings frame_bind={.storage=storage,.work=&work,.init=init,.current_player=player,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects_frame frame={0};
 for(unsigned i=0;i<4;i++){gh_effect_status st=gh_game_effects_frame_update_0030f228(&frame,&frame_bind);if(st)fprintf(stderr,"EV26 frame%u FX%d pc%X es%u ps%u\n",i,st,frame.frontier,frame.emitter_stage,frame.esp_stage);CHECK(!st);}
 const gh_title_player_view*el15=&rows[3].object.view;int borrowed=0;CHECK(!gh_effect_create_actor_has_live_refs(effects,el15,&borrowed)&&borrowed);
 const gh_game_mt before=init->random;CHECK(gh_effect_create_detach_stopped_event_effects(effects,el15,0x26)==GH_EFFECT_UNSUPPORTED&&!memcmp(&before,&init->random,sizeof(before)));
 gh_event_effect_play effect_play={0};CHECK(!gh_event_effect_init_00005000(&effect_play,&data,&config,&work,effects,&frontier));
 gh_event_effect_quit effect_quit={0};gh_game_event_status quit=gh_event_effect_quit_00005478(&effect_quit,&effect_play,&frame_bind,&frontier);if(quit)fprintf(stderr,"EV26 Quit%d pc%X stage%u\n",quit,frontier,effect_quit.stage);CHECK(!quit&&effect_quit.completed&&!effects->event_registered_41c);
 CHECK(!gh_effect_create_actor_has_live_refs(effects,el15,&borrowed)&&borrowed);
 CHECK(gh_effect_create_detach_stopped_event_effects(effects,el15,0x25)==GH_EFFECT_ARGUMENT);
 gh_effect_view original_group; /* The event resource stays owned until release-work. */
 gh_effect_emitter_view held={0};int got=0;
 for(unsigned i=0;i<256&&!got;i++)if(!gh_effect_create_emitter_at(effects,i,&held)&&held.actor==el15&&held.record.bytes){got=1;original_group=held.record;}
 const gh_game_mt after_quit=init->random;CHECK(got);uint8_t*bad=(uint8_t*)original_group.bytes;const uint8_t saved_byte=bad[0x2a0];bad[0x2a0]^=1;
 CHECK(gh_effect_create_detach_stopped_event_effects(effects,el15,0x26)==GH_EFFECT_UNSUPPORTED&&!memcmp(&after_quit,&init->random,sizeof(after_quit)));
 CHECK(!gh_effect_create_actor_has_live_refs(effects,el15,&borrowed)&&borrowed);bad[0x2a0]=saved_byte;

 gh_sound_control sound={.initialized=1,.recent_initialized=1};gh_event_actor_release release={0};
 gh_event_actor_release_bindings rb={.creation=&creation,.roster=&roster,.extra=&extra,.play=&play,.sound=&sound,.effects=effects};
 CHECK(!gh_event_actor_quit_00001588(&release,&rb,&frontier)&&!gh_event_actor_start_release_00297a88(&release,&frontier));
 int done=0;CHECK(!gh_event_actor_wait_release_00297aa8(&release,&done,&frontier)&&done&&!gh_event_actor_release_work_00297ad0(&release,&frontier));
 CHECK(pools.vectors[0].count==2&&pools.vectors[3].count==2&&!creation.work.pointer);
 CHECK(child.model.external_parent==&parent_model&&parent_model.external_borrowers==1);
 for(unsigned i=0;i<12;i++){gh_game_effects_frame f={0};gh_effect_status st=gh_game_effects_frame_update_0030f228(&f,&frame_bind);if(st)fprintf(stderr,"EV26 afterdelete FX%d pc%X\n",st,f.frontier);CHECK(!st);}
 for(unsigned i=0;i<1024;i++){if(!(word(esp+0x100000+(i>>5)*4)&(0x80000000u>>(i&31))))continue;gh_effect_esp_view v;CHECK(!gh_effect_create_esp_at(effects,i,&v));CHECK(word(v.payload+0x23a)!=0x90006u&&!v.actor&&!v.selector);}
 /* Independent room ambient from the real region refresh is left for
  * fixture host shutdown; the event nodes and actor borrows are gone. */
 CHECK(!gh_scene_actors_reset_0012e800(&scene));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);free(core);free(init);
 CHECK(!gh_event_actor_create_abort(&creation)&&!gh_event_actor_extra_abort(&extra)&&!gh_event_actor_roster_abort(&roster));
 gh_game_player_child_attachment_clear(&jacket_attachment);
 CHECK(!gh_game_player_child_release_prefix(&child)&&!gh_actor_model_release(&parent_model)&&!gh_game_player_factory_release_prefix(&parent));
 CHECK(!gh_task_threads_destroy(threads));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);CHECK(!gh_game_room_pools_release(&pools));
 CHECK(!gh_game_event_resource_abort(&resource)&&!gh_game_event_module_abort(&module)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 for(unsigned i=0;i<e->resource_count;i++)free(files[i]);free(room_data);
 puts("PASS EV26 real13 actors+EL53 accessory; cut9 EST7/4FXframes; exact-stop+whole-row negatives; originalEffectQuit/bank6 unregister; normal actor/model/resource/work release; event-only natural12FXframes and heap0 (independent room ambient uses host shutdown)");
}
