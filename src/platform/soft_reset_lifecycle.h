#ifndef GH_SOFT_RESET_LIFECYCLE_H
#define GH_SOFT_RESET_LIFECYCLE_H
#include <stdint.h>
typedef enum {GH_RESET_OK,GH_RESET_PENDING,GH_RESET_UNSUPPORTED,GH_RESET_FAILED} gh_reset_status;
typedef struct {unsigned operation,completed_sync;uint64_t wait_boundary;int waiting;uint32_t frontier;} gh_soft_reset;
static inline int gh_reset_elapsed_field_span(uint64_t frequency,uint64_t *ticks){
 if(!ticks||!frequency||frequency>(UINT64_MAX-59999)/1001)return 0;
 *ticks=(frequency*1001+59999)/60000;return *ticks!=0;
}
typedef gh_reset_status (*gh_reset_service)(void *,uint32_t,unsigned,int *,uint32_t *);
/* Recovered30B420 prefix. SyncV yields to a NEW reset clock boundary, without
 * dispatching GlobalTask or frame RNG. Callback0 is the intervening flag mask,
 * an instruction operation, never a fabricated game call/return. */
static inline gh_reset_status gh_soft_reset_step(gh_soft_reset *s,uint64_t boundary,
 gh_reset_service call,void *context){
 static const uint32_t operations[]={0x395398,0x395398,0x30f5f0,0x150078,0x1492c8,
  0x30e5c0,0x2d59f0,0x2d59f0,0x2d59f0,0x2d59f0,0x2b4da8,0x395398,
  0x2b4e48,0x2b4a30,0,0x3076e0,0x2ca040,0x201018,0x395398,0x395398,
  0x2ae5e8,0x395398,0x2c9f58,0x200ac0,0x2b4960,0x2be818,0x2962f0,
  0x2c32c0,0x12e800,0x1fdfa8,0x2a71f0,0x2a7280,0x2d73e0,0x1ffbf0};
 if(!s||!call)return GH_RESET_FAILED;
 if(s->waiting){if(boundary<=s->wait_boundary)return GH_RESET_PENDING;
  s->waiting=0;s->completed_sync++;}
 while(s->operation<sizeof(operations)/sizeof(*operations)){
  const uint32_t pc=operations[s->operation];
  if(pc==0x395398){s->operation++;s->waiting=1;s->wait_boundary=boundary;return GH_RESET_PENDING;}
  int ready=0;uint32_t frontier=0;unsigned arg=pc==0x2d59f0?s->operation-6:0;
  gh_reset_status status=call(context,pc,arg,&ready,&frontier);
  if(status==GH_RESET_PENDING){s->waiting=1;s->wait_boundary=boundary;return status;}
  if(status){s->frontier=frontier?frontier:pc;return status;}
  if(pc==0x2b4e48&&!ready){s->operation=11;continue;}
  s->operation++;
 }
 return GH_RESET_OK;
}
#endif
