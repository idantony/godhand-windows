/* Isolated host callback ownership test; no startup boot/window/audio. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "startup_host.h"
/* Minimal host storage fixture; actual production operation is shared below.
 * No unrelated startup code or prebuilt support archive is linked. */
struct gh_startup_host {
 DWORD owner_thread;void *owner_fiber;gh_host_phase phase;uint64_t ticks;
 gh_boot_work work;gh_host_display_field_sampler display_field_sampler;
 void *display_field_context;uint64_t display_field_samples;
};
static int on_owner(const gh_startup_host *h){return GetCurrentThreadId()==h->owner_thread&&IsThreadAFiber()&&GetCurrentFiber()==h->owner_fiber;}
#include "../../src/platform/startup_display_field.inc"
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_display_field_sample sample;unsigned calls;gh_display_field_status status;} fixture;
static gh_display_field_status recorded(void *p,uint64_t tick,int16_t inter,gh_display_field_sample *out){
 fixture *f=p;C(tick==17&&inter==1);f->calls++;*out=f->sample;return f->status;
}
int main(void){
 gh_startup_host *h=calloc(1,sizeof(*h));C(h);void *fiber=ConvertThreadToFiber(NULL);C(fiber);
 h->owner_thread=GetCurrentThreadId();h->owner_fiber=fiber;h->phase=GH_HOST_RUNNING;
 memset(&h->work,0xa5,sizeof(h->work));gh_boot_work before=h->work;uint32_t frontier;
 C(gh_startup_host_display_sync_0030ace4(h,1,&frontier)==GH_FIELD_UNAVAILABLE&&frontier==0x395398&&!memcmp(&h->work,&before,sizeof(before)));
 fixture f={{100,102,998,999,60,1,GH_FIELD_RECORDED_DWM},0,GH_FIELD_OK};
 C(!gh_startup_host_set_display_field_sampler(h,recorded,&f));
 C(!gh_startup_host_set_display_field_sampler(h,recorded,&f));
 C(gh_startup_host_set_display_field_sampler(h,recorded,h)==GH_HOST_ARGUMENT);
 h->ticks=17;C(gh_startup_host_set_display_field_sampler(h,recorded,&f)==GH_HOST_ARGUMENT);
 C(!gh_startup_host_display_sync_0030ace4(h,1,&frontier)&&!frontier&&f.calls==1&&h->display_field_samples==1);
 uint32_t field=0;memcpy((uint8_t*)&before+0x214,&field,4);C(!memcmp(&h->work,&before,sizeof(before)));
 f.status=GH_FIELD_TIMEOUT;f.sample.refresh_after=103;
 C(gh_startup_host_display_sync_0030ace4(h,1,&frontier)==GH_FIELD_TIMEOUT&&frontier==0x395398&&h->display_field_samples==1&&!memcmp(&h->work,&before,sizeof(before)));
 f.status=GH_FIELD_OK;f.sample.source=0;
 C(gh_startup_host_display_sync_0030ace4(h,1,&frontier)==GH_FIELD_UNAVAILABLE&&frontier==0x395398&&h->display_field_samples==1);
 f.sample.source=GH_FIELD_RECORDED_DWM;
 C(!gh_startup_host_display_sync_0030ace4(h,1,&frontier)&&!frontier&&h->display_field_samples==2);
 field=1;memcpy((uint8_t*)&before+0x214,&field,4);C(!memcmp(&h->work,&before,sizeof(before)));
 h->owner_thread++;unsigned calls=f.calls;
 C(gh_startup_host_display_sync_0030ace4(h,1,&frontier)==GH_FIELD_ARGUMENT&&f.calls==calls&&!memcmp(&h->work,&before,sizeof(before)));
 free(h);C(ConvertFiberToThread());puts("Host field sampler binding/ownership/no-default/exact214/failure retention passed");return 0;
}
