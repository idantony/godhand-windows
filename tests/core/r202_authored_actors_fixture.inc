#include "game_esp14.h"
typedef struct {unsigned event,room,actors,cuts,bytes,resource_count;const char *room_path;uint16_t source[14],kinds[20];const char *paths[20];} authored_actor_case;
static const authored_actor_case authored_actor_cases[]={
 {3,0x110,14,23,2973984,16,"st1/r110.dat",{0x605,0x606,0x607,0x60a,0x60b,0x60c,0x641,0x642,0x646,0x647,0x652,0x668,0x668,0x367},{0x605,0x606,0x607,0x60a,0x60b,0x60c,0x641,0x642,0x646,0x647,0x652,0x668,0x367,0x60d,0x100,0x101},{"el/el05.dat","el/el06.dat","el/el07.dat","el/el0a.dat","el/el0b.dat","el/el0c.dat","el/el41.dat","el/el42.dat","el/el46.dat","el/el47.dat","el/el52.dat","el/el68.dat","om/om67.dat","el/el0d.dat","pl/pl00.dat","pl/pl01.dat"}},
 {9,0x202,10,18,1872608,12,"st2/r202.dat",{0x600,0x601,0x602,0x610,0x611,0x612,0x630,0x634,0x63b,0x460},{0x600,0x601,0x602,0x610,0x611,0x612,0x630,0x634,0x63b,0x460,0x100,0x101},{"el/el00.dat","el/el01.dat","el/el02.dat","el/el10.dat","el/el11.dat","el/el12.dat","el/el30.dat","el/el34.dat","el/el3b.dat","ol/ol60.dat","pl/pl00.dat","pl/pl01.dat"}},
 {16,0x202,7,5,675040,9,"st2/r202.dat",{0x600,0x601,0x602,0x610,0x611,0x612,0x656},{0x600,0x601,0x602,0x610,0x611,0x612,0x656,0x100,0x101},{"el/el00.dat","el/el01.dat","el/el02.dat","el/el10.dat","el/el11.dat","el/el12.dat","el/el56.dat","pl/pl00.dat","pl/pl01.dat"}},
};
typedef struct {gh_event_actor_roster *roster;gh_game_player_factory *player;gh_game_player_child *child;} authored_views;
static gh_game_event_status authored_view(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{
 authored_views *v=opaque;
 if(handle==v->player->handle){*out=v->player->b.player->view;return GH_EVENT_OK;}
 if(handle==v->child->handle){*out=v->child->object.view;return GH_EVENT_OK;}
 return ev2c_view(v->roster,handle,out,frontier);
}
/* Real R203 EV2A resource and native task/actor lifetime. */
static void check_authored_event_roster(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned variant)
{
 const authored_actor_case *e=authored_actor_cases+variant;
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
 unsigned negatives=0;
 for(unsigned i=0;i<e->actors;i++){
  const uint8_t *info;CHECK(!gh_event_actor_info_at(&data,i,&info));
  CHECK(gh_event_actor_authored_03_09_10(e->event,i,e->source[i],info[4]));
  CHECK(!gh_event_actor_authored_03_09_10(e->event^0x80,i,e->source[i],info[4])&&
   !gh_event_actor_authored_03_09_10(e->event,i+32,e->source[i],info[4])&&
   !gh_event_actor_authored_03_09_10(e->event,i,e->source[i]^1,info[4])&&
   !gh_event_actor_authored_03_09_10(e->event,i,e->source[i],info[4]^2));
  if(e->source[i]!=0x668&&e->source[i]!=0x656&&e->source[i]!=0x63b&&e->source[i]!=0x460)continue;
  for(unsigned neg=0;neg<4;neg++){
   uint8_t bad_info[8];memcpy(bad_info,info,8);
   gh_event_actor_create_request q={.info=bad_info,.data=&data,.actor_index=i,.source_kind=e->source[i],.create_kind=e->source[i],.resource_kind=e->source[i],.create_argument=0xffff};
   if(!neg)bad_info[4]^=1;if(neg==1)q.actor_index+=32;if(neg==2)q.source_kind^=1;if(neg==3)q.create_argument=0;
   gh_event_actor_factory denied={0};CHECK(!gh_event_actor_factory_bind(&denied,&fb));const size_t before=gh_heap_used(heap);int nonnull=1;
   CHECK(gh_event_actor_factory_run(&denied,&q,&nonnull,&frontier)==GH_EVENT_UNSUPPORTED&&!nonnull&&!denied.stage&&gh_heap_used(heap)==before&&serial==serial_before);negatives++;
  }
 }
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
 CHECK(ready&&creation.actor_cursor==e->actors&&!creation.task_live&&serial==serial_before+e->actors+(e->event==3)&&extra.finish_stage==2);
 for(unsigned i=0;i<e->actors;i++){
  gh_event_actor_factory *r=rows+i;const unsigned source=e->source[i];
  CHECK(r->kind==source&&r->handle==creation.actor_handles[i]&&r->init_stage==4&&r->model.ready&&r->model.native_identity==&r->model);
  CHECK((word(r->object.view.bytes+0x2fc)>>16)==source&&word(r->object.view.bytes+0x2d0)==(source>=0x300&&source<0x500?0x20000000u:0x800000u));
  const uint8_t *row;size_t cut;CHECK(!gh_event_actor_create_work_at(&creation,i,&row,&cut)&&word(row+0x40)==source&&word(row+4)==source);
  CHECK(row[8]==(e->event==3&&i==12));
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
 CHECK(jacket->model.external_parent==&rows[0].model&&rows[0].model.external_borrowers==3);
 {
  size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
  gh_game_effects *fx=calloc(1,sizeof(*fx));
  uint8_t *sprites=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  const size_t offset=word(data.data+0x1c);
  CHECK(core&&fx&&sprites&&emitters&&offset&&offset<data.bytes);
  CHECK(!gh_game_effects_initialize_00305a68(fx,sprites,0x100180,emitters,0x26060,core,core_size,&room));
  if(e->event==9||e->event==0x10){CHECK(!gh_event_data_bind_tail_00297880(&data,&components,r202_nested_register,fx,&frontier));}
  else {CHECK(!gh_game_effects_register_event_002fa0b0(fx,data.data+offset,data.bytes-offset));}
  gh_effect_view group;
  if(e->event==3){
   for(unsigned index=2;index<=3;index++){
    CHECK(!gh_effect_est_at_00306030(fx,6,index,&group)&&group.size>=16+2*0x2f0&&word(group.bytes+4)==2);
    for(unsigned code=0;code<2;code++){
     gh_effect_view row={group.bytes+16+code*0x2f0,0x2f0};
     const gh_title_player_view *actor=&rows[11+code].object.view;
     CHECK(gh_effect_event_part_is_bound(row,actor,NULL)&&!gh_effect_event_part_is_bound(row,&rows[0].object.view,NULL));
     uint8_t wrong[0x2f0];memcpy(wrong,row.bytes,sizeof(wrong));wrong[0x2a0]^=1;
     CHECK(!gh_effect_event_part_is_bound((gh_effect_view){wrong,sizeof(wrong)},actor,NULL));
    }
   }
   CHECK(!gh_effect_est_at_00306030(fx,6,5,&group)&&group.size>=16+5*0x2f0);
   for(unsigned i=1;i<=4;i++)if(i!=2){
    gh_effect_view row={group.bytes+16+i*0x2f0,0x2f0};
    CHECK(gh_effect_event_part_is_bound(row,&rows[i==1?3:6].object.view,NULL));
    CHECK(!gh_effect_event_part_is_bound(row,&rows[11].object.view,NULL));
   }
  }else{
   if(e->event==9){
    CHECK(!gh_effect_est_at_00306030(fx,6,5,&group)&&group.size>=16+5*0x2f0);
    uint8_t root_payload[0x400]={0};
    put_word(root_payload+0x23a,0x50006);put_word(root_payload+0x10c,0x2504);
    gh_effect_esp_view root={.record={group.bytes+16+2*0x2f0,0x2f0},.actor=&rows[7].object.view,
      .payload=root_payload,.payload_size=sizeof(root_payload),.type=7};
    CHECK(gh_effect_event_actor_root_is_bound(root.record,root.actor,NULL));
    CHECK(gh_effect_event_without_part_is_bound(root.record,root.actor,NULL));
    CHECK(!gh_effect_event_part_is_bound(root.record,root.actor,NULL));
    CHECK(gh_effect_esp_type7_record_bound(fx,&root));
    root.actor=&rows[3].object.view;
    CHECK(!gh_effect_event_actor_root_is_bound(root.record,root.actor,NULL));
    CHECK(!gh_effect_esp_type7_record_bound(fx,&root));
    CHECK(!gh_effect_est_at_00306030(fx,6,3,&group)&&group.size>=16+2*0x2f0&&word(group.bytes+4)==2);
    for(unsigned i=0;i<2;i++){
     gh_effect_view row={group.bytes+16+i*0x2f0,0x2f0};
     CHECK(gh_effect_event_radial_record_bound(fx,row));
     uint8_t copy[0x2f0];memcpy(copy,row.bytes,sizeof(copy));
     CHECK(!gh_effect_event_radial_record_bound(fx,(gh_effect_view){copy,sizeof(copy)}));
    }
   }
   const unsigned index=e->event==9?7:1,num=e->event==9?7:0;
   CHECK(!gh_effect_est_at_00306030(fx,6,index,&group)&&group.size>=16+(num+1)*0x2f0);
   uint8_t payload[0x400]={0};put_word(payload+0x23a,index<<16|6);
   gh_effect_esp_view view={.record={group.bytes+16+num*0x2f0,0x2f0},.actor=&rows[3].object.view,
    .payload=payload,.payload_size=sizeof(payload),.type=0x1f};
   CHECK(gh_effect_esp_trail_is_bound(fx,&view));
   put_word(payload+0x23a,3u<<16|6);
   CHECK(!gh_effect_esp_trail_is_bound(fx,&view));
  }
  if(e->event==9||e->event==0x10)check_r202_el10_nested(core,core_size,rows,e->actors,&work,&room,elf,elf_bytes,&play,&pb,env,&data,&config,e->event);
  if(e->event==9||e->event==0x10)check_r202_contacts(core,core_size,rows,&work,&room,elf,elf_bytes,&play,&pb,env,&data,e->event);
  if(e->event==0x10)check_ev10_esp02(core,core_size,rows,&work,&room,elf,elf_bytes,&play,&pb,env,&data);
  if(e->event==9)check_ev09_children(core,core_size,rows,&work,&room,elf,elf_bytes,&data);
  if(e->event==9)check_ev09_radial_components(fx,rows,e->actors,&work,&room,elf,elf_bytes,&play,&pb,env,&data);
  check_event_shake18(core,core_size,rows,e->actors,&creation,&work,&room,elf,elf_bytes,&play,&pb,env,&data,e->event,e->cuts);
  free(emitters);free(sprites);free(fx);free(core);
 }
 if(e->event==3){
  gh_player_mesh_reference closed,opened;
  const uint8_t rh0[8]="RH_00",rh1[8]="RH_01";int found;
  CHECK(!gh_actor_model_find_mesh_0014b730(&rows[0].model,rh0,8,&closed,&found)&&found);
  CHECK(!gh_actor_model_find_mesh_0014b730(&rows[0].model,rh1,8,&opened,&found)&&found);
  put_word(env.bytes+0x34,0x2981d8);put_word(env.bytes+0x10,17);
  const unsigned before=word(closed.bytes+0x380),other=word(opened.bytes+0x380);
  CHECK(!gh_event_env_extra_move_object_00006b08(&components,&rows[0].model,cb.save,&frontier));
  CHECK(word(closed.bytes+0x380)==before&&word(opened.bytes+0x380)==other);
  put_word(env.bytes+0x10,18);
  CHECK(!gh_event_env_extra_move_object_00006b08(&components,&rows[0].model,cb.save,&frontier));
  CHECK((word(closed.bytes+0x380)&1)&&!(word(opened.bytes+0x380)&1));
  CHECK(!gh_event_env_extra_move_object_00006b08(&components,&rows[2].model,cb.save,&frontier));
  put_word(env.bytes+0x10,0);put_word(env.bytes+0x34,0);
 }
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
 for(unsigned i=0;i<e->resource_count;i++)free(files[i]);free(room_data);
 printf("PASS actual EV%02X R%X %u authored actors,native task/Create/Extra/first3ActorPlay/normalrelease,%u factory negatives; no EM06 dependency\n",e->event,e->room,e->actors,negatives);
}
static void check_03_09_10_rosters(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{for(unsigned i=0;i<3;i++)check_authored_event_roster(disc,elf,elf_bytes,i);}
