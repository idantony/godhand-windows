/* Actual OMS and object resources, explicit break-state entry. The callbacks
 * exercise the failure/resume contract only. Test real audio and effects in
 * the integrated route. */
static gh_object_step_status door_retire_invoke(void *raw,const gh_object_trans_request *request,
 const gh_boot_work *work,uint32_t *frontier)
{
 retire_probe *probe=raw;
 CHECK(work->room==0x102&&request->original_entry==0x19d3c8&&request->argument==3&&
  request->original_vtable==0x425d48&&gh_om_door_break_room(&request->actor)==0x102);
 ++probe->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&probe->state,&probe->bindings,
  request->handle,&request->actor,request->original_entry);
 *frontier=probe->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static uint8_t *check_r102_door_pair(gh_disc *disc,gh_om_scene_placements *records,
 gh_om_factory_bindings *bindings,gh_om_initializer_bindings *init,gh_game_scene_tables *tables)
{
 size_t extent;
 uint8_t *data=load(disc,"om/om33.dat",&extent);
 int original=0;uint32_t pc=0;
 CHECK(!gh_game_objects_add_pinned_001fece0(bindings->room_objects,0x333,data,extent,&original));
 CHECK(!gh_game_objects_set_file_extent(bindings->room_objects,0x333,data,extent));
 gh_om_door_shared shared={0};
 CHECK(!gh_om_door_shared_from_elf(&shared,init->elf,init->elf_bytes));
 init->door_shared=&shared;
 gh_boot_work *work=init->work;gh_game_init_state *state=init->init;
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_camera_envelope envelope={0};
 CHECK(!gh_game_camera_envelope_from_elf(&envelope,init->elf,init->elf_bytes,&pc));
 gh_om_factory factory={0};CHECK(!gh_om_factory_bind(&factory,bindings,2));
 for(unsigned i=0;i<2;++i){
  gh_om_placement_record record;
  CHECK(!gh_om_scene_record_at(records,22+i,&record)&&record.type==0x333&&
   !memcmp(record.bytes+0x30,i?"om016":"om015",6));
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&record,&original);
  if(e)fprintf(stderr,"OM333 row%u status%u pc%08X detail%u\n",22+i,e,factory.frontier,factory.detail);
  CHECK(!e&&original&&factory.count==i+1);
 }
 for(unsigned i=0;i<2;++i){
  gh_om_object *o=&factory.objects[i];uint8_t *a=o->view.bytes;
  gh_actor_model *model=&o->initialization->model;
  CHECK(gh_om_registered_model_owner(model,NULL)==o&&gh_om_door_break_room(&o->view)==0x102&&
   o->initialization->geometry_state.box&&o->initialization->door_segments==a+0x650);
  gh_title_player_view bad=o->view;bad.size--;
  CHECK(!gh_om_door_break_room(&bad));bad=o->view;bad.original_vtable214=0x425b90;
  CHECK(!gh_om_door_break_room(&bad));
  a[0x2fe]^=3;CHECK(!gh_om_door_break_room(&o->view));a[0x2fe]^=3;
  const float rate=1.f;
  om338_break_probe probe={.collision_key=o->source.extra_key};
  gh_om_frame_runtime runtime={.init=state,.solids=&solids,.canonical_rate=&rate,
   .context=&probe,.break_effect=om338_break_effect_probe,.break_sound=om338_break_sound_probe,
   .break_collision=om338_collision_probe,.remove_sound=om338_remove_probe,
   .fragment_atan_coeff=envelope.atan_coeff};
  gh_om_frame_state frame={0};CHECK(!gh_om_frame_bind_runtime(&frame,&runtime));
  gh_object_move_request q={.handle=o->handle,.original_entry=0x19d538,.actor=o->view};
  put_word(a+0x2f4,2);
  const gh_game_mt before=state->random;gh_game_mt expected=before;uint32_t draw=0;
  const unsigned count=model->part_count<a[0x624]?model->part_count:a[0x624];
  CHECK(count>1&&count<=7);
  for(unsigned n=0;n<6*(count-1);++n)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned attempt=0;attempt<4;++attempt){
   const uint32_t stops[]={0x306838,0x2cba48,0x1331b8,0};
   gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(pc!=stops[attempt])fprintf(stderr,"OM333 row%u try%u pc%X result%u phase%u\n",i,attempt,pc,result,frame.special_phase);
   CHECK(pc==stops[attempt]&&!!result==(attempt!=3)&&probe.effects==(attempt?2:1)&&
    probe.sounds==(attempt>1?2:attempt)&&probe.collisions==(attempt>1?attempt-1:0)&&
    !memcmp(&state->random,attempt<2?&before:&expected,sizeof(expected)));
  }
  CHECK(frame.complete&&a[0x2f5]==1&&half(a+0x62c)==29&&!o->initialization->geometry_state.box);
  for(unsigned n=1;n<count;++n)CHECK(a[0x650+n*0x60+0x54]==1);
  for(unsigned step=1;step<=45;++step){
   CHECK(!gh_om_frame_next_call(&frame));
   CHECK(!gh_om_frame_move(&frame,&factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&!pc);
   if(step==29)CHECK(a[0x2f5]==2&&half(a+0x62c)==15);
   if(step==44)CHECK(a[0x2f5]==3&&!word(a+0x24c));
  }
  CHECK(word(a+0x2f4)==3&&probe.effects==2&&probe.sounds==2&&probe.collisions==2);
  CHECK(!gh_om_frame_next_call(&frame));
  CHECK(gh_om_frame_move(&frame,&factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&pc==0x2cbe18);
  CHECK(!gh_om_frame_move(&frame,&factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)&&probe.removes==2);
  gh_collision_scroll_mutation scroll={0};
  retire_probe retire={.bindings={.factory=&factory,.tables=tables,.scroll=&scroll,.solids=&solids}};
  gh_game_object_step trans={0};CHECK(!gh_game_object_step_construct_002c53a8(&trans,state));
  trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&retire,.elf=init->elf,.elf_bytes=init->elf_bytes};
  trans.live_bound=1;
  gh_object_trans_bindings tb={.invoke=door_retire_invoke,.context=&retire};
  CHECK(!gh_game_object_step_bind_trans(&trans,&tb));
  int erased=0;
  for(unsigned step=0;step<3&&!erased;++step){
   gh_object_step_status result=gh_object_live_trans_one_0030f650(&trans,bindings->pools,work,q.handle,&erased,&pc);
   if(result)fprintf(stderr,"OM333 retirement pc%08X stage%u\n",pc,retire.state.stage);
   CHECK(!result);
  }
  CHECK(erased&&retire.calls==1&&retire.state.stage==5);
 }
 CHECK(!gh_om_factory_release(&factory));init->door_shared=NULL;
 puts("PASS R102 OMS22/23 OM333 real factory, break retries, exact fragment MT, fade, collision release and destruction");
 return data;
}
