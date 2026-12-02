#ifndef GH_ARENA_DEFAULT_H
#define GH_ARENA_DEFAULT_H
#include "memory.h"
#ifdef __cplusplus
extern "C" {
#endif
/* One borrowed native allocator, corresponding to3C3CF0/3C3CFC. Guest
 * addresses are provenance/scalar state, never host pointers or capacities. */
typedef struct {
 gh_memory_binding binding;gh_r207_memory memory;
 uint32_t guest_lower,guest_upper,guest_cursor,selected_arena;
 uint8_t bound,complete,reset_in_progress;
} gh_arena_default;
/* Cold0 binds an existing new heap; warm1 requires that SAME live owner.
 * Warm preserves completion/default selection until the original tail writes.
 * Does not initialize/reset any of the six separately owned arena phases. */
gh_mem_error gh_arena_default_begin_0030ecf8(gh_arena_default *,gh_heap *,unsigned init);
/* Caller executes ONLY after all original Arena_init phases succeeded. */
gh_mem_error gh_arena_default_finish_0030edec(gh_arena_default *);
/* Resolve the actual heap for indirect callers such as297378/297540.
 * No fallback to an unrelated supplied heap and no implicit warm reset. */
gh_mem_error gh_arena_default_heap(const gh_arena_default *,gh_heap **);
/* Native31C8B8->_MemoryAlloc(D3C3CF0), using existing allocator callbacks.
 * Cold host startup establishes30ECF8(0) before consumers become reachable. */
gh_mem_error gh_arena_default_allocate_0031c8b8(gh_arena_default *,uint32_t bytes,
 uint32_t alignment,gh_r207_allocation *);
#ifdef __cplusplus
}
#endif
#endif
