#include "game_services.h"
#include "game_enemy_ems.h"
#include "scene_at_units.h"
#include "task_threads.h"
#include "game_scenario_exec.h"
#include "../../src/rooms/r100_init.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
#include "../../src/platform/game_services_r101_deferred_types.inc"
static uint32_t u32(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static void w32(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static const uint8_t stamps[]={18,20,19,21};
static unsigned starts[4],finishes[4],invocations[4],order[4],order_count;
static int fail_at=-1,normal_null;
static gh_enemy_ems_set_call *pending_identity;
static gh_game_title_player actor;
/* Controlled existing2952D0 API, not a simulated enemy factory. The real
 * game-enemy-ems fixture separately constructs/attaches/releases held363. */
gh_scene_placement_status gh_enemy_ems_set_002952d0(gh_enemy_ems *owner,
 gh_enemy_ems_set_call *call,uint8_t stamp,gh_game_title_player **out,uint32_t *pc)
{
 C(owner==(gh_enemy_ems*)1&&call&&out&&pc);unsigned i=0;
 while(i<4&&stamps[i]!=stamp)++i;C(i<4&&!finishes[i]);
 ++invocations[i];*out=NULL;*pc=0;
 if(!call->stage){++starts[i];C(starts[i]==1);call->owner=owner;call->stamp=stamp;call->stage=1;}
 else C(call->owner==owner&&call->stamp==stamp&&call->stage==1&&pending_identity==call);
 if(fail_at==(int)i){fail_at=-1;pending_identity=call;*pc=0x26aa30;return GH_PLACE_UNSUPPORTED;}
 call->stage=2;++finishes[i];C(order_count<4);order[order_count++]=stamp;
 *out=normal_null?NULL:&actor;return GH_PLACE_OK;
}
struct gh_game_services {
 gh_services_r101_deferred r101_deferred;gh_enemy_ems *enemies;
 gh_room_state room_state;gh_r207_allocation r101_work;
 gh_task_threads *scenario_threads;gh_scene_at_manager scene_at;
 gh_task_manager scenario;uint8_t scenario_scalar[0x114],r101_layer_stage;
 gh_room_pools pools;gh_scene_meshes meshes;
 uint32_t r101_task_frontier;
};
static gh_game_services *driving;
static uint8_t unit_bytes[0x9c];
gh_scene_at_status gh_scene_at_find_id_002c3118(gh_scene_at_manager *at,uint32_t id,gh_at_native_unit *out)
{
 C(driving&&at==&driving->scene_at&&id==2);*out=(gh_at_native_unit){unit_bytes,sizeof(unit_bytes),1};
 return GH_AT_OK;
}
#include "../../src/platform/game_services_r101_deferred.inc"
#include "r101_retry_layers_fixture.inc"
static void reset(void){memset(starts,0,sizeof(starts));memset(finishes,0,sizeof(finishes));
 memset(invocations,0,sizeof(invocations));memset(order,0,sizeof(order));order_count=0;
 fail_at=-1;normal_null=0;pending_identity=NULL;}
int main(void)
{
 check_r101_retry_layers();
 uint8_t page[8]={0},counter[4],other[4];uint32_t pc;
 const uint32_t counts[]={0,1,4,5,UINT32_MAX};
 for(unsigned test=0;test<sizeof(counts)/sizeof(counts[0]);++test){
  reset();gh_services_r101_deferred call={0};w32(counter,10);
  unsigned expected=counts[test]<4?counts[test]:4;
  C(!room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,counts[test],counter,&pc)&&!pc&&
    call.complete&&call.count==expected&&call.index==expected&&u32(counter)==10+expected);
  C(order_count==expected);for(unsigned i=0;i<expected;++i)C(order[i]==stamps[i]&&starts[i]==1&&finishes[i]==1);
  C(!room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,counts[test]?0:4,counter,&pc)&&
    order_count==expected&&u32(counter)==10+expected);
 }
 for(int failure=0;failure<4;++failure){
  reset();gh_services_r101_deferred call={0};w32(counter,10);fail_at=failure;
  C(room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,4,counter,&pc)==GH_PLACE_UNSUPPORTED&&
    pc==0x26aa30&&call.index==failure&&!call.complete&&u32(counter)==10+(unsigned)failure);
  C(call.pending.stage==1&&pending_identity==&call.pending&&order_count==(unsigned)failure);
  C(room_r101_deferred_set(&call,(gh_enemy_ems*)2,page,4,counter,&pc)==GH_PLACE_BUSY&&
    pc==0x17b8&&u32(counter)==10+(unsigned)failure);
  C(room_r101_deferred_set(&call,(gh_enemy_ems*)1,page+1,4,counter,&pc)==GH_PLACE_BUSY&&pc==0x17b8);
  C(room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,4,other,&pc)==GH_PLACE_BUSY&&pc==0x17b8);
  /* The original s1 was captured before the failure, even if free0 changes. */
  C(!room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,0,counter,&pc)&&!pc&&
    call.complete&&call.index==4&&call.count==4&&u32(counter)==14&&order_count==4);
  for(unsigned i=0;i<4;++i)C(starts[i]==1&&finishes[i]==1&&order[i]==stamps[i]&&
    invocations[i]==(i==(unsigned)failure?2u:1u));
 }
 reset();gh_services_r101_deferred call={0};normal_null=1;w32(counter,UINT32_MAX);
 C(!room_r101_deferred_set(&call,(gh_enemy_ems*)1,page,1,counter,&pc)&&!pc&&call.complete&&
   u32(counter)==0&&starts[0]==1&&finishes[0]==1);
 C(room_r101_deferred_set(NULL,(gh_enemy_ems*)1,page,1,counter,&pc)==GH_PLACE_ARGUMENT);
 /* Drive the actual callback on the real backend at a fixed host tick.
  * Sleep1 counts selected visits, not work_clock; sleep0 underflows65536. */
 reset();uint8_t room_bytes[0x1614]={0};w32(room_bytes+0x1610,4);w32(counter,10);
 w32(unit_bytes+0x50,0x80000000u);gh_game_services service={0};
 service.enemies=(gh_enemy_ems*)1;service.room_state.active=room_bytes;service.room_state.size=sizeof(room_bytes);
 service.r101_work.pointer=counter;driving=&service;
 gh_task_record32 records[3]={0};gh_task_manager manager={records,3,0,-1,3,0,0,0};
 C(!gh_task_threads_create(&manager,&service.scenario_threads));int32_t slot;
 C(!gh_task_threads_start(service.scenario_threads,-1,room_r101_wait_area,&service,0,&slot)&&slot==2);
 fail_at=1;
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&records[2].running==1&&order_count==0);
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&records[2].running==1&&
   service.r101_task_frontier==0x26aa30&&service.r101_deferred.index==1&&u32(counter)==11);
 /* No host tick/clock advancement or frontier manipulation between visits. */
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&records[2].running==0&&
   !service.r101_task_frontier&&service.r101_deferred.complete&&u32(counter)==14&&
   u32(room_bytes+4)==0x80000000u&&order_count==4);
 for(unsigned i=0;i<4;++i)C(starts[i]==1&&finishes[i]==1&&order[i]==stamps[i]);
 C(!gh_task_threads_cancel(service.scenario_threads,slot));
 reset();service.r101_deferred=(gh_services_r101_deferred){0};service.r101_task_frontier=0;
 w32(counter,10);fail_at=1;
 C(!gh_task_threads_start(service.scenario_threads,-1,room_r101_wait_area,&service,0,&slot));
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK);
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&records[2].running==1&&
   service.r101_task_frontier==0x26aa30&&u32(counter)==11);
 unsigned attempted=invocations[1];C(!gh_task_threads_cancel(service.scenario_threads,slot));
 C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&records[2].running==0&&
   invocations[1]==attempted&&!service.r101_deferred.complete&&u32(counter)==11);
 C(!gh_task_threads_destroy(service.scenario_threads));
 puts("PASS real callback/fiber same-tick visits preserve child cursor/counter, expose failure then resume once, and cancel without resuming stale stack");
 puts("PASS original unsigned clamp/order, completed null return/counter wrap, same2952D0 cursor across each failure, owner/page/work rejection and idempotent completion");
 return 0;
}
