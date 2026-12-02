#include "game_room_state.h"
#include <string.h>
static const gh_room_record records[]={
 {0,-1,1u,0x003c26c0u},
 {1,-1,1u,0x003c26d4u},
 {2,-1,1u,0x003c26e8u},
 {3,-1,1u,0x003c26fcu},
 {4,-1,1u,0x003c2710u},
 {5,-1,1u,0x003c2724u},
 {6,-1,1u,0x003c2738u},
 {7,-1,1u,0x003c274cu},
 {8,-1,1u,0x003c2760u},
 {32,-1,1u,0x003c2774u},
 {33,-1,1u,0x003c2788u},
 {34,-1,1u,0x003c279cu},
 {35,-1,1u,0x003c27b0u},
 {64,-1,1u,0x003c27c4u},
 {65,-1,1u,0x003c27d8u},
 {66,-1,1u,0x003c27ecu},
 {67,-1,1u,0x003c2800u},
 {68,-1,1u,0x003c2814u},
 {69,-1,1u,0x003c2828u},
 {70,-1,0u,0x003c283cu},
 {71,-1,0u,0x003c2850u},
 {72,-1,0u,0x003c2864u},
 {73,-1,0u,0x003c2878u},
 {74,-1,0u,0x003c288cu},
 {75,-1,0u,0x003c28a0u},
 {76,-1,1u,0x003c28b4u},
 {77,-1,1u,0x003c28c8u},
 {78,-1,1u,0x003c28dcu},
 {79,-1,1u,0x003c28f0u},
 {80,-1,0u,0x003c2904u},
 {81,-1,0u,0x003c2918u},
 {82,-1,0u,0x003c292cu},
 {83,-1,0u,0x003c2940u},
 {256,0,1u,0x003c2954u},
 {257,0,1u,0x003c2968u},
 {258,1,1u,0x003c297cu},
 {259,0,1u,0x003c2990u},
 {260,0,1u,0x003c29a4u},
 {261,2,1u,0x003c29b8u},
 {272,0,1u,0x003c29ccu},
 {512,0,1u,0x003c29e0u},
 {513,0,1u,0x003c29f4u},
 {514,0,1u,0x003c2a08u},
 {515,0,1u,0x003c2a1cu},
 {516,1,1u,0x003c2a30u},
 {517,0,1u,0x003c2a44u},
 {518,0,1u,0x003c2a58u},
 {519,0,1u,0x003c2a6cu},
 {768,1,1u,0x003c2a80u},
 {769,0,1u,0x003c2a94u},
 {770,0,1u,0x003c2aa8u},
 {771,0,1u,0x003c2abcu},
 {772,2,1u,0x003c2ad0u},
 {773,0,1u,0x003c2ae4u},
 {1024,0,1u,0x003c2af8u},
 {1025,0,1u,0x003c2b0cu},
 {1026,0,1u,0x003c2b20u},
 {1027,0,1u,0x003c2b34u},
 {1028,1,1u,0x003c2b48u},
 {1029,0,1u,0x003c2b5cu},
 {1030,0,1u,0x003c2b70u},
 {1031,0,1u,0x003c2b84u},
 {1032,0,1u,0x003c2b98u},
 {1033,0,1u,0x003c2bacu},
 {1280,0,1u,0x003c2bc0u},
 {1281,1,1u,0x003c2bd4u},
 {1283,2,1u,0x003c2be8u},
 {1284,0,1u,0x003c2bfcu},
 {1285,0,1u,0x003c2c10u},
 {1286,0,1u,0x003c2c24u},
 {1287,0,1u,0x003c2c38u},
 {1288,0,1u,0x003c2c4cu},
 {1289,3,1u,0x003c2c60u},
 {1536,0,1u,0x003c2c74u},
 {1537,0,1u,0x003c2c88u},
 {1538,0,1u,0x003c2c9cu},
 {1539,0,1u,0x003c2cb0u},
 {1540,0,1u,0x003c2cc4u},
 {1541,0,1u,0x003c2cd8u},
 {1542,0,1u,0x003c2cecu},
 {1543,2,1u,0x003c2d00u},
 {1544,0,1u,0x003c2d14u},
 {1792,0,1u,0x003c2d28u},
 {1793,1,1u,0x003c2d3cu},
 {1794,0,1u,0x003c2d50u},
 {1795,0,1u,0x003c2d64u},
 {1796,0,1u,0x003c2d78u},
 {2048,1,1u,0x003c2d8cu},
 {2049,0,1u,0x003c2da0u},
 {2050,3,1u,0x003c2db4u},
 {2051,0,1u,0x003c2dc8u},
 {2052,0,1u,0x003c2ddcu},
 {2053,0,1u,0x003c2df0u},
 {2054,2,1u,0x003c2e04u},
 {3840,-1,1u,0x003c2e18u},
 {3841,-1,1u,0x003c2e2cu},
 {3842,-1,1u,0x003c2e40u},
 {3843,-1,1u,0x003c2e54u},
 {3844,-1,1u,0x003c2e68u},
 {3845,-1,1u,0x003c2e7cu},
 {3846,-1,1u,0x003c2e90u},
 {3847,-1,1u,0x003c2ea4u},
 {3848,-1,1u,0x003c2eb8u},
 {3849,-1,1u,0x003c2eccu},
 {3850,-1,1u,0x003c2ee0u},
 {3851,-1,1u,0x003c2ef4u},
 {3852,-1,1u,0x003c2f08u},
 {3853,-1,1u,0x003c2f1cu},
 {3854,-1,1u,0x003c2f30u},
 {3855,-1,1u,0x003c2f44u},
 {3856,-1,1u,0x003c2f58u},
 {-1,-1,0u,0x003c2f6cu},
};
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void w32(uint8_t*p,uint32_t v){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(v>>(8*i));}
static const gh_room_record *find(int16_t room){unsigned i=0;while(records[i].room!=-1&&records[i].room!=room)i++;return &records[i];}
gh_room_status gh_room_record_at(unsigned i,gh_room_record *out){if(!out)return GH_ROOM_ARGUMENT;if(i>=sizeof(records)/sizeof(*records))return GH_ROOM_BOUNDS;*out=records[i];return GH_ROOM_OK;}
gh_room_status gh_room_state_select_002bebc8(gh_game_prepare *p,int16_t room,uint32_t flags,gh_room_state *out){
 const gh_room_record *r;if(!p||!out)return GH_ROOM_ARGUMENT;r=find(room);out->record=r;out->size=0x1650;
 if(r->save_slot==-1){out->active=p->fields+8;out->native_handle=1;memset(out->active,0,0x1650);}
 else {if(r->save_slot<0||r->save_slot>=7)return GH_ROOM_BOUNDS;out->active=p->fields+0x1660+(unsigned)r->save_slot*0x1650;out->native_handle=(uint32_t)r->save_slot+2;}
 w32(p->fields,out->native_handle);w32(p->fields+0x1658,(uint16_t)r->save_slot);
 if(r->save_slot==0&&!(flags&0x4000000))memset(out->active,0,0x1650);return GH_ROOM_OK;
}
gh_room_status gh_room_state_mark_object_broken_002becb0(const gh_room_state *room,uint64_t key) {
 if(!key)return GH_ROOM_OK;
 if(!room||!room->active)return GH_ROOM_ARGUMENT;
 if(room->size<0x1610)return GH_ROOM_BOUNDS;
 for(unsigned index=0;index<256;index++){
  uint8_t *record=room->active+0x610+(size_t)index*16;
  if(u32(record)||u32(record+4))continue;
  w32(record,(uint32_t)key);
  w32(record+4,(uint32_t)(key>>32));
  record[8]=1;
  break;
 }
 return GH_ROOM_OK;
}
static gh_room_status cancel_scenario_tasks(gh_task_manager *tasks,gh_task_threads *threads,uint32_t *frontier){
 for(unsigned i=0;i<tasks->count;i++)if(tasks->records[i].running){
  if(!threads||tasks->step!=gh_task_threads_step||tasks->step_context!=threads){if(frontier)*frontier=0x2d59f0;return GH_ROOM_UNSUPPORTED;}
  if(gh_task_threads_cancel(threads,(int32_t)i)!=GH_THREAD_OK){if(frontier)*frontier=0x2d59f0;return GH_ROOM_THREAD;}
 }
 return GH_ROOM_OK;
}
gh_room_status gh_scenario_quit_002c32c0(gh_scene_scenario_view scene,gh_task_threads *threads,uint32_t *frontier){
 if(frontier)*frontier=0;
 if(!scene.bytes||scene.size<=0x14||!scene.manager||scene.manager->count>scene.manager->capacity||
    (scene.manager->count&&!scene.manager->records)||(threads&&gh_task_threads_manager(threads)!=scene.manager))return GH_ROOM_ARGUMENT;
 gh_room_status status=cancel_scenario_tasks(scene.manager,threads,frontier);
 if(!status)scene.bytes[0x14]=0;
 return status;
}
gh_room_status gh_scenario_reset_002c32f0(gh_game_prepare *p,gh_boot_work *work,gh_task_manager *tasks,
 gh_task_threads *threads,gh_room_state *out,uint32_t *frontier){
 if(frontier)*frontier=0;
 if(!p||!work||!tasks||!tasks->records||tasks->capacity<16||tasks->count>tasks->capacity||!out)return GH_ROOM_ARGUMENT;
 gh_room_status status=cancel_scenario_tasks(tasks,threads,frontier);if(status)return status;
 uint8_t *raw=(uint8_t*)work;w32(raw+0x5e4,u32(raw+0x5e4)&~0x40000000u);
 for(unsigned i=0;i<16;i++)tasks->records[i].attributes&=0xfe;
 return gh_room_state_select_002bebc8(p,work->room,work->flags,out);
}
