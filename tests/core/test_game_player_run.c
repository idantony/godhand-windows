#include "game_player_run.h"
#include "game_player_walk.h"
#include "game_player_idle_input.h"
#include "game_player_door_probe.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static float num(const void*p){float n;memcpy(&n,p,4);return n;}
static uint8_t*load(gh_disc*d,const char*name,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,name,&i)&&!gh_disc_entry_at(d,i,&e));uint8_t*p=malloc(*n=(size_t)e.size);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
typedef struct { unsigned object,sequence,player,objects,players; } carry_probe;

static gh_player_frame_status bind_object(void *ctx,uint32_t handle,const gh_title_player_view *v,
 const gh_player_frame_bindings *b,size_t motion,size_t sequence,uint32_t *pc)
{
 carry_probe *probe=ctx;
 C(!handle&&v==b->aux_6a0&&motion==probe->object&&sequence==probe->sequence&&!probe->players);
 *pc=0x2a8578;
 return ++probe->objects==1?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}

static gh_player_init_status bind_player(void *ctx,const gh_player_motion_request *r,uint32_t *pc)
{
 carry_probe *probe=ctx;
 C(probe->objects==2&&r->blend_frames==10&&r->release_previous_sequence&&
   r->motion_offset==word(r->resource+probe->player)&&
   r->sequence_candidate_offset==word(r->resource+probe->player+4));
 ++probe->players;*pc=0x2a8578;
 return GH_PLAYER_INIT_UNSUPPORTED;
}

/* Real PL00 offsets, no installed carry owner. Pause at each binding. */
static void check_carry_order(gh_player_frame_bindings b)
{
 uint8_t saved[GH_TITLE_PLAYER_BYTES],*raw=b.player->view.bytes;
 memcpy(saved,raw,sizeof(saved));
 gh_title_player_view held={0};
 gh_boot_work work=*b.work;work.room=0x101;b.work=&work;
 b.aux_6a0=&held;b.interact_prop=bind_object;b.initialize_motion=bind_player;
 carry_probe paths[]={{0x370,0x38c,0x34c,0,0},{0x4b4,0x4b8,0x4ac,0,0},{0x374,0x390,0x354,0,0}};
 for(unsigned i=0;i<3;i++){
  gh_player_run_call run={0};gh_player_walk_call walk={0};b.motion_context=&paths[i];
  raw[0x2f6]=0;
  for(unsigned attempt=0;attempt<3;attempt++){
   gh_player_frame_status result=i==0?gh_game_player_walk_0010c300(&walk,&b):
      i==1?gh_game_player_run_0010c5a8(&run,&b):gh_game_player_run_backwards_0010c930(&run,&b);
   C(result==GH_PLAYER_FRAME_UNSUPPORTED&&(i?run.frontier:walk.frontier)==0x2a8578&&
     paths[i].objects==(attempt?2u:1u)&&paths[i].players==attempt&&!raw[0x2f6]);
  }
  memcpy(raw,saved,sizeof(saved));
 }
}

typedef struct {gh_actor_motion motion;gh_actor_motion_call call;gh_actor_motion_bindings bindings;unsigned begins,steps;int block,door_block;gh_player_door_probe door;gh_player_door_bindings door_bindings;} bridge;
static gh_player_init_status begin_motion(void*ctx,const gh_player_motion_request*r,uint32_t*f){bridge*b=ctx;b->begins++;C(r->blend_frames==10&&!r->flags&&!r->start_frame_bits&&r->release_previous_sequence&&r->motion_offset==word(r->resource+(r->player->view.bytes[0x2f7]?0x6b4:0x68))&&r->sequence_candidate_offset==word(r->resource+(r->player->view.bytes[0x2f7]?0x6b8:0x6c)));if(b->block){b->block=0;*f=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;}gh_actor_motion_status e;if(!b->call.active||b->call.complete){e=gh_actor_motion_call_open_parameters_002a8578(&b->call,&b->motion,&b->bindings,r->motion_offset,r->sequence_candidate_offset,r->start_frame_bits,r->blend_frames,r->flags,r->release_previous_sequence);if(e){*f=b->call.frontier;return GH_PLAYER_INIT_UNSUPPORTED;}}e=gh_actor_motion_call_step_002a8578(&b->call);*f=b->call.frontier;return e?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;}
static gh_player_frame_status step_motion(void*ctx,const gh_player_motion_request*r,int*ended,uint32_t*f){bridge*b=ctx;b->steps++;gh_actor_motion_status e=gh_actor_motion_step_00157c18(&b->motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,f);return e?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;}
static gh_player_frame_status doors(void*ctx,const gh_title_player_view*v,uint32_t*f){bridge*b=ctx;C(v==b->door_bindings.player);if(b->door_block){b->door_block--;*f=0x2c2b58;return GH_PLAYER_FRAME_UNSUPPORTED;}if(!b->door.active||b->door.complete)C(!gh_player_door_probe_begin(&b->door));gh_player_door_status e=gh_player_door_probe_002dc920_002dcad8(&b->door,&b->door_bindings);*f=b->door.frontier;return e?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;}
int main(int argc,char**argv){
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,pn;uint8_t*room_bytes=load(d,"st1/r100.dat",&rn),*pl=load(d,"pl/pl00.dat",&pn);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en),*copy=malloc(pn);C(elf&&copy&&!gh_disc_read_boot_elf(d,0,elf,en));memcpy(copy,pl,pn);gh_disc_close(d);gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){
  gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x100,1));gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&room));
  gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_boot_work work={0};work.room=0x100;uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player.view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32);
  /* This focused consumer needs canonical32skeletalparts only. Whole model
   * packets/PlayerInit are not fabricated as complete for this test. */
  raw[0x570]=raw[0x571]=255;gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));bridge backend={0};backend.bindings=(gh_actor_motion_bindings){.model=&model,.resource=pl,.resource_bytes=pn,.work=&work,.ik_globals=&ik};size_t idle=word(pl+0x28);C(!gh_actor_motion_begin_002a8578(&backend.motion,&backend.bindings,idle,idle,0));uint32_t pc;int ended;C(!gh_actor_motion_step_00157c18(&backend.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!gh_actor_model_update_hierarchy_00149eb8(&model,GH_STATIC_BINARY32_REFERENCE));
  gh_player_ground_globals globals={0};C(!gh_player_ground_globals_from_elf(&globals,elf,en)&&globals.loaded&&globals.tuning_loaded);uint8_t save[GH_CORE_SAVE_BYTES]={0};float rate=1;gh_player_idle_input input={0};gh_player_idle_input_bindings ib={0};gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.current_player=&player.view,.take_binding_known=1,.elf=elf,.elf_bytes=en,.model=&model,.resource=pl,.resource_bytes=pn,.rate=&rate,.initialize_motion=begin_motion,.advance_motion=step_motion,.motion_context=&backend,.auxiliary_bindings_known=1,.save={save,sizeof(save)},.idle_input=&input,.idle_input_bindings=&ib,.door_probe=doors,.door_context=&backend,.ground_globals=&globals,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};ib.frame=b;ib.targets=(gh_player_target_bindings){.pools=&pools,.actors=&actors,.player=&player.view,.elf=elf,.elf_bytes=en};backend.door_bindings=(gh_player_door_bindings){.player=&player.view,.current_player=&player.view,.init=init,.scene_at=&at,.room=&room,.work=&work,.actors=&actors,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  float position[3]={1000,1,1000},yaw=.5f;memcpy(player.view.alias_f0,position,12);memcpy(raw+0x104,&yaw,4);float previous[3]={997,17,996};memcpy(raw+0x630,previous,12);raw[0x2f4]=0;raw[0x2f5]=0;raw[0x2f6]=raw[0x2f7]=0;raw[0x61f]=1;put(raw+0x608,0);put(raw+0x604,0);put(raw+0x60c,0x467c0400);put(raw+0x15f4,0x20);raw[0x54a]=raw[0x54b]=0;raw[0x648]=20;put(raw+0x5e0,0xffffffff);int selected=-1;C(!gh_game_player_idle_input_00123938(&input,&ib,&selected)&&selected==1&&raw[0x2f5]==2&&!raw[0x2f6]);backend.block=1;backend.door_block=2;
  check_carry_order(b);
  gh_player_run_call call={0};b.numeric_policy=GH_CAMERA_EXACT_UNAVAILABLE;C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x10c5a8&&!call.phase&&!raw[0x54a]);b.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x2a8578&&call.phase==3&&backend.begins==1&&!backend.steps&&raw[0x54a]==1&&!raw[0x54b]&&!word(raw+0x5e0)&&raw[0x648]==0&&fabs((double)num(raw+0x674)-.2)<.00000003&&word(raw+0x5a8)==0x3f800000&&word(raw+0x444)==0x3f800000);gh_game_title_player foreign=player;b.player=&foreign;C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_BUSY);b.player=&player;raw[0x648]=99;
  gh_player_frame_status e=gh_game_player_run_0010c5a8(&call,&b);if(e&&call.frontier!=0x2c2b58)fprintf(stderr,"run frontier%08X phase%u motion%08X\n",call.frontier,call.phase,backend.motion.frontier);C(e==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x2c2b58&&call.phase==10&&backend.begins==2&&backend.steps==1&&raw[0x648]==99&&raw[0x2f6]==1&&raw[0x1602]==2&&backend.motion.motion.offset==word(pl+0x68)&&backend.motion.blend_frames==10);
  float angles[3],delta[3],scale[3];memcpy(angles,raw+0x100,12);memcpy(delta,raw+0x330,12);memcpy(scale,raw+0x110,12);C(angles[0]==0&&angles[2]==0);/* Independentbinary64 Y-rotation oracle, no shared matrix kernel. */
  fenv_t oracle;C(!feholdexcept(&oracle)&&!fesetround(FE_TONEAREST));double x=(double)delta[0]*scale[0],y=(double)delta[1]*scale[1],z=(double)delta[2]*scale[2],a=angles[1];double expected[]={position[0]+cos(a)*x+sin(a)*z,position[1]+y,position[2]-sin(a)*x+cos(a)*z};for(unsigned i=0;i<3;i++)C(fabs((double)num(player.view.alias_f0+i*4)-expected[i])<.00015);C(!fesetenv(&oracle));uint8_t sampled[12];memcpy(sampled,player.view.alias_f0,12);uint32_t time=word(raw+0x430);C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&backend.steps==1&&word(raw+0x430)==time&&!memcmp(sampled,player.view.alias_f0,12));
  /* Two fault returns leave the original door call pending. Now its real
   * R100 outside-domain query runs; no fake successful door callback. */
  C(!gh_game_player_run_0010c5a8(&call,&b)&&call.complete&&backend.steps==1&&backend.door.complete&&!memcmp(sampled,player.view.alias_f0,12));C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_BUSY);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  /* A subsequent originalWalk invocation samples the SAME motion again,
   * produces nonzero realMTB rootdelta and moves its canonical alias. */
  memcpy(sampled,player.view.alias_f0,12);C(!gh_player_run_begin(&call)&&!gh_game_player_run_0010c5a8(&call,&b)&&backend.steps==2&&backend.begins==2);float dx=num(raw+0x330),dy=num(raw+0x334),dz=num(raw+0x338);C(dx!=0||dy!=0||dz!=0);C(memcmp(sampled,player.view.alias_f0,12));
  /* SAME mutable tuning owner, not a new constant copy. Changes are
   * visible on the next original call; missing owner cannot becomezero. */
  globals.walk_turn_cap=.05f;globals.run_turn_speed=9;put(raw+0x608,0x3f800000);put(raw+0x604,0x3f800000);float before_yaw=num(raw+0x104);C(!gh_player_run_begin(&call));b.ground_globals=NULL;C(gh_game_player_run_0010c5a8(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x10c794&&backend.steps==2);b.ground_globals=&globals;C(!gh_game_player_run_0010c5a8(&call,&b)&&backend.steps==3&&word(raw+0x15f0)==0x41100000);C(fabs((double)num(raw+0x104)-before_yaw-num(raw+0x364)-.05)<.000002);
  /* Original123938 bit4000 selector transition chooses the real alternate
   *6B4/6B8 MTB, not a host-accelerated copy of the ordinaryrun animation. */
  raw[0x2f5]=raw[0x2f6]=raw[0x2f7]=0;put(raw+0x15f4,word(raw+0x15f4)|0x4000);C(!gh_player_idle_input_begin(&input));selected=-1;C(!gh_game_player_idle_input_00123938(&input,&ib,&selected)&&selected==1&&raw[0x2f5]==2&&raw[0x2f7]==1);C(!gh_player_run_begin(&call));gh_player_frame_status alternate=gh_game_player_run_0010c5a8(&call,&b);if(alternate)fprintf(stderr,"alternate run frontier%08X phase%u\n",call.frontier,call.phase);C(!alternate&&backend.steps==4&&backend.begins==3&&backend.motion.motion.offset==word(pl+0x6b4)&&word(raw+0x5a8)==0x3fcccccd&&word(raw+0x444)==0x3fcccccd&&(word(raw+0x15f4)&0x8000));
  /* Actual parent dispatch continues to its next true post-state consumer;
   * no standalonewalk result is mislabeled whole108AB0 completion. */
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x10c5a8};C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1236e8&&frame.run.complete&&backend.steps==5);memcpy(sampled,player.view.alias_f0,12);time=word(raw+0x430);C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&backend.steps==5&&word(raw+0x430)==time&&!memcmp(sampled,player.view.alias_f0,12));
  C(!fesetround(FE_TONEAREST));C(!gh_actor_model_release(&model)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_scene_at_units_release(&at)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);
 }
 C(!memcmp(pl,copy,pn));free(copy);free(elf);free(pl);free(room_bytes);puts("PASS actualPL00 run68/6C realblend10/32partStep/rootdelta, originalinherited1.0step nothostvelocity, independentYgeometry,4FEnv/lateDoorretry no replay/immutable resource");return 0;
}
