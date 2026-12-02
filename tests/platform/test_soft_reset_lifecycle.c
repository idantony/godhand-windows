#include "../../src/platform/soft_reset_lifecycle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {unsigned calls,stops,polls,closes,cancels,sound_waits,arena_waits;uint32_t pc[64],argument[64];int idle,sound_finished;uint32_t reject;gh_reset_field_clock clock;gh_boot_work work;} fixture;
static gh_reset_status service(void *v,uint32_t pc,unsigned argument,int *ready,uint32_t *f){
 fixture *s=v;s->pc[s->calls]=pc;s->argument[s->calls++]=argument;
 if(pc==0x2ca040&&s->sound_waits){--s->sound_waits;return GH_RESET_PENDING;}
 if(pc==0x30ecf8&&s->arena_waits){--s->arena_waits;return GH_RESET_PENDING;}
 if((s->reject&&pc==s->reject)||(pc==0x2ca040&&!s->sound_finished)){*f=pc;return GH_RESET_UNSUPPORTED;}
 if(pc==0x2d59f0){C(argument==s->cancels);s->cancels++;}
 if(pc==0x2b4da8)s->stops++;
 if(pc==0x2b4e48){s->polls++;*ready=s->idle;}
 if(pc==0x2b4a30){C(s->idle);s->closes++;}
 if(pc==0x30b618)s->clock.field_count=0;
 if(pc==0x30b624)gh_reset_prepare_title_work(&s->work);
 return GH_RESET_OK;
}
typedef struct {unsigned calls;uint32_t arenas[16];unsigned reject;gh_reset_status status;} arena_fixture;
static gh_reset_status arena_service(void *context,unsigned init,uint32_t arena,int *detail,uint32_t *frontier)
{
 arena_fixture *s=context;C(init==1&&s->calls<16);s->arenas[s->calls++]=arena;
 if(arena==s->reject){*detail=77;*frontier=0x2a9680;return s->status;}
 return GH_RESET_OK;
}
int main(void){
 uint64_t span=0;C(gh_reset_elapsed_field_span(60000000,&span)&&span==1001000);
 C(gh_reset_elapsed_field_span(10000000,&span)&&span==166834);
 C(!gh_reset_elapsed_field_span(0,&span)&&!gh_reset_elapsed_field_span(UINT64_MAX,&span));
 gh_soft_reset s={0};fixture f={0};uint32_t rng=123,input=456,frame=789;
 C(gh_soft_reset_step(&s,10801,service,&f)==GH_RESET_PENDING&&!f.calls&&!s.completed_sync);
 C(gh_soft_reset_step(&s,10801,service,&f)==GH_RESET_PENDING&&!f.calls&&!s.completed_sync);
 C(gh_soft_reset_step(&s,10802,service,&f)==GH_RESET_PENDING&&!f.calls&&s.completed_sync==1);
 C(gh_soft_reset_step(&s,10803,service,&f)==GH_RESET_PENDING&&s.completed_sync==2);
 C(f.calls==9&&f.stops==1&&f.cancels==4&&!f.polls&&!f.closes);
 C(f.pc[0]==0x30f5f0&&f.pc[1]==0x150078&&f.pc[2]==0x1492c8&&f.pc[3]==0x30e5c0);
 C(gh_soft_reset_step(&s,10804,service,&f)==GH_RESET_PENDING&&f.polls==1&&!f.closes&&f.stops==1);
 C(gh_soft_reset_step(&s,10804,service,&f)==GH_RESET_PENDING&&f.polls==1);
 f.idle=1;C(gh_soft_reset_step(&s,10805,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x2ca040);
 C(f.polls==2&&f.closes==1&&f.stops==1&&f.cancels==4&&s.completed_sync==4);
 C(f.pc[f.calls-3]==0&&f.pc[f.calls-2]==0x3076e0&&f.pc[f.calls-1]==0x2ca040);
 f.sound_waits=1;
 unsigned previous_calls=f.calls;
 C(gh_soft_reset_step(&s,10805,service,&f)==GH_RESET_PENDING&&f.calls==previous_calls+1);
 C(gh_soft_reset_step(&s,10805,service,&f)==GH_RESET_PENDING&&f.calls==previous_calls+1);
 C(gh_soft_reset_step(&s,10806,service,&f)==GH_RESET_UNSUPPORTED&&f.pc[f.calls-1]==0x2ca040);
 C(f.calls==previous_calls+2&&s.completed_sync==5&&f.closes==1&&f.cancels==4);
 f.sound_finished=1;f.reject=0x2c9f58;
 C(gh_soft_reset_step(&s,10806,service,&f)==GH_RESET_PENDING&&f.pc[f.calls-1]==0x201018);
 unsigned after_dvd=f.calls;
 C(gh_soft_reset_step(&s,10807,service,&f)==GH_RESET_PENDING&&f.calls==after_dvd);
 C(gh_soft_reset_step(&s,10808,service,&f)==GH_RESET_PENDING&&f.pc[f.calls-1]==0x2ae5e8);
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x2c9f58&&s.completed_sync==8);
 unsigned after_sound_init=f.calls;
 f.reject=0x2962f0;
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x2962f0);
 const uint32_t media_restart[]={0x2c9f58,0x200ac0,0x2b4960,0x2be818,0x2962f0};
 C(f.calls==after_sound_init+5&&!memcmp(f.pc+after_sound_init,media_restart,sizeof(media_restart)));
 unsigned after_media=f.calls;f.reject=0x1ffbf0;
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x1ffbf0);
 const uint32_t release_scene[]={0x2962f0,0x2c32c0,0x12e800,0x1fdfa8,0x2a71f0,0x2a7280,0x2d73e0,0x1ffbf0};
 C(f.calls==after_media+8&&!memcmp(f.pc+after_media,release_scene,sizeof(release_scene)));
 unsigned after_release=f.calls;f.reject=0x30ecf8;
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x30ecf8);
 C(f.calls==after_release+2&&f.pc[after_release]==0x1ffbf0&&f.pc[after_release+1]==0x30ecf8);
 C(f.argument[after_release]==0&&f.argument[after_release+1]==1);
 f.reject=0;f.arena_waits=1;
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_PENDING);
 unsigned paused_calls=f.calls;
 C(gh_soft_reset_step(&s,10809,service,&f)==GH_RESET_PENDING&&f.calls==paused_calls);
 /* The clear of 753D80 never rewinds the host sequence used for SyncV. */
 f.clock=(gh_reset_field_clock){10810,UINT32_MAX};memset(&f.work,0xa5,sizeof(f.work));
 f.work.pad588[2]=0x25;
 unsigned char expected[sizeof(f.work)];memcpy(expected,&f.work,sizeof(expected));
 expected[0x585]&=0x7f;expected[0x58a]|=0x80;
 expected[0x5b0]=0x20;expected[0x5b1]=0;memset(expected+0x5a0,0,4);
 C(gh_soft_reset_step(&s,f.clock.boundary,service,&f)==GH_RESET_PENDING&&f.calls==paused_calls+2);
 C(f.pc[paused_calls]==0x30ecf8&&f.pc[paused_calls+1]==0x30b618);
 C(f.clock.field_count==0&&f.clock.boundary==10810&&f.work.room!=(int16_t)0x20);
 C(gh_soft_reset_step(&s,f.clock.boundary,service,&f)==GH_RESET_PENDING&&f.calls==paused_calls+2);
 gh_reset_field_elapsed(&f.clock);C(f.clock.boundary==10811&&f.clock.field_count==1);
 f.reject=0x2be200;
 C(gh_soft_reset_step(&s,f.clock.boundary,service,&f)==GH_RESET_UNSUPPORTED&&s.frontier==0x2be200);
 C(f.pc[paused_calls+2]==0x30b624&&f.pc[paused_calls+3]==0x2be200);
 C(!memcmp(expected,&f.work,sizeof(expected)));
 f.reject=0;unsigned before_poll=f.calls;
 C(gh_soft_reset_step(&s,f.clock.boundary,service,&f)==GH_RESET_OK&&f.calls==before_poll+1);
 C(f.pc[before_poll]==0x2be200&&f.clock.field_count==1);
 unsigned all_calls=f.calls;C(gh_soft_reset_step(&s,10812,service,&f)==GH_RESET_OK&&f.calls==all_calls);
 /* Owner progress belongs inside one30ECF8 call. Already completed phases
  * must not be released again on unsupported, pending, or ordinary retries. */
 gh_soft_reset_arenas arenas={0};arena_fixture a={.reject=0x754210,.status=GH_RESET_UNSUPPORTED};
 uint32_t frontier=0;int detail=0;
 C(gh_soft_reset_arenas_step(&arenas,1,arena_service,&a,&detail,&frontier)==GH_RESET_UNSUPPORTED);
 C(!arenas.completed&&a.calls==1&&frontier==0x2a9680&&detail==77);
 a.reject=0x754220;a.status=GH_RESET_PENDING;
 C(gh_soft_reset_arenas_step(&arenas,1,arena_service,&a,&detail,&frontier)==GH_RESET_PENDING);
 C(arenas.completed==2&&a.calls==4&&frontier==0x2a9680);
 C(a.arenas[1]==0x754210&&a.arenas[2]==0x754230&&a.arenas[3]==0x754220);
 a.reject=0;
 C(gh_soft_reset_arenas_step(&arenas,1,arena_service,&a,&detail,&frontier)==GH_RESET_OK);
 const uint32_t arena_tail[]={0x754220,0x754240,0x754c10,0x754c20};
 C(arenas.completed==6&&a.calls==8&&!memcmp(a.arenas+4,arena_tail,sizeof(arena_tail)));
 C(gh_soft_reset_arenas_step(&arenas,1,arena_service,&a,&detail,&frontier)==GH_RESET_OK&&a.calls==8);
 C(gh_soft_reset_arenas_step(&arenas,0,arena_service,&a,&detail,&frontier)==GH_RESET_UNSUPPORTED&&frontier==0x30ecf8&&a.calls==8);
 C(rng==123&&input==456&&frame==789);
 gh_soft_reset t={0};fixture bad={.reject=0x150078};
 C(gh_soft_reset_step(&t,1,service,&bad)==GH_RESET_PENDING);
 C(gh_soft_reset_step(&t,2,service,&bad)==GH_RESET_PENDING);
 C(gh_soft_reset_step(&t,3,service,&bad)==GH_RESET_UNSUPPORTED&&t.frontier==0x150078&&bad.calls==2);
 C(!bad.cancels&&!bad.stops&&!bad.closes);
 puts("PASS soft reset ordered owner cleanup through30ECF8(1), distinct sync/pause boundaries and six retry-preserved arena phases; no frame/RNG/input service");return 0;
}
