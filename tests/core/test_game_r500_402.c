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

static void check_room(char **argv,int small){
 const gh_fragment_break_fixture_config cases[]={
  {"st5/r500.dat","ol/ol02.dat",0x500,0x402,0,9,0x16fbd8,0x16fa10,0},
  {"st5/r500.dat","ol/ol00.dat",0x500,0x400,7,6,0x16f5e8,0x16f438,0}
 };
 const gh_fragment_break_fixture_config *cfg=cases+small;
 const unsigned placements=small?3:5;
 const int fx_id=small?0x258:0x25a;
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
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&room));
 gh_effect_create_bindings fx={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&work,.random=&hitareas->random};
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,
  .init=hitareas,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=(size_t)elf_size};
 gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&room_state,
  .objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&init};
 gh_om_factory factory={0};
 CHECK(!gh_om_factory_bind(&factory,&bindings,25));


 const unsigned rows[]={0,1,2,3,6};gh_game_mt after_init={0};gh_effect_resource *bank=NULL;
 for(unsigned i=0;i<placements;i++){
  gh_om_placement_record record;CHECK(!gh_om_scene_record_at(&records,small?cfg->row+i:rows[i],&record)&&record.type==cfg->kind);
  /* First pending Init proves that bank registration is mandatory and resumable.
   * A second identical call cannot allocate another actor or consume MT. */
  if(!i){
   gh_scene_placement_status pending=gh_om_factory_create_record(&factory,&record,&original);
   if(pending!=GH_PLACE_UNSUPPORTED||original||factory.frontier!=0x305758||factory.count!=0)fprintf(stderr,"pending status%u PC%X original%d count%zu detail%u\n",pending,factory.frontier,original,factory.count,factory.detail);
   CHECK(pending==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x305758&&factory.count==0);
   const gh_game_mt saved=hitareas->random;const size_t used=gh_heap_used(heap);const uint8_t before_serial=serial;
   CHECK(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x305758&&factory.count==0);
   CHECK(!memcmp(&saved,&hitareas->random,sizeof(saved))&&gh_heap_used(heap)==used&&serial==before_serial);
   init.effects=&fx;
  }
  CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==i+1);
  gh_om_object *o=&factory.objects[i];gh_om_ol_fragment_state *st=(gh_om_ol_fragment_state*)o->initialization;
  uint8_t *a=o->view.bytes;CHECK(o->stage==7&&o->view.size==(small?0x860:0x980)&&word(a+0x214)==(small?0x420070:0x420240)&&st->fragment.stage==5);
  CHECK(st->bank_registered&&st->effects==effects&&st->resource.bytes==resource&&st->effect_data.bytes==resource+(small?0x3d40:0x6b80)&&st->effect_data.size==(small?0x1cc0:0x2280));
  CHECK(a[0x60c]==cfg->count&&st->fragment.common.model.part_count==cfg->count&&st->fragment.segments==a+0x620);
  CHECK(word(a+0x5ec)==1&&word(a+0x5e8)==(uint32_t)fx_id&&word(a+0x5f0)==(uint32_t)fx_id&&half(a+0x5f4)==0xffff&&!half(a+0x5f6)&&half(a+0x548)==1&&half(a+0x54a)==1&&((word(a+0x5a0)&0x10)!=0)==!small);
  const uint8_t *node;gh_collision_pair_shape shape;const uint32_t dims[]={small?0x3fcccccd:0x40266666,small?0x3f800000:0x3fe66666,0x3f99999a},zero[]={0,0,0};
  CHECK(!gh_hitarea_node_at(&st->fragment.common.hitarea,0,&node,&shape)&&word(shape.record+0xe0)==4&&!memcmp(shape.record+0x1f0,dims,12)&&!memcmp(shape.record+0x130,zero,12));
  CHECK(gh_hitarea_node_at(&st->fragment.common.hitarea,1,&node,&shape));
  bank=NULL;for(unsigned j=0;j<64;j++)if(effects->resources[j].kind==fx_id)bank=effects->resources+j;
  CHECK(bank&&bank->references==i+1&&effects->emd_tables[fx_id].bytes==resource+(small?0x59c0:0x8de0));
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
  for(unsigned j=0;j<3;j++){
   CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&!frontier);
   CHECK(!gh_om_frame_next_call(&frame));
  }
  CHECK(!memcmp(&after_init,&hitareas->random,sizeof(after_init))&&!word(o->view.bytes+0x2f4));
  gh_om_frame_state bad={0};gh_object_move_request wrong=request;wrong.original_entry+=4;
  CHECK(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  wrong=request;wrong.handle++;memset(&bad,0,sizeof(bad));CHECK(gh_om_frame_move(&bad,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  /* Explicit component input at the next genuine break call: OL bank, not
   * a successful generic positional effect or fabricated ready particles. */
  put_word(o->view.bytes+0x2f4,2);
  CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x306528);
  CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x306528);
  CHECK(!memcmp(&after_init,&hitareas->random,sizeof(after_init)));
  CHECK(gh_om_retire_entry(cfg->kind)==cfg->destructor&&!gh_om_retire_mark_00312708(&factory,o->handle,voices,&frontier));
 }
 /* 284F10 calls 30FA98 before virtual Init. The saved parent and
  * follower are exercised by EMA2, here verify the independent owner. */
 size_t b1size;
 uint8_t *b1=load(disc,"om/omb1.dat",&b1size);
 CHECK(!gh_game_objects_add_pinned_001fece0(local,0x3b1,b1,b1size,&original));
 CHECK(!gh_game_objects_set_file_extent(local,0x3b1,b1,b1size));
 gh_om_runtime_create create={0};gh_om_object *held=NULL;
 CHECK(gh_om_factory_create_0030fa98(&factory,&create,0x3b1,0,&held)==GH_PLACE_UNSUPPORTED&&!held&&!create.bound);
 CHECK(!gh_om_factory_create_0030fa98(&factory,&create,0x3b1,0xffff,&held)&&held&&held->registered);
 CHECK(held==factory.objects+placements&&held->view.size==0x790&&held->view.original_vtable214==0x42aa98);
 CHECK(!held->initialization&&held->resource.bytes==b1);
 CHECK(!gh_om_factory_initialize_runtime_weapon_001c9268(&factory,held));
 const gh_om382_state *weapon=(const gh_om382_state *)held->initialization;
 CHECK(weapon->common.stage==6&&weapon->common.model.ready&&weapon->hit_owned==3);
 CHECK(word(held->view.bytes+0x668)==100&&word(held->view.bytes+0x2f4)==0x20000);
 CHECK(!gh_om_factory_create_0030fa98(&factory,&create,0x3b1,0xffff,&held)&&held==factory.objects+placements);
 CHECK(factory.count==placements+1&&!gh_om_retire_mark_00312708(&factory,held->handle,voices,&frontier));
 after_init=hitareas->random;
 gh_collision_scroll_mutation scroll={0};
 for(unsigned i=0;i<=placements;i++){
  gh_om_object *o=&factory.objects[i];const uint32_t handle=o->handle;
  retire_probe retirement={.destructor=i==placements?0x1c91b0:cfg->destructor,.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=fx.storage}};
  gh_game_object_step trans={0};CHECK(!gh_game_object_step_construct_002c53a8(&trans,hitareas));
  trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&retirement,.elf=elf,.elf_bytes=(size_t)elf_size};trans.live_bound=1;
  gh_object_trans_bindings tb={.invoke=retire_invoke,.context=&retirement};CHECK(!gh_game_object_step_bind_trans(&trans,&tb));
  int erased=0;for(unsigned j=0;j<3&&!erased;j++){
   gh_object_step_status x=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier);
   if(x)fprintf(stderr,"retire i%u status%u PC%X stage%u prefix%u\n",i,x,frontier,retirement.state.stage,retirement.state.prefix.stage);
   CHECK(!x);
  }
  CHECK(erased&&retirement.calls==1&&!o->registered&&!o->view.bytes&&!o->initialization);
  if(i<placements)CHECK(bank->references==placements-1-i&&(i+1==placements?bank->kind==5:bank->kind==fx_id));
  CHECK(!memcmp(&after_init,&hitareas->random,sizeof(after_init)));
 }
 CHECK(!effects->emd_tables[fx_id].bytes);
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio);
 free(effects);free(esp);free(emit);free(core);
 CHECK(!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&
       !gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 CHECK(!gh_game_room_pools_release(&unrelated_pool));
 CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(hitareas);free(b1);free(resource);free(room_data);free(elf);gh_disc_close(disc);
}

int main(int argc,char **argv)
{
 CHECK(argc==3);
 check_room(argv,0);
 check_room(argv,1);
 puts("PASS R500 five OL02 and three OL00 placements, shape, effect lifetime, Move and retirement");
 return 0;
}
