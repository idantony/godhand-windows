#ifndef GH_STARTUP_QA_FINITE_AUDIO_WAIT_H
#define GH_STARTUP_QA_FINITE_AUDIO_WAIT_H
#include <stdint.h>
#include <stddef.h>
/* QA-only bounded observer. Real adapter reads XAudio2; tests inject isolated
 * observations. There is no game update or voice-completion write callback. */
typedef struct {uint32_t id;uint8_t looped,channels;} gh_qa_finite_source;
typedef struct {uint32_t sources,pending,elapsed_ms;uint8_t timed_out;} gh_qa_finite_audio_wait;
typedef struct {void *context;int (*queued)(void *,unsigned,uint32_t *);uint64_t (*milliseconds)(void *);void (*sleep_one_ms)(void *);} gh_qa_finite_wait_io;
typedef enum {GH_QA_FINITE_OK,GH_QA_FINITE_ARGUMENT,GH_QA_FINITE_UNSUPPORTED,GH_QA_FINITE_TIMEOUT,GH_QA_FINITE_DEVICE} gh_qa_finite_status;
typedef struct {
    uint64_t tick;
    uint16_t next_room;
} gh_qa_title_audio_checkpoint;

static inline int gh_qa_title_audio_boundary(gh_qa_title_audio_checkpoint expected,
    uint64_t tick,unsigned room,unsigned next,unsigned state,unsigned phase,int begun)
{
    return expected.tick && tick==expected.tick && room==0x20 && next==expected.next_room &&
           next!=room && state==4 && phase==0 && !begun;
}
static inline gh_qa_finite_status gh_qa_wait_finite_title(const gh_qa_finite_source *sources,unsigned count,
    const gh_qa_finite_wait_io *io,uint32_t deadline,gh_qa_finite_audio_wait *out)
{
 if(!io||!io->queued||!io->milliseconds||!io->sleep_one_ms||!out||count>64||
    (count&&!sources)||!deadline||deadline>3000)return GH_QA_FINITE_ARGUMENT;
 for(unsigned i=0;i<count;++i)
  if(sources[i].looped||!sources[i].id||sources[i].id>10||sources[i].channels!=1)
   return GH_QA_FINITE_UNSUPPORTED;
 out->sources=count;out->pending=0;out->elapsed_ms=0;out->timed_out=0;
 const uint64_t start=io->milliseconds(io->context);
 for(;;){
  out->pending=0;
  for(unsigned i=0;i<count;++i){uint32_t queued;
   if(!io->queued(io->context,i,&queued))return GH_QA_FINITE_DEVICE;
   if(queued)++out->pending;
  }
  const uint64_t now=io->milliseconds(io->context);
  if(now<start)return GH_QA_FINITE_DEVICE;
  const uint64_t elapsed=now-start;
  out->elapsed_ms=elapsed>UINT32_MAX?UINT32_MAX:(uint32_t)elapsed;
  if(!out->pending)return GH_QA_FINITE_OK;
  if(elapsed>=deadline){out->timed_out=1;return GH_QA_FINITE_TIMEOUT;}
  io->sleep_one_ms(io->context);
 }
}
#endif
