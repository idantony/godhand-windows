/* Host display-boundary adapter for original395398 ->30ACF0.
 * DWM desktop refresh parity is an explicit native mapping, not PS2 phase. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#include <string.h>
#include "display_field.h"
#include "display_field_reacquire.h"
typedef HRESULT (WINAPI *timing_fn)(HWND,DWM_TIMING_INFO *);
/* DWM's process-local counter epoch resets when the DLL is unloaded. Keep the
 * real provider alive for process lifetime, as for other Windows system APIs. */
static INIT_ONCE provider_once=INIT_ONCE_STATIC_INIT;
static timing_fn provider_get;
static BOOL CALLBACK initialize_provider(PINIT_ONCE once,PVOID arg,PVOID *context){
 (void)once;(void)arg;(void)context;
 HMODULE dll=LoadLibraryExW(L"dwmapi.dll",NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!dll)return FALSE;
 FARPROC proc=GetProcAddress(dll,"DwmGetCompositionTimingInfo");
 _Static_assert(sizeof(proc)==sizeof(provider_get),"Windows function-pointer ABI");
 if(!proc){FreeLibrary(dll);return FALSE;}
 memcpy(&provider_get,&proc,sizeof(provider_get));return TRUE;
}
gh_display_field_status gh_display_field_wait(uintptr_t window,gh_display_field_sample *out){
 if(!out)return GH_FIELD_ARGUMENT;
 HWND hwnd=(HWND)window;
 if(hwnd&&(!IsWindow(hwnd)||GetWindowThreadProcessId(hwnd,NULL)!=GetCurrentThreadId()))return GH_FIELD_ARGUMENT;
 if(!InitOnceExecuteOnce(&provider_once,initialize_provider,NULL,NULL))return GH_FIELD_UNAVAILABLE;
 timing_fn get=provider_get;
 LARGE_INTEGER start,clock,frequency;gh_display_field_status status=GH_FIELD_UNAVAILABLE;
 if(!get||!QueryPerformanceFrequency(&frequency)||frequency.QuadPart<=0||
    !QueryPerformanceCounter(&start)||start.QuadPart<0)goto done;
 gh_field_reacquire capture={.start=(uint64_t)start.QuadPart,.budget=(uint64_t)frequency.QuadPart,.fault=GH_FIELD_TIMEOUT};
 for(;;){
   DWM_TIMING_INFO now = {0};
   now.cbSize = sizeof(now);
   const HRESULT result = get(NULL, &now);
   if (!QueryPerformanceCounter(&clock) || clock.QuadPart < 0)
     goto done;
   const gh_field_observation observed = {now.cRefresh, now.qpcVBlank, now.rateRefresh.uiNumerator,
                                          now.rateRefresh.uiDenominator};
   gh_display_field_sample accepted;
   const int poll = gh_field_reacquire_observe(&capture, result == S_OK ? &observed : NULL,
                                               (uint64_t)clock.QuadPart, &accepted);
   if (poll != GH_FIELD_POLL_AGAIN) {
     status = (gh_display_field_status)poll;
     if (status == GH_FIELD_OK) {
       if (hwnd && (!IsWindow(hwnd) || GetWindowThreadProcessId(hwnd, NULL) != GetCurrentThreadId())) {
         status = GH_FIELD_UNAVAILABLE;
         goto done;
       }
       *out = accepted;
     }
     goto done;
   }
  Sleep(1);
 }
 done:return status;
}
gh_display_field_status gh_display_field_latch_0030acf0(gh_boot_work *work,int16_t inter,const gh_display_field_sample *s){
 if(!work||!s)return GH_FIELD_ARGUMENT;
 if((s->source!=GH_FIELD_DWM_DESKTOP&&s->source!=GH_FIELD_RECORDED_DWM)||
 !s->rate_numerator||!s->rate_denominator||s->refresh_after<=s->refresh_before||s->qpc_vblank<=s->qpc_before_vblank)return GH_FIELD_UNAVAILABLE;
 const uint32_t value=inter==1?(uint32_t)(s->refresh_after&1u):1u;
 memcpy((uint8_t*)work+0x214,&value,sizeof(value));return GH_FIELD_OK;
}
