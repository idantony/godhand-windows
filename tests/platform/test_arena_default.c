#include "arena_default.h"
#include "../core/game_event_resource.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char**argv)
{
 C(argc==2);gh_heap *heap=NULL,*foreign=NULL,*resolved=NULL;
 C(!gh_heap_create(2*1024*1024,&heap)&&!gh_heap_create(128,&foreign));
 gh_arena_default s={0},before=s;gh_r207_allocation a={0};
 C(gh_arena_default_begin_0030ecf8(&s,heap,1)==GH_MEM_BUSY&&!memcmp(&s,&before,sizeof(s)));
 C(!gh_arena_default_begin_0030ecf8(&s,heap,0));
 C(s.guest_lower==0x7c0000&&s.guest_upper==0x1ffb000&&s.guest_cursor==0x7c0000&&!s.complete);
 before=s;C(gh_arena_default_begin_0030ecf8(&s,heap,1)==GH_MEM_BUSY&&!memcmp(&s,&before,sizeof(s)));
 C(gh_arena_default_allocate_0031c8b8(&s,64,32,&a)==GH_MEM_BUSY&&!a.pointer&&!gh_heap_used(heap));
 C(!gh_arena_default_finish_0030edec(&s)&&s.selected_arena==0x754220&&s.complete);
 C(!gh_arena_default_heap(&s,&resolved)&&resolved==heap);
 C(!gh_arena_default_allocate_0031c8b8(&s,64,32,&a)&&a.owner==heap&&!((uintptr_t)a.pointer&31));
 memset(a.pointer,0x72,64);before=s;
 C(gh_arena_default_begin_0030ecf8(&s,foreign,1)==GH_MEM_OWNER&&!memcmp(&s,&before,sizeof(s)));
 C(gh_arena_default_begin_0030ecf8(&s,heap,0)==GH_MEM_BUSY&&!memcmp(&s,&before,sizeof(s)));
 C(gh_arena_default_begin_0030ecf8(&s,heap,2)==GH_MEM_ARGUMENT&&!memcmp(&s,&before,sizeof(s)));
 C(!gh_arena_default_begin_0030ecf8(&s,heap,1)&&s.complete&&s.reset_in_progress);
 C(!gh_arena_default_heap(&s,&resolved)&&resolved==heap); /* original warm byte stays set */
 C(!gh_arena_default_begin_0030ecf8(&s,heap,1)&&!gh_arena_default_finish_0030edec(&s));
 C(!gh_arena_default_finish_0030edec(&s));
 for(unsigned i=0;i<64;i++)C(((unsigned char*)a.pointer)[i]==0x72);
 C(gh_heap_used(heap)==64&&!gh_heap_used(foreign));
 gh_arena_default copied=s;C(gh_arena_default_heap(&copied,&resolved)==GH_MEM_OWNER&&!resolved);
 uint32_t selected=s.selected_arena;s.selected_arena=0x754210;
 C(gh_arena_default_heap(&s,&resolved)==GH_MEM_BUSY&&!resolved);s.selected_arena=selected;
 gh_r207_allocation failed={0};C(gh_arena_default_allocate_0031c8b8(&s,3*1024*1024,16,&failed)==GH_MEM_CAPACITY&&!failed.pointer);
 C(gh_arena_default_allocate_0031c8b8(&s,32,3,&failed)==GH_MEM_ARGUMENT&&!failed.pointer);
 /* MIT297540 consumes D3C3CF0: existing real DVD loader receives the
  * resolved owner, allocates its real Event bytes, then cancels/releases. */
 gh_disc *disc=NULL;C(!gh_disc_open(argv[1],&disc));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 gh_game_event event={.initialized=1};event.fields.data_number=1;gh_event_resource resource={0};
 C(!gh_arena_default_heap(&s,&resolved));
 C(!gh_game_event_resource_begin_00297540(&resource,&event,&dvd,resolved));
 C(resource.allocation.pointer&&resource.allocation.owner==heap&&resource.file_bytes==873872);
 C(resource.allocated_bytes==874496&&gh_heap_used(heap)==64+874496&&!gh_heap_used(foreign));
 uint32_t job=resource.job;C(gh_dvd_check(&dvd,job));
 C(!gh_game_event_resource_abort(&resource)&&!gh_dvd_check(&dvd,job)&&gh_heap_used(heap)==64);
 C(!gh_heap_release(heap,a)&&!gh_heap_destroy(heap)&&!gh_heap_destroy(foreign));gh_disc_close(disc);
 puts("PASS cold/warm default arena binding, real callback allocation and Event DATA owner/cancel, preserved persistent bytes and rejected foreign/stale/incomplete selectors; no guest pointers/device");return 0;
}
