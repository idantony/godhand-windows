#include "../../src/platform/soft_reset_lifecycle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {unsigned calls,stops,polls,closes,cancels,sound_waits;uint32_t pc[64],argument[64];int idle,sound_finished;uint32_t reject;} fixture;
static gh_reset_status service(void *v,uint32_t pc,unsigned argument,int *ready,uint32_t *f){
 fixture *s=v;s->pc[s->calls]=pc;s->argument[s->calls++]=argument;
 if(pc==0x2ca040&&s->sound_waits){--s->sound_waits;return GH_RESET_PENDING;}
 if((s->reject&&pc==s->reject)||(pc==0x2ca040&&!s->sound_finished)){*f=pc;return GH_RESET_UNSUPPORTED;}
 if(pc==0x2d59f0){C(argument==s->cancels);s->cancels++;}
 if(pc==0x2b4da8)s->stops++;
 if(pc==0x2b4e48){s->polls++;*ready=s->idle;}
 if(pc==0x2b4a30){C(s->idle);s->closes++;}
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
 C(rng==123&&input==456&&frame==789);
 gh_soft_reset t={0};fixture bad={.reject=0x150078};
 C(gh_soft_reset_step(&t,1,service,&bad)==GH_RESET_PENDING);
 C(gh_soft_reset_step(&t,2,service,&bad)==GH_RESET_PENDING);
 C(gh_soft_reset_step(&t,3,service,&bad)==GH_RESET_UNSUPPORTED&&t.frontier==0x150078&&bad.calls==2);
 C(!bad.cancels&&!bad.stops&&!bad.closes);
 puts("PASS soft reset two distinct sync boundaries, ordered owner/task/movie cleanup, async movie idle/retry and exact sound boundary; no frame/RNG/input service");return 0;
}
