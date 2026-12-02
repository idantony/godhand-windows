/* Native binding for MIT0030ecf8.c/00306200.c/00150830.c. No arena image or
 * guest address dereference; actual payload lifetime remains with gh_heap. */
#include "arena_default.h"
static int valid(const gh_arena_default *s)
{
 return s&&s->bound&&s->binding.heap&&s->memory.context==&s->binding&&
  s->memory.default_heap==s->binding.heap&&s->memory.allocate&&s->memory.release;
}
gh_mem_error gh_arena_default_begin_0030ecf8(gh_arena_default*s,gh_heap*heap,unsigned init)
{
 if(!s||!heap||init>1)return GH_MEM_ARGUMENT;
 if(s->bound){
  if(!valid(s)||s->binding.heap!=heap)return GH_MEM_OWNER;
  if(init!=1)return GH_MEM_BUSY;
  if(!s->complete)return GH_MEM_BUSY;
  if(s->reset_in_progress)return GH_MEM_OK;
 }else{
  if(init!=0)return GH_MEM_BUSY;
  /* Bind in place: callback context must refer to this canonical owner. */
  gh_mem_error e=gh_memory_bind(&s->binding,heap,&s->memory);if(e)return e;
  s->bound=1;
 }
 s->guest_lower=0x7c0000;s->guest_upper=0x1ffb000;s->guest_cursor=0x7c0000;
 s->reset_in_progress=1;return GH_MEM_OK;
}
gh_mem_error gh_arena_default_finish_0030edec(gh_arena_default*s)
{
 if(!valid(s))return GH_MEM_OWNER;
 if(!s->reset_in_progress)return s->complete&&s->selected_arena==0x754220?GH_MEM_OK:GH_MEM_BUSY;
 s->selected_arena=0x754220; /* original30EDEC, before completion byte */
 s->complete=1;s->reset_in_progress=0;return GH_MEM_OK;
}
gh_mem_error gh_arena_default_heap(const gh_arena_default*s,gh_heap**out)
{
 if(!out)return GH_MEM_ARGUMENT;*out=NULL;
 if(!valid(s))return GH_MEM_OWNER;
 if(!s->complete||s->selected_arena!=0x754220)return GH_MEM_BUSY;
 *out=s->binding.heap;return GH_MEM_OK;
}
gh_mem_error gh_arena_default_allocate_0031c8b8(gh_arena_default*s,uint32_t bytes,
 uint32_t alignment,gh_r207_allocation*out)
{
 if(!out)return GH_MEM_ARGUMENT;*out=(gh_r207_allocation){0};
 gh_heap*heap=NULL;gh_mem_error e=gh_arena_default_heap(s,&heap);if(e)return e;
 *out=s->memory.allocate(s->memory.context,bytes,alignment,heap);
 return s->binding.last_error;
}
