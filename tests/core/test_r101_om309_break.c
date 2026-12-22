#include "frame_state.h"
#include "game_om303.h"
#include "game_om_fragments.h"
#include "game_om_frame.h"
#include "game_om_box_lottery.h"
#include "disc.h"
#include "se_voice.h"
#include "game_camera_envelope.h"
#include "game_effect_create.h"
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

typedef struct {unsigned effects,sounds,collisions,removes;uint64_t collision_key;int program;} om338_break_probe;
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
 CHECK(request&&request->bank==2&&request->program==probe->program);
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

static const gh_om_factory *cylinder_owner(const gh_actor_model *model)
{
 return gh_om_r101_cylinder_break_factory(model,NULL);
}

typedef struct {gh_om_factory *factory;unsigned calls;int reject_query;uint32_t vtable;} lottery_probe;

static gh_object_step_status resolve_lottery_actor(void *context,uint32_t handle,
 gh_title_player_view *view,uint32_t *frontier)
{
 lottery_probe *probe=context;
 if(probe->reject_query){
  probe->reject_query=0;
  *frontier=0x291510;
  return GH_OBJSTEP_UNSUPPORTED;
 }
 *frontier=0;
 return gh_om_factory_object_view(probe->factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static gh_object_step_status reject_lottery_drop(void *context,gh_om_box_item_drop *drop,
 const gh_title_player_view *source,uint32_t *frontier)
{
 lottery_probe *probe=context;
 CHECK(source->original_vtable214==probe->vtable&&drop->selected_kind==0x3d7);
 ++probe->calls;
 *frontier=0x30fa98;
 return GH_OBJSTEP_UNSUPPORTED;
}

static void verify_registered_lottery(gh_om_factory *factory,gh_om_object *object,
 gh_om_initializer_bindings *initializer,const gh_om_frame_runtime *runtime)
{
 gh_game_init_state *init=runtime->init;
 const gh_core_save_view saved_save=initializer->save;
 const gh_game_mt saved_random=init->random;
 const uint32_t saved_pity=word(init->enemies+0x534);
 uint8_t *saved_actor=malloc(object->view.size);
 uint8_t *save=calloc(1,GH_CORE_SAVE_BYTES);
 CHECK(saved_actor&&save);
 memcpy(saved_actor,object->view.bytes,object->view.size);
 initializer->save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};
 for(unsigned seed=1;seed<=2;++seed){
  memcpy(object->view.bytes,saved_actor,object->view.size);
  object->view.bytes[0x2f4]=2;
  object->view.bytes[0x2f5]=0;
  put_word(object->view.bytes+0x5b0,0);
  put_word(object->view.bytes+0x560,0xffff);
  put_word(init->enemies+0x534,100);
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  gh_game_mt expected=init->random;
  uint32_t draw;
  /* Seed1 includes the original nearby query with an empty enemy manager.
   * Seed2 selects the ordinary lottery branch. Both finish at item3D7. */
  for(unsigned i=0;i<4;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  lottery_probe probe={.factory=factory,.reject_query=seed==1,.vtable=object->view.original_vtable214};
  gh_om_frame_runtime bound=*runtime;
  bound.context=&probe;
  bound.drop_item=reject_lottery_drop;
  bound.resolve_actor=resolve_lottery_actor;
  bound.scene_tables=initializer->dynamic->tables;
  gh_om_frame_state frame={.phase=1,.special_phase=6};
  CHECK(!gh_om_frame_bind_runtime(&frame,&bound));
  const unsigned kind=object->source.type;
  const gh_object_move_request request={.handle=object->handle,
      .original_entry=kind==0x301?0x186c58:kind==0x30b?0x18d160:kind==0x30c?0x18df18:0x18b568,.actor=object->view};
  if(seed==1){
   uint32_t frontier=0;
   gh_game_mt prefix=init->random;
   for(unsigned i=0;i<2;++i)CHECK(!gh_game_mt_next_0030f348(&prefix,&draw));
   CHECK(gh_om_frame_move(&frame,factory,&request,initializer->work,
       GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED);
   CHECK(frontier==0x291510&&frame.special_phase==12&&frame.box_lottery_phase==1&&
       !probe.calls&&!memcmp(&prefix,&init->random,sizeof(prefix)));
   if(kind!=0x309){
    CHECK(gh_om_box_lottery_owner(&frame));
    put_word(object->view.bytes+0x214,0x4237e8);
    CHECK(!gh_om_box_lottery_owner(&frame));
    put_word(object->view.bytes+0x214,probe.vtable);
    put_word(object->view.bytes+0x560,0x3d6);
    CHECK(!gh_om_box_lottery_owner(&frame));
    CHECK(gh_om_frame_move(&frame,factory,&request,initializer->work,
       GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED);
    CHECK(frontier==0x291010&&frame.special_phase==12&&frame.box_lottery_phase==1&&!probe.calls);
    put_word(object->view.bytes+0x560,0xffff);
    CHECK(gh_om_box_lottery_owner(&frame)&&!memcmp(&prefix,&init->random,sizeof(prefix)));
   }
  }
  for(unsigned retry=1;retry<=2;++retry){
   uint32_t frontier=0;
   CHECK(gh_om_frame_move(&frame,factory,&request,initializer->work,
       GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED);
   if(frontier!=0x30fa98||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"OM%03X lottery seed%u retry%u frontier%X special%u lottery%u calls%u selected%X rng%u expected%u\n",
        kind,seed,retry,frontier,frame.special_phase,frame.box_lottery_phase,probe.calls,
        frame.box_item_drop.selected_kind,init->random.index,expected.index);
   CHECK(frontier==0x30fa98&&probe.calls==retry&&frame.special_phase==7&&
       frame.box_lottery_phase==2&&!word(init->enemies+0x534)&&
       !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 memcpy(object->view.bytes,saved_actor,object->view.size);
 initializer->save=saved_save;
 init->random=saved_random;
 put_word(init->enemies+0x534,saved_pity);
 free(save);
 free(saved_actor);
 printf("PASS canonical OM%03X parameter-zero success, nearby fallback, exact draws and spawn retry\n",object->source.type);
}

static int verify(int argc,char **argv,uint16_t kind)
{
 const int cylinder=kind==0x30b||kind==0x30c;
 const int barrel=kind==0x301;
 const uint16_t room_id=barrel?0x702:0x101;
 const uint32_t vtable=kind==0x30b?0x4239c8:0x423ab8;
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
 uint8_t *room_data=load(disc,barrel?"st7/r702.dat":"st1/r101.dat",&room_size);
 uint8_t *resource=load(disc,barrel?"om/om01.dat":kind==0x30b?"om/om0b.dat":kind==0x30c?"om/om0c.dat":"om/om09.dat",&resource_size);
 gh_bundle room;
 gh_bundle_entry oms;
 CHECK(!gh_bundle_open(room_data,room_size,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements records={0};
 int original;
 CHECK(gh_om_scene_bind_001c3cb8(&records,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};
 gh_room_state room_state;
 uint8_t start=0;
 CHECK(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&start));
 CHECK(!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;
 gh_room_pools pools={0};
 gh_room_pools unrelated_pool={0};
 CHECK(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 CHECK(!gh_game_room_pools_initialize_002a5d80(&unrelated_pool,&room,heap));
 gh_stage_slots global_slots={0},room_slots={0};
 gh_game_objects *global,*local;
 CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&local));
 CHECK(!gh_stage_slots_reset(&global_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 CHECK(!gh_game_objects_add_pinned_001fece0(local,kind,resource,resource_size,&original));
 CHECK(!gh_game_objects_set_file_extent(local,kind,resource,resource_size));
 gh_boot_work work={.room=(int16_t)room_id};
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

 gh_om_placement_record record;unsigned physical=10;
 if(cylinder||barrel){physical=0;while(!gh_om_scene_record_at(&records,physical,&record)&&record.type!=kind)physical++;}
 CHECK(!gh_om_scene_record_at(&records,physical,&record)&&record.type==kind);
 CHECK(!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==1);
 gh_om_object *object=&factory.objects[0];gh_om303_state *state=(gh_om303_state*)object->initialization;
 uint8_t *actor=object->view.bytes;CHECK(state->common.model.part_count==((cylinder||barrel)?6:9)&&state->segments==actor+0x660);
 CHECK(object->resource.file_extent==((cylinder||barrel)?resource_size:21472)&&object->source.index==physical&&object->registered);
 CHECK(word(actor+0x560)==0xffff&&word(actor+0x5ec)==0&&half(actor+0x5f6)==0);
 if (barrel) {
   gh_actor_model *m = &state->common.model;
   CHECK(!gh_om301_r702_break_factory(m));
   put_word(actor + 0x2f4, 2);
   put_word(actor + 0x5b0, 0x10);
   CHECK(gh_om301_r702_break_factory(m) == &factory);
   gh_actor_model copied = *m;
   copied.native_identity = &copied;
   CHECK(!gh_om301_r702_break_factory(&copied));
   gh_om_frame_state proof = {.factory = &factory, .object = object, .handle = object->handle};
   CHECK(gh_om_box_lottery_owner(&proof));
   size_t extent = object->resource.file_extent;
   object->resource.file_extent = 1;
   CHECK(!gh_om301_r702_break_factory(m) && !gh_om_box_lottery_owner(&proof));
   object->resource.file_extent = extent;
   proof.handle++;
   CHECK(!gh_om_box_lottery_owner(&proof));
   proof.handle--;
   const float lottery_rate = 1;
   gh_game_collision_solids lottery_solids = {0};
   const gh_om_frame_runtime bound = {
       .init = hitareas, .canonical_rate = &lottery_rate, .solids = &lottery_solids};
   verify_registered_lottery(&factory, object, &init, &bound);
   CHECK(gh_om_runtime_pickup_supported(0x702, 0x3d8) && gh_om_runtime_pickup_supported(0x702, 0x3df));
   goto release_fixture;
 }
 const gh_om_factory *(*owner)(const gh_actor_model *)=cylinder?cylinder_owner:gh_om309_break_factory;
 if(!cylinder){
  const uint32_t flags=word(actor+0x5b0);
  put_word(actor+0x5b0,flags|4u);put_word(actor+0x2f4,0x10100);
  CHECK(gh_om_thrown_owner(&pools,&work,&object->view)==object);
  gh_title_player_view clone=object->view;
  CHECK(!gh_om_thrown_owner(&pools,&work,&clone));
  put_word(actor+0x2f4,0x10200);
  CHECK(!gh_om_thrown_owner(&pools,&work,&object->view));
  put_word(actor+0x2f4,0x10100);put_word(actor+0x5b0,flags&~4u);
  CHECK(!gh_om_thrown_owner(&pools,&work,&object->view));
  put_word(actor+0x2f4,0);put_word(actor+0x5b0,flags);
 }
 CHECK(!owner(&state->common.model));put_word(actor+0x2f4,2);
 CHECK(owner(&state->common.model)==&factory);
 gh_actor_model copy=state->common.model;CHECK(!owner(&copy));
 state->common.model.native_identity=NULL;CHECK(!owner(&state->common.model));state->common.model.native_identity=&state->common.model;
 if(cylinder){
  CHECK(object->view.original_vtable214==vtable&&object->view.size==0x8a0);
  CHECK((gh_om30c_break_factory(&state->common.model)==&factory)==(kind==0x30c));
  gh_effect_create_call effect={0};uint32_t xyz[3]={0};
  CHECK(!gh_effect_create_r101_cylinder_break(&effect,&state->common.model,xyz));
  CHECK(!effect.request.bank&&effect.request.index==(kind==0x30b?0xcb:0xcc));
  gh_actor_model clone=state->common.model;clone.native_identity=&clone;CHECK(!owner(&clone));
  for(unsigned fault=0;fault<5;fault++){
   const uint32_t mode=word(actor+0x2f4),vt=word(actor+0x214);const uint16_t room_id=work.room;
   const size_t extent=object->resource.file_extent;
   if(fault==0)work.room=0x102;if(fault==1)put_word(actor+0x214,0x425c78);
   if(fault==2)put_word(actor+0x2f4,1);if(fault==3)put_word(actor+0x2f4,3);
   if(fault==4)object->resource.file_extent=1;
   CHECK(!owner(&state->common.model));work.room=room_id;put_word(actor+0x214,vt);put_word(actor+0x2f4,mode);object->resource.file_extent=extent;
  }
  size_t ses_bytes;uint8_t *ses=load(disc,"se/r101.ses",&ses_bytes);gh_audio_registry *audio;gh_audio_token token;
  CHECK(!gh_audio_registry_create(&audio)&&!gh_audio_commit_se_with_external_index(audio,2,ses,ses_bytes,disc,&token));
  uint8_t row[48];gh_sound_span sample,tail;
  CHECK(!gh_audio_get_program(audio,2,15,0,row)&&word(row)==0x000f0002&&word(row+4)==0x02170003&&word(row+8)==0x254);
  CHECK(!gh_audio_sample_at(audio,2,3,&sample,&tail)&&sample.size==16&&word(sample.data)==0xb8f0&&word(sample.data+4)==16000&&word(sample.data+8)==0x5fc080ff);
  gh_adpcm_pcm pcm={0};CHECK(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm)&&pcm.frames);
  printf("R101_SES2F slot3 offsetB8F0 rate16000 frames%zu\n",(size_t)pcm.frames);gh_audio_pcm_release(&pcm);
  gh_audio_registry_destroy(audio);free(ses);
 }
 const float rate=1;gh_game_collision_solids solids={0};gh_camera_envelope envelope={0};
 CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)elf_size,&frontier));
 om338_break_probe probe={.program=cylinder?0xf:0,.collision_key=(uint64_t)word(actor+0x544)<<32|word(actor+0x540)};
 gh_om_frame_runtime runtime={.init=hitareas,.canonical_rate=&rate,.solids=&solids,.context=&probe,
  .break_effect=om338_break_effect_probe,.break_sound=om338_break_sound_probe,.break_collision=om338_collision_probe,
  .remove_sound=om338_remove_probe,.fragment_atan_coeff=envelope.atan_coeff};
 gh_om_frame_state frame={0};gh_object_opacity_environment environment={.init=hitareas};
 CHECK(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));
 gh_object_move_request request={.handle=object->handle,.original_entry=kind==0x30b?0x18d160:kind==0x30c?0x18df18:0x18b568,.actor=object->view};
 put_word((uint8_t *)&work+0x574,0x3f800000);put_word(hitareas->enemies+0x548,0x3f800000);gh_game_mt_seed_0030f2b0(&hitareas->random,42);
 CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x306838);
 CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x2cba48);
 gh_game_mt expected=hitareas->random;uint32_t ignored;for(unsigned i=0;i<(cylinder?30:48);i++)CHECK(!gh_game_mt_next_0030f348(&expected,&ignored));
 CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE&&frontier==0x1331b8);
 CHECK(!memcmp(&expected,&hitareas->random,sizeof(expected)));
 for(unsigned i=1;i<(cylinder?6:9);i++)CHECK(state->segments[i*0x60+0x54]==1);
 gh_object_step_status status=gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
 fprintf(stderr,"OM309 next status%u frontier%08X special%u draws%u\n",status,frontier,frame.special_phase,hitareas->random.index);
 CHECK(status&&frontier==0x1fa010);
 gh_game_mt retained=hitareas->random;CHECK(gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frontier==0x1fa010&&!memcmp(&retained,&hitareas->random,sizeof(retained)));
 CHECK(probe.effects==2&&probe.sounds==2&&probe.collisions==2);
 verify_registered_lottery(&factory,object,&init,&runtime);
 CHECK(!memcmp(&retained,&hitareas->random,sizeof(retained)));
 if(cylinder){
  gh_om_frame_state die={0};
  put_word(actor+0x2f4,3);
  CHECK(!owner(&state->common.model));
  CHECK(!gh_om_frame_bind_environment(&die,&environment)&&!gh_om_frame_bind_runtime(&die,&runtime));
  CHECK(gh_om_frame_move(&die,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_CALLEE);
  CHECK(frontier==0x2cbe18&&probe.removes==1&&!(word(actor+0x250)&0x80000000u));
  CHECK(!gh_om_frame_move(&die,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(probe.removes==2&&(word(actor+0x250)&0x80000002u)==0x80000002u);
  CHECK(!gh_om_frame_next_call(&die));
  CHECK(!gh_om_frame_move(&die,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  CHECK(probe.removes==2&&!memcmp(&retained,&hitareas->random,sizeof(retained)));
  const uint32_t destructor=kind==0x30b?0x18cf28:0x18dce0;
  CHECK(gh_om_fragment_destroy_descriptor(&factory,object->handle,&object->view,destructor,vtable));
  CHECK(!gh_om_fragment_destroy_descriptor(&factory,object->handle,&object->view,0x19c610,vtable));
  CHECK(!gh_om_fragment_destroy_descriptor(&factory,object->handle,&object->view,destructor,0x425c78));
  gh_title_player_view wrong_view=object->view;
  wrong_view.size--;
  CHECK(!gh_om_fragment_destroy_descriptor(&factory,object->handle,&wrong_view,destructor,vtable));
  work.room=0x104;
  CHECK(!gh_om_fragment_destroy_descriptor(&factory,object->handle,&object->view,destructor,vtable));
  work.room=0x101;
 }
release_fixture:
 CHECK(!gh_om_factory_release(&factory)&&gh_heap_used(heap)==baseline);
 CHECK(!gh_game_object_pool_release_001fdfa8(hitareas,&frontier)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);CHECK(!gh_game_room_pools_release(&unrelated_pool)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(hitareas);free(resource);free(room_data);free(elf);gh_disc_close(disc);
 printf("PASS R101 object %03X registered break, retry and cleanup checks\n",kind);return 0;
}

int main(int argc,char **argv)
{
 CHECK(!verify(argc,argv,0x309));CHECK(!verify(argc,argv,0x30c));CHECK(!verify(argc,argv,0x30b));
 CHECK(!verify(argc,argv,0x301));return 0;
}
