#include "game_player_idle_input.h"
#include "game_player_square_frame.h"
#include "game_scene_at_geometry.h"
#include "scene_at_units.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"R608area line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const void*p){uint32_t x;memcpy(&x,p,4);return x;}static void wr(void*p,uint32_t x){memcpy(p,&x,4);}static float num(const void*p){float x;memcpy(&x,p,4);return x;}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
int main(int argc,char**argv)
{
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,pn;uint8_t*raw_room=load(d,"st6/r608.dat",&rn),*pl=load(d,"pl/pl00.dat",&pn);gh_bundle room,pl_bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(raw_room,rn,&room)&&!gh_bundle_open(pl,pn,&pl_bundle)&&!gh_bundle_find(&pl_bundle,"MD",0,&md)&&!gh_bundle_find(&pl_bundle,"TM3",0,&tm));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x608,1));gh_at_native_unit unit;C(!gh_scene_at_find_id_002c3118(&at,0,&unit)&&unit.bytes&&unit.size==0x9c&&unit.bytes[0x35]==13&&!rd(unit.bytes+0x48));
 const uint32_t qa_bits[]={1109563838u,3252897709u,1112979519u};float outside[3],inside[3];memcpy(outside,qa_bits,12);inside[0]=num(unit.bytes+0x14);inside[1]=num(unit.bytes+8)+num(unit.bytes+12)*.5f;inside[2]=num(unit.bytes+0x18);
 uint8_t unit_snapshot[0x9c];memcpy(unit_snapshot,unit.bytes,sizeof unit_snapshot);const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint32_t pc=0;int hit;
 for(unsigned k=0;k<4;k++){
  C(!fesetround(modes[k])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));const int except=fetestexcept(FE_ALL_EXCEPT);float output[4]={123,124,125,126},before[4];memcpy(before,output,16);
  C(!gh_scene_at_type13_region_002c2568(&at,outside,output,&hit,&pc)&&!hit&&!pc&&!memcmp(output,before,16));
  C(!gh_scene_at_type13_region_002c2568(&at,inside,output,&hit,&pc)&&hit&&!pc&&!memcmp(output,unit.bytes+0x5c,12)&&rd(output+3)==rd(before+3));
  unit.bytes[0x34]&=(uint8_t)~1u;C(!gh_scene_at_type13_region_002c2568(&at,inside,NULL,&hit,&pc)&&hit);unit.bytes[0x34]=unit_snapshot[0x34];
  unit.bytes[0x35]=12;memcpy(output,before,16);C(!gh_scene_at_type13_region_002c2568(&at,inside,output,&hit,&pc)&&!hit&&!memcmp(output,before,16));unit.bytes[0x35]=13;
  wr(unit.bytes+0x48,1);C(gh_scene_at_type13_region_002c2568(&at,inside,output,&hit,&pc)==GH_AT_UNSUPPORTED&&pc==0x2c1d68&&!hit&&!memcmp(output,before,16));wr(unit.bytes+0x48,0);
  float bad[3];memcpy(bad,inside,12);wr(bad,0x7fc00000);C(gh_scene_at_type13_region_002c2568(&at,bad,output,&hit,&pc)==GH_AT_UNSUPPORTED&&pc==0x1f83e8&&!memcmp(output,before,16));
  C(!memcmp(unit_snapshot,unit.bytes,sizeof unit_snapshot)&&fegetround()==modes[k]&&fetestexcept(FE_ALL_EXCEPT)==except);
 }
 C(!fesetround(FE_TONEAREST));gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 uint8_t player_raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(player_raw,sizeof player_raw,&player.view));gh_boot_work work={.room=0x608};
 gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player.view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32);
 /* This component owns the same genuine PL00 skeletal prefix as the stock
  * Square fixture. It does not pretend that whole model packets are ready.
  * Consumer cursors below are their established input-call test seams. */
 uint8_t base[GH_TITLE_PLAYER_BYTES];memcpy(base,player_raw,sizeof base);const float rate=1;gh_game_action_buttons actions={0};
 for(unsigned kind=0;kind<3;kind++)for(unsigned positive=0;positive<2;positive++)for(unsigned k=0;k<4;k++){
  memcpy(player_raw,base,sizeof base);wr(player_raw+0x548,0x00640064);wr(player_raw+0x54c,0x40a00000);wr(player_raw+0x15f4,0x20);wr(player_raw+0x3ac,0x20);wr(player_raw+0x5e0,1);memset(player_raw+0x61e,0,12);memcpy(player.view.alias_f0,positive?inside:outside,12);
  wr((uint8_t*)&work+8,0);gh_player_idle_input input={0};gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,.current_player=&player.view,.scene_at=&at,.auxiliary_bindings_known=1,.model=&model,.resource=pl,.resource_bytes=pn,.rate=&rate,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE},.targets={.pools=&pools,.player=&player.view,.init=init},.action_buttons=&actions};b.frame.idle_input=&input;b.frame.idle_input_bindings=&b;
  gh_player_target target={0};gh_player_square_frame_bindings square_b={.frame=&b.frame,.target_bindings=&b.targets,.target_640=&target,.action_buttons=&actions};gh_player_square_frame square={.stage=15};
  gh_game_player_frame frame={.b=b.frame,.bound=1,.stage=15,.state_entry=0x11a8f8,.hurt_phase=11};
  const gh_game_mt random=init->random;int result=17;gh_player_frame_status e;C(!fesetround(modes[k])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  if(kind==0)e=gh_game_player_idle_input_00123938(&input,&b,&result);else if(kind==1)e=gh_game_player_frame_00108ab0(&frame,&b.frame);else e=gh_game_player_square_frame_0010d3a8(&square,&square_b);
  const uint32_t frontier=kind==0?input.frontier:kind==1?frame.frontier:square.frontier;
  fprintf(stderr,"R608 consumer%u hit%u e%d PC%X phase%u/%u/%u\n",kind,positive,e,frontier,input.phase,frame.stage,square.stage);
  if(positive){C(e==GH_PLAYER_FRAME_UNSUPPORTED&&frontier==0x2dbe98);uint8_t paused[GH_TITLE_PLAYER_BYTES];memcpy(paused,player_raw,sizeof paused);for(unsigned retry=0;retry<2;retry++){
   if(kind==0)e=gh_game_player_idle_input_00123938(&input,&b,&result);else if(kind==1)e=gh_game_player_frame_00108ab0(&frame,&b.frame);else e=gh_game_player_square_frame_0010d3a8(&square,&square_b);C(e==GH_PLAYER_FRAME_UNSUPPORTED&&!memcmp(paused,player_raw,sizeof paused));}
  }else if(kind==0)C(!e&&!result&&input.phase==100);else if(kind==1)C(e==GH_PLAYER_FRAME_UNSUPPORTED&&frame.stage==16&&frontier==0x1fd610);else C(!e&&square.stage==17&&!square.input_result);
  C(!memcmp(&random,&init->random,sizeof random)&&!memcmp(unit_snapshot,unit.bytes,sizeof unit_snapshot)&&fegetround()==modes[k]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 }
 C(!fesetround(FE_TONEAREST)&&!gh_actor_model_release(&model)&&!gh_scene_at_quit_002c1270(&at,&pc)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(pl);free(raw_room);gh_disc_close(d);
 puts("PASS actualR608type13 canonicalquery/QA9232miss/centerhit/disabledstillhit/XYZonly/attachment+NaNrefuse/3realinputconsumers/noMTretry4FEnv/nativecleanupheap0; positive prompt2DBE98 retained");return 0;
}
