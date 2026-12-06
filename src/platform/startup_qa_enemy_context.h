#ifndef GH_STARTUP_QA_ENEMY_CONTEXT_H
#define GH_STARTUP_QA_ENEMY_CONTEXT_H
#ifdef GH_NATIVE_STARTUP_QA
#include "native_enemy_observation.h"
#include <stddef.h>
#include <string.h>
/* End-exclusive17D0 includes the final original32-bit read at17CC. */
static inline int gh_startup_qa_read_enemy_context(gh_native_enemy_context*r,
 const unsigned char*p,size_t size)
{
 if(!r)return 0;
 r->actor_known=0;
 if(!p||size<0x17d0)return 0;
 r->appearance=p[0x1650];
 memcpy(&r->home16c4,p+0x16c4,4);memcpy(&r->drop560,p+0x560,4);
 memcpy(&r->behavior16d0,p+0x16d0,4);memcpy(&r->status16d4,p+0x16d4,4);
 memcpy(&r->seq3ac,p+0x3ac,2);memcpy(r->selectors,p+0x17b9,11);
 memcpy(&r->timer173c,p+0x173c,4);memcpy(&r->timer1740,p+0x1740,4);
 memcpy(&r->timer17cc,p+0x17cc,4);memcpy(&r->raw1644,p+0x1644,4);
 memcpy(&r->manager53e,p+0x53e,2);r->actor_known=1;return 1;
}
#endif
#endif
