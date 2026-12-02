#ifndef GH_ID_VIEW_DIAGNOSTIC_H
#define GH_ID_VIEW_DIAGNOSTIC_H
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
/* Native metadata only: never dereference view/source pointers. */
typedef struct {const char *classification;size_t owner_index,offset;} gh_id_view_match;
static inline gh_id_view_match gh_id_view_classify(const void *source,size_t bytes,
 const void *base,size_t capacity,size_t index)
{
 uintptr_t p=(uintptr_t)source,b=(uintptr_t)base;
 if(!source)return (gh_id_view_match){bytes?"null-with-bytes":"empty",SIZE_MAX,0};
 if(!base||p<b||p-b>capacity)return (gh_id_view_match){"unmatched",SIZE_MAX,0};
 size_t offset=(size_t)(p-b);
 return (gh_id_view_match){bytes<=capacity-offset?"contained":"out-of-bounds",index,offset};
}
#endif
