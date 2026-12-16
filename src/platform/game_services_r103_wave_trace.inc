/* QA-only: consume completed original results; never query actors or run game work.
 * Counts describe the original arena script's dead predicates, not HP alone.
 * Masks are observations retained within one epoch; unpolled stamps stay unknown. */
#ifdef GH_NATIVE_STARTUP_QA
#include <errno.h>
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef GH_R103_WAVE_TRACE_OUTPUT
#define GH_R103_WAVE_TRACE_OUTPUT stderr
#endif
static void qa_r103_wave_result(gh_game_services *s,const char *event,int wave,int stamp,int dead)
{
 const int saved_errno=errno;fenv_t env;const int have_env=fegetenv(&env)==0;
 const char *setting=getenv("GODHAND_QA_R103_WAVE_TRACE");
 if(!setting||strcmp(setting,"1")||!s||!s->b.work||s->b.work->room!=0x103||
    !s->observation_room_epoch||!s->r103_initialized||!s->module.bound||s->module.room!=0x103)
  goto done;
 if(s->qa_r103_epoch!=s->observation_room_epoch){
  s->qa_r103_epoch=s->observation_room_epoch;s->qa_r103_known=s->qa_r103_dead=s->qa_r103_waves=0;
 }
 if(stamp>=0&&stamp<10){
  unsigned bit=1u<<(unsigned)stamp;
  if((s->qa_r103_known&bit)&&!!(s->qa_r103_dead&bit)==!!dead)goto done;
  s->qa_r103_known|=bit;
  if(dead)s->qa_r103_dead|=bit;else s->qa_r103_dead&=~bit;
 }
 if(wave>=0&&wave<5)s->qa_r103_waves|=1u<<(unsigned)wave;
 uint32_t clock=0;memcpy(&clock,(const uint8_t*)s->b.work+0x210,4);
 unsigned count=0;for(unsigned i=2;i<8;i++)count+=(s->qa_r103_dead>>i)&1u;
 fprintf(GH_R103_WAVE_TRACE_OUTPUT,"QA_R103_WAVE_TRACE {\"event\":\"%s\",\"room_epoch\":%llu,\"frame_clock\":%u,\"wave\":%d,\"stamp\":%d,\"dead\":",
  event,(unsigned long long)s->qa_r103_epoch,clock,wave,stamp);
 if(stamp>=0)fprintf(GH_R103_WAVE_TRACE_OUTPUT,"%s",dead?"true":"false");else fputs("null",GH_R103_WAVE_TRACE_OUTPUT);
 fprintf(GH_R103_WAVE_TRACE_OUTPUT,",\"observed_wave_calls_mask\":%u,\"known_stamps_mask\":%u,\"dead_stamps_mask\":%u,\"six_registered\":",
  s->qa_r103_waves,s->qa_r103_known,s->qa_r103_dead);
 if((s->qa_r103_known&0xfcu)==0xfcu)fprintf(GH_R103_WAVE_TRACE_OUTPUT,"%u",count);else fputs("null",GH_R103_WAVE_TRACE_OUTPUT);
 fputs(",\"both_bosses_dead\":",GH_R103_WAVE_TRACE_OUTPUT);
 if((s->qa_r103_known&3u)==3u)fputs((s->qa_r103_dead&3u)==3u?"true":"false",GH_R103_WAVE_TRACE_OUTPUT);else fputs("null",GH_R103_WAVE_TRACE_OUTPUT);
 fputs("}\n",GH_R103_WAVE_TRACE_OUTPUT);
done:
 if(have_env)(void)fesetenv(&env);errno=saved_errno;
}
#define QA_R103_WAVE(...) qa_r103_wave_result(__VA_ARGS__)
#else
#define QA_R103_WAVE(...) ((void)0)
#endif
