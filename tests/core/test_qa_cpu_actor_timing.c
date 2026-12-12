#include "qa_cpu_actor_timing.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
typedef struct {uint64_t now;int fail;} clock_state;
static int clock_read(void *context,uint64_t *out)
{clock_state *s=context;*out=s->now;return !s->fail;}
int main(void)
{
 clock_state clock={0};gh_qa_actor_timing s={.clock=clock_read,.context=&clock,.scene=0x30f090};
 assert(gh_qa_actor_timing_begin(0)==UINT_MAX);
 assert(!gh_qa_actor_timing_set(&s));
 unsigned outer=gh_qa_actor_timing_begin(0);clock.now=10;
 unsigned inner=gh_qa_actor_timing_begin(1);clock.now=30;gh_qa_actor_timing_end(inner,1);
 clock.now=50;gh_qa_actor_timing_end(outer,0);
 assert(s.rows[0].inclusive==50&&s.rows[0].self==30&&s.rows[1].inclusive==20&&s.rows[1].self==20);
 assert(s.rows[1].failed==1&&s.rows[1].returned==1&&!s.depth&&!s.clock_errors);
 /* Recursive same-entry invocations count every call but never double-count self. */
 clock.now=100;outer=gh_qa_actor_timing_begin(0);clock.now=110;inner=gh_qa_actor_timing_begin(0);
 clock.now=130;gh_qa_actor_timing_end(inner,0);clock.now=150;gh_qa_actor_timing_end(outer,0);
 assert(s.rows[0].inclusive==120&&s.rows[0].self==80&&s.rows[0].calls==3);
 s.scene=0x30f650;outer=gh_qa_actor_timing_begin(3);clock.now=160;gh_qa_actor_timing_end(outer,0);
 assert(s.rows[9].inclusive==10);
 s.scene=0x123;clock.fail=1;outer=gh_qa_actor_timing_begin(5);gh_qa_actor_timing_end(outer,1);
 assert(s.rows[17].failed==1&&s.clock_errors==1&&!s.depth);clock.fail=0;
 unsigned tokens[GH_QA_ACTOR_TIMING_DEPTH];
 for(unsigned i=0;i<GH_QA_ACTOR_TIMING_DEPTH;i++)tokens[i]=gh_qa_actor_timing_begin(2);
 assert(gh_qa_actor_timing_begin(2)==UINT_MAX&&s.dropped==1);
 for(unsigned i=GH_QA_ACTOR_TIMING_DEPTH;i;i--)gh_qa_actor_timing_end(tokens[i-1],0);
 assert(!s.depth);assert(gh_qa_actor_timing_set(NULL)==&s);
 puts("PASS bounded actor phase timing: disabled, nested/recursive self, parent scenes, failed clock/return, overflow");return 0;
}
