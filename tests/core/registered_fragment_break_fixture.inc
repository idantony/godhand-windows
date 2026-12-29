#include "frame_state.h"
#include "game_om303.h"
#include "../../src/assets/elf_file_span.h"
#include "game_om_fragments.h"
#include "game_om_frame.h"
#include "game_om_break.h"
#include "disc.h"
#include "game_camera_envelope.h"
#include "game_hitarea_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
 const char *room_asset,*object_asset;
 uint16_t room,kind;
 unsigned row,count;
 uint32_t move,destructor;
 int sphere;
} gh_fragment_break_fixture_config;

#define CHECK(condition) do {if(!(condition)){fprintf(stderr,"line %d: %s\n",__LINE__,#condition);exit(1);}}while(0)
static uint32_t word(const uint8_t *p){uint32_t value;memcpy(&value,p,4);return value;}
static uint16_t half(const uint8_t *p){uint16_t value;memcpy(&value,p,2);return value;}
static void put_word(uint8_t *p,uint32_t value){memcpy(p,&value,4);}

typedef struct {unsigned effects,sounds,collisions,removes,first_program;uint64_t collision_key;} om338_break_probe;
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
 CHECK(request&&request->bank==2&&request->program==(probe->sounds<2?(int)probe->first_program:0x13));
 if(handle)*handle=0;
 if((++probe->sounds&1u)!=0){if(frontier)*frontier=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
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
 retire_probe *probe=raw;CHECK(work->room==probe->bindings.factory->bindings.work->room&&request->original_entry==gh_om_retire_entry(probe->bindings.factory->objects[0].source.type)&&request->argument==3);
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

static int gh_run_fragment_break_fixture(int argc,char **argv,const gh_fragment_break_fixture_config *cfg)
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
 uint8_t *room_data=load(disc,cfg->room_asset,&room_size);
 uint8_t *resource=load(disc,cfg->object_asset,&resource_size);
 gh_bundle room;
 gh_bundle_entry oms;
 CHECK(!gh_bundle_open(room_data,room_size,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements records={0};
 int original;
 CHECK(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};
 gh_room_state room_state;
 uint8_t start=0;
 CHECK(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},cfg->room,&start));
 CHECK(!gh_room_state_select_002bebc8(&prepare,cfg->room,0,&room_state));
 gh_heap *heap;
 gh_room_pools pools={0};
 gh_room_pools unrelated_pool={0};
 CHECK(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 CHECK(!gh_game_room_pools_initialize_002a5d80(&unrelated_pool,&room,heap));
 gh_stage_slots global_slots={0},room_slots={0};
 gh_game_objects *global,*local;
 CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&local));
 CHECK(!gh_stage_slots_reset(&global_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 CHECK(!gh_game_objects_add_pinned_001fece0(local,cfg->kind,resource,resource_size,&original));
 CHECK(!gh_game_objects_set_file_extent(local,cfg->kind,resource,resource_size));
 gh_boot_work work={.room=cfg->room};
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

 gh_om_placement_record record;CHECK(!gh_om_scene_record_at(&records,cfg->row,&record)&&record.type==cfg->kind);
 CHECK(gh_om_retire_entry(record.type)==cfg->destructor);
 CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==1);
 gh_om_object *object=&factory.objects[0];gh_om303_state *state=(gh_om303_state*)object->initialization;
 uint8_t *actor=object->view.bytes;
 /* Original317/318 each bind six parts and six fragment records.
  * The distinct319 class reserves five; never borrow its count for318. */
 const unsigned parts=cfg->count;
 CHECK(actor[0x60c]==cfg->count&&state->common.model.part_count==parts&&actor[0x2b4]==parts);
 CHECK(0x620u+cfg->count*0x60u<=object->view.size);
 CHECK(object->resource.file_extent==resource_size&&object->source.index==cfg->row&&object->registered);
 if(cfg->kind==0x317||cfg->kind==0x318||cfg->kind==0x319){
  const unsigned corner=cfg->kind==0x318,short_segment=cfg->kind==0x319;
  CHECK(object->view.original_vtable214==(cfg->kind==0x317?0x4243f0:corner?0x4244d8:0x4245c0)&&
    object->view.size==(short_segment?0x800u:0x860u));
  const uint32_t straight[]={0x40866666,0x3f99999a,0x3ecccccd};
  const uint32_t corner_a[]={0x3ecccccd,0x3f99999a,0x40133333},corner_b[]={0x40133333,0x3f99999a,0x3ecccccd};
  const uint32_t small[]={0x3fa66666,0x3ff33333,0x3f4ccccd};
  const uint32_t zero[]={0,0,0},offset_a[]={0,0,0x3f800000},offset_b[]={0xbf800000,0,0};
  for(unsigned i=0;i<(corner?2u:1u);i++){
   const uint8_t *node;gh_collision_pair_shape box;
   CHECK(!gh_hitarea_node_at(&state->common.hitarea,i,&node,&box)&&word(box.record+0xe0)==4);
   CHECK(!memcmp(box.record+0x1f0,corner?(i?corner_b:corner_a):short_segment?small:straight,12)&&
     !memcmp(box.record+0x130,corner?(i?offset_b:offset_a):zero,12));
  }
  const uint8_t *extra;gh_collision_pair_shape missing;
  CHECK(gh_hitarea_node_at(&state->common.hitarea,corner?2:1,&extra,&missing));
 }

 const uint8_t *node;gh_collision_pair_shape sphere;
 CHECK(!!state->sphere_created==cfg->sphere);
 if(cfg->sphere)CHECK(!gh_hitarea_node_at(&state->sphere_unit,0,&node,&sphere));
 gh_om_frame_state frame={0};gh_object_opacity_environment environment={.init=hitareas};
 CHECK(!gh_om_frame_bind_environment(&frame,&environment));
 gh_object_move_request request={.handle=object->handle,.original_entry=cfg->move,.actor=object->view};
   /* Exercise service retries on the actor and model loaded from the ISO. */
   static const float rate=1.0f;
   gh_game_collision_solids solids={0};
   gh_camera_envelope envelope={0};
   CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)elf_size,&frontier));
   om338_break_probe probe={.first_program=cfg->kind==0x320?10u:0u,
    .collision_key=(uint64_t)word(actor+0x544)<<32|word(actor+0x540)};
   gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids,
    .context=&probe,.break_effect=om338_break_effect_probe,.break_sound=om338_break_sound_probe,
    .break_collision=om338_collision_probe,.remove_sound=om338_remove_probe,
    .fragment_atan_coeff=envelope.atan_coeff};
   CHECK(word(actor+0x5ec)==7&&half(actor+0x5f6)==(cfg->kind==0x320?10:0)&&word(actor+0x560)==0xffff);
   CHECK(!word(actor+0x600)&&!word(actor+0x604)&&!!state->sphere_created==cfg->sphere);
   /* Explicit fixture clock and RNG, never an actor/continuation shortcut. */
   put_word((uint8_t *)&work+0x574,0x3f800000u);
   put_word(hitareas->enemies+0x548,0x3f800000u);
   gh_game_mt_seed_0030f2b0(&hitareas->random,42);
   CHECK(!gh_om_fragment_break_factory(&state->common.model));
   if (cfg->kind == 0x320) {
     /* The loaded ELF, not a synthetic A4 target, authorizes this same
      * real OMS45/46 owner. No HP, force, RNG or RoomSave writes belong
      * to the request leaf. */
     CHECK(object->view.size == 0x800);
     uint8_t before[0x800], expected[0x800];
     memcpy(before, actor, sizeof(before));
     memcpy(expected, actor, sizeof(expected));
     put_word(expected + 0x5b0, word(expected + 0x5b0) | 1u);
     put_word(expected + 0x2f4, 2);
     const gh_game_mt before_request = hitareas->random;
     const uint32_t before_handles = pools.next_object_handle;
     const uint8_t *dispatch = gh_elf_file_span(elf, (size_t)elf_size, 0x424c30 + 0xa0, 8);
     CHECK(dispatch && !word(dispatch) && word(dispatch + 4) == 0x1c3b98);
     gh_actor_model copied = state->common.model;
     CHECK(gh_om_start_break_001c3b98(&copied, &frontier) == GH_OBJSTEP_UNSUPPORTED &&
           frontier == 0x1c3b98 && !memcmp(before, actor, sizeof(before)));
     const gh_object_view saved = object->resource;
     object->resource.source.generation++;
     CHECK(gh_om_start_break_001c3b98(&state->common.model, &frontier) == GH_OBJSTEP_UNSUPPORTED &&
           !memcmp(before, actor, sizeof(before)));
     object->resource = saved;
     put_word((uint8_t *)dispatch + 4, 0x1c3b9c);
     CHECK(gh_om_start_break_001c3b98(&state->common.model, &frontier) == GH_OBJSTEP_UNSUPPORTED &&
           !memcmp(before, actor, sizeof(before)));
     put_word((uint8_t *)dispatch + 4, 0x1c3b98);
     CHECK(!gh_om_start_break_001c3b98(&state->common.model, &frontier) && !frontier &&
           !memcmp(expected, actor, sizeof(expected)) &&
           !memcmp(&before_request, &hitareas->random, sizeof(before_request)) &&
           pools.next_object_handle == before_handles);
     actor[0x2f5] = 3;
     actor[0x2f6] = 4;
     actor[0x2f7] = 5;
     CHECK(!gh_om_start_break_001c3b98(&state->common.model, &frontier) &&
           !memcmp(expected, actor, sizeof(expected)));
     put_word(actor + 0x5b0, word(actor + 0x5b0) | 2u);
     actor[0x2f5] = 3;
     actor[0x2f6] = 4;
     actor[0x2f7] = 5;
     memcpy(before, actor, sizeof(before));
     CHECK(!gh_om_start_break_001c3b98(&state->common.model, &frontier) &&
           !memcmp(before, actor, sizeof(before)));
     memcpy(actor, expected, sizeof(expected));
   } else
     put_word((uint8_t *)actor + 0x2f4, 2);
   CHECK(gh_om_fragment_break_factory(&state->common.model)==&factory);
   gh_title_player_view copied_actor=object->view;
   CHECK(gh_om338_break_owner(&pools,&object->view)==NULL);
   CHECK(gh_om338_break_owner(&pools,&state->common.model.root)==NULL);
   CHECK(!gh_om338_break_owner(&pools,&copied_actor));
   CHECK(!gh_om338_break_owner(&unrelated_pool,&object->view));
   gh_actor_model copied_model=state->common.model;
   CHECK(!gh_om_fragment_break_factory(&copied_model));
   if (cfg->kind == 0x317 || cfg->kind == 0x318 || cfg->kind == 0x319 || cfg->kind == 0x31a ||
       cfg->kind == 0x31b || cfg->kind == 0x32f || cfg->kind == 0x337 || cfg->kind == 0x339 ||
       cfg->kind == 0x320 || cfg->kind == 0x42f || cfg->kind == 0x381) {
     /* Same real OMS owner, independently corrupted identities. None may
     * borrow its positional effect or attached breaking voice. */
     gh_object_view saved_resource = object->resource;
     object->resource.kind ^= 1;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->resource = saved_resource;
     object->resource.bytes = NULL;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->resource = saved_resource;
     object->resource.file_extent_known = 0;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->resource = saved_resource;
     const uint8_t *source = object->source.bytes;
     object->source.bytes = NULL;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->source.bytes = source;
     object->runtime_created = 1;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->runtime_created = 0;
     object->registered = 0;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->registered = 1;
     uint32_t saved_handle = object->handle;
     object->handle++;
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     object->handle = saved_handle;
     uint32_t saved_vtable = word(actor + 0x214);
     put_word(actor + 0x214, saved_vtable + 4);
     CHECK(!gh_om_fragment_break_factory(&state->common.model));
     put_word(actor + 0x214, saved_vtable);
     put_word(actor + 0x2f4, 3);
     if (cfg->kind == 0x320 || cfg->kind == 0x42f || cfg->kind == 0x381)
       CHECK(gh_om_fragment_break_factory(&state->common.model) == &factory);
     else
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
     put_word(actor + 0x2f4, 2);
     if (cfg->kind == 0x42f || cfg->kind == 0x381) {
       const uint16_t saved_room = work.room;
       work.room = 0x702;
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
       work.room = saved_room;
       object->resource.source.generation++;
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
       object->resource = saved_resource;
       uint8_t *saved_segments = state->segments;
       state->segments += 0x60;
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
       state->segments = saved_segments;
       actor[0x60c] = (uint8_t)(cfg->count + 1);
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
       actor[0x60c] = (uint8_t)cfg->count;
       put_word(actor + 0x5ec, 8);
       CHECK(!gh_om_fragment_break_factory(&state->common.model));
       put_word(actor + 0x5ec, 7);
     }
     CHECK(gh_om_fragment_break_factory(&state->common.model) == &factory);
   }
   CHECK(!gh_om_frame_bind_runtime(&frame,&runtime));
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x306838&&probe.effects==1&&!probe.sounds);
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x2cba48&&probe.effects==2&&probe.sounds==1);
   const unsigned sound_calls=cfg->kind==0x32f?4u:2u;
   if(cfg->kind==0x32f){
    const gh_game_mt held=hitareas->random;
    CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
    CHECK(frontier==0x2cba48&&probe.effects==2&&probe.sounds==3&&frame.special_phase==10&&
          !memcmp(&held,&hitareas->random,sizeof(held)));
   }
   /* An extra fragment must fail before any RNG draws. */
   gh_game_mt before_bad=hitareas->random;actor[0x60c]=(uint8_t)(cfg->count+1);
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c3540);
   CHECK(!memcmp(&before_bad,&hitareas->random,sizeof(before_bad)));actor[0x60c]=(uint8_t)cfg->count;
   gh_game_mt expected_spawn=hitareas->random;uint32_t ignored,expected_spin[10][3];
   for(unsigned part=0;part<cfg->count;part++)for(unsigned draw=0;draw<6;draw++){
    CHECK(!gh_game_mt_next_0030f348(&expected_spawn,&ignored));
    if(draw>=3){uint32_t bits=gh_frame_jitter_bits_0031d020_word(ignored);float jitter;memcpy(&jitter,&bits,4);const float spin=jitter*.1f;memcpy(&expected_spin[part][draw-3],&spin,4);}
   }
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==0x1331b8&&probe.effects==2&&probe.sounds==sound_calls&&probe.collisions==1);
   CHECK(!memcmp(&expected_spawn,&hitareas->random,sizeof(expected_spawn)));
   uint8_t fragments_before[10*0x60];memcpy(fragments_before,state->segments,cfg->count*0x60);
   gh_game_mt after_spawn=hitareas->random;
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   CHECK(frame.complete&&!frontier&&probe.collisions==2&&probe.effects==2&&probe.sounds==sound_calls);
   CHECK(!memcmp(&after_spawn,&hitareas->random,sizeof(after_spawn)));
   CHECK(actor[0x2f4]==2&&actor[0x2f5]==1&&half(actor+0x60e)==29);
   CHECK((word(actor+0x5b0)&0x1a)==0x12&&!(word(actor+0x5b8)&0x40));
   if(cfg->sphere)CHECK(half(node+0x30)==4&&(word(sphere.record)&2));
   for(unsigned fragment=0;fragment<cfg->count;++fragment){
    CHECK(state->segments[fragment*0x60+0x54]==1);
    CHECK(!memcmp(state->segments+fragment*0x60+0x30,expected_spin[fragment],12));
    CHECK(memcmp(fragments_before+fragment*0x60,state->segments+fragment*0x60,0x30));
   }
   for(unsigned step=1;step<=45;++step){
    gh_hitarea_frame hit_frame={0};
    CHECK(!gh_hitarea_frame_resume_001fdfd8(hitareas,&work,rate,GH_STATIC_BINARY32_REFERENCE,&hit_frame,&frontier));
    if(cfg->sphere&&step<=4)CHECK(half(node+0x30)==4-step&&!!(word(sphere.record)&2)==(step<4));
    CHECK(!gh_om_frame_next_call(&frame));
    gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
    if(moved)fprintf(stderr,"OM303 step%u status%u frontier%08x phase%u special%u\n",step,moved,frontier,actor[0x2f5],frame.special_phase);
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
    if(status)fprintf(stderr,"OM303 retirement status%u frontier%08x stage%u prefix%u\n",status,frontier,retirement.state.stage,retirement.state.prefix.stage);
    CHECK(!status);
   }
   CHECK(erased&&retirement.calls==1&&retirement.state.stage==5);
   CHECK(!object->view.bytes&&!object->registered&&!object->acquired&&!object->initialization);
   printf("PASS real room%04X OMS%u OM%04X break/fade/remove/retirement; retries and owner/count negatives; %u fragments/%u MT draws; sphere%d\n",cfg->room,cfg->row,cfg->kind,cfg->count,cfg->count*6,cfg->sphere);
 CHECK(!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&
       !gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 CHECK(!gh_game_room_pools_release(&unrelated_pool));
 CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);return 0;
}
