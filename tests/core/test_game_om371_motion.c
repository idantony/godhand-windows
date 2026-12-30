#include "game_om371.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_actor_motion_ik.h"
#include "game_actor_matrix.h"
#include "game_math_globals.h"
#include "scene_at_units.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"OM371 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static float number(const void*p){float n;memcpy(&n,p,4);return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static void check_motion(gh_disc*d,const uint8_t*elf,size_t en){
 size_t rn,fn;uint8_t*raw=load(d,"st3/r305.dat",&rn),*file=load(d,"om/om71.dat",&fn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_boot_work work={.room=0x305,.phase569=2,.canonical_rate574=1};
 gh_game_prepare prepare={0};gh_room_state state={0};uint8_t mode=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x305,&mode)&&!gh_room_state_select_002bebc8(&prepare,0x305,0,&state));
 gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));const gh_game_mt mt=init->random;
 gh_game_math_globals math={0};gh_motion_ik_globals ik={0};C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,en));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_game_scene_tables tables={0};gh_scene_dynamic_owner dynamic={0};C(!gh_scene_actors_0012e670(&tables,&room)&&!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added=0;
 C(!gh_game_objects_add_pinned_001fece0(local,0x371,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(local,0x371,file,fn));uint32_t fog=0;uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_initializer_bindings bindings={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=en};
 gh_om_factory factory={0};gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&state,.objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&bindings};C(!gh_om_factory_bind(&factory,&fb,4));
 gh_om_runtime_create create={0};gh_om_object*o=NULL;C(!gh_om_factory_create_0030fa98(&factory,&create,0x371,0xffff,&o)&&o&&!gh_om_factory_initialize_runtime_371(&factory,o)&&serial==1&&solids.unit_count==1);
 gh_om371_state*dog=(gh_om371_state*)o->initialization;C(gh_om371_registered_owner(&dog->common.model,NULL)==o&&!word(o->view.bytes+0x600));
 gh_scene_at_manager at={0};gh_at_native_unit area;C(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x305,1)&&!gh_scene_at_find_id_002c3118(&at,2,&area)&&area.bytes);float position[3]={0};C(!gh_scene_at_center_002c0e78(area,position));
 float center[3] = {0};
 C(!gh_scene_at_center_by_id_002c2a48(&at, 0x10002, center, GH_AT_REQUIRED));
 C(!memcmp(center, position, sizeof(center)));
 const float saved[3] = {7, 8, 9};
 memcpy(center, saved, sizeof(center));
 C(!gh_scene_at_center_by_id_002c2a48(&at, 0xfffe, center, GH_AT_OPTIONAL));
 C(!memcmp(center, saved, sizeof(center)));
 C(gh_scene_at_center_by_id_002c2a48(&at, 0xfffe, center, GH_AT_REQUIRED) == GH_AT_UNSUPPORTED);
 C(!memcmp(center, saved, sizeof(center)));
 const uint8_t active = area.bytes[0x34];
 area.bytes[0x34] &= (uint8_t)~1u;
 C(!gh_scene_at_center_by_id_002c2a48(&at, 2, center, GH_AT_REQUIRED) &&
   !memcmp(center, saved, sizeof(center)));
 area.bytes[0x34] = active;

 /* Authored position from the original Create648 caller, no actor-state bypass. */
 memcpy(o->view.alias_f0,position,12);memcpy(o->view.bytes+0x490,position,12);
 float rate=1;gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.ik_globals=&ik};gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));const gh_object_move_request q={.handle=o->handle,.actor=o->view,.original_entry=0x1b1c78};
 C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&o->view.bytes[0x2f4]==1&&dog->default_wait.complete);
 const gh_actor_motion_bindings motion={.model=&dog->common.model,.work=&work,.resource=file,.resource_bytes=fn,.ik_globals=&ik};
 const struct{uint32_t method,row,blend;unsigned loop;}cases[]={{0x1b1f58,0x14,5,1},{0x1b1fe0,0x20,5,0},{0x1b2018,0x38,10,1},{0x1b1f00,0x10,5,1}};
 unsigned ticks=0;float run_distance=0;const int caller_round=fegetround();
 for(unsigned i=0;i<4;i++){
  gh_actor_motion_call call={0};uint8_t before[0x610];memcpy(before,o->view.bytes,sizeof(before));
  gh_actor_motion_bindings bad=motion;bad.ik_globals=NULL;C(gh_om371_set_motion(o,&call,&bad,cases[i].method,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x156d70&&!call.active&&!memcmp(before,o->view.bytes,sizeof(before)));
  C(!gh_om371_set_motion(o,&call,&motion,cases[i].method,&pc)&&!pc&&call.complete&&dog->motion.motion.offset==word(file+cases[i].row)&&!dog->motion.sequence_valid&&dog->motion.sequence_offset==SIZE_MAX&&dog->motion.blend_frames==cases[i].blend&&dog->motion.motion.flags==cases[i].loop);
  C(gh_om371_motion_parameters(&motion,word(file+cases[i].row),SIZE_MAX,0,cases[i].blend,0));
  C(!gh_om371_motion_parameters(&motion,word(file+cases[i].row),word(file+0x18),0,cases[i].blend,0)&&!gh_om371_motion_parameters(&motion,word(file+cases[i].row),SIZE_MAX,1,cases[i].blend,0)&&!gh_om371_motion_parameters(&motion,word(file+cases[i].row),SIZE_MAX,0,cases[i].blend,0x40));
  const unsigned count=dog->motion.motion.frames;unsigned terminal=0;
  for(unsigned step=0;step<count;step++){
   float old[3],angles[4];memcpy(old,o->view.alias_f0,12);memcpy(angles,o->view.bytes+0x100,16);
   C(!gh_om_frame_next_call(&frame)&&!fesetround(FE_DOWNWARD));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);C(fegetround()==FE_DOWNWARD&&!fesetround(caller_round));if(e)fprintf(stderr,"method%x step%u e%d pc%x special%u\n",cases[i].method,step,e,pc,frame.special_phase);C(!e&&frame.complete);
   float delta[3],expected_angles[4],matrix[16];for(unsigned j=0;j<3;j++){delta[j]=mul(number(o->view.bytes+0x330+j*4),number(o->view.bytes+0x110+j*4));angles[j]=add(angles[j],number(o->view.bytes+0x360+j*4));}
   C(!gh_actor_euler_adjust_001f7da0(angles,expected_angles,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_actor_matrix_rotation_00147728(expected_angles,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
   for(unsigned j=0;j<3;j++){const float moved=add(add(add(mul(matrix[j],delta[0]),mul(matrix[4+j],delta[1])),mul(matrix[8+j],delta[2])),matrix[12+j]);const float expected=add(old[j],moved);C(fabsf(number(o->view.alias_f0+j*4)-expected)<0.00002f&&fabsf(number(o->view.bytes+0x100+j*4)-expected_angles[j])<0.00002f);if(!i)run_distance+=fabsf(moved);}
   terminal+=(word(o->view.bytes+0x600)&0x100u)!=0;ticks++;
  }
  C(terminal==1&&dog->motion.motion.frames==count&&o->view.bytes[0x436]==1);
  C(cases[i].loop?number(o->view.bytes+0x430)==1.0f:number(o->view.bytes+0x430)==(float)(count-1));
  memcpy(before,o->view.bytes,sizeof(before));C(!gh_om371_set_motion(o,&call,&motion,cases[i].method,&pc)&&!memcmp(before,o->view.bytes,sizeof(before)));
  C(gh_om371_set_motion(o,&call,&motion,cases[(i+1)%4].method,&pc)==GH_ACTOR_MOTION_BUSY&&!memcmp(before,o->view.bytes,sizeof(before)));
 }
 C(run_distance>.05f&&!memcmp(&mt,&init->random,sizeof(mt)));
 /* 1B2050 uses a real sequence even in the room with the null Run SEQ.
  * Reject the wrong column and an address inside the setter. */
 const size_t clip = word(file + 0x4c), seq = word(file + 0x50);
 C(gh_om371_motion_parameters(&motion, clip, seq, 0, 5, 0));
 C(!gh_om371_motion_parameters(&motion, clip, SIZE_MAX, 0, 5, 0));
 gh_actor_motion_call special = {0};
 C(!gh_om371_set_motion(o, &special, &motion, 0x1b2050, &pc) && special.complete &&
   dog->motion.motion.offset == clip && dog->motion.sequence_valid && dog->motion.sequence_offset == seq &&
   (word(o->view.bytes + 0x600) & 8u));
 uint8_t before[0x610];
 memcpy(before, o->view.bytes, sizeof(before));
 gh_actor_motion_call denied = {0};
 C(gh_om371_set_motion(o, &denied, &motion, 0x1b2054, &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
   pc == 0x1b2054 && !denied.active && !memcmp(before, o->view.bytes, sizeof(before)));
 o->resource.source.generation++;C(gh_om371_set_motion(o,&denied,&motion,0x1b1f58,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(before,o->view.bytes,sizeof(before)));o->resource.source.generation--;
 gh_actor_model foreign=dog->common.model;gh_actor_motion_bindings borrowed=motion;borrowed.model=&foreign;C(gh_om371_set_motion(o,&denied,&borrowed,0x1b1f58,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 C(!gh_scene_at_quit_002c1270(&at,&pc));gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings retirement={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};gh_om300_full_retirement death={0};put(o->view.bytes+0x250,0xa0000002u);C(!gh_om_retire_0030f8b0(&death,&retirement,o->handle)&&death.stage==5&&gh_collision_solid_units_empty(&solids)&&!gh_om_factory_release_retired(&factory));
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));free(init);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 printf("PASS realOM71 Wait/Run/Turn/010:4 exact setters,4 stableIK retries,%u nativeMoves/root deltas/loop+terminal/FEnv,call-cursor refusals,resourcegen,mode3heap0/noMT;Run distance%f\n",ticks,(double)run_distance);
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check_motion(d,elf,(size_t)n);free(elf);gh_disc_close(d);return 0;}
