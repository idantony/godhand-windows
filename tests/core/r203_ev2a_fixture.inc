typedef struct {gh_event_actor_roster *roster;gh_game_player_factory *player;gh_game_player_child *child;} ev2a_views;
static gh_game_event_status ev2a_view(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{
 ev2a_views *v=opaque;
 if(handle==v->player->handle){*out=v->player->b.player->view;return GH_EVENT_OK;}
 if(handle==v->child->handle){*out=v->child->object.view;return GH_EVENT_OK;}
 return ev2c_view(v->roster,handle,out,frontier);
}
/* Real EV2A, EV2B and EV3A share the player attachments and pack resolver. */
static void check_room_enemy_event(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,int number)
{
 const int stage3=number==0x3a,outro=number==0x2b;
 const unsigned count=stage3?7:outro?9:8,first_enemy=stage3?5:3;
 gh_heap *heap;CHECK(!gh_heap_create(64*1024*1024,&heap));
 gh_boot_work work={0};work.room=stage3?0x303:0x203;gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 size_t rn;uint8_t *room_data=load(disc,stage3?"st3/r303.dat":"st2/r203.dat",&rn);gh_bundle room;CHECK(!gh_bundle_open(room_data,rn,&room));
 gh_room_pools pools={0};CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 CHECK(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const char *paths2[]={"el/el00.dat","el/el01.dat","el/el02.dat","em/em06.dat","om/om66.dat","om/om67.dat","pl/pl00.dat","pl/pl01.dat","om/om21.dat"};
 const unsigned kinds2[]={0x600,0x601,0x602,0x206,0x366,0x367,0x100,0x101,0x321};
 const char *paths3[]={"el/el00.dat","el/el01.dat","el/el02.dat","em/em78.dat","el/el5a.dat","el/el5d.dat","pl/pl00.dat","pl/pl01.dat","om/oma9.dat"};
 const unsigned kinds3[]={0x600,0x601,0x602,0x278,0x65a,0x65d,0x100,0x101,0x3a9};
 const unsigned *kinds=stage3?kinds3:kinds2;
 const char **paths=stage3?paths3:paths2;
 const unsigned resources=stage3||outro?9:8;
 uint8_t *files[9];size_t sizes[9];
 for(unsigned i=0;i<resources;i++){files[i]=load(disc,paths[i],sizes+i);int added=0;gh_game_objects *objects=i==3?local:global;
  CHECK(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(objects,kinds[i],files[i],sizes[i]));}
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
 CHECK(!gh_bundle_open(files[6],sizes[6],&pl)&&!gh_bundle_find(&pl,"MD",0,&md)&&!gh_bundle_find(&pl,"TM3",0,&tm));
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
 uint32_t frontier=0;gh_game_event_status launched=gh_game_event_play_start_00296458(&launch,number,&frontier);
 if(launched)fprintf(stderr,"EV%02X PlayStart status%d pc%X config%X\n",number,launched,frontier,config.flags);
 CHECK(!launched&&!frontier&&event.fields.data_number==number);
 gh_event_module module={0};CHECK(!gh_game_event_module_begin_00297378(&module,&event,&work,&dvd,heap));
 int ready=0;for(unsigned i=0;i<64&&!ready;i++){CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&module,&ready));}CHECK(ready);
 gh_event_components components={0};CHECK(!gh_event_components_bind(&components,&module,elf,elf_bytes)&&!gh_event_components_construct_00297680(&components,number));
 gh_event_resource resource={0};CHECK(!gh_game_event_resource_begin_00297540(&resource,&event,&dvd,heap));
 ready=0;for(unsigned i=0;i<256&&!ready;i++){CHECK(!gh_dvd_pump(&dvd)&&!gh_game_event_resource_poll_002975d0(&resource,&ready));}
 CHECK(ready&&resource.loaded&&resource.file_bytes==(stage3?474112u:outro?868016u:1049616u));
 gh_event_data_prefix data={0};CHECK(!gh_event_data_bind_prefix_002977e8(&data,&components,&resource,&frontier)&&!gh_event_actor_cuts_bind_00297864(&data,&frontier));
 CHECK(data.actor_count==count&&data.camera_count==(stage3?5:outro?6:8));
 const uint16_t source2[]={0x600,0x601,0x602,0x208,0x20b,0x21c,0x366,0x367},pack2[]={0x600,0x601,0x602,0x206,0x206,0x206,0x366,0x367};
 const uint16_t source3[]={0x600,0x601,0x602,0x65a,0x65d,0x278,0x3a9};
 const uint16_t outro_source[]={0x600,0x601,0x602,0x208,0x20b,0x21c,0x321,0x366,0x367};
 const uint16_t outro_pack[]={0x600,0x601,0x602,0x206,0x206,0x206,0x321,0x366,0x367};
 const unsigned outro_resource[]={0,1,2,3,3,3,8,4,5};
 const uint16_t *source=stage3?source3:outro?outro_source:source2,*pack=stage3?source3:outro?outro_pack:pack2;
 const unsigned occurrence[]={0,0,0,1,2,0,0,0};
 const unsigned resource3[]={0,1,2,4,5,3,8};
 for(unsigned i=0;i<count;i++){
  const uint8_t *info;CHECK(!gh_event_actor_info_at(&data,i,&info)&&!info[4]);
  if(i<3)continue;
  if(stage3){
   const int packed=i==5;
   CHECK(gh_event_actor_packed_enemy(number,i,source[i],0)==packed);
   CHECK(gh_event_actor_authored_source_kind(number,i,source[i],0)==!packed);
   for(unsigned bad=0;bad<3;bad++){
    unsigned id=source[i]^(bad==0),row=i+(bad==1),code=bad==2;
    CHECK(!gh_event_actor_packed_enemy(number,row,id,code)&&!gh_event_actor_authored_source_kind(number,row,id,code));
   }
   continue;
  }
  const int enemy=i<6;
  CHECK(enemy?gh_event_actor_packed_enemy(number,i,source[i],0):gh_event_actor_r203_prop(number,i,source[i],0));
  CHECK(!gh_event_actor_packed_enemy(0x29,i,source[i],0)&&!gh_event_actor_r203_prop(0x29,i,source[i],0));
  CHECK(!gh_event_actor_packed_enemy(number,i,source[i],1)&&!gh_event_actor_r203_prop(number,i,source[i],1));
  CHECK(!gh_event_actor_packed_enemy(number,i,source[i]^1,0)&&!gh_event_actor_r203_prop(number,i,source[i]^1,0));
  CHECK(!gh_event_actor_packed_enemy(number,i+8,source[i],0)&&!gh_event_actor_r203_prop(number,i+8,source[i],0));
 }
 gh_event_actor_factory rows[9]={{0}};gh_event_actor_roster roster={0};CHECK(!gh_event_actor_roster_bind(&roster,&fb,rows,count));
 /* Wrong selected pack/occurrence/resource must fail before any allocation. */
 for(unsigned i=first_enemy;i<6;i++)for(unsigned neg=0;neg<3;neg++){
  const uint8_t *info;CHECK(!gh_event_actor_info_at(&data,i,&info));
  gh_event_actor_create_request q={.info=info,.data=&data,.actor_index=i,.source_kind=source[i],.create_kind=pack[i],.resource_kind=pack[i],.create_argument=0xffff,.packed_resource=1,.pack_index=occurrence[i]};
  if(neg==0)q.pack_index^=1;if(neg==1)q.create_kind=0x2fe;if(neg==2)q.resource_kind=0x2fe;
  gh_event_actor_factory denied={0};CHECK(!gh_event_actor_factory_bind(&denied,&fb));const size_t before=gh_heap_used(heap);int nonnull=1;
  CHECK(gh_event_actor_factory_run(&denied,&q,&nonnull,&frontier)==GH_EVENT_UNSUPPORTED&&!nonnull&&!denied.stage&&gh_heap_used(heap)==before&&serial==serial_before);
 }
 gh_game_math_globals math={0};CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 ev2a_views views={&roster,&parent,&child};
 gh_event_actor_create creation={0};gh_event_weapon_slot weapon={.known=1};
 gh_event_actor_extra extra={0};gh_event_actor_extra_bindings eb={.factory=rows,.player=player,.child=jacket,.attachment=attachment,.weapon_slot=&weapon,
   .save={save,sizeof(save)},.roster=&roster,.creation=&creation,.math=&math,.boot_elf=elf,.boot_elf_size=elf_bytes};CHECK(!gh_event_actor_extra_bind(&extra,&eb));
 gh_event_actor_create_bindings cb={.components=&components,.data=&data,.heap=heap,.pools=&pools,.objects=global,.global_threads=threads,
  .save={save,sizeof(save)},.object_view=ev2a_view,.context=&views,.factory=gh_event_actor_roster_run,.factory_context=&roster,
  .initialize=gh_event_actor_roster_initialize,.extra=gh_event_actor_extra_run,.extra_context=&extra,.row_limit=count,.finish=gh_event_actor_extra_finish,.room_enemy_slots=&rs};
 CHECK(!gh_event_actor_create_start_002979f0(&creation,&cb,&frontier));ready=0;
 for(unsigned i=0;i<256&&!ready;i++){
  CHECK(!gh_dvd_pump(&dvd)&&!gh_tasks_run_matching_002d52a0(&manager).status);
  gh_game_event_status status=gh_event_actor_create_task_status(&creation,&frontier);
  if(status)fprintf(stderr,"EV%02X row%zu status%d pc%X REL%X\n",number,creation.actor_cursor,status,frontier,creation.frontier_rel);
  CHECK(!status&&!gh_event_actor_creation_poll_00297a68(&components,&ready));
 }
 CHECK(ready&&creation.actor_cursor==count&&!creation.task_live&&serial==serial_before+count&&extra.finish_stage==2);
 if(number==0x2a){
  size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);
  gh_game_effects *fx=calloc(1,sizeof(*fx));
  uint8_t *sprites=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  const size_t offset=word(data.data+0x1c);
  CHECK(core&&fx&&sprites&&emitters&&offset&&offset<data.bytes);
  CHECK(!gh_game_effects_initialize_00305a68(fx,sprites,0x100180,emitters,0x26060,core,cn,&room));
  CHECK(!gh_game_effects_register_event_002fa0b0(fx,data.data+offset,data.bytes-offset));
  for(unsigned group=2;group<=8;group+=6){
   gh_effect_view est;const unsigned count=group==2?3:4;
   CHECK(!gh_effect_est_at_00306030(fx,6,group,&est)&&est.size>=16+count*0x2f0&&word(est.bytes+4)==count);
   for(unsigned row=0;row<count;row++){
    const gh_effect_view record={est.bytes+16+row*0x2f0,0x2f0};
    const unsigned who=group==2&&row!=1?3:6;
    CHECK(gh_effect_event_part_is_bound(record,&rows[who].object.view,NULL));
    CHECK(!gh_effect_event_part_is_bound(record,&rows[9-who].object.view,NULL));
   }
  }
  free(emitters);free(sprites);free(fx);free(core);
 }
 for(unsigned i=0;i<count;i++){
  gh_event_actor_factory *r=rows+i;CHECK(r->kind==pack[i]&&r->handle==creation.actor_handles[i]&&r->init_stage==4&&r->model.ready&&r->model.native_identity==&r->model);
  CHECK((word(r->object.view.bytes+0x2fc)>>16)==source[i]&&word(r->object.view.bytes+0x2d0)==(i>=first_enemy&&i<6?0x40000000u:i>=6?0x20000000u:0x800000u));
  const uint8_t *row;size_t cut;CHECK(!gh_event_actor_create_work_at(&creation,i,&row,&cut)&&word(row+0x40)==pack[i]&&word(row+4)==source[i]);
  CHECK(r->resource.kind==pack[i]&&r->resource.bytes==files[stage3?resource3[i]:outro?outro_resource[i]:i<3?i:i<6?3:i-2]);
  if(!stage3&&i==5)CHECK(word(row+0x34)==0x21c&&(row[0x24]&8)&&r->object.view.bytes[0x2fa0]==1);
  if(!stage3&&i==(outro?7u:6u))CHECK(word(r->object.view.bytes+0x250)&0x40000u);
  if(i>=first_enemy&&i<6)CHECK(r->object.view.bytes[0x4d0]&&word(r->object.view.bytes+0x4d4)==occurrence[i]&&r->object.view.bytes[0x4d8]&&word(r->object.view.bytes+0x4dc)==3);
  else if(i>=6)for(unsigned j=0;j<r->model.script.mesh_count;j++){const uint8_t *node;size_t mesh;CHECK(!gh_actor_model_node_at(&r->model,j,&node,&mesh));if(node[0x40c]>=0x40)CHECK(word(node+0x380)&1);}
 }
 gh_actor_motion motions[9]={{0}};const float rate=1;
 gh_event_actor_play play={0};gh_event_actor_play_bindings pb={.creation=&creation,.roster=&roster,.extra=&extra,.motions=motions,.motion_capacity=count,.rate=&rate};
 CHECK(!gh_event_actor_play_init_00001468(&play,&pb,&frontier));gh_event_component_view env;CHECK(!gh_event_component_at(&components,0,&env));
 for(unsigned frame=0;frame<3;frame++){
  float value=(float)frame;memcpy(env.bytes+0x14,&value,4);gh_game_event_status status=gh_event_actor_play_move_000014c8(&play,&pb,&frontier);
  if(status)fprintf(stderr,"EV%02X frame%u row%zu status%d pc%X\n",number,frame,play.row,status,frontier);CHECK(!status);
 }
 CHECK(jacket->model.external_parent==&rows[0].model&&rows[0].model.external_borrowers==3);
 gh_sound_control sound={.initialized=1,.recent_initialized=1};gh_event_actor_release release={0};
 gh_event_actor_release_bindings rb={.creation=&creation,.roster=&roster,.extra=&extra,.play=&play,.sound=&sound};
 CHECK(!gh_event_actor_quit_00001588(&release,&rb,&frontier)&&!gh_event_actor_start_release_00297a88(&release,&frontier));
 int done=0;CHECK(!gh_event_actor_wait_release_00297aa8(&release,&done,&frontier)&&done&&!gh_event_actor_release_work_00297ad0(&release,&frontier));
 CHECK(pools.vectors[0].count==2&&pools.vectors[3].count==2&&!creation.work.pointer);
 CHECK(child.model.external_parent==&parent_model&&parent_model.external_borrowers==1);
 CHECK(!gh_event_actor_create_abort(&creation)&&!gh_event_actor_extra_abort(&extra)&&!gh_event_actor_roster_abort(&roster));
 gh_game_player_child_attachment_clear(&jacket_attachment);
 CHECK(!gh_game_player_child_release_prefix(&child)&&!gh_actor_model_release(&parent_model)&&!gh_game_player_factory_release_prefix(&parent));
 CHECK(!gh_task_threads_destroy(threads));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);CHECK(!gh_game_room_pools_release(&pools));
 CHECK(!gh_game_event_resource_abort(&resource)&&!gh_game_event_module_abort(&module)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 for(unsigned i=0;i<resources;i++)free(files[i]);free(room_data);
 printf("PASS EV%02X with %u registered actors, three updates and native release\n",number,count);
}
