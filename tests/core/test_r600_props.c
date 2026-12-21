#include "game_om309.h"
#include "game_scene_at_geometry.h"
#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om041c.h"
#include "r003_flags.h"
#include "id_layout_rotation.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_targets.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
#include "game_dynamic_corners.h"
#include "game_scene_dynamic_geometry.h"
#include "game_om354.h"
static void check_props(gh_disc*disc,const uint8_t*elf,size_t elf_size,unsigned room_id)
{
 const int pair=room_id==0x607,gate=room_id==0x603;const unsigned expected=gate?1:pair?2:3;char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size[2];uint8_t *file[2]={0};for(unsigned k=0;k<((gate||pair)?1u:2u);k++){char name[32];unsigned kind=gate?0x426:pair?0x420:k?0x42d:0x429;snprintf(name,sizeof(name),"ol/ol%02x.dat",kind&255);file[k]=load(disc,name,file_size+k);int added;C(!gh_game_objects_add_pinned_001fece0(global,kind,file[k],file_size[k],&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file[k],file_size[k]));}
 gh_boot_work work={0};work.room=(int16_t)room_id;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;


 unsigned count=0;
 const unsigned first=gate?10:pair?0:5;
 for(unsigned index=first;index<first+expected;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));C(row.type==(gate?0x426:pair?0x420:index==5?0x429:0x42d));
  if(index==(pair?0u:6u)){init.dynamic=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bd228);const size_t used=gh_heap_used(heap);const uint8_t saved=serial;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bd228&&gh_heap_used(heap)==used&&serial==saved);init.dynamic=&dynamic;}
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&original);if(e)fprintf(stderr,"row%u Init%d pc%X\n",index,e,factory.frontier);C(!e&&original&&factory.count==++count);
  gh_om_object*o=factory.objects+count-1;gh_om_init_state*t=o->initialization;uint8_t*a=o->view.bytes;
  C(o->stage==7&&!t->hitarea_created);if(gate){
   C(o->view.size==0x610&&t->stage==3&&w(a+0x214)==0x422308&&(w(a+0x250)&0x10000));
   C(gh_ol26_registered_owner(&t->model,NULL)==o&&!gh_ol29_registered_owner(&t->model,NULL));
   int open=-1;C(!gh_ol26_is_open_0017f218(o,&open,&frontier)&&!open&&!frontier);
   o->resource.source.generation++;
   C(gh_ol26_open_0017f1f0(o,&frontier)==GH_PLACE_ARGUMENT&&frontier==0x17f1f0&&!a[0x2f4]);
   o->resource.source.generation--;
  }else if(index==5){C(o->view.size==0x770&&t->stage==3&&w(a+0x214)==0x422498&&gh_ol29_registered_owner(&t->model,NULL)==o);for(unsigned j=0x650;j<=0x720;j+=16)C(!w(a+j)&&!w(a+j+4)&&!w(a+j+8)&&w(a+j+12)==0x3f800000);}
  else if(pair){
   C(o->view.size==0x6b0&&t->stage==6&&w(a+0x214)==0x421e38&&
     gh_ol20_registered_owner(&t->model,NULL)==o&&!gh_ol2d_registered_owner(&t->model,NULL));
   C(w(a+0x548)==0x10001&&w(a+0x610)==0x3fe00000&&w(a+0x614)==0x40466666&&
     w(a+0x618)==0x3e4ccccd&&a[0x624]==1&&t->door_segments==a+0x650&&(w(a+0x5b8)&2));
   o->resource.source.generation++;
   C(!gh_ol20_registered_owner(&t->model,NULL));
   o->resource.source.generation--;
  }
  else{C(o->view.size==0x6b0&&t->stage==6&&w(a+0x214)==0x422770&&gh_ol2d_registered_owner(&t->model,NULL)==o);C(w(a+0x548)==0x10001&&w(a+0x610)==0x3fd47ae1&&w(a+0x614)==0x408f0a3d&&w(a+0x618)==0x3e4ccccd&&a[0x624]==1&&t->door_segments==a+0x650&&(w(a+0x5b8)&2));}
 }
 C(count==expected&&dynamic.allocation_count==(gate?0u:2u)&&serial==expected&&!memcmp(&before,&hitstate->random,sizeof(before)));
 gh_dynamic_corner_tables corners={0};C(!gh_dynamic_corners_from_elf(&corners,elf,elf_size)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object*o=factory.objects+i;uint8_t*a=o->view.bytes;gh_object_move_request q={.handle=o->handle,.original_entry=gate?0x17eed8:pair?0x17d560:i?0x1817c8:0x17f5f0,.actor=o->view};
  float pos[3];memcpy(pos,o->view.alias_f0,12);gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<100;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"Move%u/%u %d pc%X phase%u\n",i,tick,e,frontier,frame.phase);C(!e&&frame.complete&&!memcmp(pos,o->view.alias_f0,12)&&!memcmp(&before,&hitstate->random,sizeof(before)));C(!gh_scene_dynamic_step_0012e840(&dynamic,&corners,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));}
  if(gate){
   C(!gh_ol26_open_0017f1f0(o,&frontier)&&!frontier&&w(a+0x2f4)==1);
   for(unsigned tick=1;tick<=33;tick++){
    C(!gh_om_frame_next_call(&frame));
    gh_object_step_status e=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
    if(tick<33)C(!e&&frame.complete);
    if(tick==7)C(a[0x2f5]==1&&!w(a+0x604));
    if(tick==8)C(a[0x2f5]==2&&w(a+0x604)==0x41c80000&&w(a+0x608)==0x3c23d70a);
    if(tick==33){
     C(e==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cba48&&!w(a+0x604)&&!a[0x600]);
     uint32_t pitch=w(a+0x100),speed=w(a+0x608);
     C((pitch>>31)&&speed>0x3c23d70a);
     C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==e);
     C(frontier==0x2cba48&&w(a+0x100)==pitch&&w(a+0x608)==speed&&!w(a+0x604));
    }
   }
   continue;
  }
  gh_om_frame_state denied={0};C(!gh_om_frame_bind_runtime(&denied,&runtime)&&!gh_om_frame_bind_environment(&denied,&env));a[(pair||i)?0x2f5:0x2f4]=1;C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==((pair||i)?0x1bc1c8:0x2cba48));a[(pair||i)?0x2f5:0x2f4]=0;
 }
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){gh_om_object*o=factory.objects+i;uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status e=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(e)fprintf(stderr,"retire%u %d pc%X prefix%u full%u\n",i,e,retired.frontier,retired.prefix.stage,retired.stage);C(!e&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);}
 C(!dynamic.allocation_count&&!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file[0]);free(file[1]);free(raw);puts(gate?"PASS R603 OL26 owner/cold/trigger/32 moves/sound retry/retirement":pair?"PASS R607 DoorL/R OL20 retry/200 cold moves/dynamic/retirement":"PASS R600 actual OMS5..7 OL29/2D ctor/Init retry,300 coldMoves+world,strict hot frontier,full retirement zeroMT/heap");
}
int main(int argc,char**argv){C(argc==3);C(!fesetround(FE_TONEAREST));gh_disc *disc;C(!gh_disc_open(argv[1],&disc));
 FILE*f=fopen(argv[2],"rb");C(f);C(!fseek(f,0,SEEK_END));long length=ftell(f);C(length>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)length);C(elf&&fread(elf,1,(size_t)length,f)==(size_t)length);fclose(f);
 check_props(disc,elf,(size_t)length,0x600);check_props(disc,elf,(size_t)length,0x603);check_props(disc,elf,(size_t)length,0x607);free(elf);gh_disc_close(disc);return 0;}
