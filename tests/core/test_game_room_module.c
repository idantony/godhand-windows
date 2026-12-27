#include "game_room_module.h"
#include "scene_at_units.h"
#include "game_enemy_row2.h"
#include "game_enemy_request.h"
#include "game_om30e.h"
#include "game_objects.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)

typedef struct {
 gh_room_module *module;
 uint16_t room;
 int returned;
 gh_room_module_status result;
} context;

static void load(void *opaque,int32_t argument)
{
 context *c=opaque;
 (void)argument;
 c->result=gh_room_module_load_002be708(c->module,c->room);
 c->returned=1;
}

int main(int argc,char **argv)
{
 static const struct {uint16_t room;size_t bytes;uint32_t init,move,end;} profiles[]={
  {0x20,24129,0x1a0,0x220,0x248},{0x100,25663,0x208,0x740,0},
  {3,5005,0x1a0,0x228,0},{0x101,14284,0x1a0,0x520,0},
  {0x102,23217,0x1a8,0x670,0},{0x103,11708,0x1a0,0x250,0},{0x105,12628,0x1a8,0x398,0},
  {0x110,3249,0x1a0,0x208,0},
  {0x200,12749,0x1a0,0x338,0},
  {0x201,20464,0x1a0,0x750,0},
  {0x202,4031,0x1e8,0x250,0},
  {0x203,6179,0x1a8,0x268,0},
  {0x204,14783,0x1a0,0x340,0},
  {0x205,11527,0x1a0,0x2f8,0},
  {0x206,12632,0x1a0,0x778,0},
  {0x207,1720,0x1a0,0x1d0,0},
#define GH_ROOM_PROFILE(number,path,size,pre,init,move,end,...) {number,size,init,move,end},
#include "game_room_profiles.inc"
#undef GH_ROOM_PROFILE
 };
 gh_disc *disc;
 gh_heap *heap;
 gh_dvd_jobs dvd;
 gh_task_threads *threads;
 gh_task_record32 records[4]={0};
 gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 CHECK(argc==2&&gh_disc_open(argv[1],&disc)==GH_DISC_OK&&gh_heap_create(1024*1024,&heap)==GH_MEM_OK);
 gh_dvd_jobs_init(&dvd,disc);
 CHECK(gh_task_threads_create(&manager,&threads)==GH_THREAD_OK);
 gh_room_module module={.input={.dvd=&dvd,.heap=heap,.threads=threads}};
 CHECK(gh_room_module_load_002be708(&module,0x208)==GH_ROOM_MODULE_UNSUPPORTED&&!module.bound&&!gh_heap_used(heap));

 const uint16_t held[]={0x502};
 for(size_t i=0;i<sizeof(held)/sizeof(*held);++i)
  CHECK(gh_room_module_load_002be708(&module,held[i])==GH_ROOM_MODULE_UNSUPPORTED&&!module.bound&&!gh_heap_used(heap));

 for(size_t i=0;i<sizeof(profiles)/sizeof(profiles[0]);++i){
  if(profiles[i].room==0x22)memset(module.r022_move_line,0xab,12);
  /* Exercise list, literal source and destination independently. */
  static const size_t mutations[][4]={
   {0,0x3880,0x1930,0x3794},{0x206,0x100,0x1818,0x1b08},{0x301,0x4fa0,0x40ec,0x4c34},
   {0x501,0x7940,0x2c64,0x7528},{0x607,0x26e0,0x1a44,0x2518},
   {0x700,0x34c0,0x26fc,0x30b8},{0x701,0x1bc0,0x14a4,0x1988},
   {0x702,0x1310,0xfec,0x1208}
  };
  const size_t *mutation=NULL;
  for(size_t k=0;k<sizeof(mutations)/sizeof(*mutations);++k)
   if(mutations[k][0]==profiles[i].room)mutation=mutations[k];
  for(int corrupt=mutation?3:1;corrupt>=0;--corrupt){
   context c={.module=&module,.room=profiles[i].room};
   int32_t slot;
   CHECK(gh_task_threads_start(threads,1,load,&c,0,&slot)==GH_THREAD_OK);
   unsigned visits=0;
   while(!c.returned&&visits<8){
    CHECK(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK);
    if(!visits){
     CHECK(module.input.allocation.pointer&&module.input.job&&!module.bound);
     CHECK(!gh_room_module_r206_globals(&module));
     CHECK(gh_room_module_release(&module)==GH_ROOM_MODULE_BUSY);
    }
    CHECK(gh_dvd_pump(&dvd)==GH_DVD_OK);
    /* Mutate only this owned native buffer after the disc read. */
    if(!visits&&corrupt){
     const size_t at=mutation?mutation[corrupt]:0x100;
     CHECK(at<module.input.file_bytes);
     ((uint8_t*)module.input.allocation.pointer)[at]^=1;
    }
    ++visits;
   }
   CHECK(c.returned&&visits==3&&module.input.file_bytes==profiles[i].bytes);
   if(corrupt){
    CHECK(!module.r501_globals.constructor_calls);
    CHECK(!module.vector_constructors);
    CHECK(c.result==GH_ROOM_MODULE_VERSION&&!module.bound&&module.frontier==0x394dd8);
    CHECK(!gh_room_module_r206_globals(&module)&&!module.r206_globals.done&&
      !module.r206_globals.constructor_calls);
   }else{
    CHECK(c.result==GH_ROOM_MODULE_OK&&module.bound&&module.room==profiles[i].room);
    CHECK(module.hook8.kind==GH_SCENE_HOOK_UNRESOLVED&&module.hook12.kind==GH_SCENE_HOOK_UNRESOLVED);
    CHECK(module.init_offset==profiles[i].init&&module.move_offset==profiles[i].move&&module.end_offset==profiles[i].end);
    if(module.room==0x102||module.room==0x105||module.room==0x203||module.room==0x405){
     const uint8_t *bytes=module.input.allocation.pointer;
     static const uint8_t original_preinit[]={0x08,0x00,0xe0,0x03,0,0,0,0};
     for(size_t j=0;j<sizeof(original_preinit);j++)CHECK(bytes[0x1a0+j]==original_preinit[j]);
     uint32_t frontier=0xffffffffu;
     CHECK(module.hook4.kind==GH_SCENE_HOOK_NATIVE&&module.hook4.call&&module.hook4.context==&module);
     CHECK(module.hook4.call(module.hook4.context,&frontier)==GH_SCENE_OK&&!frontier);
    }else{
     CHECK(module.hook4.kind==((module.room==0x100||module.room==0x202||module.room==0x300||
       module.room==0x400||module.room==0x503||module.room==0x801)?GH_SCENE_HOOK_UNRESOLVED:GH_SCENE_HOOK_ABSENT)&&!module.hook4.call);
    }
    if(!module.room)CHECK(!memcmp(module.vectors.r000_skill_list_3880,(uint8_t[0x94]){0},0x94));
    if(module.room==0x22)CHECK(!memcmp(module.r022_move_line,(uint32_t[3]){0},12));
    const gh_room_static_vectors *v=&module.vectors;
    const uint8_t *raw=module.input.allocation.pointer;
    switch(module.room){
    case 0x301:
     CHECK(module.vector_constructors==2);
     CHECK(!memcmp(v->r301_4f80,(float[4]){-6,4.78f,0,1},16));
     CHECK(!memcmp(v->r301_4fa0,v->r301_4f80,16));
     CHECK(!memcmp(raw+0x4f80,(uint8_t[16]){0},16)&&!memcmp(raw+0x4fa0,(uint8_t[16]){0},16));
     break;
    case 0x607:
     CHECK(module.vector_constructors==1);
     CHECK(!memcmp(v->r607_26c0,(float[3][4]){{34.31f,-37.96f,-4.69f,1},
      {48.92f,-37.96f,25.35f,1},{54.1f,-34.1f,1.5f,1}},48));
     CHECK(!memcmp(raw+0x26c0,(uint8_t[48]){0},48));
     break;
    case 0x700:
     CHECK(module.vector_constructors==1);
     CHECK(!memcmp(v->r700_3280[0],(float[4]){-28.1763f,.1419f,82.3474f,1},16));
     CHECK(!memcmp(v->r700_3280[36],(float[4]){-2.083f,0,129.5886f,1},16));
     CHECK(!memcmp(raw+0x3280,(uint8_t[592]){0},592));
     break;
    case 0x701:
     CHECK(module.vector_constructors==1);
     CHECK(!memcmp(v->r701_1a80[0],(float[4]){-24,0,49,1},16));
     CHECK(!memcmp(v->r701_1a80[20],(float[4]){20,0,134,1},16));
     CHECK(!memcmp(raw+0x1a80,(uint8_t[336]){0},336));
     break;
    case 0x702:
     CHECK(module.vector_constructors==1);
     CHECK(!memcmp(v->r702_1300,(float[2][4]){{0,0,0,1},{4.53f,4.91f,10.48f,1}},32));
     CHECK(!memcmp(raw+0x1300,(uint8_t[32]){0},32));
     break;
    default:CHECK(!module.vector_constructors);
    }
    if(module.room==0x501){
     const float expected[5][4]={
      {-2.09f,1.49f,2.42f,1},{0,0x1.41b2f8p-3f,0,1},
      {0,5.33f,24.32f,1},{0,5.32f,34.77f,1},{0,4.52f,26.27f,1}};
     CHECK(module.r501_globals.constructor_calls==1);
     CHECK(!memcmp(module.r501_globals.vectors_7900_7940,expected,sizeof(expected)));
     CHECK(!memcmp((const uint8_t*)module.input.allocation.pointer+0x7900,(uint8_t[80]){0},80));
    }else CHECK(!module.r501_globals.constructor_calls);
    if(module.room==0x206){
     static const uint32_t expected[2][4]={
      {0xc1e26666,0x3dcccccd,0x420b3333,0x3f800000},
      {0xc1133333,0x3dcccccd,0x41dfae14,0x3f800000}};
     const gh_room_r206_globals *g=gh_room_module_r206_globals(&module);
     CHECK(g==&module.r206_globals&&g->done&&g->constructor_calls==1);
     CHECK(!memcmp(g->vectors_1c00_1c10,expected,sizeof(expected)));
     const uint8_t *raw=module.input.allocation.pointer;
     for(unsigned n=0;n<32;++n)CHECK(!raw[0x1c00+n]);
     CHECK(!raw[0x1c30]&&module.hook4.kind==GH_SCENE_HOOK_ABSENT);
     gh_boot_work work={0};uint8_t scenario[0x114]={0};uint8_t em=1;
     gh_task_manager sm={0};
     gh_scene_scenario_view sv={scenario,sizeof(scenario),&sm};uint32_t frontier=1;
     CHECK(gh_scene_before_objects_002c33d8(sv,&work,&em,module.hook4,&frontier)==GH_SCENE_OK&&!em&&!frontier);
     CHECK(module.hook8.kind==GH_SCENE_HOOK_UNRESOLVED&&!module.hook8.call);
     gh_room_module copy=module;copy.bound=0;CHECK(!gh_room_module_r206_globals(&copy));
     copy=module;copy.room=0x205;CHECK(!gh_room_module_r206_globals(&copy));
     copy=module;copy.r206_globals.constructor_calls=2;CHECK(!gh_room_module_r206_globals(&copy));
    }else CHECK(!gh_room_module_r206_globals(&module));
    if(module.room==0x110){
     const uint8_t *raw=module.input.allocation.pointer;
     const uint8_t empty_move[]={8,0,0xe0,3,0,0,0,0};
     CHECK(!memcmp(raw+0x208,empty_move,sizeof(empty_move)));
     CHECK(!memcmp(raw+0x680,(uint8_t[16]){0},16));
    }
    if(module.room==0x103){
     const uint8_t *bytes=module.input.allocation.pointer;
     static const uint8_t original_move[]={0x08,0x00,0xe0,0x03,0,0,0,0};
     for(size_t j=0;j<sizeof(original_move);j++)CHECK(bytes[0x250+j]==original_move[j]);
    }
    CHECK(gh_room_module_load_002be708(&module,profiles[i].room)==GH_ROOM_MODULE_BUSY);
   }
   CHECK(gh_room_module_release(&module)==GH_ROOM_MODULE_OK&&!module.bound&&!gh_heap_used(heap));
   CHECK(!module.vector_constructors);
   CHECK(!memcmp(&module.vectors,(uint8_t[sizeof(module.vectors)]){0},sizeof(module.vectors)));
   gh_room_r206_globals zero={0};CHECK(!memcmp(&module.r206_globals,&zero,sizeof(zero)));
   CHECK(!gh_room_module_r206_globals(&module));
  }
 }
 /* R200 JMP2 really enters R204. Check the original payload, then the
  * next room's EMS and small 3BB resource without creating a fake OM class. */
 {
  size_t index;gh_disc_entry file;gh_bundle room_bundle;gh_bundle_entry jumps,ems;
  CHECK(!gh_disc_find(disc,"st2/r200.dat",&index)&&!gh_disc_entry_at(disc,index,&file));
  uint8_t *data=malloc((size_t)file.size);CHECK(data&&!gh_disc_read(disc,index,0,data,(size_t)file.size)&&
    !gh_bundle_open(data,(size_t)file.size,&room_bundle)&&!gh_bundle_find(&room_bundle,"JMP",0,&jumps));
  const size_t jump2=4+2*20;
  CHECK(jumps.size==128&&jumps.bytes[0]==4&&jumps.bytes[jump2+8]==4&&
    jumps.bytes[jump2+9]==2&&jumps.bytes[jump2+10]==0);
  free(data);
  CHECK(!gh_disc_find(disc,"st2/r204.dat",&index)&&!gh_disc_entry_at(disc,index,&file)&&file.size==1081728);
  data=malloc((size_t)file.size);CHECK(data&&!gh_disc_read(disc,index,0,data,(size_t)file.size)&&
    !gh_bundle_open(data,(size_t)file.size,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems));
  CHECK(ems.size==960&&ems.bytes[4]==14&&ems.bytes[12+42]==5&&ems.bytes[12+41]==2);
  uint8_t active[0x1650]={0};gh_room_state room_state={.active=active,.size=sizeof(active)};
  gh_em_scene_placements placements={0};gh_boot_work work={.room=0x204};int loaded=0;
  CHECK(!gh_em_scene_load_native_00294b98(&placements,&room_state,&ems,&work,0,
    GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded&&active[8]==14);
  gh_enemy_request request={0};int spawn=1;int16_t saved;uint32_t frontier=0;
  CHECK(!gh_enemy_request_from_room_00294ca0(&room_state,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
    &request,&spawn,&saved,&frontier)&&!spawn&&!request.object_kind&&
    active[12+0x12]==5&&active[12+0x11]==2&&(active[12+11]&0x80));
  free(data);
  CHECK(!gh_disc_find(disc,"om/ombb.dat",&index)&&!gh_disc_entry_at(disc,index,&file)&&file.size==1408);
  data=malloc((size_t)file.size);CHECK(data&&!gh_disc_read(disc,index,0,data,(size_t)file.size));
  gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;gh_object_view resource;
  CHECK(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,heap)&&
    !gh_game_objects_add_pinned_001fece0(objects,0x3bb,data,(size_t)file.size,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x3bb,data,(size_t)file.size)&&
    !gh_game_objects_acquire_001fea48(objects,0x3bb,&resource)&&resource.kind==0x3bb&&
    resource.bytes==data&&resource.file_extent_known&&resource.file_extent==1408&&
    !gh_game_objects_validate_source(objects,&resource.source,data,1408));
  CHECK(gh_game_objects_validate_source(objects,&resource.source,data,1409)!=GH_OBJECT_OK);
  CHECK(!gh_game_objects_release_reference_001ff0b0(objects,0x3bb));
  gh_game_objects_destroy(objects);free(data);CHECK(!gh_heap_used(heap));
 }
 /* The original R103 room pack supplies the return jump disabled by 0670. */
 gh_disc_entry room_entry;
 size_t room_index;
 CHECK(gh_disc_find(disc,"st1/r103.dat",&room_index)==GH_DISC_OK);
 CHECK(gh_disc_entry_at(disc,room_index,&room_entry)==GH_DISC_OK&&room_entry.size==439744);
 uint8_t *room=malloc((size_t)room_entry.size);
 gh_bundle bundle;
 CHECK(room&&gh_disc_read(disc,room_index,0,room,(size_t)room_entry.size)==GH_DISC_OK);
 CHECK(gh_bundle_open(room,(size_t)room_entry.size,&bundle)==GH_BUNDLE_OK);
 gh_bundle_entry original_jumps;
 CHECK(gh_bundle_find(&bundle,"JMP",0,&original_jumps)==GH_BUNDLE_OK&&original_jumps.size>=44);
 CHECK(original_jumps.bytes[0]==2&&original_jumps.bytes[32]==2&&
       original_jumps.bytes[33]==1&&original_jumps.bytes[34]==3);
 /* Eight EMS entries on load, two more only after the scripted SetEm calls. */
 gh_bundle_entry placements;
 CHECK(gh_bundle_find(&bundle,"EMS",0,&placements)==GH_BUNDLE_OK);
 uint8_t page[0x1620]={0};
 gh_room_state placed={.active=page,.size=sizeof(page)};
 gh_em_scene_placements em={0};
 gh_boot_work boot={.room=0x103};
 int loaded;
 CHECK(gh_em_scene_load_native_00294b98(&em,&placed,&placements,&boot,0,
       GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)==GH_PLACE_OK&&loaded&&page[8]==10);
 const unsigned original_models[]={3,4,0,0,2,2,1,1,0,0};
 const uint32_t original_motions[]={0x413a80,0x413a80,0x1b5400,0x1b5400,
     0x31f380,0x31f380,0x2b9d80,0x2b9d80,0x254380,0x254380};
 gh_disc_entry enemy_entry;
 size_t enemy_index;
 CHECK(gh_disc_find(disc,"em/em04.dat",&enemy_index)==GH_DISC_OK);
 CHECK(gh_disc_entry_at(disc,enemy_index,&enemy_entry)==GH_DISC_OK&&enemy_entry.size==5274560);
 uint8_t *enemy=malloc((size_t)enemy_entry.size);
 CHECK(enemy&&gh_disc_read(disc,enemy_index,0,enemy,(size_t)enemy_entry.size)==GH_DISC_OK);
 const gh_object_view enemy_data={.bytes=enemy,.size=(size_t)enemy_entry.size,.kind=0x204,
      .file_extent=(size_t)enemy_entry.size,.file_extent_known=1};
 for(unsigned i=0;i<10;++i){
  gh_enemy_request request;
  int spawn;
  int16_t saved;
  uint32_t frontier;
  CHECK(gh_enemy_request_from_room_00294ca0(&placed,i,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
        &request,&spawn,&saved,&frontier)==GH_PLACE_OK&&spawn==(i<8));
  if(i>=8){
   uint8_t *row=page+12+24*i;
   CHECK(row[11]==0x84&&row[0x13]==i);
   row[11]&=0x7f; /* 2952D0 clears only the deferred bit. */
   CHECK(!gh_enemy_request_from_room_00294ca0(&placed,i,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
          &request,&spawn,&saved,&frontier)&&spawn&&request.appearance==10&&request.dependency_flags==1);
   gh_enemy_request bad=request;
   bad.flags|=0x80000000u;
   CHECK(!gh_enemy204_is_r103_entry(&bad,0x103));
   bad=request;bad.entry_number=3;
   CHECK(!gh_enemy204_is_r103_entry(&bad,0x103));
   bad=request;bad.appearance=24;
   CHECK(!gh_enemy204_is_r103_entry(&bad,0x103));
  }
  CHECK(gh_enemy204_is_r103_entry(&request,0x103)&&!gh_enemy204_is_r103_entry(&request,0x102));
  unsigned model;
  CHECK(gh_enemy_model_occurrence_002ddea0(request.object_kind,request.dependency_kind,&model)==GH_ACTOR_MODEL_OK&&model==original_models[i]);
  gh_enemy_initial_motion_selection animation;
  CHECK(gh_enemy204_motion_select_002036b0(&request,&enemy_data,&animation)==GH_ACTOR_MODEL_OK&&
        animation.motion_offset==original_motions[i]&&animation.substate==(i<2?0x7d:i<8?1:0x76));
  if(i>=8)CHECK(animation.sequence_offset==0x255640);
  request.dependency_flags^=1;
  CHECK(!gh_enemy204_is_r103_entry(&request,0x103));
 }
 free(enemy);
 gh_bundle_entry objects;
 CHECK(gh_bundle_find(&bundle,"OMS",0,&objects)==GH_BUNDLE_OK);
 gh_om_scene_placements props={0};
 int original_placement;
 CHECK(gh_om_scene_bind_001c3cb8(&props,&objects,&original_placement)==GH_PLACE_UNSUPPORTED);
 for(unsigned i=8;i<=9;++i){
  gh_om_placement_record prop;
  CHECK(gh_om_scene_record_at(&props,i,&prop)==GH_PLACE_OK&&prop.type==0x326);
 }
 uint8_t object[0x610]={0};
 gh_title_player_view view;
 CHECK(gh_om326_construct_00199dc0(object,sizeof(object)-1,&view)==GH_PLACE_BOUNDS);
 CHECK(gh_om326_construct_00199dc0(object,sizeof(object),&view)==GH_PLACE_OK&&view.original_vtable214==0x4251c0);
 gh_scene_at_manager at={0};
 CHECK(gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,0x103,1)==GH_AT_OK);
 gh_at_native_unit jump;
 CHECK(gh_scene_at_get_jump_002c2ae0(&at,1,&jump)==GH_AT_OK&&jump.bytes&&(jump.bytes[0x34]&1));
 int original;
 CHECK(gh_scene_at_set_enabled(&at,jump,0,&original)==GH_AT_OK&&original&&!(jump.bytes[0x34]&1));
 CHECK(gh_scene_at_units_release(&at)==GH_AT_OK&&!gh_heap_used(heap));
 free(room);
 CHECK(gh_task_threads_destroy(threads)==GH_THREAD_OK&&gh_heap_destroy(heap)==GH_MEM_OK);
 gh_disc_close(disc);
 puts("PASS original room modules including R110 reserved event identity and R206 real ctor, immutable REL, absent PreInit, lifecycle/corruption and prior profiles/return/JMP regressions");
 return 0;
}
