/* QA-only observations of already-completed original calls. No game queries. */
#ifdef GH_NATIVE_STARTUP_QA
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#ifndef GH_R102_GATE_TRACE_OUTPUT
#define GH_R102_GATE_TRACE_OUTPUT stderr
#endif
static void qa_r102_gate_event(gh_game_services *s,const char *event,uint32_t pc,int result,
 const char *detail,...)
{
 const int saved_errno=errno;fenv_t env;const int have_env=fegetenv(&env)==0;
 const char *setting=getenv("GODHAND_QA_R102_GATE_TRACE");
 if(setting&&!strcmp(setting,"1")){
  uint32_t clock=0;memcpy(&clock,(const uint8_t*)s->b.work+0x210,4);
  fprintf(GH_R102_GATE_TRACE_OUTPUT,"QA_R102_GATE_TRACE {\"event\":\"%s\",\"room_epoch\":%llu,\"frame_clock\":%u,\"pc\":%u,\"result\":%d",
   event,(unsigned long long)s->observation_room_epoch,clock,pc,result);
  if(detail){va_list arguments;va_start(arguments,detail);vfprintf(GH_R102_GATE_TRACE_OUTPUT,detail,arguments);va_end(arguments);}
  fputs("}\n",GH_R102_GATE_TRACE_OUTPUT);
 }
 if(have_env)(void)fesetenv(&env);errno=saved_errno;
}
#define QA_R102_GATE(...) qa_r102_gate_event(__VA_ARGS__)
#else
#define QA_R102_GATE(...) ((void)0)
#endif
