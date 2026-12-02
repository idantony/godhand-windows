#ifndef GH_MEMORY_H
#define GH_MEMORY_H
#include <stddef.h>
#include "../rooms/r207.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {GH_MEM_OK,GH_MEM_ARGUMENT,GH_MEM_CAPACITY,GH_MEM_OVERFLOW,GH_MEM_SYSTEM,GH_MEM_OWNER,GH_MEM_BUSY} gh_mem_error;
typedef struct gh_heap gh_heap;
gh_mem_error gh_heap_create(size_t capacity,gh_heap **out);
gh_mem_error gh_heap_destroy(gh_heap *heap);
gh_mem_error gh_heap_allocate(gh_heap *,size_t size,size_t alignment,gh_r207_allocation *out);
gh_mem_error gh_heap_release(gh_heap *,gh_r207_allocation allocation);
size_t gh_heap_used(const gh_heap *);
#ifdef GH_NATIVE_STARTUP_QA
void gh_heap_qa_trace_live(const gh_heap *);
#endif
/* Explicit per-binding error channel; no process-global allocator state.
 * Capacity measures requested payload bytes, excluding host bookkeeping.
 * Zero-size requests and alignment below 16 are rejected host policies. */
typedef struct {gh_heap *heap;gh_mem_error last_error;} gh_memory_binding;
gh_mem_error gh_memory_bind(gh_memory_binding *,gh_heap *,gh_r207_memory *out);
/* Read-only exact membership proof. Every live block must appear ONCE in
 * expected; NULL entries are ignored. Never frees/reset an arena. Unknown
 * blocks report BUSY and their actual identity/bytes, missing/foreign aliases
 * report OWNER. Valid expected blocks from other arenas may remain live. */
gh_mem_error gh_heap_verify_membership(const gh_heap *,const gh_r207_allocation *expected,size_t count,
 gh_r207_allocation *unmatched,size_t *unmatched_bytes);
gh_mem_error gh_heap_allocation_bytes(const gh_heap *,gh_r207_allocation,size_t *);
#ifdef __cplusplus
}
#endif
#endif
