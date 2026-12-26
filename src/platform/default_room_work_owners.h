#ifndef GH_DEFAULT_ROOM_WORK_OWNERS_H
#define GH_DEFAULT_ROOM_WORK_OWNERS_H
#include "memory.h"
enum {GH_DEFAULT_ROOM_WORK_COUNT=6};
/* R100/R101/R103/R104/R200/R102 REL allocators use MemDefalutHeapPtr
 * (30ECF8 assigns754220). Observe only; release stays at room teardown. */
static inline int gh_default_room_work_valid(gh_heap *heap,
 const gh_r207_allocation owners[GH_DEFAULT_ROOM_WORK_COUNT])
{
 static const size_t sizes[GH_DEFAULT_ROOM_WORK_COUNT]={12,4,0x138,4,0x24,8};
 if(!heap||!owners)return 0;
 for(unsigned i=0;i<GH_DEFAULT_ROOM_WORK_COUNT;i++){
  if(!owners[i].pointer){if(owners[i].owner)return 0;continue;}
  size_t bytes=0;
  if(owners[i].owner!=heap||gh_heap_allocation_bytes(heap,owners[i],&bytes)||bytes!=sizes[i])return 0;
  for(unsigned j=0;j<i;j++)if(owners[j].pointer==owners[i].pointer)return 0;
 }
 return 1;
}
#endif
