#include "game_om30e.h"

/* Actual R101 OMS33 / OM30: shared1BFB80 damage-to-break call boundaries.
 * Keep real model/HitArea/room state, and inspect callbacks rather than
 * installing synthetic EST/audio resources or editing the guest state table. */
typedef struct {
  gh_om_object *object;
  gh_actor_model *model;
  gh_game_scene_tables *tables;
  gh_collision_scroll_mutation scroll;
  unsigned effects, sounds, collisions, removals;
} r101_330_break_probe;
static gh_object_step_status r101_330_effect_probe(void *raw, const gh_actor_model *model,
                                                   const uint32_t position[3], uint32_t yaw, uint32_t *pc)
{
  r101_330_break_probe *p = raw;
  C(model == p->model && !memcmp(position, p->object->view.alias_f0, 12));
  C(p->object->view.bytes[0x2f4] == 2 && !p->object->view.bytes[0x2f5]);
  gh_effect_create_call effect = {0};
  C(!gh_effect_create_om324_break_begin_001bfd28(&effect, position, yaw));
  C(effect.request.bank == 0 && effect.request.index == 0x1c && effect.request.mode == -1 &&
    effect.request.selector == -1);
  ++p->effects;
  *pc = 0x306528;
  return p->effects == 1 ? GH_OBJSTEP_UNSUPPORTED : GH_OBJSTEP_OK;
}
static gh_actor_motion_status r101_330_sound_probe(void *raw, const gh_motion_sound_request *r,
                                                   uint32_t *handle, uint32_t *pc)
{
  r101_330_break_probe *p = raw;
  C(p->effects == 2 && r->model == p->model && r->actor == &p->object->view && r->bank == 2 &&
    r->program == 10 && !r->part);
  ++p->sounds;
  *handle = 0;
  *pc = 0x2cba48;
  return p->sounds == 1 ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_OK;
}
static gh_object_step_status r101_330_collision_probe(void *raw, uint64_t key, uint32_t *pc)
{
  r101_330_break_probe *p = raw;
  const uint8_t *a = p->object->view.bytes;
  C(p->effects == 2 && p->sounds == 2 && key == ((uint64_t)w(a + 0x544) << 32 | w(a + 0x540)));
  uint32_t changed = 0;
  C(!gh_collision_scroll_set_key_enabled_001331b8(p->tables, &p->scroll, key, 0, &changed));
  ++p->collisions;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status r101_330_remove_probe(void *raw, gh_actor_model *model, uint32_t *pc)
{
  r101_330_break_probe *p = raw;
  C(model == p->model && p->collisions == 1 && p->effects == 2 && p->sounds == 2);
  ++p->removals;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static void check_r101_330_shared_break(gh_om_factory *factory, gh_om_object *o, gh_boot_work *work,
                                        gh_game_init_state *hitstate, gh_game_collision_solids *solids,
                                        gh_game_scene_tables *tables,
                                        const gh_object_opacity_environment *environment)
{
  C(work->room == 0x101 && o->source.type == 0x330 && o->source.index == 33 && o->view.size == 0x610 &&
    o->view.original_vtable214 == 0x425ac0 && w(o->view.bytes + 0x214) == 0x425ac0);
  gh_om303_state *state = (gh_om303_state *)o->initialization;
  gh_om_init_state *common = &state->common;
  uint8_t *a = o->view.bytes;
  C(!a[0x2f4] && w(a + 0x548) == 0x10001 && common->hitarea_created);
  r101_330_break_probe probe = {.object = o, .model = &common->model, .tables = tables};
  const float rate = 1;
  gh_om_frame_runtime runtime = {.init = hitstate,
                                 .canonical_rate = &rate,
                                 .solids = solids,
                                 .scene_tables = tables,
                                 .context = &probe,
                                 .break_effect = r101_330_effect_probe,
                                 .break_sound = r101_330_sound_probe,
                                 .break_collision = r101_330_collision_probe,
                                 .remove_sound = r101_330_remove_probe};
  gh_object_move_request request = {.handle = o->handle, .original_entry = 0x19c2b0, .actor = o->view};
  uint32_t pc = 0;
  /* Unknown state is still rejected before callbacks or native mutations. */
  gh_om_frame_state denied = {0};
  a[0x2f4] = 4;
  uint8_t image[0x610];
  memcpy(image, a, sizeof(image));
  C(!gh_om_frame_bind_runtime(&denied, &runtime) && !gh_om_frame_bind_environment(&denied, environment));
  C(gh_om_frame_move(&denied, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_UNSUPPORTED &&
    pc == 0x19c2b0 && !denied.complete && !memcmp(image, a, sizeof(image)) && !probe.effects &&
    !probe.sounds);
  a[0x2f4] = 0;
  gh_om_frame_state frame = {0};
  C(!gh_om_frame_bind_runtime(&frame, &runtime) && !gh_om_frame_bind_environment(&frame, environment));
  const gh_game_mt before = hitstate->random;
  /* Publish a contact in this actual owned receiving HitArea;1B7380 must
  * debit real HP1 by3 and only then1BFC88 enters state2. */
  uint8_t *hit = common->hitarea.bytes;
  const uint8_t *hit_node = NULL;
  gh_collision_pair_shape hit_shape = {0};
  C(!gh_hitarea_node_at(&common->hitarea, 0, &hit_node, &hit_shape) && hit_node && hit_shape.record &&
    (w(hit_shape.record) & 2u));
  const uint32_t flags = 1, power = 3, forward = 0x3f800000;
  memcpy(hit + 0x60, &flags, 4);
  memcpy(hit + 0x4c, &power, 4);
  memset(hit + 0x10, 0, 12);
  memcpy(hit + 0x18, &forward, 4);
  hit[0x46] = 0x19;
  C(!w(hit + 0x34));
  C(!gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    frame.complete && a[0x2f4] == 2 && !a[0x2f5] && (w(a + 0x548) >> 16) == 0xfffe && !probe.effects &&
    !probe.sounds);
  C(!gh_om_frame_next_call(&frame));
  C(gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_UNSUPPORTED &&
    pc == 0x306528 && frame.phase == 2 && !frame.special_phase && probe.effects == 1 && !probe.sounds);
  C(gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_UNSUPPORTED &&
    pc == 0x2cba48 && frame.phase == 2 && frame.special_phase == 1 && probe.effects == 2 &&
    probe.sounds == 1 && !probe.collisions);
  C(!gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    frame.complete && a[0x2f4] == 2 && a[0x2f5] == 1 && probe.effects == 2 && probe.sounds == 2 &&
    probe.collisions == 1 && (w(common->hitarea.bytes) & 1) && !(w(hit_shape.record) & 2u) &&
    (w(a + 0x5b0) & 2) && (w(a + 0x250) & 0x10000));
  const gh_actor_node_packets *first;
  C(!gh_actor_model_packet_at(&common->model, 0, &first) && (w(first->node + 0x380) & 0x2001u) == 0x2001u);
  int broken = 0;
  C(!gh_om_room_slot_used_002bed08(factory->bindings.room_state, o->source.key, &broken) && broken);
  unsigned ticks = 0;
  int fade = 0;
  while (a[0x2f4] != 3 && ticks++ < 46) {
    C(!gh_om_frame_next_call(&frame) &&
      !gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
      frame.complete);
    if (a[0x2f5] == 2)
      fade = 1;
    C(probe.effects == 2 && probe.sounds == 2 && probe.collisions == 1 && !probe.removals);
  }
  C(a[0x2f4] == 3 && fade && ticks == 45);
  C(!gh_om_frame_next_call(&frame) &&
    !gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    frame.complete && (w(a + 0x250) & 0x80000002u) == 0x80000002u && probe.removals == 1);
  C(!gh_om_frame_next_call(&frame) &&
    !gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    frame.complete && probe.removals == 1 && !memcmp(&before, &hitstate->random, sizeof(before)));
  C(!gh_collision_scroll_mutation_release(&probe.scroll));
  puts(
      "PASS real R101 OMS33 OM330: owned contact3 debits HP1, shared1BFD28 effect/sound resumptions, native HitArea/mesh/room/scroll cleanup,30+15 fade, once-only retirement mark; unknown-state and six birth-owner negatives retained");
}

/* Actual OL06..09 plus original OM0E initializer regressions, no synthesized OMS. */
static void check_plain_box_room(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id,unsigned kind,unsigned expected)
{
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
 char object_path[32];snprintf(object_path,sizeof(object_path),kind==0x30e?"om/om0e.dat":kind==0x330?"om/om30.dat":"ol/ol%02x.dat",kind&255);
 size_t file_size;uint8_t *file=load(disc,object_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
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
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=kind)continue;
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
  const uint32_t vtables[]={0x4205e0,0x4206b0,0x420780,0x420850,0x423c70,0x425ac0};
  const unsigned idx=kind==0x30e?4:kind==0x330?5:kind-0x406;C(idx<6);
  const uint32_t vt=vtables[idx];
  C(gh_om_registered_model_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==0x610&&o->view.original_vtable214==vt&&w(a+0x214)==vt&&s->stage==5&&s->common.stage==3&&w(a+0x548)==0x10001&&s->common.hitarea_created&&!w(a+0x600));
  const gh_actor_node_packets *first;C(!gh_actor_model_packet_at(&s->common.model,0,&first)&&!(w(first->node+0x380)&1));
  const uint8_t *node,*matrix;gh_collision_pair_shape box;const uint32_t sizes[][3]={
   {0x40466666,0x403a3d71,0x3e4ccccd},{0x4044dd2f,0x3f4624dd,0x3f439581},
   {0x40310625,0x3f4624dd,0x3f439581},{0x4052b021,0x3f4624dd,0x3f32b021},{0x3f6809d4,0x40000000,0x3e4ccccd},
   {0x3f570a3d,0x3fad9168,0x3f570a3d}};
  C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&box)&&!gh_collision_pair_shape_source_matrix(&box,&matrix)&&matrix==a+0x80&&w(box.record+0xe0)==4&&!memcmp(box.record+0x1f0,sizes[idx],12)&&(w(s->common.hitarea.bytes)&1));
  C(w(box.record+0x124)==(kind==0x406?0xbfba3d71:kind==0x30e?0xbf800000:kind==0x330?0xbf2d9168:0xbec624dd));
  count++;
 }
 C(count==expected&&serial==count&&!memcmp(&before,&hitstate->random,sizeof(before)));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&((gh_om303_state*)o->initialization)->common.model;
  const uint32_t moves[]={0x1706e0,0x170970,0x170c00,0x170e90};
  gh_object_move_request q={.handle=o->handle,.original_entry=kind==0x30e?0x18ee38:kind==0x330?0x19c2b0:moves[kind-0x406],.actor=o->view};
  if(kind!=0x30e)for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.original_entry=0x18c370;if(neg==5)bad.handle++;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  if(!i&&kind!=0x30e&&kind!=0x330){
   const uint32_t entries[]={0,0x1bfce0,0x1bfd28,0x1bff48};C(!o->view.bytes[0x2f4]);
   for(unsigned state=1;state<=3;state++){
    gh_om_frame_state denied={0};o->view.bytes[0x2f4]=(uint8_t)state;
    C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));
    C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==entries[state]&&!denied.complete&&denied.phase==2);
   }
   o->view.bytes[0x2f4]=0;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
  C(!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R300 row%u tick%u Move%d pc%X phase%u special%u\n",rows[i],tick,moved,frontier,frame.phase,frame.special_phase);
   C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&before,&hitstate->random,sizeof(before)));
  }
  if(!i&&kind==0x330)check_r101_330_shared_break(&factory,o,&work,hitstate,&solids,&tables,&env);
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object *o=factory.objects+i;const uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R300 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 printf("PASS R%03X actual%u kind%X:originalBox/centerY/HP/layer0/Bflag,2shape retries,3coldMove/object,OL6owner+3state refusals/fullmode3/zeroheap\n",room_id,count,kind);
}

static void check_plain_boxes(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{check_plain_box_room(disc,elf,elf_size,0x406,0x406,18);
 check_plain_box_room(disc,elf,elf_size,0x406,0x407,8);
 check_plain_box_room(disc,elf,elf_size,0x406,0x408,4);
 check_plain_box_room(disc,elf,elf_size,0x406,0x409,8);
 check_plain_box_room(disc,elf,elf_size,0x100,0x30e,8);
 check_plain_box_room(disc,elf,elf_size,0x101,0x330,3);}
