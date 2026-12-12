#include "qa_cpu_actor_timing.h"
#include <limits.h>
static _Thread_local gh_qa_actor_timing *active;
gh_qa_actor_timing *gh_qa_actor_timing_set(gh_qa_actor_timing *next)
{gh_qa_actor_timing *previous=active;active=next;return previous;}
unsigned gh_qa_actor_timing_begin(unsigned kind)
{
 gh_qa_actor_timing *s=active;
 if(!s||!s->clock||kind>=GH_QA_ACTOR_TIMING_KINDS)return UINT_MAX;
 if(s->depth==GH_QA_ACTOR_TIMING_DEPTH){++s->dropped;return UINT_MAX;}
 const unsigned token=s->depth++,group=s->scene==0x30f090?0:s->scene==0x30f650?1:2;
 s->stack[token].row=group*GH_QA_ACTOR_TIMING_KINDS+kind;
 s->stack[token].children=0;
 ++s->rows[s->stack[token].row].calls;
 s->stack[token].measured=s->clock(s->context,&s->stack[token].start);
 return token;
}
void gh_qa_actor_timing_end(unsigned token,int failed)
{
 gh_qa_actor_timing *s=active;uint64_t end;
 if(token==UINT_MAX)return;
 if(!s||!s->depth||token!=s->depth-1){if(s)++s->clock_errors;return;}
 --s->depth;
 gh_qa_actor_timing_row *r=&s->rows[s->stack[token].row];
 ++r->returned;if(failed)++r->failed;
 if(!s->stack[token].measured||!s->clock(s->context,&end)||end<s->stack[token].start){++s->clock_errors;return;}
 const uint64_t elapsed=end-s->stack[token].start,children=s->stack[token].children;
 r->inclusive+=elapsed;
 if(elapsed>=children)r->self+=elapsed-children;else ++s->clock_errors;
 if(elapsed>r->maximum)r->maximum=elapsed;
 if(token)s->stack[token-1].children+=elapsed;
}
