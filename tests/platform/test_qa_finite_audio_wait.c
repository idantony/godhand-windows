#include "../../src/platform/startup_qa_finite_audio_wait.h"
#include "../../src/platform/startup_qa_title_audio_hold.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)

typedef struct {uint64_t wall;unsigned polls,sleeps,finish_at;int device_ok;
 uint64_t host_tick;uint32_t rng,input_index,game_voice_flags,engine_nodes;} fixture;
static int queued(void *c,unsigned index,uint32_t *n){fixture*f=(fixture*)c;C(index==0);f->polls++;*n=f->wall<f->finish_at;return f->device_ok;}
static uint64_t now(void*c){return ((fixture*)c)->wall;}
static void sleep_ms(void*c){fixture*f=(fixture*)c;f->wall++;f->sleeps++;}
static fixture fresh(unsigned finish){fixture f;memset(&f,0,sizeof(f));f.finish_at=finish;f.device_ok=1;f.host_tick=583;f.rng=543;f.input_index=583;f.game_voice_flags=0x20000;f.engine_nodes=7;return f;}
static void no_host_advance(const fixture*f){C(f->host_tick==583&&f->rng==543&&f->input_index==583&&f->game_voice_flags==0x20000&&f->engine_nodes==7);}
static void test_title_audio_hold(void)
{
    gh_qa_title_audio_checkpoint hold={0,0};
    C(gh_qa_title_hold_parse("568","0x102",&hold));
    C(hold.tick==568 && hold.next_room==0x102);
    C(gh_qa_title_hold_parse("568","258",&hold));
    const char *bad_ticks[]={"","0","-1","+568"," 568","568x","18446744073709551616"};
    for(unsigned i=0;i<sizeof(bad_ticks)/sizeof(*bad_ticks);++i){
        gh_qa_title_audio_checkpoint before=hold;
        C(!gh_qa_title_hold_parse(bad_ticks[i],"0x102",&hold));
        C(hold.tick==before.tick && hold.next_room==before.next_room);
    }
    const char *bad_rooms[]={"","0x","-1","+258"," 258","0x20","65536","0x10000","0x102x"};
    for(unsigned i=0;i<sizeof(bad_rooms)/sizeof(*bad_rooms);++i)
        C(!gh_qa_title_hold_parse("568",bad_rooms[i],&hold));
    C(!gh_qa_title_hold_parse("568","0x102",NULL));
    const gh_qa_title_audio_checkpoint disabled={0,0};
    for(unsigned tick=0;tick<=850;++tick){
        /* Equivalence to the successful private 568 adapter at its actual
         * title-exit boundary; actual-ready false is never made true. */
        C(gh_qa_title_hold_ready(hold,tick,0x20,0x102,5,1,1)==(tick>=568));
        C(!gh_qa_title_hold_ready(hold,tick,0x20,0x102,5,1,0));
        C(gh_qa_title_hold_ready(disabled,tick,0x20,0x102,5,1,1));
        C(!gh_qa_title_hold_ready(disabled,tick,0x20,0x102,5,1,0));
    }
    C(gh_qa_title_hold_ready(hold,556,0x102,0x102,5,1,1));
    C(gh_qa_title_hold_ready(hold,556,0x20,0x104,5,1,1));
    C(gh_qa_title_hold_ready(hold,556,0x20,0x102,4,1,1));
    C(gh_qa_title_hold_ready(hold,556,0x20,0x102,5,0,1));
    /* A genuinely late device is still pending beyond the chosen tick. */
    C(!gh_qa_title_hold_ready(hold,700,0x20,0x102,5,1,0));
    C(gh_qa_title_hold_ready(hold,701,0x20,0x102,5,1,1));
    C(gh_qa_title_hold_parse("18446744073709551615","0XFFFF",&hold));
    C(hold.tick==UINT64_MAX && hold.next_room==UINT16_MAX);
}
int main(void){
 test_title_audio_hold();
 gh_qa_finite_source source={10,0,1},saved=source;fixture f=fresh(2);
 gh_qa_finite_wait_io io={&f,queued,now,sleep_ms};gh_qa_finite_audio_wait out;
 C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_OK);
 C(out.sources==1&&out.pending==0&&out.elapsed_ms==2&&!out.timed_out&&f.polls==3&&f.sleeps==2);no_host_advance(&f);C(!memcmp(&source,&saved,sizeof(source)));
 f=fresh(99);source.looped=1;C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_UNSUPPORTED);C(!f.polls&&!f.sleeps);no_host_advance(&f);
 source.looped=0;source.id=11;C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_UNSUPPORTED);C(!f.polls&&!f.sleeps);source.id=0;C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_UNSUPPORTED);source.id=10;source.channels=2;C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_UNSUPPORTED);C(!f.polls&&!f.sleeps);no_host_advance(&f);
 source.channels=1;f=fresh(99);C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_TIMEOUT);C(out.pending==1&&out.timed_out&&out.elapsed_ms==3&&f.polls==4&&f.sleeps==3);no_host_advance(&f);
 f=fresh(0);f.device_ok=0;C(gh_qa_wait_finite_title(&source,1,&io,3,&out)==GH_QA_FINITE_DEVICE);C(f.polls==1&&!f.sleeps);no_host_advance(&f);
 f=fresh(0);C(gh_qa_wait_finite_title(NULL,0,&io,3,&out)==GH_QA_FINITE_OK);C(!out.pending&&!f.polls&&!f.sleeps);C(gh_qa_wait_finite_title(&source,1,&io,0,&out)==GH_QA_FINITE_ARGUMENT);C(gh_qa_wait_finite_title(&source,1,&io,3001,&out)==GH_QA_FINITE_ARGUMENT);no_host_advance(&f);
 const gh_qa_title_audio_checkpoint r200={583,0x200}, r102={553,0x102}, r100={445,0x100};
 C(gh_qa_title_audio_boundary(r100,445,0x20,0x100,4,0,0));
 C(!gh_qa_title_audio_boundary(r100,448,0x20,0x100,5,2,1));
 C(gh_qa_title_audio_boundary(r200,583,0x20,0x200,4,0,0));
 C(!gh_qa_title_audio_boundary(r200,584,0x20,0x200,4,0,0));
 C(!gh_qa_title_audio_boundary(r200,583,0x200,0x200,4,0,0));
 C(!gh_qa_title_audio_boundary(r200,583,0x20,0x200,5,0,0));
 C(!gh_qa_title_audio_boundary(r200,583,0x20,0x200,4,1,0));
 C(!gh_qa_title_audio_boundary(r200,583,0x20,0x200,4,0,1));
 C(gh_qa_title_audio_boundary(r102,553,0x20,0x102,4,0,0));
 C(!gh_qa_title_audio_boundary(r102,553,0x20,0x200,4,0,0));
 C(!gh_qa_title_audio_boundary((gh_qa_title_audio_checkpoint){0,0x102},0,0x20,0x102,4,0,0));
 C(!gh_qa_title_audio_boundary((gh_qa_title_audio_checkpoint){553,0x20},553,0x20,0x20,4,0,0));
 puts("qa-finite-audio-wait: PASS completion/looped/unknown/timeout/device/phase/no-host-advance");return 0;
}
