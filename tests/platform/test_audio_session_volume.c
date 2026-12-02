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
 gh_adpcm_pcm pcm={.samples=samples,.frames=4800,.loop_frames=4800};uint32_t voice;
 /* A completed XAudio2 stream can reset SamplesPlayed before the next poll.
  * Observe the frame count on a live loop, then the natural end on a one-shot. */
 C(!gh_audio_output_play(output,&pcm,48000,0.01f,0.01f,&voice));
 int active=1;uint64_t played=0;
 ULONGLONG end=GetTickCount64()+3000;
 do {
  C(!gh_audio_output_active(output,voice,&active,&played)&&active);
  if(played>=pcm.frames)break;
  Sleep(5);
 }while(GetTickCount64()<end);
 C(played>=pcm.frames);
 const uint64_t live_frames=played;
 C(!gh_audio_output_stop(output,voice));
 pcm.loop_frames=0;
 C(!gh_audio_output_play(output,&pcm,48000,0.01f,0.01f,&voice));
 end=GetTickCount64()+3000;
 do {
  C(!gh_audio_output_active(output,voice,&active,&played));
  if(!active)break;
  Sleep(5);
 }while(GetTickCount64()<end);
 C(!active);gh_audio_output_reap(output);gh_audio_output_destroy(output);
 printf("PASS real session GetVolume10%%, mastering initially1/muted0 preserved; %llu loop frames observed and 4800-frame one-shot drained\n",(unsigned long long)live_frames);
 return 0;
}
