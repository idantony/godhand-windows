#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <initguid.h>
#include <mmsystem.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <stdio.h>
#include "test_session_volume.h"
int gh_test_session_volume_parse(const wchar_t *text,unsigned *out)
{
 unsigned value=0,count=0;if(!text||!out||!*text)return 0;
 for(;*text;text++){
  if(*text<L'0'||*text>L'9'||++count>3)return 0;
  value=value*10+(unsigned)(*text-L'0');if(value>100)return 0;
 }
 *out=value;return 1;
}
typedef HRESULT (WINAPI *volume_com_init)(LPVOID,DWORD);
typedef void (WINAPI *volume_com_end)(void);
typedef HRESULT (WINAPI *volume_com_create)(REFCLSID,LPUNKNOWN,DWORD,REFIID,LPVOID *);
static HRESULT apply_sessions(IMMDeviceEnumerator *enumerator,gh_test_session_volume_observation *o)
{
 IMMDeviceCollection *devices=NULL;HRESULT hr=IMMDeviceEnumerator_EnumAudioEndpoints(enumerator,eRender,DEVICE_STATE_ACTIVE,&devices);
 if(FAILED(hr))return hr;UINT count=0;hr=IMMDeviceCollection_GetCount(devices,&count);
 for(UINT d=0;SUCCEEDED(hr)&&d<count;d++){
  IMMDevice *device=NULL;IAudioSessionManager2 *manager=NULL;IAudioSessionEnumerator *sessions=NULL;
  hr=IMMDeviceCollection_Item(devices,d,&device);
  if(SUCCEEDED(hr))hr=IMMDevice_Activate(device,&IID_IAudioSessionManager2,CLSCTX_INPROC_SERVER,NULL,(void **)&manager);
  if(SUCCEEDED(hr))hr=IAudioSessionManager2_GetSessionEnumerator(manager,&sessions);
  int length=0;if(SUCCEEDED(hr))hr=IAudioSessionEnumerator_GetCount(sessions,&length);
  if(SUCCEEDED(hr)&&length<0)hr=HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
  for(int i=0;SUCCEEDED(hr)&&i<length;i++){
   IAudioSessionControl *control=NULL;IAudioSessionControl2 *control2=NULL;ISimpleAudioVolume *volume=NULL;
   HRESULT query=IAudioSessionEnumerator_GetSession(sessions,i,&control);
   if(SUCCEEDED(query))query=IAudioSessionControl_QueryInterface(control,&IID_IAudioSessionControl2,(void **)&control2);
   DWORD pid=0;
   if(SUCCEEDED(query))query=IAudioSessionControl2_GetProcessId(control2,&pid);
   /* A multi-process/system session must never be mistaken for this process.
    * GetProcessId's non-S_OK success code is explicitly excluded. */
   if(query==S_OK&&pid==o->pid){
    hr=IAudioSessionControl_QueryInterface(control,&IID_ISimpleAudioVolume,(void **)&volume);
    const float requested=(float)o->requested_percent/100.0f;float actual=0;BOOL muted=FALSE;
    if(SUCCEEDED(hr))hr=ISimpleAudioVolume_SetMasterVolume(volume,requested,NULL);
    if(SUCCEEDED(hr))hr=ISimpleAudioVolume_GetMasterVolume(volume,&actual);
    if(SUCCEEDED(hr))hr=ISimpleAudioVolume_GetMute(volume,&muted);
    if(SUCCEEDED(hr)&&!(actual>=requested-0.000001f&&actual<=requested+0.000001f))hr=HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    if(SUCCEEDED(hr)){
     if(!o->matched_sessions)o->min_session_gain=o->max_session_gain=actual;
     if(actual<o->min_session_gain)o->min_session_gain=actual;
     if(actual>o->max_session_gain)o->max_session_gain=actual;
     o->session_gain=actual;o->matched_sessions++;o->readback_count++;o->muted_sessions+=muted!=FALSE;
    }
   }
   if(volume)ISimpleAudioVolume_Release(volume);
   if(control2)IAudioSessionControl2_Release(control2);
   if(control)IAudioSessionControl_Release(control);
  }
  if(sessions)IAudioSessionEnumerator_Release(sessions);
  if(manager)IAudioSessionManager2_Release(manager);
  if(device)IMMDevice_Release(device);
 }
 IMMDeviceCollection_Release(devices);return hr;
}
static gh_test_session_volume_status volume_error(const char *backend,gh_test_session_volume_observation *o,
 HRESULT hr,gh_test_session_volume_status status,const char *reason)
{
 o->native_hresult=(int32_t)hr;
 fprintf(stderr,"NATIVE_TEST_SESSION_VOLUME {\"status\":\"error\",\"requested_percent\":%u,\"pid\":%u,\"backend\":\"%s\",\"matched_sessions\":%u,\"native_hresult\":%u,\"reason\":\"%s\"}\n",
  o->requested_percent,o->pid,backend,o->matched_sessions,(uint32_t)hr,reason);
 return status;
}
__attribute__((weak)) int gh_test_session_volume_is_cpu_winmm_sink(uintptr_t handle)
{(void)handle;return 0;}
static gh_test_session_volume_status before_play(const char *backend,gh_test_session_volume_observation *o,uintptr_t waveout,int is_waveout)
{
 if(!backend||!o)return GH_TEST_SESSION_VOLUME_ARGUMENT;
 *o=(gh_test_session_volume_observation){.pid=GetCurrentProcessId()};
 wchar_t text[5]={0};SetLastError(ERROR_SUCCESS);
 DWORD length=GetEnvironmentVariableW(L"GODHAND_TEST_VOLUME_PERCENT",text,5);
 if(!length&&GetLastError()==ERROR_ENVVAR_NOT_FOUND)return GH_TEST_SESSION_VOLUME_OK;
 o->configured=1;unsigned percent=0;
 if(!length||length>=5||!gh_test_session_volume_parse(text,&percent))
  return volume_error(backend,o,HRESULT_FROM_WIN32(ERROR_INVALID_PARAMETER),GH_TEST_SESSION_VOLUME_CONFIG,"invalid-percent");
 o->requested_percent=percent;
 if(is_waveout){
  if(gh_test_session_volume_is_cpu_winmm_sink(waveout)){
   o->not_device=1;
   fprintf(stderr,"NATIVE_TEST_SESSION_VOLUME {\"status\":\"not-device\",\"requested_percent\":%u,\"pid\":%u,\"backend\":\"%s\",\"matched_sessions\":0,\"readback_count\":0,\"reason\":\"cpu-winmm-sink\"}\n",percent,o->pid,backend);
   return GH_TEST_SESSION_VOLUME_OK;
  }
  UINT device=0;
  MMRESULT result=waveout?waveOutGetID((HWAVEOUT)waveout,&device):MMSYSERR_INVALHANDLE;
  if(result!=MMSYSERR_NOERROR)return volume_error(backend,o,HRESULT_FROM_WIN32(ERROR_INVALID_HANDLE),GH_TEST_SESSION_VOLUME_PLATFORM,"invalid-native-winmm-handle");
 }

 HMODULE ole=LoadLibraryExW(L"ole32.dll",NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!ole)return volume_error(backend,o,HRESULT_FROM_WIN32(GetLastError()),GH_TEST_SESSION_VOLUME_PLATFORM,"ole32");
 volume_com_init init=(volume_com_init)(void *)GetProcAddress(ole,"CoInitializeEx");
 volume_com_end uninit=(volume_com_end)(void *)GetProcAddress(ole,"CoUninitialize");
 volume_com_create create=(volume_com_create)(void *)GetProcAddress(ole,"CoCreateInstance");
 HRESULT hr=E_NOINTERFACE;int owns=0;IMMDeviceEnumerator *enumerator=NULL;
 if(init&&uninit&&create){
  hr=init(NULL,COINIT_MULTITHREADED);owns=SUCCEEDED(hr);
  if(SUCCEEDED(hr)||hr==RPC_E_CHANGED_MODE)hr=create(&CLSID_MMDeviceEnumerator,NULL,CLSCTX_INPROC_SERVER,&IID_IMMDeviceEnumerator,(void **)&enumerator);
  if(SUCCEEDED(hr)){
   const ULONGLONG until=GetTickCount64()+500;
   do{
    o->matched_sessions=o->readback_count=o->muted_sessions=0;
    hr=apply_sessions(enumerator,o);
    if(FAILED(hr)||o->matched_sessions||GetTickCount64()>=until)break;
    Sleep(5);
   }while(1);
  }
 }
 if(enumerator)IMMDeviceEnumerator_Release(enumerator);
 if(owns)uninit();FreeLibrary(ole);
 if(FAILED(hr))return volume_error(backend,o,hr,GH_TEST_SESSION_VOLUME_PLATFORM,"session-volume");
 if(!o->matched_sessions)return volume_error(backend,o,HRESULT_FROM_WIN32(ERROR_NOT_FOUND),GH_TEST_SESSION_VOLUME_NOT_FOUND,"no-current-process-session");
 fprintf(stderr,"NATIVE_TEST_SESSION_VOLUME {\"status\":\"applied\",\"requested_percent\":%u,\"session_gain\":%.9g,\"pid\":%u,\"backend\":\"%s\",\"matched_sessions\":%u,\"readback_count\":%u,\"min_session_gain\":%.9g,\"max_session_gain\":%.9g,\"muted_sessions\":%u}\n",
  o->requested_percent,(double)o->session_gain,o->pid,backend,o->matched_sessions,o->readback_count,(double)o->min_session_gain,(double)o->max_session_gain,o->muted_sessions);
 return GH_TEST_SESSION_VOLUME_OK;
}

gh_test_session_volume_status gh_test_session_volume_before_play(const char *backend,gh_test_session_volume_observation *o)
{return before_play(backend,o,0,0);}
gh_test_session_volume_status gh_test_session_volume_before_waveout(const char *backend,uintptr_t handle,gh_test_session_volume_observation *o)
{return before_play(backend,o,handle,1);}
