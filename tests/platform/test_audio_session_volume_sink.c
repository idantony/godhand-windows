#include "test_session_volume.h"
#include <stdio.h>
static unsigned char owned_sink;
/* Explicit injected CPU transport identity, never inferred from an API error. */
int gh_test_session_volume_is_cpu_winmm_sink(uintptr_t handle)
{return handle==(uintptr_t)&owned_sink;}
int main(void)
{
 gh_test_session_volume_observation o;
 if(gh_test_session_volume_before_waveout("movie",(uintptr_t)&owned_sink,&o)||
    !o.configured||!o.not_device||o.matched_sessions||o.readback_count)return 1;
 if(gh_test_session_volume_before_waveout("adx",0,&o)==GH_TEST_SESSION_VOLUME_OK||o.not_device)return 2;
 puts("PASS explicit CPU sink identified without claiming hardware; unrelated invalid handle rejected");return 0;
}
