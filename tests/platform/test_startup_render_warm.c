#include "../../src/platform/startup_host.c"
#include "startup_cpu_sink.h"
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {fixture_sink sink;int fail;} fixture;
static gh_id_error reset(void*p,const gh_host_render_reset_request*r,uint32_t*f)
{fixture*s=p;if(s->fail)return GH_ID_BUSY;return cpu_render_warm_reset(&s->sink,r,f);}
int main(void){
 (void)configure_cpu_sink;int converted=!IsThreadAFiber();void*fiber=converted?ConvertThreadToFiber(NULL):GetCurrentFiber();C(fiber);
 gh_startup_host*h=calloc(1,sizeof(*h));C(h);h->owner_thread=GetCurrentThreadId();h->owner_fiber=fiber;h->phase=GH_HOST_RUNNING;
 C(!gh_heap_create(1024,&h->heap)&&!gh_arena_default_begin_0030ecf8(&h->default_arena,h->heap,0)&&!gh_arena_default_finish_0030edec(&h->default_arena));
 uint32_t f=0;C(gh_startup_host_render_warm_reset_0031a338(h,&f)==GH_ID_UNSUPPORTED&&f==0x31a338);
 fixture s={.sink={.world=10,.actor=20,.shadow=30,.effects=40,.ui=50,.movie=60}},other={0};
 C(!gh_startup_host_set_render_warm_reset(h,reset,&s)&&!gh_startup_host_set_render_warm_reset(h,reset,&s));
 C(gh_startup_host_set_render_warm_reset(h,reset,&other)==GH_HOST_ARGUMENT);
 for(uint32_t counter=0;counter<2;counter++){
  memcpy((uint8_t*)&h->work+0x210,&counter,4);
  h->mc_frame_pending=h->scene_frame_pending=h->scene_frame_open=1;
  h->mc_frame_ready=h->scene_frame_ready=1;h->mc_frame_serial=71;h->scene_frame_serial=72;
  s.fail=1;C(gh_startup_host_render_warm_reset_0031a338(h,&f)==GH_ID_BUSY&&f==0x31a338);
  C(h->mc_frame_pending&&h->scene_frame_pending&&h->scene_frame_open);
  s.fail=0;C(!gh_startup_host_render_warm_reset_0031a338(h,&f)&&!f);
  C(!h->mc_frame_pending&&!h->scene_frame_pending&&!h->scene_frame_open);
  C(h->mc_frame_ready&&h->scene_frame_ready&&h->mc_frame_serial==71&&h->scene_frame_serial==72);
  C(s.sink.last_reset_parity==counter&&s.sink.render_warm_resets==counter+1);
 }
 C(s.sink.world==10&&s.sink.actor==20&&s.sink.shadow==30&&s.sink.effects==40&&s.sink.ui==50&&s.sink.movie==60);
 gh_host_render_reset_request invalid={.frame_counter=0,.build_parity=1};
 C(cpu_render_warm_reset(&s.sink,&invalid,&f)==GH_ID_ARGUMENT&&s.sink.render_warm_resets==2);
 C(!gh_heap_destroy(h->heap));free(h);if(converted)C(ConvertFiberToThread());
 puts("PASS real host render callback binding, both current parities, negative provider, retry and CPU immediate-empty reset preserving cumulative/presented state; no game/device");return 0;
}
