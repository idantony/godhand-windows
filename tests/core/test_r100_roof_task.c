#include "r100_roof_task.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void wr(void*p,uint32_t n){memcpy(p,&n,4);}
typedef struct {
  gh_room_pools *p;
  uint8_t object[2][0x600];
  size_t first_size;
} fixture;
static gh_r100_init_status view(void *ctx, uint32_t h, gh_r100_om_view *out, uint32_t *f)
{
  fixture *s = ctx;
  void *p = NULL;
  if (gh_room_object_lookup(s->p, h, 3, s, &p)) {
    *f = 0x14fd98;
    return GH_R100_INIT_ARGUMENT;
  }
  *out = (gh_r100_om_view){p, p == s->object[0] && s->first_size ? s->first_size : 0x600, p};
  return GH_R100_INIT_OK;
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;size_t i;gh_disc_entry e;C(!gh_disc_open(argv[1],&d)&&!gh_disc_find(d,"st1/r100.dat",&i)&&!gh_disc_entry_at(d,i,&e));uint8_t*data=malloc((size_t)e.size);C(data&&!gh_disc_read(d,i,0,data,(size_t)e.size));gh_bundle b;C(!gh_bundle_open(data,(size_t)e.size,&b));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&b));gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&b,heap));fixture fx={.p=&pools};uint32_t handles[2];const char*names[]={"rofF00","rofF01"};for(unsigned n=0;n<2;n++){fx.object[n][0x2ff]=3;memcpy(fx.object[n]+0x538,names[n],6);C(!gh_room_object_register(&pools,fx.object[n],&fx,3,8,&handles[n]));}
 /* Scalar fixtures exercise the task; they do not claim virtual OM Init ran. */
 gh_r100_init init={0};C(!gh_heap_allocate(heap,12,16,&init.work));uint32_t changed;C(!gh_collision_scroll_set_enabled_001332d0(&tables,&init.collision,"H03_Jfl2",0,&changed)&&changed==12);C(!gh_collision_scroll_set_enabled_001332d0(&tables,&init.collision,"H03_Jfl3",0,&changed)&&changed==12);uint8_t*mutation=init.collision.owned;
 uint8_t room_bytes[0x1650]={0},scenario_bytes[0x114]={0};gh_room_state room={.active=room_bytes,.size=sizeof(room_bytes)};gh_task_record32 records[16]={0};for(unsigned n=0;n<16;n++)records[n].thread_id=-1;gh_task_manager manager={.records=records,.count=16,.capacity=16,.current_index=-1};gh_task_threads*threads;C(!gh_task_threads_create(&manager,&threads));gh_r100_roof_bindings bind={.room_init=&init,.room=&room,.pools=&pools,.actors=&tables,.scenario={scenario_bytes,sizeof(scenario_bytes),&manager},.threads=threads,.object_view=view,.context=&fx};gh_r100_roof_task task={0};int32_t slot;C(!gh_r100_roof_bind(&task,&bind)&&!gh_r100_roof_register_00002f30(&task,-1,&slot)&&slot==2&&!task.entered);C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&task.sleep_calls==1&&!task.finished);
 memcpy(room_bytes + 0x610, names[0], 6);
 room_bytes[0x618] = 2;
 memcpy(room_bytes + 0x620, names[0], 6);
 room_bytes[0x628] = 1;
 int broken = 9;
 uint32_t f = 0;
 /* Searching past a scroll in the shared vector must not read an OM name.
  * A truncated OM or type header is still malformed. */
 fx.first_size = 0x360;
 fx.object[0][0x2ff] = 0;
 C(!gh_r100_roof_is_broken_002c5168(&bind, names[1], &broken, &f) && !broken && !f);
 fx.first_size = 0x2ff;
 C(gh_r100_roof_is_broken_002c5168(&bind, names[1], &broken, &f) == GH_R100_SCRIPT_BOUNDS && f == 0x14fd98);
 fx.first_size = 0x360;
 fx.object[0][0x2ff] = 3;
 C(gh_r100_roof_is_broken_002c5168(&bind, names[1], &broken, &f) == GH_R100_SCRIPT_BOUNDS && f == 0x14fd98);
 fx.first_size = 0;
 C(!gh_r100_roof_is_broken_002c5168(&bind, names[0], &broken, &f) && !broken);
 wr(fx.object[0] + 0x5b0, 2);
 C(gh_tasks_run_matching_002d52a0(&manager).status == GH_TASK_OK && task.enabled[0] && !task.enabled[1] &&
   !task.finished && task.changed[0] == 12);
 for (unsigned n = 385; n < 397; n++)
   C(!(rd(tables.actor_links[4].view.bytes + n * 20 + 16) & 2));
 for (unsigned n = 397; n < 409; n++)
   C(rd(tables.actor_links[4].view.bytes + n * 20 + 16) & 2);
 memcpy(room_bytes+0x630,names[1],6);room_bytes[0x638]=1;C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&task.finished&&task.changed[1]==12&&init.collision.owned==mutation);for(unsigned n=397;n<409;n++)C(!(rd(tables.actor_links[4].view.bytes+n*20+16)&2));C(!gh_room_object_unregister(&pools,handles[0],&fx));C(!gh_r100_roof_is_broken_002c5168(&bind,names[0],&broken,&f)&&broken==1);C(!gh_room_object_unregister(&pools,handles[1],&fx));C(!gh_task_threads_destroy(threads)&&!gh_collision_scroll_mutation_release(&init.collision)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_heap_release(heap,init.work)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(data);gh_disc_close(d);puts("PASS real R100 AKG two12-triangle enables; Scenario2F30 trueSleep, liveflag and RoomSave firstmatch, samecollision owner, freshlookup afterunregister");return 0;}
