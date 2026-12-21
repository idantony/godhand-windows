#include "frame_state.h"
#include "game_om303.h"
#include "game_om382.h"
#include "game_om35ef.h"
#include "scene_at_units.h"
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


static void float_move(gh_om_frame_state*f,const gh_om_factory*factory,const gh_object_move_request*q,const gh_boot_work*work,uint32_t*pc)
{gh_object_step_status status=gh_om_frame_move(f,factory,q,work,GH_STATIC_BINARY32_REFERENCE,pc);if(status)fprintf(stderr,"float status%d pc%x phase%u special%u\n",status,*pc,f->phase,f->special_phase);CHECK(!status&&f->complete&&!*pc&&!gh_om_frame_next_call(f));}
static void check_room(char **argv){
 FILE *file=fopen(argv[2],"rb");CHECK(file&&!fseek(file,0,SEEK_END));long elf_size=ftell(file);CHECK(elf_size>0&&!fseek(file,0,SEEK_SET));uint8_t *elf=malloc((size_t)elf_size);CHECK(elf&&fread(elf,1,(size_t)elf_size,file)==(size_t)elf_size&&!fclose(file));
 gh_disc *disc;CHECK(!gh_disc_open(argv[1],&disc));size_t room_size,resource_size[2];uint8_t *room_data=load(disc,"st6/r608.dat",&room_size),*resources_raw[2];resources_raw[0]=load(disc,"ol/ol22.dat",resource_size);resources_raw[1]=load(disc,"ol/ol21.dat",resource_size+1);
 gh_bundle room;gh_bundle_entry oms;CHECK(!gh_bundle_open(room_data,room_size,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements records={0};int original;CHECK(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED&&records.count==13&&records.version==3);
 gh_game_prepare prepare={0};gh_room_state room_state;uint8_t start=0;CHECK(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x608,&start)&&!gh_room_state_select_002bebc8(&prepare,0x608,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};CHECK(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*local;CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&local)&&!gh_stage_slots_reset(&global_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 for(unsigned i=0;i<2;i++){unsigned kind=i?0x421:0x422;CHECK(!gh_game_objects_add_pinned_001fece0(local,kind,resources_raw[i],resource_size[i],&original)&&!gh_game_objects_set_file_extent(local,kind,resources_raw[i],resource_size[i]));}
 gh_boot_work work={.room=0x608,.canonical_rate574=1};gh_game_math_globals math={0};CHECK(!gh_game_math_globals_from_elf(&math,elf,(size_t)elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));size_t baseline=gh_heap_used(heap);
 gh_game_init_state *hitareas=calloc(1,sizeof(*hitareas));CHECK(hitareas);gh_game_init_state_initialize(hitareas);uint32_t frontier;CHECK(!gh_hitarea_objects_construct_001fde00(hitareas,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitareas));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t serial=0;uint32_t fog=0;gh_game_scene_tables tables={0};CHECK(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_object_resource_bindings resources={0};
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitareas,.shapes=&shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=(size_t)elf_size};gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&init};gh_om_factory factory={0};CHECK(!gh_om_factory_bind(&factory,&bindings,4));
 const unsigned rows[]={1,4,5,6};const gh_game_mt before_init=hitareas->random;
 for(unsigned i=0;i<4;i++){
  gh_om_placement_record record;CHECK(!gh_om_scene_record_at(&records,rows[i],&record)&&record.type==(i?0x421:0x422));
  if(i==1){init.dynamic=NULL;CHECK(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x17dcb8&&factory.count==1);const size_t used=gh_heap_used(heap);CHECK(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x17dcb8&&factory.count==1&&gh_heap_used(heap)==used);init.dynamic=&dynamic;}
  CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==i+1);
  gh_om_object *o=factory.objects+i;CHECK(o->stage==7&&o->initialization->stage==4&&o->view.size==(i?0x680u:0x780u)&&word(o->view.bytes+0x214)==(i?0x421f20u:0x421fe8u));const gh_om_factory *registered=NULL;CHECK((i?gh_ol21_registered_owner(&o->initialization->model,&registered):gh_ol22_registered_owner(&o->initialization->model,&registered))==o&&registered==&factory);
  CHECK(!memcmp(o->view.alias_f0,record.bytes,12));
  if(i){gh_ol21_state *st=(gh_ol21_state*)o->initialization;CHECK(st->quad_stage==9);for(unsigned q=0;q<9;q++){gh_scene_dynamic_box_view v;CHECK(st->quads[q]&&!gh_scene_dynamic_box_view_at(&dynamic,st->quads[q],&v)&&v.actor==&o->view&&v.matrix==o->view.bytes+0x80&&v.size==0x100&&!v.world_ready&&!word(o->view.bytes+0x654+q*4));CHECK(word(v.bytes+0xa0)==(q<4?0x407ccccc:q<8?0x40accccc:0x406ccccc)&&word(v.bytes+0xa4)==(q<8?0x40000000:0x406ccccc));}}
  else CHECK((word(o->view.bytes+0x250)&0x10000)&&(word(o->view.bytes+0x5b8)&8)&&!o->view.bytes[0x600]);
 }
 CHECK(dynamic.allocation_count==27&&!memcmp(&before_init,&hitareas->random,sizeof(before_init)));
 gh_game_title_player player={0};int made;CHECK(!gh_game_player_construct_00312f00(&player,&pools,&work,&made)&&made);const float far[]={10000,1000,10000};memcpy(player.view.alias_f0,far,12);
 const float rate=1;gh_game_collision_solids solids={0};put_word(hitareas->enemies+0x548,0x3f800000);gh_object_opacity_environment environment={.init=hitareas,.current_player=&player.view,.player_binding_known=1};gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids};
 gh_om_object *bridge=factory.objects;gh_object_move_request request={.handle=bridge->handle,.original_entry=0x17e230,.actor=bridge->view};gh_om_frame_state frame={0};CHECK(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));
 for(unsigned n=0;n<100;n++){CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&!frontier);CHECK(!gh_om_frame_next_call(&frame));}
 const gh_actor_part *part;uint8_t before_open[64],before_close[64];CHECK(!gh_actor_model_part_at(&bridge->initialization->model,0,&part));memcpy(before_open,part->bytes+0x80,64);
 CHECK(!gh_ol22_set_fix(bridge,1,&frontier)&&bridge->view.bytes[0x601]==1);CHECK(!gh_actor_model_part_at(&bridge->initialization->model,0,&part)&&word(part->bytes+0x100)==0xbfc90fdb);
 for(unsigned n=0;n<20;n++){CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!gh_om_frame_next_call(&frame));}
 CHECK(!gh_actor_model_part_at(&bridge->initialization->model,0,&part)&&memcmp(before_open,part->bytes+0x80,64));CHECK(!gh_actor_model_part_at(&bridge->initialization->model,1,&part));memcpy(before_close,part->bytes+0x80,64);
 CHECK(!gh_ol22_set_fix(bridge,0,&frontier)&&!bridge->view.bytes[0x601]);CHECK(!gh_actor_model_part_at(&bridge->initialization->model,1,&part)&&word(part->bytes+0x100)==0x3fc90fdb);
 for(unsigned n=0;n<20;n++){CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!gh_om_frame_next_call(&frame));}
 CHECK(!gh_actor_model_part_at(&bridge->initialization->model,1,&part)&&memcmp(before_close,part->bytes+0x80,64));
 CHECK(!memcmp(&before_init,&hitareas->random,sizeof(before_init)));
 /* Real setter and nine enclosing Moves reach the original global2:1F
  * request. An absent origin consumer remains an exact retryable frontier. */
 CHECK(!gh_ol22_set_open_0017e678(bridge,&frontier));for(unsigned n=0;n<8;n++)CHECK(!gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!gh_om_frame_next_call(&frame));CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0);const size_t paused_heap=gh_heap_used(heap);CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cb8a0&&gh_heap_used(heap)==paused_heap&&!memcmp(&before_init,&hitareas->random,sizeof(before_init)));
 gh_scene_at_manager areas={0};CHECK(!gh_scene_at_initialize_units_002c0f90(&areas,&room,heap,0x608,1));gh_frame_random random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};gh_game_mt_seed_0030f2b0(&hitareas->random,12345);
 for(unsigned i=1;i<4;i++){
  gh_om_object *o=factory.objects+i;gh_object_move_request rq={.handle=o->handle,.original_entry=0x17d6b0,.actor=o->view};gh_om_frame_state stopped={0};CHECK(!gh_om_frame_bind_environment(&stopped,&environment)&&!gh_om_frame_bind_runtime(&stopped,&runtime));gh_game_mt before=hitareas->random;size_t used=gh_heap_used(heap);for(unsigned n=0;n<100;n++)float_move(&stopped,&factory,&rq,&work,&frontier);CHECK(o->view.bytes[0x650]==1&&gh_heap_used(heap)==used&&!memcmp(&before,&hitareas->random,sizeof(before)));
  gh_at_native_unit a,b;float first[3],second[3];CHECK(!gh_scene_at_find_id_002c3118(&areas,2+(i-1)*2,&a)&&a.bytes&&!gh_scene_at_find_id_002c3118(&areas,3+(i-1)*2,&b)&&b.bytes&&!gh_scene_at_center_002c0e78(a,first)&&!gh_scene_at_center_002c0e78(b,second));
  uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&hitareas->random,&draw));uint32_t bits=gh_frame_jitter_bits_0031d020_word(draw);float f;memcpy(&f,&bits,4);const float duration=f*30+240;before=hitareas->random;gh_game_mt expected=before;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));gh_frame_random before_aux=random,expected_aux=random;uint8_t byte;CHECK(!gh_frame_random_byte_0031cef8(&expected_aux,&byte));
  CHECK(gh_ol21_init_move_0017db60(o,first,second,0,&random,&frontier)==GH_PLACE_ARGUMENT&&!memcmp(&before,&hitareas->random,sizeof(before))&&!memcmp(&random,&before_aux,sizeof(random)));
  ++o->resource.source.generation;CHECK(gh_ol21_init_move_0017db60(o,first,second,duration,&random,&frontier)==GH_PLACE_ARGUMENT&&!memcmp(&before,&hitareas->random,sizeof(before)));--o->resource.source.generation;
  float original_y;memcpy(&original_y,o->view.alias_f0+4,4);CHECK(!gh_ol21_init_move_0017db60(o,first,second,duration,&random,&frontier)&&!memcmp(&expected,&hitareas->random,sizeof(expected))&&!memcmp(&random,&expected_aux,sizeof(random))&&!memcmp(o->view.bytes+0x620,first,12)&&!memcmp(o->view.bytes+0x630,second,12)&&!memcmp(o->view.alias_f0+4,&original_y,4));
  unsigned moving=0,waiting=0,reversals=0;
  for(unsigned n=0;n<1000;n++){uint32_t vx=word(o->view.bytes+0x640);moving+=!o->view.bytes[0x2f5];waiting+=o->view.bytes[0x2f5]==1;
   float_move(&stopped,&factory,&rq,&work,&frontier);reversals+=vx!=word(o->view.bytes+0x640);}
  CHECK(moving&&waiting&&reversals&&!memcmp(&expected,&hitareas->random,sizeof(expected))&&!memcmp(&random,&expected_aux,sizeof(random)));
  /* A genuine other registered OM is carried without its490/W being
   * rewritten; the421 entries themselves are excluded from this walk. */
  uint8_t bridge_previous[12];memcpy(bridge_previous,bridge->view.bytes+0x490,12);float bridge_position[3];memcpy(bridge_position,bridge->view.alias_f0,12);
  memcpy(bridge->view.alias_f0,o->view.alias_f0,12);float bridge_contact[3];memcpy(bridge_contact,bridge->view.alias_f0,12);const uint32_t bridge_w=word(bridge->view.alias_f0+12);
  float_move(&stopped,&factory,&rq,&work,&frontier);
  for(unsigned k=0;k<3;k++){float value=bridge_contact[k]+stopped.ol21.delta[k];CHECK(!memcmp(bridge->view.alias_f0+4*k,&value,4));}
  CHECK(!memcmp(bridge_previous,bridge->view.bytes+0x490,12)&&word(bridge->view.alias_f0+12)==bridge_w);memcpy(bridge->view.alias_f0,bridge_position,12);
  /* Real distant frames set650. Original contact ignores height. */
  float prior[3],platform_before[3],delta[3];memcpy(prior,o->view.alias_f0,12);prior[1]+=20;memcpy(player.view.alias_f0,prior,12);memcpy(platform_before,o->view.alias_f0,12);
  const uint32_t player_w=word(player.view.alias_f0+12);float_move(&stopped,&factory,&rq,&work,&frontier);
  for(unsigned k=0;k<3;k++){float now;memcpy(&now,o->view.alias_f0+4*k,4);delta[k]=now-platform_before[k];float value=prior[k]+delta[k];CHECK(!memcmp(player.view.alias_f0+4*k,&value,4));}
  CHECK(!memcmp(player.view.bytes+0x490,player.view.alias_f0,12)&&!memcmp(player.view.bytes+0x650,stopped.ol21.delta,12)&&word(player.view.alias_f0+12)==player_w);
  /* Genuine flag80 resets first-contact latch; next near frame pulls half. */
  player.view.bytes[0x15f4]|=0x80;float_move(&stopped,&factory,&rq,&work,&frontier);CHECK(!o->view.bytes[0x650]);player.view.bytes[0x15f4]&=0x7f;
  memcpy(prior,o->view.alias_f0,12);prior[1]+=20;memcpy(player.view.alias_f0,prior,12);memcpy(platform_before,o->view.alias_f0,12);
  float_move(&stopped,&factory,&rq,&work,&frontier);CHECK(o->view.bytes[0x650]);
  for(unsigned k=0;k<3;k++){float now,actual;memcpy(&now,o->view.alias_f0+4*k,4);memcpy(&actual,player.view.alias_f0+4*k,4);const float carried=prior[k]+stopped.ol21.delta[k];const float value=carried+(now-carried)*.5f;CHECK(actual==value);}
  gh_room_object_binding*om_binding=NULL;for(size_t n=0;n<pools.object_slots;n++)if(pools.objects[n].handle==bridge->handle){om_binding=pools.objects+n;break;}CHECK(om_binding);
  const uint32_t old_kind=om_binding->kind;om_binding->kind=0;
  CHECK(gh_om_frame_move(&stopped,&factory,&rq,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x14fd98&&stopped.special_phase==2);
  uint8_t paused_platform[0x680],paused_player[GH_TITLE_PLAYER_BYTES];memcpy(paused_platform,o->view.bytes,sizeof(paused_platform));memcpy(paused_player,player.view.bytes,sizeof(paused_player));float paused_position[3];memcpy(paused_position,o->view.alias_f0,12);
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_om_frame_move(&stopped,&factory,&rq,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x14fd98&&!memcmp(paused_platform,o->view.bytes,sizeof(paused_platform))&&!memcmp(paused_player,player.view.bytes,sizeof(paused_player))&&!memcmp(&expected,&hitareas->random,sizeof(expected)));
  om_binding->kind=old_kind;float_move(&stopped,&factory,&rq,&work,&frontier);CHECK(!memcmp(paused_position,o->view.alias_f0,12)&&!memcmp(paused_player,player.view.bytes,sizeof(paused_player)));
  memcpy(player.view.alias_f0,far,12);CHECK(!memcmp(&expected,&hitareas->random,sizeof(expected)));

 }
 CHECK(!gh_scene_at_quit_002c1270(&areas,&frontier));
 gh_audio_registry *audio;gh_se_voice_engine *voices;gh_se_mix mix;CHECK(!gh_audio_registry_create(&audio)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,(gh_audio_output*)(void*)&work,&mix,&voices));
 const gh_game_mt after=hitareas->random;for(unsigned i=0;i<4;i++)CHECK(!gh_om_retire_mark_00312708(&factory,factory.objects[i].handle,voices,&frontier));gh_collision_scroll_mutation scroll={0};
 for(unsigned i=0;i<4;i++){
  gh_om_object *o=factory.objects+i;uint32_t handle=o->handle;retire_probe retirement={.destructor=i?0x17d638:0x17e1c0,.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids}};gh_game_object_step trans={0};CHECK(!gh_game_object_step_construct_002c53a8(&trans,hitareas));trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&retirement,.elf=elf,.elf_bytes=(size_t)elf_size};trans.live_bound=1;gh_object_trans_bindings tb={.invoke=retire_invoke,.context=&retirement};CHECK(!gh_game_object_step_bind_trans(&trans,&tb));int erased=0;for(unsigned n=0;n<3&&!erased;n++){gh_object_step_status e=gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier);if(e)fprintf(stderr,"retire %u pc%x stage%u prefix%u\n",i,frontier,retirement.state.stage,retirement.state.prefix.stage);CHECK(!e);}CHECK(erased&&retirement.calls==1&&!o->registered&&!o->initialization&&!o->view.bytes);
 }
 CHECK(!memcmp(&after,&hitareas->random,sizeof(after)));gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio);CHECK(!gh_game_title_player_release(&player));CHECK(!gh_om_factory_release_retired(&factory)&&gh_heap_used(heap)==baseline);CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);CHECK(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(hitareas);free(resources_raw[0]);free(resources_raw[1]);free(room_data);free(elf);gh_disc_close(disc);
}
int main(int argc,char **argv){CHECK(argc==3);check_room(argv);puts("PASS R608 co-loaded bridge+3Floats/27realquads/Init retry/bridge cold100+fix/real setOpen sound frontier/realSCA InitMove MT+Rnd/Float frontier/mode3 heap0");return 0;}
