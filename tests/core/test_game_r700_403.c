#include "frame_state.h"
#include "game_om303.h"
#include "game_om382.h"
#include "game_om_fragments.h"
#include "game_om_frame.h"
#include "disc.h"
#include "game_camera_envelope.h"
#include "game_hitarea_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include <stdio.h>
#include <math.h>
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

typedef struct {
 const gh_om_factory *factory;gh_om_object *object;
 unsigned effects,sound0,sound2,collisions;uint64_t collision_key;
} pillar_break_probe;
static gh_object_step_status pillar_effect(void *raw,const gh_actor_model *model,
 const uint32_t xyz[3],uint32_t yaw,uint32_t *pc)
{
 pillar_break_probe *p=raw;
 CHECK(gh_om_r700_pillar_factory(model)==p->factory&&
  model==&((gh_om303_state*)p->object->initialization)->common.model&&
  !memcmp(xyz,p->object->view.alias_f0,12)&&!yaw&&!p->sound0&&!p->sound2);
 *pc=0;if(++p->effects==1){*pc=0x306838;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static gh_actor_motion_status pillar_sound(void *raw,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 pillar_break_probe *p=raw;
 CHECK(r&&r->actor==&p->object->view&&gh_om_r700_pillar_factory(r->model)==p->factory&&
  r->bank==2&&(r->program==0||r->program==2)&&p->effects==2);
 unsigned *calls=r->program==0?&p->sound0:&p->sound2;
 CHECK(r->program==0?!p->sound2:p->sound0==2);
 *handle=0;*pc=0;if(++*calls==1){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status pillar_collision(void *raw,uint64_t key,uint32_t *pc)
{
 pillar_break_probe *p=raw;CHECK(key==p->collision_key&&p->effects==2&&p->sound0==2&&p->sound2==2);
 *pc=0;if(++p->collisions==1){*pc=0x1331b8;return GH_OBJSTEP_CALLEE;}
 return GH_OBJSTEP_OK;
}
static float random_float(gh_game_mt *mt,int unit)
{
 uint32_t draw,bits;CHECK(!gh_game_mt_next_0030f348(mt,&draw));
 bits=unit?gh_frame_unit_bits_0030f518_word(draw):gh_frame_jitter_bits_0031d020_word(draw);
 float v;memcpy(&v,&bits,4);return v;
}
typedef struct {gh_om300_retire_bindings bindings;gh_om300_full_retirement state;unsigned calls;uint32_t destructor;} retire_probe;
static gh_object_step_status retire_resolve(void *raw,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{
 retire_probe *probe=raw;*frontier=0;
 return gh_om_factory_object_view(probe->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static gh_object_step_status retire_invoke(void *raw,const gh_object_trans_request *request,
 const gh_boot_work *work,uint32_t *frontier)
{
 retire_probe *probe=raw;CHECK(work->room==probe->bindings.factory->bindings.work->room&&request->original_entry==probe->destructor&&request->argument==3);
 if(request->original_entry==0x1c91b0){
  CHECK(request->original_vtable==0x42aa98&&half(request->actor.bytes+0x2fe)==0x3b1);
 }else{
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
 }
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

static void check_room(char **argv,unsigned which){
 const gh_fragment_break_fixture_config cases[]={
  {"st7/r700.dat","ol/ol03.dat",0x700,0x403,0,6,0x16fe48,0x16fd08,0},
  {"st7/r700.dat","ol/ol04.dat",0x700,0x404,10,8,0x170130,0x16fff0,0},
  {"st7/r700.dat","ol/ol05.dat",0x700,0x405,20,8,0x170418,0x1702d8,0}
 };
 const gh_fragment_break_fixture_config *cfg=cases+which;
 const unsigned placements=which==2?7:10;
 const uint32_t height=which?0x40800000:0x40400000;
 const uint32_t vtable=which==0?0x420328:which==1?0x420410:0x4204f8;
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
 gh_game_mt_seed_0030f2b0(&hitareas->random,42);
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


 gh_camera_envelope envelope={0};CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)elf_size,&frontier));
 gh_game_mt after_init={0};
 for(unsigned i=0;i<placements;i++){
  gh_om_placement_record record;CHECK(!gh_om_scene_record_at(&records,cfg->row+i,&record)&&record.type==cfg->kind);
  CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==i+1);
  gh_om_object *o=&factory.objects[i];gh_om303_state *st=(gh_om303_state*)o->initialization;
  uint8_t *a=o->view.bytes;CHECK(o->stage==7&&o->view.size==(which?0x920:0x860)&&word(a+0x214)==vtable&&st->stage==5);
  CHECK(o->resource.bytes==resource&&!gh_om_fragment_effect_bank(cfg->kind));
  CHECK(a[0x60c]==cfg->count&&st->common.model.part_count==cfg->count&&st->segments==a+0x620);
  CHECK(!word(a+0x5e4)&&!word(a+0x5e8)&&!word(a+0x5ec)&&!word(a+0x5f0));
  CHECK(half(a+0x5f4)==0xffff&&half(a+0x5f6)==(which?0:0xffff)&&half(a+0x548)==1&&half(a+0x54a)==1&&half(a+0x610)==30);
  const uint8_t *node;gh_collision_pair_shape shape;const uint32_t zero[]={0,0,0};
  CHECK(!gh_hitarea_node_at(&st->common.hitarea,0,&node,&shape)&&word(shape.record+0xe0)==2&&word(shape.record+0x1f0)==height&&word(shape.record+0x1f4)==0x3f4ccccd&&!memcmp(shape.record+0x130,zero,12));
  CHECK(gh_hitarea_node_at(&st->common.hitarea,1,&node,&shape));
 }
 after_init=hitareas->random;
 gh_audio_registry *audio;gh_se_voice_engine *voices;gh_se_mix mix;
 CHECK(!gh_audio_registry_create(&audio)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(audio,(gh_audio_output*)(void*)&work,&mix,&voices));
 gh_object_opacity_environment environment={.init=hitareas};const float rate=1;
 gh_game_collision_solids solids={0};put_word((uint8_t*)&work+0x574,0x3f800000);put_word(hitareas->enemies+0x548,0x3f800000);
 for(unsigned i=0;i<placements;i++){
  gh_om_object *o=&factory.objects[i];gh_om_frame_state frame={0};gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids};
  CHECK(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));
  gh_object_move_request request={.handle=o->handle,.original_entry=cfg->move,.actor=o->view};
  const gh_game_mt cold=hitareas->random;
  for(unsigned j=0;j<3;j++){
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&!frontier);
   CHECK(!gh_om_frame_next_call(&frame));
  }
  CHECK(!memcmp(&cold,&hitareas->random,sizeof(cold))&&!word(o->view.bytes+0x2f4));
  gh_om_frame_state bad={0};gh_object_move_request wrong=request;wrong.original_entry+=4;
  CHECK(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  wrong=request;wrong.handle++;memset(&bad,0,sizeof(bad));CHECK(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(half(o->view.bytes+0x610)==27);
  gh_om_frame_state corrupted={0};
  CHECK(!gh_om_frame_bind_environment(&corrupted,&environment)&&!gh_om_frame_bind_runtime(&corrupted,&runtime));
  const gh_game_mt guard_mt=hitareas->random;const size_t guard_heap=gh_heap_used(heap);
  const uint32_t own_vtable=word(o->view.bytes+0x214);put_word(o->view.bytes+0x214,own_vtable+4);
  CHECK(gh_om_frame_move(&corrupted,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  put_word(o->view.bytes+0x214,own_vtable);
  memset(&corrupted,0,sizeof(corrupted));
  CHECK(!gh_om_frame_bind_environment(&corrupted,&environment)&&!gh_om_frame_bind_runtime(&corrupted,&runtime));
  ++o->resource.source.generation;
  CHECK(gh_om_frame_move(&corrupted,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  --o->resource.source.generation;
  CHECK(!memcmp(&guard_mt,&hitareas->random,sizeof(guard_mt))&&gh_heap_used(heap)==guard_heap);
  /* Missing original FX remains a rejecting frontier with no mutation.
   * A valid runtime must then issue FX,2:0,2:2 exactly once on success,
   * preserving each independent suspended call across retries. */
  put_word(o->view.bytes+0x2f4,2);
  CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x306838);
  const gh_game_mt retry_mt=hitareas->random;const size_t retry_heap=gh_heap_used(heap);
  CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x306838);
  CHECK(!memcmp(&retry_mt,&hitareas->random,sizeof(retry_mt))&&gh_heap_used(heap)==retry_heap);
  gh_om303_state *st=(gh_om303_state*)o->initialization;
  gh_actor_model copy=st->common.model;copy.native_identity=&copy;
  CHECK(gh_om_r700_pillar_factory(&st->common.model)==&factory&&!gh_om_r700_pillar_factory(&copy));
  pillar_break_probe probe={.factory=&factory,.object=o,
    .collision_key=(uint64_t)word(o->view.bytes+0x544)<<32|word(o->view.bytes+0x540)};
  runtime.context=&probe;runtime.break_effect=pillar_effect;runtime.break_sound=pillar_sound;
  runtime.break_collision=pillar_collision;runtime.fragment_atan_coeff=envelope.atan_coeff;
  CHECK(gh_om_frame_bind_runtime(&frame,&runtime)==GH_OBJSTEP_ARGUMENT);
  /* A new fixture invocation supplies the complete immutable runtime. */
  frame=(gh_om_frame_state){0};CHECK(!gh_om_frame_bind_environment(&frame,&environment));
  CHECK(!gh_om_frame_bind_runtime(&frame,&runtime));
  const uint32_t kick_bits[3]={0x42c80000,0x43480000,0xc2c80000}; /*100,200,-100*/
  memcpy(o->view.bytes+0x5c0,kick_bits,12);
  float initial_y[10];for(unsigned k=0;k<cfg->count;k++)memcpy(initial_y+k,st->common.model.parts[k].bytes+0xb4,4);
  for(unsigned attempt=0;attempt<3;attempt++){
   CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
   CHECK(frontier==(attempt?0x2cba48u:0x306838u)&&!memcmp(&retry_mt,&hitareas->random,sizeof(retry_mt)));
  }
  /* Second sound succeeds, then collision suspends AFTER exactly one kick. */
  CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x1331b8);
  gh_game_mt kicked=retry_mt;float expected_velocity[10][3];
  float root_y;memcpy(&root_y,o->view.alias_f0+4,4);
  for(unsigned k=0;k<cfg->count;k++){
   float x=random_float(&kicked,0),y=random_float(&kicked,1),z=random_float(&kicked,0);
   for(unsigned axis=0;axis<3;axis++)(void)random_float(&kicked,0);
   const double h=(double)initial_y[k]-root_y-2.0;
   const double attenuation=h<0?1:h<2?(2-h)*.5:0;
   expected_velocity[k][0]=(float)((1.0+(double)x*.2)*attenuation);
   expected_velocity[k][1]=(float)((2.0+.099999994+(double)y*.4)*attenuation);
   expected_velocity[k][2]=(float)((-1.0+(double)z*.2)*attenuation);
   float actual[3];memcpy(actual,st->segments+k*0x60+0x20,12);
   for(unsigned axis=0;axis<3;axis++)CHECK(fabsf(actual[axis]-expected_velocity[k][axis])<0.000002f);
   CHECK(word(st->segments+k*0x60+0x0c)==0x3f800000&&word(st->segments+k*0x60+0x4c)==0x3f800000);
  }
  CHECK(!memcmp(&kicked,&hitareas->random,sizeof(kicked)));
  CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&!frontier);
  CHECK(probe.effects==2&&probe.sound0==2&&probe.sound2==2&&probe.collisions==2&&half(o->view.bytes+0x60e)==29);
  CHECK(!memcmp(&kicked,&hitareas->random,sizeof(kicked)));
  for(unsigned tick=0;tick<45;tick++){
   CHECK(!gh_om_frame_next_call(&frame));
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&!frontier);
  }
  CHECK(word(o->view.bytes+0x2f4)==3&&probe.effects==2&&probe.sound0==2&&probe.sound2==2&&probe.collisions==2);
  CHECK(!memcmp(&kicked,&hitareas->random,sizeof(kicked))&&gh_heap_used(heap)==retry_heap);
  CHECK(gh_om_retire_entry(cfg->kind)==cfg->destructor&&!gh_om_retire_mark_00312708(&factory,o->handle,voices,&frontier));
 }
 after_init=hitareas->random;
 gh_collision_scroll_mutation scroll={0};
 for(unsigned i=0;i<placements;i++){
  gh_om_object *o=&factory.objects[i];const uint32_t handle=o->handle;
  retire_probe retirement={.destructor=cfg->destructor,.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids}};
  gh_game_object_step trans={0};CHECK(!gh_game_object_step_construct_002c53a8(&trans,hitareas));
  trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&retirement,.elf=elf,.elf_bytes=(size_t)elf_size};trans.live_bound=1;
  gh_object_trans_bindings tb={.invoke=retire_invoke,.context=&retirement};CHECK(!gh_game_object_step_bind_trans(&trans,&tb));
  int erased=0;for(unsigned j=0;j<3&&!erased;j++){
   gh_object_step_status x=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier);
   if(x)fprintf(stderr,"retire i%u status%u PC%X stage%u prefix%u\n",i,x,frontier,retirement.state.stage,retirement.state.prefix.stage);
   CHECK(!x);
  }
  CHECK(erased&&retirement.calls==1&&!o->registered&&!o->view.bytes&&!o->initialization);
  CHECK(!memcmp(&after_init,&hitareas->random,sizeof(after_init)));
 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio);
 CHECK(!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&
       !gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 CHECK(!gh_game_room_pools_release(&unrelated_pool));
 CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);
}

int main(int argc,char **argv)
{
 CHECK(argc==3);
 for(unsigned which=0;which<3;which++)check_room(argv,which);
 puts("PASS R700 genuine 10 OL03 + 10 OL04 + 7 OL05 placements, Cylinder, cold Move and native mode3, two original break sounds, FX retries, attenuated six-draw kicks, 45 frames and native retirement");
 return 0;
}
