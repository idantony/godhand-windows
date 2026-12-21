#include "game_om354.h"
#include "audio_startup.h"
typedef struct {const char *room_asset,*object_asset;uint16_t room,kind;unsigned row,count;uint32_t move,destructor;int sphere;} r601_prop_fixture_config;
static uint16_t r601_half(const uint8_t*p){uint16_t x;memcpy(&x,p,2);return x;}
static void r601_put(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
typedef struct {gh_om300_retire_bindings bindings;gh_om300_full_retirement state;unsigned calls;uint32_t destructor;} r601_retire_probe;
static gh_object_step_status r601_retire_resolve(void *raw,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 r601_retire_probe *probe=raw;*frontier=0;
 return gh_om_factory_object_view(probe->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static gh_object_step_status r601_retire_invoke(void *raw,const gh_object_trans_request *request,
 const gh_boot_work *work,uint32_t *frontier)
{
 r601_retire_probe *probe=raw;C(work->room==probe->bindings.factory->bindings.work->room&&request->original_entry==probe->destructor&&request->argument==3);
 if(r601_half(request->actor.bytes+0x2fe)==0x41e){
 C(request->original_vtable==0x428a20&&request->original_entry==0x1b6f38);
 }else{
 C(gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry,request->original_vtable));
 C(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry+4,request->original_vtable));
 C(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry,request->original_vtable+4));
 gh_title_player_view bad=request->actor;bad.size--;
 C(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&bad,request->original_entry,request->original_vtable));
 C(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle+0x100000,&request->actor,request->original_entry,request->original_vtable));
 }
 ++probe->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&probe->state,&probe->bindings,
     request->handle,&request->actor,request->original_entry);
 *frontier=probe->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static uint8_t *r601_load(gh_disc *disc,const char *path,size_t *size)
{
 size_t index;
 gh_disc_entry entry;
 C(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&entry));
 *size=(size_t)entry.size;
 uint8_t *p=malloc(*size);
 C(p&&!gh_disc_read(disc,index,0,p,*size));
 return p;
}

typedef struct {
  gh_se_voice_engine *voices;
  unsigned calls, probes, draws;
} r601_door_sound_probe;
static gh_voice_status r601_door_audio_env(void *opaque, const float position[4], int update,
                                           gh_se_attached_environment *environment, uint32_t *pc)
{
  r601_door_sound_probe *s = opaque;
  (void)position;
  (void)update;
  (void)environment;
  s->probes++;
  *pc = 0x2cba48;
  return GH_VOICE_UNSUPPORTED;
}
static gh_voice_status r601_door_audio_draw(void *opaque, uint32_t *word, uint32_t *pc)
{
  r601_door_sound_probe *s = opaque;
  s->draws++;
  *word = 0;
  *pc = 0;
  return GH_VOICE_OK;
}
static gh_actor_motion_status r601_door_sound(void *opaque, const gh_motion_sound_request *q,
                                              uint32_t *handle, uint32_t *pc)
{
  r601_door_sound_probe *s = opaque;
  const gh_om_object *o = gh_ol23_28_registered_owner(q->model, NULL);
  C(o && q->actor == &o->view && !q->other_actor && !q->part && q->bank == 2 && q->program == 3 &&
    !q->argument7 && !q->argument8 && !q->sequence_owner && !o->view.bytes[0x2f4] &&
    (o->view.bytes[0x2f5] == 1 || o->view.bytes[0x2f5] == 2) && !o->view.bytes[0x2f6]);
  const gh_voice_status e = gh_se_voice_request_attached(
      s->voices, s, q, q->model, -1, 2, 3, 0, 0, r601_door_audio_env, s, r601_door_audio_draw, s, handle);
  if (e)
    fprintf(stderr, "R601 door sound %X status%d pc%X\n", o->source.type, e,
            gh_se_voice_frontier(s->voices));
  C(!e && !*handle && !s->probes && !s->draws);
  s->calls++;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static void check_r601_single_doors(char **argv,unsigned kind,unsigned row,uint32_t move,uint32_t destructor,uint32_t vtable){
 char resource_path[32];snprintf(resource_path,sizeof(resource_path),"ol/ol%02x.dat",kind&255);
 const r601_prop_fixture_config instance={"st6/r601.dat",resource_path,0x601,(uint16_t)kind,row,1,move,destructor,0};
 const r601_prop_fixture_config *cfg=&instance;
 const unsigned placements=kind==0x41e?1:2;

 FILE *file=fopen(argv[2],"rb");
 C(file&&!fseek(file,0,SEEK_END));
 long elf_size=ftell(file);
 C(elf_size>0&&!fseek(file,0,SEEK_SET));
 uint8_t *elf=malloc((size_t)elf_size);
 C(elf&&fread(elf,1,(size_t)elf_size,file)==(size_t)elf_size&&!fclose(file));
 gh_disc *disc;
 C(!gh_disc_open(argv[1],&disc));
 size_t room_size,resource_size;
 uint8_t *room_data=r601_load(disc,cfg->room_asset,&room_size);
 uint8_t *resource=r601_load(disc,cfg->object_asset,&resource_size);
 gh_bundle room;
 gh_bundle_entry oms;
 C(!gh_bundle_open(room_data,room_size,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements records={0};
 int original;
 C(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED&&records.count==13&&records.version==3);
 gh_game_prepare prepare={0};
 gh_room_state room_state;
 uint8_t start=0;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},cfg->room,&start));
 C(!gh_room_state_select_002bebc8(&prepare,cfg->room,0,&room_state));
 gh_heap *heap;
 gh_room_pools pools={0};
 C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots global_slots={0},room_slots={0};
 gh_game_objects *global,*local;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&local));
 C(!gh_stage_slots_reset(&global_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 C(!gh_game_objects_add_pinned_001fece0(local,cfg->kind,resource,resource_size,&original));
 C(!gh_game_objects_set_file_extent(local,cfg->kind,resource,resource_size));
 gh_boot_work work={.room=cfg->room};
 gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,(size_t)elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 size_t baseline=gh_heap_used(heap);
 gh_game_init_state *hitareas=malloc(sizeof(*hitareas));
 C(hitareas);
 gh_game_init_state_initialize(hitareas);
 uint32_t frontier;
 C(!gh_hitarea_objects_construct_001fde00(hitareas,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitareas));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t serial=0;
 uint32_t fog=0;
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_object_resource_bindings resources={0};
 gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)elf_size));
 gh_om_initializer_bindings init={.door_shared=&shared,.work=&work,.packet_heap=heap,.fog_rgb=&fog,
  .init=hitareas,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=(size_t)elf_size};
 gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&room_state,
  .objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&init};
 gh_om_factory factory={0};
 C(!gh_om_factory_bind(&factory,&bindings,placements));


 gh_game_mt after_init={0};
 for(unsigned i=0;i<placements;i++){
  gh_om_placement_record record;C(!gh_om_scene_record_at(&records,cfg->row+i,&record)&&record.type==cfg->kind);
  if(kind!=0x41e){
  init.shapes=NULL;
  C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&factory.count==i&&factory.objects[i].stage==4);
  const size_t retry_heap=gh_heap_used(heap);const gh_game_mt retry_mt=hitareas->random;
  C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&factory.count==i&&factory.objects[i].stage==4&&gh_heap_used(heap)==retry_heap&&!memcmp(&retry_mt,&hitareas->random,sizeof(retry_mt)));
  init.shapes=&shapes;
  }
  C(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==i+1);
  gh_om_object *o=&factory.objects[i];gh_om_init_state *st=o->initialization;uint8_t *a=o->view.bytes;
  if(kind==0x41e){C(o->stage==7&&o->view.size==0x600&&w(a+0x214)==vtable&&st->stage==3&&!st->hitarea_created&&!st->geometry_state.complete);}
  else{
  C(o->stage==7&&o->view.size==0x6b0&&w(a+0x214)==vtable&&st->stage==8&&st->hitarea_created&&st->geometry_state.complete);
  C(gh_ol23_28_registered_owner(&st->model,NULL)==o&&st->door_segments==a+0x650&&a[0x624]==1&&r601_half(a+0x548)==1&&r601_half(a+0x54a)==1);
  const uint32_t dims[]={0x400851ec,0x4071eb85,0x3e4ccccd},offset[]={0xbf8851ec,0,0},zero[3]={0};C(!memcmp(a+0x610,dims,12));
  const uint8_t *node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&st->hitarea,0,&node,&shape)&&w(shape.record+0xe0)==4&&!memcmp(shape.record+0x1f0,dims,12)&&!memcmp(shape.record+0x130,offset,12)&&!memcmp(shape.record+0x160,zero,12));C(gh_hitarea_node_at(&st->hitarea,1,&node,&shape));
  }

 }
 after_init=hitareas->random;
 gh_audio_registry *audio;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&audio)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(audio,(gh_audio_output*)(void*)&work,&mix,&voices));
 size_t ses_size;
 uint8_t *ses = r601_load(disc, "se/r601.ses", &ses_size);
 gh_sound_bank sound_bank;
 C(!gh_sound_bank_open(ses, ses_size, &sound_bank) && sound_bank.sections[0].data == ses + 0x70 &&
   w(sound_bank.sections[0].data) == 0xbb && w(sound_bank.sections[0].data + 4) == 0x20 &&
   w(ses + 0x120 + 12) == 0x80000000u);
 gh_audio_token token;
 C(!gh_audio_commit_se(audio, 2, ses, ses_size, &token));
 free(ses);
 r601_door_sound_probe sound = {.voices = voices};
 gh_object_opacity_environment environment={.init=hitareas};const float rate=1;
 gh_game_collision_solids solids={0};r601_put((uint8_t*)&work+0x574,0x3f800000);r601_put(hitareas->enemies+0x548,0x3f800000);
 for(unsigned i=0;i<placements;i++){
  gh_om_object *o=&factory.objects[i];gh_om_frame_state frame={0};gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids};
  C(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));
  gh_object_move_request request={.handle=o->handle,.original_entry=cfg->move,.actor=o->view};


  for(unsigned j=0;j<100;j++){
   gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(moved)fprintf(stderr,"single kind%X Move%u pc%X phase%u state%x\n",kind,moved,frontier,frame.phase,w(o->view.bytes+0x2f4));C(!moved&&frame.complete&&!frontier);
   C(!gh_om_frame_next_call(&frame));
  }
  C(!memcmp(&after_init,&hitareas->random,sizeof(after_init))&&!w(o->view.bytes+0x2f4));
  if(kind!=0x41e){gh_om_door_geometry *g=&o->initialization->geometry_state;C(!gh_om_door_set_lock_001bd178(g,1));const uint32_t yaw=w(o->view.bytes+0x104);C(!gh_om_door_set_open_001bcfb0(g,1,1)&&w(o->view.bytes+0x104)==yaw&&!(w(o->view.bytes+0x620)&1));C(!gh_om_door_set_lock_001bd178(g,0)&&!gh_om_door_set_open_001bcfb0(g,1,1)&&(w(o->view.bytes+0x620)&1)&&w(o->view.bytes+0x104)==w(o->view.bytes+0x640)&&!w(o->view.bytes+0x2f4));}
  gh_om_frame_state bad={0};gh_object_move_request wrong=request;wrong.original_entry+=4;
  C(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  wrong=request;wrong.handle++;memset(&bad,0,sizeof(bad));C(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));

  gh_om_frame_state corrupted={0};
  C(!gh_om_frame_bind_environment(&corrupted,&environment)&&!gh_om_frame_bind_runtime(&corrupted,&runtime));
  const gh_game_mt guard_mt=hitareas->random;const size_t guard_heap=gh_heap_used(heap);
  const uint32_t own_vtable=w(o->view.bytes+0x214);r601_put(o->view.bytes+0x214,own_vtable+4);
  C(gh_om_frame_move(&corrupted,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  r601_put(o->view.bytes+0x214,own_vtable);
  memset(&corrupted,0,sizeof(corrupted));
  C(!gh_om_frame_bind_environment(&corrupted,&environment)&&!gh_om_frame_bind_runtime(&corrupted,&runtime));
  ++o->resource.source.generation;
  C(gh_om_frame_move(&corrupted,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  --o->resource.source.generation;
  C(!memcmp(&guard_mt,&hitareas->random,sizeof(guard_mt))&&gh_heap_used(heap)==guard_heap);
  if (kind != 0x41e) {
    C(!gh_om_door_set_close_001bd120(&o->initialization->geometry_state) && o->view.bytes[0x2f5] == 2);
    gh_om_frame_state pending = {0};
    C(gh_om_frame_move(&pending, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
          GH_OBJSTEP_UNSUPPORTED &&
      frontier == 0x2cba48);
    const size_t paused = gh_heap_used(heap);
    C(gh_om_frame_move(&pending, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
          GH_OBJSTEP_UNSUPPORTED &&
      frontier == 0x2cba48 && gh_heap_used(heap) == paused &&
      !memcmp(&after_init, &hitareas->random, sizeof(after_init)));
    runtime.break_sound = r601_door_sound;
    runtime.context = &sound;
    gh_om_frame_state active = {0};
    C(!gh_om_frame_bind_environment(&active, &environment) && !gh_om_frame_bind_runtime(&active, &runtime));
    for (unsigned cycle = 0; cycle < 4; cycle++) {
      if (cycle) {
        if (cycle & 1u)
          C(!gh_om_door_set_open_001bcfb0(&o->initialization->geometry_state, 1, 0));
        else
          C(!gh_om_door_set_close_001bd120(&o->initialization->geometry_state));
      }
      unsigned elapsed = 0;
      for (; elapsed < 60; elapsed++) {
        C(!gh_om_frame_move(&active, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &frontier) &&
          active.complete);
        C(!gh_om_frame_next_call(&active));
        if (!w(o->view.bytes + 0x2f4))
          break;
      }
      C(elapsed < 60 && w(o->view.bytes + 0x104) == w(o->view.bytes + ((cycle & 1u) ? 0x640 : 0x638)) &&
        !memcmp(&after_init, &hitareas->random, sizeof(after_init)));
    }
    C(sound.calls == 4 * (i + 1) && !sound.probes && !sound.draws &&
      !gh_se_voice_attached_reservations(voices) && !gh_se_voice_update(voices));
  }
  C(gh_om_retire_entry(cfg->kind)==cfg->destructor&&!gh_om_retire_mark_00312708(&factory,o->handle,voices,&frontier));
 }
 after_init=hitareas->random;
 gh_collision_scroll_mutation scroll={0};
 for(unsigned i=0;i<placements;i++){
  gh_om_object *o=&factory.objects[i];const uint32_t handle=o->handle;
  r601_retire_probe retirement={.destructor=cfg->destructor,.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids}};
  gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,hitareas));
  trans.live_objects=(gh_object_move_bindings){.resolve=r601_retire_resolve,.context=&retirement,.elf=elf,.elf_bytes=(size_t)elf_size};trans.live_bound=1;
  gh_object_trans_bindings tb={.invoke=r601_retire_invoke,.context=&retirement};C(!gh_game_object_step_bind_trans(&trans,&tb));
  int erased=0;for(unsigned j=0;j<3&&!erased;j++){
   gh_object_step_status x=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier);
   if(x)fprintf(stderr,"retire kind%X i%u status%u PC%X stage%u prefix%u\n",kind,i,x,frontier,retirement.state.stage,retirement.state.prefix.stage);
   C(!x);
  }
  C(erased&&retirement.calls==1&&!o->registered&&!o->view.bytes&&!o->initialization);
  C(!memcmp(&after_init,&hitareas->random,sizeof(after_init)));
 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio);
 C(!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 C(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&
       !gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 printf("PASS R601 real %X placements%u Init/receiver+dynamic/100Move/immediateOpen/close frontier/native mode3 heap0\n",kind,placements);
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);
}
