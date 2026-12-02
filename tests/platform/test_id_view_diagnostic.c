#include "../../src/platform/id_view_diagnostic.h"
#include <assert.h>
#include <string.h>
int main(void){
 const void *base=(const void *)(uintptr_t)0x1000;
 gh_id_view_match m=gh_id_view_classify((const void *)(uintptr_t)0x1010,16,base,32,7);
 assert(!strcmp(m.classification,"contained")&&m.owner_index==7&&m.offset==16);
 m=gh_id_view_classify((const void *)(uintptr_t)0x1010,17,base,32,7);
 assert(!strcmp(m.classification,"out-of-bounds")&&m.owner_index==7);
 m=gh_id_view_classify((const void *)(uintptr_t)0x1030,1,base,32,7);
 assert(!strcmp(m.classification,"unmatched")&&m.owner_index==SIZE_MAX);
 m=gh_id_view_classify(NULL,0,base,32,7);assert(!strcmp(m.classification,"empty"));
 m=gh_id_view_classify(NULL,1,base,32,7);assert(!strcmp(m.classification,"null-with-bytes"));
 m=gh_id_view_classify((const void *)(uintptr_t)(UINTPTR_MAX-3),SIZE_MAX,
  (const void *)(uintptr_t)(UINTPTR_MAX-7),7,1);
 assert(!strcmp(m.classification,"out-of-bounds")&&m.offset==4);
 return 0;
}
