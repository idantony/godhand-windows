#ifndef GH_QA_CPU_ACTOR_TIMING_H
#define GH_QA_CPU_ACTOR_TIMING_H
#include <stdint.h>
#define GH_QA_ACTOR_TIMING_KINDS 6u
#define GH_QA_ACTOR_TIMING_ROWS 18u
#define GH_QA_ACTOR_TIMING_DEPTH 32u
typedef int (*gh_qa_actor_clock)(void *,uint64_t *);
typedef struct {uint64_t calls,returned,failed,inclusive,self,maximum;} gh_qa_actor_timing_row;
typedef struct {
 gh_qa_actor_clock clock;void *context;uint32_t scene;unsigned depth;
 uint64_t dropped,clock_errors;
 gh_qa_actor_timing_row rows[GH_QA_ACTOR_TIMING_ROWS];
 struct {uint64_t start,children;unsigned row;int measured;} stack[GH_QA_ACTOR_TIMING_DEPTH];
} gh_qa_actor_timing;
/* QA-only callers install a per-thread, per-host collector during scene calls.
 * Clock callbacks must be integer-only and must preserve the FP environment. */
gh_qa_actor_timing *gh_qa_actor_timing_set(gh_qa_actor_timing *);
unsigned gh_qa_actor_timing_begin(unsigned kind);
void gh_qa_actor_timing_end(unsigned token,int failed);
#endif
