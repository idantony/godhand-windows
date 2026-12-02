/* Native host mechanism, not a recovery of cHeap internals. The verified r207
 * import calls size/alignment/default heap and releases through allocation
 * owner. Host metadata is kept separately, never at a guest pointer offset. */
#include "memory.h"
#include <stdlib.h>
#include <stdint.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <windows.h>
#include <dbghelp.h>
#include <stdio.h>
#include <string.h>
enum {GH_HEAP_STACK_DEPTH=8};
#endif
typedef struct block {void *raw,*pointer;size_t size;struct block *next;
#ifdef GH_NATIVE_STARTUP_QA
    unsigned depth;void *frames[];
#endif
} block;
struct gh_heap {size_t capacity,used;block *blocks;
#ifdef GH_NATIVE_STARTUP_QA
    int record_origins;
#endif
};
gh_mem_error gh_heap_create(size_t capacity,gh_heap **out) {
    gh_heap *h;if(!out)return GH_MEM_ARGUMENT;*out=NULL;
    if(!capacity)return GH_MEM_ARGUMENT;
    h=calloc(1,sizeof(*h));if(!h)return GH_MEM_SYSTEM;
#ifdef GH_NATIVE_STARTUP_QA
    const char *trace=getenv("GODHAND_QA_HEAP_ORIGINS");
    h->record_origins=trace&&!strcmp(trace,"1");
#endif
    h->capacity=capacity;*out=h;return GH_MEM_OK;
}
gh_mem_error gh_heap_destroy(gh_heap *h) {
    if(!h)return GH_MEM_ARGUMENT;
    if(h->blocks)return GH_MEM_BUSY;
    free(h);return GH_MEM_OK;
}
size_t gh_heap_used(const gh_heap *h){return h?h->used:0;}
gh_mem_error gh_heap_allocate(gh_heap *h,size_t size,size_t align,gh_r207_allocation *out) {
    block *b;uintptr_t address;
    if(!out)return GH_MEM_ARGUMENT;out->pointer=NULL;out->owner=NULL;
    if(!h||!size||align<16||(align&(align-1)))return GH_MEM_ARGUMENT;
    if(size>SIZE_MAX-(align-1))return GH_MEM_OVERFLOW;
    if(size>h->capacity-h->used)return GH_MEM_CAPACITY;
    size_t metadata=sizeof(*b);
#ifdef GH_NATIVE_STARTUP_QA
    if(h->record_origins)metadata+=GH_HEAP_STACK_DEPTH*sizeof(void*);
#endif
    b=malloc(metadata);if(!b)return GH_MEM_SYSTEM;
    b->raw=malloc(size+align-1);if(!b->raw){free(b);return GH_MEM_SYSTEM;}
    address=(uintptr_t)b->raw;
    if(address>UINTPTR_MAX-(align-1)){free(b->raw);free(b);return GH_MEM_OVERFLOW;}
    b->pointer=(void*)((address+align-1)&~(uintptr_t)(align-1));b->size=size;
#ifdef GH_NATIVE_STARTUP_QA
    if(h->record_origins)b->depth=CaptureStackBackTrace(1,GH_HEAP_STACK_DEPTH,b->frames,NULL);
#endif
    b->next=h->blocks;h->blocks=b;h->used+=size;
    out->pointer=b->pointer;out->owner=h;return GH_MEM_OK;
}
gh_mem_error gh_heap_release(gh_heap *h,gh_r207_allocation a) {
    block **link,*b;
    if(!h)return GH_MEM_ARGUMENT;
    if(a.owner!=h)return GH_MEM_OWNER;
    if(!a.pointer)return GH_MEM_ARGUMENT;
    for(link=&h->blocks;*link;link=&(*link)->next)if((*link)->pointer==a.pointer)break;
    if(!*link)return GH_MEM_OWNER;
    b=*link;*link=b->next;h->used-=b->size;free(b->raw);free(b);return GH_MEM_OK;
}
static gh_r207_allocation cb_alloc(void *ctx,uint32_t n,uint32_t alignment,void *heap) {
    gh_memory_binding *binding=ctx;gh_r207_allocation a={0};
    if(heap!=binding->heap){binding->last_error=GH_MEM_OWNER;return a;}
    binding->last_error=gh_heap_allocate(binding->heap,n,alignment,&a);return a;
}
static void cb_free(void *ctx,void *owner,void *ptr) {
    gh_memory_binding *binding=ctx;gh_r207_allocation a={ptr,owner};
    binding->last_error=gh_heap_release(binding->heap,a);
}
gh_mem_error gh_memory_bind(gh_memory_binding *b,gh_heap *h,gh_r207_memory *out) {
    if(!b||!h||!out)return GH_MEM_ARGUMENT;
    b->heap=h;b->last_error=GH_MEM_OK;
    out->context=b;out->default_heap=h;out->allocate=cb_alloc;out->release=cb_free;
    return GH_MEM_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
void gh_heap_qa_trace_live(const gh_heap *heap){
    if(!heap||!heap->record_origins)return;
    HMODULE image=GetModuleHandleW(NULL);
    if(!image)return;
    const IMAGE_DOS_HEADER *dos=(const IMAGE_DOS_HEADER*)image;
    const IMAGE_NT_HEADERS *nt=(const IMAGE_NT_HEADERS*)((const char*)image+dos->e_lfanew);
    const DWORD64 base=(DWORD64)(uintptr_t)image;
    wchar_t path[32768];
    DWORD path_size=GetModuleFileNameW(image,path,sizeof(path)/sizeof(*path));
    /* Give DbgHelp a private session and load only this executable's symbols. */
    HANDLE session=(HANDLE)heap;
    DWORD old=SymGetOptions();
    SymSetOptions(old|SYMOPT_IGNORE_NT_SYMPATH|SYMOPT_DISABLE_SYMSRV_AUTODETECT|
                  SYMOPT_EXACT_SYMBOLS|SYMOPT_FAIL_CRITICAL_ERRORS|SYMOPT_NO_PROMPTS);
    BOOL initialized=path_size&&path_size<sizeof(path)/sizeof(*path)&&SymInitializeW(session,L".",FALSE);
    DWORD64 loaded=initialized?SymLoadModuleExW(session,NULL,path,NULL,base,nt->OptionalHeader.SizeOfImage,NULL,0):0;
    size_t blocks=0,total=0;
    for(const block *b=heap->blocks;b;b=b->next){
        ++blocks;total+=b->size;
        fprintf(stderr,"QA_HEAP_LIVE %p %zu",b->pointer,b->size);
        for(unsigned i=0;i<b->depth;++i){
            DWORD64 pc=(DWORD64)(uintptr_t)b->frames[i];
            if(pc<=base||pc-base>=nt->OptionalHeader.SizeOfImage)continue;
            union {SYMBOL_INFO info;unsigned char storage[sizeof(SYMBOL_INFO)+MAX_SYM_NAME];} symbol={0};
            symbol.info.SizeOfStruct=sizeof(SYMBOL_INFO);symbol.info.MaxNameLen=MAX_SYM_NAME;
            DWORD64 displacement=0;
            const char *name=loaded&&SymFromAddr(session,pc-1,&displacement,&symbol.info)?symbol.info.Name:"?";
            fprintf(stderr,"\t0x%llx=%s",(unsigned long long)(pc-1-base),name);
        }
        fputc('\n',stderr);
    }
    fprintf(stderr,"QA_HEAP_TOTAL blocks=%zu bytes=%zu heap_used=%zu\n",blocks,total,heap->used);
    if(initialized)SymCleanup(session);
    SymSetOptions(old);
}
#endif
gh_mem_error gh_heap_verify_membership(const gh_heap *h,const gh_r207_allocation *expected,size_t count,
 gh_r207_allocation *unmatched,size_t *bytes)
{
 if(!h||(!expected&&count)||!unmatched||!bytes||count>4096)return GH_MEM_ARGUMENT;
 *unmatched=(gh_r207_allocation){0};*bytes=0;
 for(size_t i=0;i<count;i++)if(expected[i].pointer){
  if(expected[i].owner!=h){*unmatched=expected[i];return GH_MEM_OWNER;}
  for(size_t j=0;j<i;j++)if(expected[j].pointer==expected[i].pointer){*unmatched=expected[i];return GH_MEM_OWNER;}
  const block *b=h->blocks;while(b&&b->pointer!=expected[i].pointer)b=b->next;
  if(!b){*unmatched=expected[i];return GH_MEM_OWNER;}
 }
 for(const block *b=h->blocks;b;b=b->next){size_t i;
  for(i=0;i<count;i++)if(expected[i].pointer==b->pointer)break;
  if(i==count){*unmatched=(gh_r207_allocation){b->pointer,(void *)h};*bytes=b->size;return GH_MEM_BUSY;}
 }
 return GH_MEM_OK;
}
gh_mem_error gh_heap_allocation_bytes(const gh_heap *h,gh_r207_allocation allocation,size_t *bytes)
{
 if(!h||!bytes)return GH_MEM_ARGUMENT;*bytes=0;
 if(allocation.owner!=h||!allocation.pointer)return GH_MEM_OWNER;
 for(const block *b=h->blocks;b;b=b->next)if(b->pointer==allocation.pointer){*bytes=b->size;return GH_MEM_OK;}
 return GH_MEM_OWNER;
}
