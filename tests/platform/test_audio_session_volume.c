#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "test_session_volume.h"
#include "audio_events.h"
#include <stdio.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%u %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv)
{
 unsigned percent=999;
 const wchar_t *good[]={L"0",L"10",L"100",L"010"};const unsigned wanted[]={0,10,100,10};
 for(unsigned i=0;i<4;i++)C(gh_test_session_volume_parse(good[i],&percent)&&percent==wanted[i]);
 const wchar_t *bad[]={L"",L"101",L"-1",L"+10",L"1.0",L"10 ",L" 10",L"1e1",L"0000",L"\uff11\uff10"};
 for(unsigned i=0;i<sizeof(bad)/sizeof(*bad);i++){percent=999;C(!gh_test_session_volume_parse(bad[i],&percent)&&percent==999);}
 C(!gh_test_session_volume_parse(NULL,&percent)&&!gh_test_session_volume_parse(L"10",NULL));
 if(argc==1){
  /* Absence is tested without creating an output engine: no unprotected sound. */
  wchar_t previous[32];DWORD n=GetEnvironmentVariableW(L"GODHAND_TEST_VOLUME_PERCENT",previous,32);
  C(n<32&&SetEnvironmentVariableW(L"GODHAND_TEST_VOLUME_PERCENT",NULL));
  gh_test_session_volume_observation o;
  C(gh_test_session_volume_before_play("xaudio2",&o)==GH_TEST_SESSION_VOLUME_OK&&!o.configured&&!o.matched_sessions);
  C(SetEnvironmentVariableW(L"GODHAND_TEST_VOLUME_PERCENT",n?previous:NULL));
  puts("PASS explicit session-volume parser and absent-env no-op; no device opened");return 0;
 }
 if(argc==2&&!strcmp(argv[1],"--invalid-device")){
  gh_test_session_volume_observation rejected;
  C(gh_test_session_volume_before_waveout("movie",0,&rejected)!=GH_TEST_SESSION_VOLUME_OK&&!rejected.not_device);
  puts("PASS ordinary invalid WinMM handle fails closed, never not-device");return 0;
 }
 C(argc==2&&!strcmp(argv[1],"--device-muted"));
 wchar_t current[8];C(GetEnvironmentVariableW(L"GODHAND_TEST_VOLUME_PERCENT",current,8)==2&&!wcscmp(current,L"10"));
 gh_audio_output *output;int32_t native=0;
 C(gh_audio_output_create(&output,&native)==GH_VOICE_OK);
 float master=0;C(!gh_audio_output_get_gain(output,&master)&&master==1.0f); /* no voice-layer0.1 */
 C(!gh_audio_output_set_gain(output,0)&&!gh_audio_output_get_gain(output,&master)&&master==0);
 gh_test_session_volume_observation observed;
 C(!gh_test_session_volume_before_play("xaudio2",&observed)&&observed.configured&&observed.requested_percent==10&&
   observed.matched_sessions&&observed.readback_count==observed.matched_sessions&&
   observed.session_gain>=0.099999f&&observed.session_gain<=0.100001f);
 C(!gh_audio_output_get_gain(output,&master)&&master==0); /* guard preserves mute */
 int16_t samples[4800];for(unsigned i=0;i<4800;i++)samples[i]=(i/24)&1?1024:-1024;
 const gh_adpcm_pcm pcm={.samples=samples,.frames=4800};uint32_t voice;
 C(!gh_audio_output_play(output,&pcm,48000,0.01f,0.01f,&voice));
 int active=1;uint64_t played=0,maximum=0;const ULONGLONG end=GetTickCount64()+2000;
 while(active&&GetTickCount64()<end){C(!gh_audio_output_active(output,voice,&active,&played));if(played>maximum)maximum=played;Sleep(5);}
 C(!active&&maximum>3800&&maximum<=4800);gh_audio_output_reap(output);gh_audio_output_destroy(output);
 printf("PASS real session GetVolume10%%, mastering initially1/muted0 preserved; nonzero PCM submitted and%llu frames observed, silent output only\n",(unsigned long long)maximum);
 return 0;
}
