/* All28 actual OL11 placements across R300/R304/R305, no synthesized OMS. */
/* Registered phase1 hit waits share the original fifteen-tick leaf. */
typedef struct {
  gh_actor_model *model;
  const gh_title_player_view *actor;
  unsigned calls, blocked;
} prop_wait_probe;
static gh_actor_motion_status prop_wait_sound(void *opaque, const gh_motion_sound_request *r,
                                              uint32_t *handle, uint32_t *pc)
{
  prop_wait_probe *p = opaque;
  ++p->calls;
  C(r->model == p->model && r->actor == p->actor && r->bank == 2 && r->program == 2 && !r->other_actor &&
    !r->part && !r->argument7 && !r->argument8 && !r->sequence_owner && !r->sequence_record_index &&
    !r->sequence_surface);
  for (unsigned i = 0; i < 12; i++)
    C(!r->sequence_record[i]);
  *handle = 0;
  *pc = 0x2cba48;
  return p->blocked ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_OK;
}
static unsigned prop_wait_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static void check_prop_hit_wait(gh_om_factory *factory, gh_om_object *o, const gh_object_move_request *q,
                                gh_boot_work *work, const gh_om_frame_runtime *runtime,
                                const gh_object_opacity_environment *env, unsigned timer, int sound)
{
  C(o && o->handle == q->handle);
  uint8_t *p = o->view.bytes, *saved = malloc(o->view.size);
  C(saved);
  memcpy(saved, p, o->view.size);
  gh_actor_model *model = &o->initialization->model;
  const gh_game_mt before = runtime->init->random;
  uint32_t pc = 0;
  gh_om_frame_runtime rt = *runtime;
  prop_wait_probe probe = {model, &o->view, 0, 1};
  memcpy(p + 0x2f4, &(uint32_t){1}, 4);
  p[timer] = 0x55;
  p[timer + 1] = 0;
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_runtime(&frame, &rt) && !gh_om_frame_bind_environment(&frame, env));
  if (sound) {
    for (unsigned retry = 0; retry < 2; retry++)
      C(gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
            GH_OBJSTEP_UNSUPPORTED &&
        pc == 0x2cba48 && !frame.complete && w(p + 0x2f4) == 1 && prop_wait_half(p + timer) == 0x55);
    /* Binding identity is immutable: use a fresh call for the installed provider. */
    rt.context = &probe;
    rt.break_sound = prop_wait_sound;
    frame = (gh_om_frame_state){0};
    C(!gh_om_frame_bind_runtime(&frame, &rt) && !gh_om_frame_bind_environment(&frame, env));
    for (unsigned retry = 0; retry < 2; retry++)
      C(gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
            GH_OBJSTEP_UNSUPPORTED &&
        pc == 0x2cba48 && !frame.complete && w(p + 0x2f4) == 1 && prop_wait_half(p + timer) == 0x55 &&
        probe.calls == retry + 1);
    probe.blocked = 0;
  }
  C(!gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) && frame.complete &&
    w(p + 0x2f4) == 0x101 && prop_wait_half(p + timer) == 14);
  const unsigned calls = probe.calls;
  C(!gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    prop_wait_half(p + timer) == 14 && probe.calls == calls);
  /* Test the boundary directly, without iterating all fifteen frames. */
  p[timer] = 1;
  p[timer + 1] = 0;
  C(!gh_om_frame_next_call(&frame));
  C(!gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) && frame.complete &&
    !w(p + 0x2f4) && !prop_wait_half(p + timer) && probe.calls == calls);
  C(!gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) && !w(p + 0x2f4) &&
    probe.calls == calls);
  /* An already initialized wait never requests419's entry sound. */
  memcpy(p + 0x2f4, &(uint32_t){0x101}, 4);
  p[timer] = 2;
  p[timer + 1] = 0;
  frame = (gh_om_frame_state){0};
  C(!gh_om_frame_bind_runtime(&frame, runtime) && !gh_om_frame_bind_environment(&frame, env) &&
    !gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) && frame.complete &&
    w(p + 0x2f4) == 0x101 && prop_wait_half(p + timer) == 1 && probe.calls == calls &&
    !memcmp(&before, &runtime->init->random, sizeof(before)));
  memcpy(p, saved, o->view.size);
  free(saved);
}

/* Stop at the real sound boundary: no fragment, RNG or drop is executed. */
typedef struct {
  gh_om_object *object;
  gh_actor_model *model;
  gh_effect_create_call *call;
  unsigned effect, program, effects, sounds, block_effect;
} prop_break_probe;
static gh_object_step_status prop_break_effect(void *opaque, gh_effect_create_call *call,
                                               const gh_actor_model *model, uint32_t *pc)
{
  prop_break_probe *p = opaque;
  ++p->effects;
  C(model == p->model && call->active && !call->complete && call->request.bank == 0 &&
    call->request.index == p->effect && call->request.mode == -1 && call->request.selector == -1 &&
    !call->request.actor && call->configuration_positioned &&
    !memcmp(call->configuration_positioned_position, p->object->view.alias_f0, 12));
  if (p->call)
    C(p->call == call);
  else
    p->call = call;
  *pc = 0x306838;
  if (p->block_effect)
    return GH_OBJSTEP_UNSUPPORTED;
  call->complete = 1;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static gh_actor_motion_status prop_break_sound(void *opaque, const gh_motion_sound_request *r,
                                               uint32_t *handle, uint32_t *pc)
{
  prop_break_probe *p = opaque;
  ++p->sounds;
  const gh_motion_sound_request copy = *r;
  C(gh_om_prop_break_model(p->model) && gh_om_prop_break_sound_request(p->model, r));
  C(!gh_om_prop_break_sound_request(p->model, &copy) &&
    !gh_om_prop_break_sound_request(p->model, &p->sounds));
  ++p->object->resource.source.generation;
  C(!gh_om_prop_break_sound_request(p->model, r));
  --p->object->resource.source.generation;
  C(gh_om_prop_break_sound_request(p->model, r));
  C(p->call && p->call->complete && r->model == p->model && r->actor == &p->object->view && r->bank == 2 &&
    r->program == (int16_t)p->program && !r->other_actor && !r->part && !r->argument7 && !r->argument8 &&
    !r->sequence_owner && !r->sequence_record_index && !r->sequence_surface);
  for (unsigned i = 0; i < 12; i++)
    C(!r->sequence_record[i]);
  *handle = 0;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
static void check_prop_break_prefix(gh_om_factory *factory, gh_om_object *o,
                                    const gh_object_move_request *q, gh_boot_work *work,
                                    const gh_om_frame_runtime *runtime,
                                    const gh_object_opacity_environment *env, unsigned effect,
                                    unsigned program)
{
  uint8_t *saved = malloc(o->view.size);
  C(saved);
  memcpy(saved, o->view.bytes, o->view.size);
  gh_actor_model *model = &o->initialization->model;
  const gh_om_factory *registered = NULL;
  C(gh_om_registered_model_owner(model, &registered) == o && registered == factory);
  const gh_game_mt before = runtime->init->random;
  uint32_t pc = 0;
  memcpy(o->view.bytes + 0x2f4, &(uint32_t){2}, 4);
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_runtime(&frame, runtime) && !gh_om_frame_bind_environment(&frame, env));
  for (unsigned retry = 0; retry < 2; retry++)
    C(gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
          GH_OBJSTEP_UNSUPPORTED &&
      pc == 0x306838 && !frame.complete && frame.phase == 2 && w(o->view.bytes + 0x2f4) == 2 &&
      !memcmp(&before, &runtime->init->random, sizeof(before)));
  prop_break_probe probe = {
      .object = o, .model = model, .effect = effect, .program = program, .block_effect = 1};
  gh_om_frame_runtime rt = *runtime;
  rt.context = &probe;
  rt.create_effect = prop_break_effect;
  rt.break_sound = prop_break_sound;
  frame = (gh_om_frame_state){0};
  C(!gh_om_frame_bind_runtime(&frame, &rt) && !gh_om_frame_bind_environment(&frame, env));
  for (unsigned retry = 0; retry < 2; retry++)
    C(gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
          GH_OBJSTEP_UNSUPPORTED &&
      pc == 0x306838 && !frame.complete && probe.effects == retry + 1 && !probe.sounds &&
      w(o->view.bytes + 0x2f4) == 2);
  probe.block_effect = 0;
  for (unsigned retry = 0; retry < 2; retry++)
    C(gh_om_frame_move(&frame, factory, q, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
          GH_OBJSTEP_UNSUPPORTED &&
      pc == 0x2cba48 && !frame.complete && probe.effects == 3 && probe.sounds == retry + 1 &&
      w(o->view.bytes + 0x2f4) == 2 && !memcmp(&before, &runtime->init->random, sizeof(before)));
  C(!gh_om_prop_break_sound_request(model,&frame.break_sound));
  memcpy(o->view.bytes, saved, o->view.size);
  free(saved);
}

static void check_stage3_ol11_room(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id,unsigned expected)
{
 char path[32];snprintf(path,sizeof(path),"st3/r%03x.dat",room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size;uint8_t *file=load(disc,"ol/ol11.dat",&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x411,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x411,file,file_size));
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
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;
 unsigned rows[32],count=0;
 for(unsigned index=0;index<placement.count;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=0x411)continue;
  C(count<expected);rows[count]=index;
  if(!count){init.shapes=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8);
   gh_om303_state *pending=(gh_om303_state*)factory.objects[0].initialization;
   C(pending->stage==1&&pending->common.stage==3&&pending->common.hitarea_created);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&pending->stage==1&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&before,&hitstate->random,sizeof(before)));
   init.shapes=&shapes;
  }
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R%03X OL11 row%u Init%d pc%X detail%X\n",room_id,index,status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==count+1);gh_om_object *o=factory.objects+count;gh_om303_state *s=(gh_om303_state*)o->initialization;uint8_t *a=o->view.bytes;
  C(gh_om_registered_model_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==0xb40&&o->view.original_vtable214==0x4210d0&&w(a+0x214)==0x4210d0&&s->stage==5&&s->common.stage==3&&s->common.model.part_count==9&&s->common.model.script.mesh_count==2&&w(a+0x548)==0x10001&&s->segments==a+0x660&&s->common.hitarea_created&&!w(a+0x650));
  for(unsigned n=0;n<13;n++){C(!a[0x660+n*0x60+0x54]);for(unsigned v=0;v<5;v++)C(w(a+0x660+n*0x60+v*16+12)==0x3f800000);}
  const gh_actor_node_packets *first,*second;C(!gh_actor_model_packet_at(&s->common.model,0,&first)&&!gh_actor_model_packet_at(&s->common.model,1,&second)&&(w(first->node+0x380)&1)&&!(w(second->node+0x380)&1));
  for(unsigned n=1;n<s->common.model.part_count;n++){const gh_actor_part *part;C(!gh_actor_model_part_at(&s->common.model,n,&part)&&(w(part->bytes+0x154)&0x18)==0x18);}
  const uint8_t *node,*matrix;gh_collision_pair_shape box;
  C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&box)&&!gh_collision_pair_shape_source_matrix(&box,&matrix)&&matrix==a+0x80&&w(box.record+0xe0)==4&&w(box.record+0x1f0)==0x3f874539&&w(box.record+0x1f4)==0x3f87837b&&w(box.record+0x1f8)==0x3f874539);
  count++;
 }
 C(count==expected&&serial==count&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&((gh_om303_state*)o->initialization)->common.model;
  gh_object_move_request q={.handle=o->handle,.original_entry=0x174a78,.actor=o->view};
  for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x18c370;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  if(!i){
   C(!o->view.bytes[0x2f4]);
   check_prop_hit_wait(&factory,o,&q,&work,&runtime,&env,0x654,0);
   for(unsigned state=2;state<=3;state++){
    gh_om_frame_state denied={0};o->view.bytes[0x2f4]=(uint8_t)state;
    C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));
    if (state == 2) {
      check_prop_break_prefix(&factory, o, &q, &work, &runtime, &env, 7, 0);
      continue;
    }
    C(gh_om_frame_move(&denied, &factory, &q, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
          GH_OBJSTEP_UNSUPPORTED &&
      frontier == 0x2cbe18u && !denied.complete && denied.phase == 2);
   }
   o->view.bytes[0x2f4]=0;
   const uint32_t saved=w(o->view.bytes+0x5b0),physics=saved|4u;memcpy(o->view.bytes+0x5b0,&physics,4);
   gh_om_frame_state denied={0};C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c7e30&&!denied.complete);
   memcpy(o->view.bytes+0x5b0,&saved,4);
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  if(!i){C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2db6b0&&frame.phase==4&&!frame.complete);}
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R300 row%u tick%u Move%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R300 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 printf(
     "PASS R%03X actual%u OL11:13records/realBbox,2shape retries,3coldMove/object,6owner refusals/object,hit timer, suspended effect/sound, missing removal provider, active environment resume/fullmode3/zeroheap\n",
     room_id, count);
}

static void check_stage3_ol11(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{check_stage3_ol11_room(disc,elf,elf_size,0x300,7);check_stage3_ol11_room(disc,elf,elf_size,0x304,11);check_stage3_ol11_room(disc,elf,elf_size,0x305,10);}
