#include "frame_state.h"
#include "game_om354.h"
#include "game_om35ef.h"
#include "game_om_fragments.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_hitarea_frame.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"R604props line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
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

static void check_r601_single_doors(char **argv,unsigned kind,unsigned row,uint32_t move,uint32_t destructor,uint32_t vtable){
 char resource_path[32];snprintf(resource_path,sizeof(resource_path),"ol/ol%02x.dat",kind&255);
 const r601_prop_fixture_config instance={"st6/r604.dat",resource_path,0x604,(uint16_t)kind,row,1,move,destructor,0};
 const r601_prop_fixture_config *cfg=&instance;
 const unsigned placements=1;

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
 C(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED&&records.count==20&&records.version==3);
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
  C(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==i+1);
  gh_om_object *o=&factory.objects[i];gh_om_init_state *st=o->initialization;uint8_t *a=o->view.bytes;
  C(o->stage==7&&o->view.size==0xa30&&w(a+0x214)==vtable&&st->stage==4&&!st->hitarea_created&&!st->geometry_state.complete&&gh_ol2b_registered_owner(&st->model,NULL)==o);
  C(w(a+0xa24)==1&&!a[0xa28]&&!a[0xa29]&&(w(a+0x250)&0x10000)&&(w(a+0x5b8)&8)&&st->model.part_count>=3);
  static const uint32_t open[3][3]={{0xbe6e8ec8,0x3f538d8a,0x3f182678},{0,0x3f5bd3e5,0},{0xbeb5d4db,0x3ee1c52c,0xbeaa3011}};
  for(unsigned part=0;part<3;part++){const gh_actor_part*node;C(!gh_actor_model_part_at(&st->model,part,&node)&&!memcmp(node->bytes+0x100,open[part],12));uint8_t*r=a+0x600+part*0x160;C(!w(r)&&!w(r+4)&&!w(r+8)&&w(r+0x5c)==0x3f800000&&w(r+0x12c)==0x3f800000);}

 }
 after_init=hitareas->random;
 gh_audio_registry *audio;gh_se_voice_engine *voices;gh_se_mix mix;
 C(!gh_audio_registry_create(&audio)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(audio,(gh_audio_output*)(void*)&work,&mix,&voices));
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
  int state=-1,active=-1;C(!gh_ol2b_get_state_00180688(o,&state,&frontier)&&state==1&&!gh_ol2b_is_active_00180690(o,&active,&frontier)&&!active);
  const uint32_t entries[]={0x1804f8,0x180388,0x180440};
  static const uint32_t angles[3][3][3]={
   {{0xbe12565c,0x3f6ce0b5,0x3f83bfca},{0,0x3faf5c09,0},{0xbe2ce0a5,0x3eaa5b87,0xbc607978}},
   {{0xbe6e8ec8,0x3f538d8a,0x3f182678},{0,0x3f5bd3e5,0},{0xbeb5d4db,0x3ee1c52c,0xbeaa3011}},
   {{0xbd5b9cfe,0x3f89a233,0x3f43f7e7},{0,0x4008b8dc,0},{0xbc99b360,0x3df92358,0xbc16fbee}}};
  for(unsigned n=0;n<3;n++){C(!gh_ol2b_control(o,entries[n],&frontier)&&w(o->view.bytes+0xa24)==n&&!w(o->view.bytes+0x2f4));for(unsigned k=0;k<3;k++){const gh_actor_part*part;C(!gh_actor_model_part_at(&o->initialization->model,k,&part)&&!memcmp(part->bytes+0x100,angles[n][k],12));}uint8_t copy[0xa30];memcpy(copy,o->view.bytes,sizeof(copy));C(!gh_ol2b_control(o,entries[n],&frontier)&&!memcmp(copy,o->view.bytes,sizeof(copy)));}
  const uint32_t command[]={0x180310,0x180338,0x180360},pcs[]={0x17fda0,0x17ff68,0x180140};
  for(unsigned n=0;n<3;n++){C(!gh_ol2b_control(o,n==1?0x180388:0x180440,&frontier)&&!gh_ol2b_control(o,command[n],&frontier));gh_om_frame_state pending={0};C(gh_om_frame_move(&pending,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==pcs[n]);const size_t used=gh_heap_used(heap);C(gh_om_frame_move(&pending,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==pcs[n]&&gh_heap_used(heap)==used&&!memcmp(&after_init,&hitareas->random,sizeof(after_init)));}
  C(!gh_ol2b_control(o,0x1804f8,&frontier)&&!gh_ol2b_get_state_00180688(o,&state,&frontier)&&!state);
  C(gh_ol2b_control(o,0x1805a8,&frontier)==GH_PLACE_UNSUPPORTED&&frontier==0x306528&&!o->view.bytes[0xa29]);C(!gh_ol2b_control(o,0x180648,&frontier));
  const size_t used=gh_heap_used(heap);uint8_t snapshot[0xa30];memcpy(snapshot,o->view.bytes,sizeof(snapshot));C(gh_ol2b_control(o,0x180388+4,&frontier)==GH_PLACE_ARGUMENT&&!memcmp(snapshot,o->view.bytes,sizeof(snapshot))&&gh_heap_used(heap)==used);
  ++o->resource.source.generation;C(gh_ol2b_control(o,0x180388,&frontier)==GH_PLACE_ARGUMENT&&!memcmp(snapshot,o->view.bytes,sizeof(snapshot)));--o->resource.source.generation;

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
 printf("PASS R604 real %X placements%u Init/3Sub/openPose/100coldMove/3Fix/3exactMotionFrontier/noMT/native mode3 heap0\n",kind,placements);
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);
}

int main(int argc,char**argv){C(argc==3);check_r601_single_doors(argv,0x42b,2,0x17fcb8,0x17fc30,0x422560);return 0;}
