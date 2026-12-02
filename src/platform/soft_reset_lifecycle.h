#ifndef GH_SOFT_RESET_LIFECYCLE_H
#define GH_SOFT_RESET_LIFECYCLE_H
#include <stdint.h>
#include <string.h>
#include "../core/boot.h"
typedef enum {GH_RESET_OK,GH_RESET_PENDING,GH_RESET_UNSUPPORTED,GH_RESET_FAILED} gh_reset_status;
typedef struct {unsigned operation,completed_sync;uint64_t wait_boundary;int waiting;uint32_t frontier;} gh_soft_reset;
/* The reset loop observes elapsed NTSC fields. Keep its monotonic wait token
 * separate from the resettable word incremented by the original field handler. */
typedef struct {uint64_t boundary;uint32_t field_count;} gh_reset_field_clock;
static inline void gh_reset_field_elapsed(gh_reset_field_clock *clock){
 ++clock->boundary;
 ++clock->field_count;
}
static inline void gh_reset_prepare_title_work(gh_boot_work *work){
 uint32_t flags588;
 memcpy(&flags588,work->pad588,sizeof(flags588));
 work->flags&=~UINT32_C(0x8000);
 flags588|=UINT32_C(0x00800000);
 memcpy(work->pad588,&flags588,sizeof(flags588));
 work->room=0x20;
 memset(work->pad5a0,0,sizeof(uint32_t));
}
static inline int gh_reset_elapsed_field_span(uint64_t frequency,uint64_t *ticks){
 if(!ticks||!frequency||frequency>(UINT64_MAX-59999)/1001)return 0;
 *ticks=(frequency*1001+59999)/60000;return *ticks!=0;
}
typedef gh_reset_status (*gh_reset_service)(void *,uint32_t,unsigned,int *,uint32_t *);
/* Warm30ECF8 skips754200. These six owner phases replace the original
 * fixed-address Arena_init calls, not a memset of shared native heap storage. */
typedef struct {unsigned completed;} gh_soft_reset_arenas;
typedef gh_reset_status (*gh_reset_arena_service)(void *,unsigned,uint32_t,int *,uint32_t *);
static inline gh_reset_status gh_soft_reset_arenas_step(gh_soft_reset_arenas *s,
 unsigned init,gh_reset_arena_service call,void *context,int *detail,uint32_t *frontier)
{
 static const uint32_t arenas[]={0x754210,0x754230,0x754220,0x754240,0x754c10,0x754c20};
 static const uint32_t sites[]={0x30ed5c,0x30ed74,0x30ed94,0x30edac,0x30edc4,0x30eddc};
 if(!s||!call||!detail||!frontier)return GH_RESET_FAILED;
 *frontier=0;*detail=0;
 if(init!=1||s->completed>6){*frontier=0x30ecf8;return GH_RESET_UNSUPPORTED;}
 while(s->completed<6){
  gh_reset_status e=call(context,init,arenas[s->completed],detail,frontier);
  if(e){if(!*frontier)*frontier=sites[s->completed];return e;}
  ++s->completed;
 }
 return GH_RESET_OK; /* ONLY arena phases; default selector/flag are separate */
}
/* Recovered30B420 prefix. SyncV yields to a NEW reset clock boundary, without
 * dispatching GlobalTask or frame RNG. Callback0 is the intervening flag mask,
 * an instruction operation, never a fabricated game call/return. */
static inline gh_reset_status gh_soft_reset_step(gh_soft_reset *s,uint64_t boundary,
 gh_reset_service call,void *context){
 static const uint32_t operations[]={0x395398,0x395398,0x30f5f0,0x150078,0x1492c8,
  0x30e5c0,0x2d59f0,0x2d59f0,0x2d59f0,0x2d59f0,0x2b4da8,0x395398,
  0x2b4e48,0x2b4a30,0,0x3076e0,0x2ca040,0x201018,0x395398,0x395398,
  0x2ae5e8,0x395398,0x2c9f58,0x200ac0,0x2b4960,0x2be818,0x2962f0,
  0x2c32c0,0x12e800,0x1fdfa8,0x2a71f0,0x2a7280,0x2d73e0,0x1ffbf0,0x30ecf8,
  0x30b618,0x395398,0x30b624,0x2be200};
 if(!s||!call)return GH_RESET_FAILED;
 if(s->waiting){if(boundary<=s->wait_boundary)return GH_RESET_PENDING;
  s->waiting=0;s->completed_sync++;}
 while(s->operation<sizeof(operations)/sizeof(*operations)){
  const uint32_t pc=operations[s->operation];
  if(pc==0x395398){s->operation++;s->waiting=1;s->wait_boundary=boundary;return GH_RESET_PENDING;}
  int ready=0;uint32_t frontier=0;unsigned arg=pc==0x2d59f0?s->operation-6:pc==0x30ecf8?1:0;
  gh_reset_status status=call(context,pc,arg,&ready,&frontier);
  if(status==GH_RESET_PENDING){s->waiting=1;s->wait_boundary=boundary;return status;}
  if(status){s->frontier=frontier?frontier:pc;return status;}
  if(pc==0x2b4e48&&!ready){s->operation=11;continue;}
  s->operation++;
 }
 return GH_RESET_OK;
}
#endif
