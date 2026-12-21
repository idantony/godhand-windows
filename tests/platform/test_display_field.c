#include "display_field.h"
#include "../../src/platform/display_field_reacquire.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);return 1;}}while(0)
/* Deterministic observation-policy tests. These model native-provider
 * returns and QPC deadlines; they are not actual device or QA tape evidence. */
static int check_reacquire(void)
{
  gh_display_field_sample out, untouched;
  memset(&untouched, 0xa5, sizeof(untouched));
  memcpy(&out, &untouched, sizeof(out));
  gh_field_reacquire s = {.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
  gh_field_observation a = {100, 500, 60, 1}, b = {101, 510, 60, 1};
  C(gh_field_reacquire_observe(&s, &a, 100, &out) == GH_FIELD_POLL_AGAIN &&
    !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_field_reacquire_observe(&s, &b, 101, &out) && out.refresh_before == 100 &&
    out.refresh_after == 101 && out.qpc_before_vblank == 500 && out.qpc_vblank == 510 &&
    out.source == GH_FIELD_DWM_DESKTOP);
  /* A counter reset observation is discarded, not reused as the first
  * successful endpoint. Both later endpoints must be independently seen. */
  s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
  memcpy(&out, &untouched, sizeof(out));
  C(gh_field_reacquire_observe(&s, &a, 100, &out) == GH_FIELD_POLL_AGAIN);
  gh_field_observation reset = {1, 50, 60, 1}, fresh = {2, 60, 60, 1}, next = {3, 70, 60, 1};
  C(gh_field_reacquire_observe(&s, &reset, 200, &out) == GH_FIELD_POLL_AGAIN && !s.anchored);
  C(gh_field_reacquire_observe(&s, &fresh, 300, &out) == GH_FIELD_POLL_AGAIN &&
    !memcmp(&out, &untouched, sizeof(out)));
  C(!gh_field_reacquire_observe(&s, &next, 400, &out) && out.refresh_before == 2 &&
    out.refresh_after == 3 && out.qpc_before_vblank == 60);
  /* Rate switch and each independent backwards counter discard the pair. */
  for (unsigned kind = 0; kind < 3; kind++) {
    s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
    memcpy(&out, &untouched, sizeof(out));
    C(gh_field_reacquire_observe(&s, &a, 100, &out) == GH_FIELD_POLL_AGAIN);
    gh_field_observation broken = b;
    if (!kind)
      broken.numerator = 144;
    if (kind == 1)
      broken.refresh = 99;
    if (kind == 2)
      broken.qpc = 499;
    C(gh_field_reacquire_observe(&s, &broken, 200, &out) == GH_FIELD_POLL_AGAIN && !s.anchored);
    fresh = (gh_field_observation){200, 600, 144, 1};
    next = (gh_field_observation){201, 610, 144, 1};
    C(gh_field_reacquire_observe(&s, &fresh, 300, &out) == GH_FIELD_POLL_AGAIN);
    C(!gh_field_reacquire_observe(&s, &next, 400, &out) && out.rate_numerator == 144 &&
      out.refresh_before == 200 && out.qpc_before_vblank == 600);
  }
  /* HRESULT failure, zero rate and absent VBlank also require two fresh
  * subsequent observations and never output a partial sample. */
  for (unsigned kind = 0; kind < 4; kind++) {
    s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
    memcpy(&out, &untouched, sizeof(out));
    C(gh_field_reacquire_observe(&s, &a, 100, &out) == GH_FIELD_POLL_AGAIN);
    gh_field_observation invalid = b;
    if (kind == 1)
      invalid.numerator = 0;
    if (kind == 2)
      invalid.denominator = 0;
    if (kind == 3)
      invalid.qpc = 0;
    C(gh_field_reacquire_observe(&s, kind ? &invalid : NULL, 200, &out) == GH_FIELD_POLL_AGAIN &&
      !s.anchored);
    C(gh_field_reacquire_observe(&s, &a, 300, &out) == GH_FIELD_POLL_AGAIN &&
      !memcmp(&out, &untouched, sizeof(out)));
    C(!gh_field_reacquire_observe(&s, &b, 400, &out) && out.refresh_before == 100 &&
      out.refresh_after == 101);
  }
  /* Flat stream, perpetual provider failure and repeated discontinuities
  * terminate at the original deadline, with the output wholly untouched. */
  for (unsigned kind = 0; kind < 3; kind++) {
    s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
    memcpy(&out, &untouched, sizeof(out));
    for (unsigned i = 0; i < 10; i++) {
      gh_field_observation sample = a;
      if (kind == 2 && i & 1u)
        sample.refresh--;
      C(gh_field_reacquire_observe(&s, kind == 1 ? NULL : &sample, 100 + i * 100, &out) ==
        GH_FIELD_POLL_AGAIN);
    }
    const int expected = kind == 0   ? GH_FIELD_TIMEOUT
                         : kind == 1 ? GH_FIELD_UNAVAILABLE
                                     : GH_FIELD_DISCONTINUITY;
    C(gh_field_reacquire_observe(&s, &b, 1100, &out) == expected && !memcmp(&out, &untouched, sizeof(out)));
  }
  s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
  memcpy(&out, &untouched, sizeof(out));
  C(gh_field_reacquire_observe(&s, &a, 1099, &out) == GH_FIELD_POLL_AGAIN);
  C(gh_field_reacquire_observe(&s, &b, 1100, &out) == GH_FIELD_TIMEOUT &&
    !memcmp(&out, &untouched, sizeof(out)));
  C(gh_field_reacquire_observe(&s, &b, 99, &out) == GH_FIELD_UNAVAILABLE &&
    !memcmp(&out, &untouched, sizeof(out)));
  /* One progressing counter alone cannot certify a boundary. */
  s = (gh_field_reacquire){.start = 100, .budget = 1000, .fault = GH_FIELD_TIMEOUT};
  C(gh_field_reacquire_observe(&s, &a, 100, &out) == GH_FIELD_POLL_AGAIN);
  b.qpc = a.qpc;
  C(gh_field_reacquire_observe(&s, &b, 101, &out) == GH_FIELD_POLL_AGAIN &&
    !memcmp(&out, &untouched, sizeof(out)));
  b.qpc++;
  C(!gh_field_reacquire_observe(&s, &b, 102, &out) && out.refresh_before == 100 &&
    out.refresh_after == 101);
  /* Even an accidentally zero-initialized fault cannot fake success at timeout. */
  s = (gh_field_reacquire){.start = 100, .budget = 1};
  memcpy(&out, &untouched, sizeof(out));
  C(gh_field_reacquire_observe(&s, &a, 101, &out) == GH_FIELD_TIMEOUT &&
    !memcmp(&out, &untouched, sizeof(out)));
  puts(
      "Display field deterministic reacquire: fresh native pairs, reset/rate/provider gaps, one total deadline and untouched failures passed");
  return 0;
}
int main(int argc,char **argv){
 C(!check_reacquire());
 gh_boot_work work,before;memset(&work,0xa5,sizeof(work));before=work;
 gh_display_field_sample s={100,102,998,999,60,1,GH_FIELD_RECORDED_DWM};uint32_t value;
 C(!gh_display_field_latch_0030acf0(&work,1,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==0);
 memcpy((uint8_t*)&before+0x214,&value,4);C(!memcmp(&before,&work,sizeof(work)));
 s.refresh_after=103;C(!gh_display_field_latch_0030acf0(&work,1,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==1);
 s.refresh_after=104;C(!gh_display_field_latch_0030acf0(&work,0,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==1);
 before=work;s.refresh_after=100;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 s.refresh_after=105;s.source=0;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 s.source=GH_FIELD_RECORDED_DWM;s.rate_denominator=0;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE);
 s.rate_denominator=1;s.qpc_vblank=s.qpc_before_vblank;
 C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 gh_display_field_sample untouched=s;
 C(gh_display_field_wait(1,&s)==GH_FIELD_ARGUMENT&&!memcmp(&untouched,&s,sizeof(s)));
 C(gh_display_field_wait(0,NULL)==GH_FIELD_ARGUMENT);
 if(argc==2&&!strcmp(argv[1],"--device")){
  uint64_t previous=0;
  for(unsigned round=0;round<2;round++){
  s=(gh_display_field_sample){0};gh_display_field_status status=gh_display_field_wait(0,&s);
  printf("NATIVE_DISPLAY_FIELD {\"status\":%u,\"source\":\"dwm-desktop-native-mapping\",\"before\":%llu,\"after\":%llu,\"parity\":%u,\"qpc_before_vblank\":%llu,\"qpc_vblank\":%llu,\"rate_numerator\":%u,\"rate_denominator\":%u}\n",status,(unsigned long long)s.refresh_before,(unsigned long long)s.refresh_after,(unsigned)(s.refresh_after&1),(unsigned long long)s.qpc_before_vblank,(unsigned long long)s.qpc_vblank,s.rate_numerator,s.rate_denominator);
  if(status==GH_FIELD_UNAVAILABLE){puts("DWM unavailable; no device sampling claimed");return 0;}
  C(!status&&s.source==GH_FIELD_DWM_DESKTOP&&s.refresh_after>s.refresh_before&&s.refresh_before>=previous&&s.qpc_vblank>s.qpc_before_vblank);
  previous=s.refresh_after;
  before=work;C(!gh_display_field_latch_0030acf0(&work,1,&s));
  memcpy(&value,(uint8_t*)&work+0x214,4);C(value==(uint32_t)(s.refresh_after&1));
  memcpy((uint8_t*)&before+0x214,&value,4);C(!memcmp(&before,&work,sizeof(work)));
  }
 }
 puts("Display field mapping/isolatedWork214/explicitrecorded-source guards passed");return 0;
}
