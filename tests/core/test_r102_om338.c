#include "game_om303.h"
#include "game_om_fragments.h"
#include "game_om_frame.h"
#include "disc.h"
#include "game_camera_envelope.h"
#include "game_hitarea_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition) do {if(!(condition)){fprintf(stderr,"line %d: %s\n",__LINE__,#condition);exit(1);}}while(0)
static uint32_t word(const uint8_t *p){uint32_t value;memcpy(&value,p,4);return value;}
static uint16_t half(const uint8_t *p){uint16_t value;memcpy(&value,p,2);return value;}
static void put_word(uint8_t *p,uint32_t value){memcpy(p,&value,4);}

typedef struct {unsigned effects,sounds,collisions,removes;uint64_t collision_key;} om338_break_probe;
static gh_object_step_status om338_break_effect_probe(void *context,const gh_actor_model *model,
 const uint32_t position[3],uint32_t yaw,uint32_t *frontier)
{
 om338_break_probe *probe=context;
 CHECK(model&&position&&!yaw);
 if(++probe->effects==1){if(frontier)*frontier=0x306838;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static gh_actor_motion_status om338_break_sound_probe(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 om338_break_probe *probe=context;
 CHECK(request&&request->bank==2&&request->program==0);
 if(handle)*handle=0;
 if(++probe->sounds==1){if(frontier)*frontier=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 return GH_ACTOR_MOTION_OK;
}

static gh_object_step_status om338_collision_probe(void *context,uint64_t key,uint32_t *frontier)
{
 om338_break_probe *probe=context;CHECK(key==probe->collision_key);
 if(++probe->collisions==1){*frontier=0x1331b8;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static gh_object_step_status om338_remove_probe(void *context,gh_actor_model *model,uint32_t *frontier)
{
 om338_break_probe *probe=context;CHECK(model&&model->ready);
 if(++probe->removes==1){*frontier=0x2cbe18;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
typedef struct {gh_om300_retire_bindings bindings;gh_om300_full_retirement state;unsigned calls;} retire_probe;
static gh_object_step_status retire_resolve(void *raw,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 retire_probe *probe=raw;*frontier=0;
 return gh_om_factory_object_view(probe->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static gh_object_step_status retire_invoke(void *raw,const gh_object_trans_request *request,
 const gh_boot_work *work,uint32_t *frontier)
{
 retire_probe *probe=raw;CHECK(work->room==0x102&&request->original_entry==0x19df58&&request->argument==3);
 CHECK(gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry,request->original_vtable));
 CHECK(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry+4,request->original_vtable));
 CHECK(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry,request->original_vtable+4));
 const uint32_t current_vtable=word(request->actor.bytes+0x214);
 put_word(request->actor.bytes+0x214,0x429c80); /* Original shared destructor prefix. */
 CHECK(gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&request->actor,request->original_entry,request->original_vtable));
 put_word(request->actor.bytes+0x214,current_vtable);
 gh_title_player_view bad=request->actor;bad.size--;
 CHECK(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle,&bad,request->original_entry,request->original_vtable));
 CHECK(!gh_om_fragment_destroy_descriptor(probe->bindings.factory,request->handle+0x100000,&request->actor,request->original_entry,request->original_vtable));
 ++probe->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&probe->state,&probe->bindings,
     request->handle,&request->actor,request->original_entry);
 *frontier=probe->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static uint8_t *load(gh_disc *disc,const char *path,size_t *size)
{
 size_t index;
 gh_disc_entry entry;
 CHECK(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&entry));
 *size=(size_t)entry.size;
 uint8_t *p=malloc(*size);
 CHECK(p&&!gh_disc_read(disc,index,0,p,*size));
 return p;
}

#include "r102_door_pair_fixture.inc"

int main(int argc,char **argv)
{
 CHECK(argc==3);
 FILE *file=fopen(argv[2],"rb");
 CHECK(file&&!fseek(file,0,SEEK_END));
 long elf_size=ftell(file);
 CHECK(elf_size>0&&!fseek(file,0,SEEK_SET));
 uint8_t *elf=malloc((size_t)elf_size);
 CHECK(elf&&fread(elf,1,(size_t)elf_size,file)==(size_t)elf_size&&!fclose(file));
 gh_disc *disc;
 CHECK(!gh_disc_open(argv[1],&disc));
 size_t room_size,resource_size;
 uint8_t *room_data=load(disc,"st1/r102.dat",&room_size);
 uint8_t *resource=load(disc,"om/om38.dat",&resource_size);
 gh_bundle room;
 gh_bundle_entry oms;
 CHECK(!gh_bundle_open(room_data,room_size,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements records={0};
 int original;
 CHECK(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};
 gh_room_state room_state;
 uint8_t start=0;
 CHECK(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&start));
 CHECK(!gh_room_state_select_002bebc8(&prepare,0x102,0,&room_state));
 gh_heap *heap;
 gh_room_pools pools={0};
 gh_room_pools unrelated_pool={0};
 CHECK(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 CHECK(!gh_game_room_pools_initialize_002a5d80(&unrelated_pool,&room,heap));
 gh_stage_slots global_slots={0},room_slots={0};
 gh_game_objects *global,*local;
 CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&local));
 CHECK(!gh_stage_slots_reset(&global_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 CHECK(!gh_game_objects_add_pinned_001fece0(local,0x338,resource,resource_size,&original));
 CHECK(!gh_game_objects_set_file_extent(local,0x338,resource,resource_size));
 gh_boot_work work={.room=0x102};
 gh_game_math_globals math={0};
 CHECK(!gh_game_math_globals_from_elf(&math,elf,(size_t)elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};
 CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 size_t baseline=gh_heap_used(heap);
 gh_game_init_state *hitareas=malloc(sizeof(*hitareas));
 CHECK(hitareas);
 gh_game_init_state_initialize(hitareas);
 uint32_t frontier;
 CHECK(!gh_hitarea_objects_construct_001fde00(hitareas,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitareas));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t serial=0;
 uint32_t fog=0;
 gh_game_scene_tables tables={0};CHECK(!gh_scene_actors_0012e670(&tables,&room));
 gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_object_resource_bindings resources={0};
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,
  .init=hitareas,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=(size_t)elf_size};
 gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&room_state,
  .objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&init};
 gh_om_factory factory={0};
 CHECK(!gh_om_factory_bind(&factory,&bindings,25));

 _Alignas(16) uint8_t storage[GH_OM338_BYTES];
 memset(storage,0xa5,sizeof(storage));
 gh_title_player_view constructed;
 CHECK(gh_om338_construct_0019ded0(storage,sizeof(storage)-1,&constructed)==GH_PLACE_BOUNDS&&storage[0]==0xa5);
 CHECK(!gh_om338_construct_0019ded0(storage,sizeof(storage),&constructed));
 for(unsigned i=0;i<6;i++){
  const uint8_t *segment=storage+0x620+i*0x60;
  CHECK(!segment[0x54]&&segment[0x55]==0xa5&&word(segment+0x5c)==0xa5a5a5a5);
  for(unsigned j=0;j<5;j++)CHECK(!word(segment+j*16)&&word(segment+j*16+12)==0x3f800000);
 }

 for(unsigned i=0;i<2;i++){
  gh_om_placement_record record;
  CHECK(!gh_om_scene_record_at(&records,6+i,&record)&&record.type==0x338);
  CHECK(!memcmp(record.bytes+0x30,i?"om009":"om008",6));
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);
  if(status)fprintf(stderr,"row %u status %u frontier %08x detail %u\n",6+i,status,factory.frontier,factory.detail);
  CHECK(!status&&original&&factory.count==i+1);
  gh_om_object *object=&factory.objects[i];
  gh_om303_state *state=(gh_om303_state*)object->initialization;
  const uint8_t *actor=object->view.bytes;
  CHECK(object->allocation.bytes==GH_OM338_BYTES&&object->registered&&object->stage==7);
  CHECK(object->view.original_vtable214==0x426180&&word(actor+0x214)==0x426180);
  CHECK(!memcmp(actor+0x490,record.bytes,12)&&!memcmp(object->view.alias_f0,record.bytes,12));
  CHECK(!memcmp(actor+0x100,record.bytes+0x10,12));
  CHECK(state->segments==actor+0x620&&actor[0x60c]==6&&word(actor+0x5ec)==7);
  CHECK(word(actor+0x548)==0x00010001&&(word(actor+0x610)&0xffff)==30);
  gh_actor_model *model=NULL;
  CHECK(!gh_om_factory_model_at(&factory,object->handle,&model)&&model==&state->common.model);
  CHECK(model->part_count==6&&model->ready);
  CHECK(!gh_om338_break_owner(&pools,&object->view));
  for(unsigned part=1;part<6;part++)CHECK((word(model->parts[part].bytes+0x154)&0x18)==0x18);
  const uint8_t *node;
  gh_collision_pair_shape box;
  CHECK(state->common.hitarea_created&&state->common.hitarea.group==2);
  CHECK(!gh_hitarea_node_at(&state->common.hitarea,0,&node,&box)&&word(box.record+0xe0)==4);
  CHECK(word(box.record+0x1f0)==0x3f19999a&&word(box.record+0x1f4)==0x3f800000&&word(box.record+0x1f8)==0x3f19999a);
  CHECK(state->sphere_created&&state->sphere_unit.group==1&&
        (word(state->sphere_unit.bytes)&1)&&(word(state->sphere_unit.bytes+0x46)&0xffffu)==0x32);
  gh_collision_pair_shape sphere;
  CHECK(!gh_hitarea_node_at(&state->sphere_unit,0,&node,&sphere)&&!(word(sphere.record)&2)&&
        word(sphere.record+0x1f0)==0x3f800000);
  gh_om_frame_state frame={0};
  gh_object_opacity_environment environment={.init=hitareas};
  CHECK(!gh_om_frame_bind_environment(&frame,&environment));
  gh_object_move_request request={.handle=object->handle,.original_entry=0x19e150,.actor=object->view};
  CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier&&(word(actor+0x610)&0xffff)==29&&!actor[0x2f4]);
  CHECK(!gh_om_frame_next_call(&frame));
  CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier&&(word(actor+0x610)&0xffff)==28&&!actor[0x2f4]);
  CHECK(!gh_om_frame_next_call(&frame));
  const uint32_t paused=0x20000000;
  memcpy((uint8_t*)&work+0x5d8,&paused,4);
  CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier&&(word(actor+0x610)&0xffff)==28);
  memset((uint8_t*)&work+0x5d8,0,4);
  if(i==0){
   /* Directed service/retry contract fixture only: injected state 2 is not
    * evidence that a natural R102 recording reaches this state. The actor,
    * model and room resource remain those loaded from the actual ISO. */
   static const float rate=1.0f;
   gh_game_collision_solids solids={0};
   gh_camera_envelope envelope={0};
   CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)elf_size,&frontier));
   om338_break_probe probe={.collision_key=(uint64_t)word(actor+0x544)<<32|word(actor+0x540)};
   gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids,
    .context=&probe,.break_effect=om338_break_effect_probe,.break_sound=om338_break_sound_probe,
    .break_collision=om338_collision_probe,.remove_sound=om338_remove_probe,
    .fragment_atan_coeff=envelope.atan_coeff};
   CHECK(word(actor+0x5ec)==7&&half(actor+0x5f6)==0&&word(actor+0x560)==0xffff);
   CHECK(!word(actor+0x600)&&!word(actor+0x604)&&state->sphere_created);
   /* Explicit fixture clock and RNG, never an actor/continuation shortcut. */
   put_word((uint8_t *)&work+0x574,0x3f800000u);
   put_word(hitareas->enemies+0x548,0x3f800000u);
   gh_game_mt_seed_0030f2b0(&hitareas->random,42);
   CHECK(!gh_om338_break_factory(&state->common.model));
   put_word((uint8_t *)actor+0x2f4,2);
   CHECK(gh_om338_break_factory(&state->common.model)==&factory);
   gh_title_player_view copied_actor=object->view;
   CHECK(gh_om338_break_owner(&pools,&object->view)==object);
   CHECK(gh_om338_break_owner(&pools,&state->common.model.root)==object);
   CHECK(!gh_om338_break_owner(&pools,&copied_actor));
   CHECK(!gh_om338_break_owner(&unrelated_pool,&object->view));
   gh_actor_model copied_model=state->common.model;
   CHECK(!gh_om338_break_factory(&copied_model));
   CHECK(!gh_om_frame_next_call(&frame)&&!gh_om_frame_bind_runtime(&frame,&runtime));
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x306838&&probe.effects==1&&!probe.sounds);
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x2cba48&&probe.effects==2&&probe.sounds==1);
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x1331b8&&probe.effects==2&&probe.sounds==2&&probe.collisions==1);
   uint8_t fragments_before[6*0x60];memcpy(fragments_before,state->segments,sizeof(fragments_before));
   gh_game_mt after_spawn=hitareas->random;
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   CHECK(frame.complete&&!frontier&&probe.collisions==2&&probe.effects==2&&probe.sounds==2);
   CHECK(!memcmp(&after_spawn,&hitareas->random,sizeof(after_spawn)));
   CHECK(actor[0x2f4]==2&&actor[0x2f5]==1&&half(actor+0x60e)==29);
   CHECK((word(actor+0x5b0)&0x1a)==0x12&&!(word(actor+0x5b8)&0x40));
   CHECK(half(node+0x30)==4&&(word(sphere.record)&2));
   for(unsigned fragment=0;fragment<6;++fragment){
    CHECK(state->segments[fragment*0x60+0x54]==1);
    CHECK(memcmp(fragments_before+fragment*0x60,state->segments+fragment*0x60,0x30));
   }
   for(unsigned step=1;step<=45;++step){
    gh_hitarea_frame hit_frame={0};
    CHECK(!gh_hitarea_frame_resume_001fdfd8(hitareas,&work,rate,GH_STATIC_BINARY32_REFERENCE,&hit_frame,&frontier));
    if(step<=4)CHECK(half(node+0x30)==4-step&&!!(word(sphere.record)&2)==(step<4));
    CHECK(!gh_om_frame_next_call(&frame));
    gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
    if(moved)fprintf(stderr,"OM338 step%u status%u frontier%08x phase%u special%u\n",step,moved,frontier,actor[0x2f5],frame.special_phase);
    CHECK(!moved&&frame.complete&&!frontier);
    if(step==28)CHECK(actor[0x2f5]==1&&half(actor+0x60e)==1);
    if(step==29)CHECK(actor[0x2f5]==2&&half(actor+0x60e)==15);
    if(step==44)CHECK(actor[0x2f5]==3&&half(actor+0x60e)==0&&word(actor+0x24c)==0);
   }
   CHECK(actor[0x2f4]==3&&!actor[0x2f5]);
   CHECK(!gh_om_frame_next_call(&frame));
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x2cbe18&&probe.removes==1);
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   CHECK(probe.removes==2&&(word(actor+0x250)&0x80000002u)==0x80000002u);
   gh_collision_scroll_mutation scroll={0};
   retire_probe retirement={.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids}};
   gh_game_object_step trans={0};CHECK(!gh_game_object_step_construct_002c53a8(&trans,hitareas));
   trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&retirement,.elf=elf,.elf_bytes=(size_t)elf_size};
   trans.live_bound=1;
   gh_object_trans_bindings trans_bindings={.invoke=retire_invoke,.context=&retirement};
   CHECK(!gh_game_object_step_bind_trans(&trans,&trans_bindings));
   int erased=0;
   for(unsigned step=0;step<3&&!erased;++step){
    gh_object_step_status status=gh_object_live_trans_one_0030f650(&trans,&pools,&work,object->handle,&erased,&frontier);
    if(status)fprintf(stderr,"OM338 retirement status%u frontier%08x stage%u prefix%u\n",status,frontier,retirement.state.stage,retirement.state.prefix.stage);
    CHECK(!status);
   }
   CHECK(erased&&retirement.calls==1&&retirement.state.stage==5);
   CHECK(!object->view.bytes&&!object->registered&&!object->acquired&&!object->initialization);
   puts("PASS directed actual OM338 natural break/fade/remove/retirement; retry effects/sound/collision; sphere four frames; six fragments");

  }
 }
 CHECK(!gh_om338_break_owner(&pools,&factory.objects[1].view));
 static const struct {
  const char *path;
  uint16_t kind;
  unsigned row, count;
  uint32_t vtable, move, box[3];
 } cases[]={
  {"om/om1b.dat",0x31b,20,5,0x424790,0x1936a8,{0x3f970a3d,0x3fce147b,0x3f2b851f}},
  {"om/om36.dat",0x336,24,5,0x425fb0,0x19dbd8,{0x3fa66666,0x3ff33333,0x3f4ccccd}},
  {"om/om37.dat",0x337,25,6,0x426098,0x19de60,{0x3f4ccccd,0x40933333,0x3f4ccccd}},
 };
 uint8_t *prop_resource[sizeof(cases)/sizeof(cases[0])];
 for(size_t i=0;i<sizeof(cases)/sizeof(cases[0]);i++){
  size_t extent;
  prop_resource[i]=load(disc,cases[i].path,&extent);
  CHECK(!gh_game_objects_add_pinned_001fece0(local,cases[i].kind,prop_resource[i],extent,&original));
  CHECK(!gh_game_objects_set_file_extent(local,cases[i].kind,prop_resource[i],extent));
  gh_om_placement_record record;
  CHECK(!gh_om_scene_record_at(&records,cases[i].row,&record)&&record.type==cases[i].kind);
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&record,&original);
  if(status)fprintf(stderr,"%x frontier %08x detail %u\n",cases[i].kind,factory.frontier,factory.detail);
  CHECK(!status&&original&&factory.count==3+i);
  gh_om_object *object=&factory.objects[2+i];
  gh_om303_state *state=(gh_om303_state*)object->initialization;
  uint8_t *actor=object->view.bytes;
  CHECK(object->view.original_vtable214==cases[i].vtable&&
    !memcmp(actor+0x490,record.bytes,12)&&!memcmp(actor+0x100,record.bytes+0x10,12));
  CHECK(state->common.model.ready&&actor[0x60c]==cases[i].count&&state->segments==actor+0x620);
  CHECK(state->common.hitarea_created&&state->common.hitarea.group==2&&!state->sphere_created);
  const uint8_t *node;
  gh_collision_pair_shape box;
  CHECK(!gh_hitarea_node_at(&state->common.hitarea,0,&node,&box)&&word(box.record+0xe0)==4);
  for(unsigned axis=0;axis<3;axis++)CHECK(word(box.record+0x1f0+4*axis)==cases[i].box[axis]);
  gh_om_frame_state frame={0};
  gh_object_opacity_environment environment={.init=hitareas};
  CHECK(!gh_om_frame_bind_environment(&frame,&environment));
  gh_object_move_request move={.handle=object->handle,.original_entry=cases[i].move,.actor=object->view};
  CHECK(!gh_om_frame_move(&frame,&factory,&move,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier&&(word(actor+0x610)&0xffff)==29&&!actor[0x2f4]);
 }
 gh_om_door_shared shared331={0};
 CHECK(!gh_om_door_shared_from_elf(&shared331,elf,(size_t)elf_size));
 init.door_shared=&shared331;
 size_t alternate_extent;
 uint8_t *alternate=load(disc,"om/om31.dat",&alternate_extent);
 CHECK(!gh_game_objects_add_pinned_001fece0(local,0x331,alternate,alternate_extent,&original));
 CHECK(!gh_game_objects_set_file_extent(local,0x331,alternate,alternate_extent));
 for(unsigned i=0;i<2;i++){
  gh_om_placement_record record;
  CHECK(!gh_om_scene_record_at(&records,28+i,&record)&&record.type==0x331&&record.bytes[0x2d]==i+1);
  CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==6+i);
  gh_om_object *object=&factory.objects[5+i];
  gh_om_init_state *state=object->initialization;
  uint8_t *actor=object->view.bytes;
  CHECK((word(actor+0x254)&0x10000000u)&&actor[0x2d4]==i+1);
  for(unsigned slot=1;slot<16;slot++)CHECK(actor[0x2d4+slot]==255);
  CHECK(state->door_segments==actor+0x650&&object->view.original_vtable214==0x425b90);
  CHECK(object->view.size==0x8f0&&state->geometry_state.box&&actor[0x624]==7);
  const uint8_t *node;
  gh_collision_pair_shape box;
  CHECK(!gh_hitarea_node_at(&state->hitarea,0,&node,&box));
  CHECK(word(box.record+0xe0)==4&&word(box.record+0x1f0)==0x3fc00000&&
        word(box.record+0x1f4)==0x4019999a&&word(box.record+0x1f8)==0x3e4ccccd);
  gh_om_frame_state frame={0};
  gh_object_opacity_environment environment={.init=hitareas};
  CHECK(!gh_om_frame_bind_environment(&frame,&environment));
  gh_object_move_request move={.handle=object->handle,.original_entry=0x19c518,.actor=object->view};
  CHECK(!gh_om_frame_move(&frame,&factory,&move,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier);
  actor[0x2f4]=1;
  CHECK(!gh_om_frame_next_call(&frame));
  CHECK(!gh_om_frame_move(&frame,&factory,&move,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(frame.complete&&!frontier&&actor[0x2f5]==1&&(word(actor+0x62c)&0xffff)==14);
 }
 CHECK(serial==7&&!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 uint8_t *door_pair=check_r102_door_pair(disc,&records,&bindings,&init,&tables);
 CHECK(gh_heap_used(heap)==baseline);
 free(alternate);
 puts("PASS actual R102 OM331 authored TXE rows 0 and 1 choose the corresponding textures");
 puts("PASS actual R102 031B, 0336 and 0337 original geometry, boxes, fragment and Move profiles");
 CHECK(!pools.vectors[0].count&&!pools.vectors[3].count&&!pools.arenas[2].live_allocations);
 CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&
       !gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);
 free(door_pair);
 gh_game_objects_destroy(global);
 CHECK(!gh_game_room_pools_release(&unrelated_pool));
 CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 for(size_t i=0;i<sizeof(prop_resource)/sizeof(prop_resource[0]);i++)free(prop_resource[i]);
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);
 puts("PASS R102 OM338 placements, break retries, six fragments, timed sphere, fade and registered destruction");
 return 0;
}
