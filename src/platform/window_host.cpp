#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <cstring>
#include <memory>
#include <new>
#include <cstdio>
#include <string>
#include <vector>
#include <filesystem>
#include "window_host.h"
#include "d3d11_adapter.h"
template<class T>struct WP{T*p=nullptr;~WP(){reset();}T**out(){return&p;}void reset(){if(p)p->Release();p=nullptr;}};
struct gh_window_host{std::wstring capture_dir;uint64_t capture_present=0,capture_token=0;bool capture_bad_request=false;HWND hwnd=nullptr;DWORD owner=0;bool closed=false,suspended=false;gh_window_suspend_output suspend_output=nullptr;void*suspend_context=nullptr;unsigned width=0,height=0,sw=0,sh=0;gh_native_input input={};int controller=-1;HMODULE xinput=nullptr;DWORD(WINAPI*get_state)(DWORD,XINPUT_STATE*)=nullptr;WP<ID3D11Device>device;WP<ID3D11DeviceContext>context;WP<IDXGISwapChain>swap;WP<ID3D11ComputeShader>shader;WP<ID3D11Buffer>constants;WP<ID3D11Texture2D>source,target,staging;WP<ID3D11ShaderResourceView>srv;WP<ID3D11UnorderedAccessView>uav;};

#include "window_capture.inc"
static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM w,LPARAM l){auto*p=(gh_window_host*)GetWindowLongPtrW(hwnd,GWLP_USERDATA);if(msg==WM_NCCREATE){p=(gh_window_host*)((CREATESTRUCTW*)l)->lpCreateParams;p->hwnd=hwnd;SetWindowLongPtrW(hwnd,GWLP_USERDATA,(LONG_PTR)p);}if(p){switch(msg){case WM_CLOSE:p->closed=true;return 0;case WM_SETFOCUS:gh_native_input_focus(&p->input,1);return 0;case WM_KILLFOCUS:gh_native_input_focus(&p->input,0);return 0;case WM_KEYDOWN:case WM_SYSKEYDOWN:gh_native_input_key(&p->input,(unsigned)w,1);return msg==WM_SYSKEYDOWN?DefWindowProcW(hwnd,msg,w,l):0;case WM_KEYUP:case WM_SYSKEYUP:gh_native_input_key(&p->input,(unsigned)w,0);return msg==WM_SYSKEYUP?DefWindowProcW(hwnd,msg,w,l):0;}}return DefWindowProcW(hwnd,msg,w,l);}
static const char*shader=R"(Texture2D<uint4> source:register(t0);RWTexture2D<float4> target:register(u0);cbuffer C:register(b0){uint4 size;uint4 viewport;};[numthreads(8,8,1)]void main(uint3 id:SV_DispatchThreadID){uint2 p=id.xy;if(any(p>=size.xy))return;if(any(p<viewport.xy)||any(p>=viewport.xy+viewport.zw)){target[p]=float4(0,0,0,1);return;}uint2 s=(p-viewport.xy)*size.zw/viewport.zw;target[p]=float4(source.Load(int3(s,0)).rgb/255.0,1);})";
#define WG(x) do{if(FAILED(x))return GH_WINDOW_GPU;}while(0)
static bool owner(const gh_window_host*p){return p&&p->owner==GetCurrentThreadId();}
extern "C" uintptr_t gh_window_native_handle(const gh_window_host*p){return p?(uintptr_t)p->hwnd:0;}
extern "C" void gh_window_destroy(gh_window_host*p){if(!p)return;if(p->hwnd)DestroyWindow(p->hwnd);if(p->xinput)FreeLibrary(p->xinput);delete p;}
extern "C" gh_window_error gh_window_create(const gh_window_config*c,gh_window_host**out){
 if(!c||!out||!c->width||!c->height||c->width>4096||c->height>4096||c->show<0||c->show>1||c->xinput_index<-1||c->xinput_index>3)return GH_WINDOW_ARGUMENT;*out=nullptr;
 std::unique_ptr<gh_window_host,decltype(&gh_window_destroy)>p(new(std::nothrow)gh_window_host,gh_window_destroy);if(!p||!gh_native_input_init(&p->input,&c->input,c->map))return GH_WINDOW_ARGUMENT;p->owner=GetCurrentThreadId();p->controller=c->xinput_index;if(!configure_capture(p.get()))return GH_WINDOW_ARGUMENT;
 WNDCLASSW wc={};wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"GodHandNativeWindowHost";wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return GH_WINDOW_SYSTEM;
 wchar_t title[512]=L"God Hand native developer host";if(c->title&&!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,c->title,-1,title,512))return GH_WINDOW_ARGUMENT;RECT rect={0,0,(LONG)c->width,(LONG)c->height};AdjustWindowRect(&rect,WS_OVERLAPPEDWINDOW,FALSE);p->hwnd=CreateWindowExW(0,wc.lpszClassName,title,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,nullptr,nullptr,wc.hInstance,p.get());if(!p->hwnd)return GH_WINDOW_SYSTEM;
 WP<IDXGIFactory1>factory;WP<IDXGIAdapter1>adapter;WG(CreateDXGIFactory1(__uuidof(IDXGIFactory1),(void**)factory.out()));
 WG(gh_d3d11_hardware_adapter(factory.p,adapter.out()));
 DXGI_SWAP_CHAIN_DESC desc={};desc.BufferDesc.Width=c->width;desc.BufferDesc.Height=c->height;desc.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.SampleDesc.Count=1;desc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;desc.BufferCount=2;desc.OutputWindow=p->hwnd;desc.Windowed=TRUE;desc.SwapEffect=DXGI_SWAP_EFFECT_DISCARD;WG(D3D11CreateDeviceAndSwapChain(adapter.p,D3D_DRIVER_TYPE_UNKNOWN,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&desc,p->swap.out(),p->device.out(),nullptr,p->context.out()));factory.p->MakeWindowAssociation(p->hwnd,DXGI_MWA_NO_ALT_ENTER);
 WP<ID3DBlob>code,errors;WG(D3DCompile(shader,strlen(shader),nullptr,nullptr,nullptr,"main","cs_5_0",D3DCOMPILE_ENABLE_STRICTNESS,0,code.out(),errors.out()));WG(p->device.p->CreateComputeShader(code.p->GetBufferPointer(),code.p->GetBufferSize(),nullptr,p->shader.out()));D3D11_BUFFER_DESC bd={};bd.ByteWidth=32;bd.Usage=D3D11_USAGE_DEFAULT;bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;WG(p->device.p->CreateBuffer(&bd,nullptr,p->constants.out()));
 p->xinput=LoadLibraryExW(L"xinput1_4.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);if(p->xinput)p->get_state=(DWORD(WINAPI*)(DWORD,XINPUT_STATE*))GetProcAddress(p->xinput,"XInputGetState");if(c->show)ShowWindow(p->hwnd,SW_SHOW);*out=p.release();return GH_WINDOW_OK;
}
static void pump_window_messages(gh_window_host*p){
 MSG message;
 while(PeekMessageW(&message,p->hwnd,0,0,PM_REMOVE)){TranslateMessage(&message);DispatchMessageW(&message);}
}

extern "C" gh_window_error gh_window_set_output_suspension(gh_window_host *p,gh_window_suspend_output callback,void *context){
 if(!owner(p)||p->suspended)return GH_WINDOW_ARGUMENT;
 p->suspend_output=callback;p->suspend_context=context;return GH_WINDOW_OK;
}
static gh_window_error suspend_output(gh_window_host *p,bool paused){
 if(p->suspended==paused)return GH_WINDOW_OK;
 if(p->suspend_output&&!p->suspend_output(p->suspend_context,paused?1:0))return GH_WINDOW_SYSTEM;
 p->suspended=paused;return GH_WINDOW_OK;
}
static gh_window_error wait_for_drawable(gh_window_host*p){
 while(!p->closed){
  RECT client;
  if(!GetClientRect(p->hwnd,&client))return GH_WINDOW_SYSTEM;
  if(client.right>client.left&&client.bottom>client.top&&!IsIconic(p->hwnd))return suspend_output(p,false);
  const gh_window_error suspended=suspend_output(p,true);
  if(suspended!=GH_WINDOW_OK)return suspended;
  // Restore and Close are delivered on this thread. Bound the wait so a
  // synchronous size change is observed even when it leaves no queued message.
  if(MsgWaitForMultipleObjectsEx(0,nullptr,250,QS_ALLINPUT,0)==WAIT_FAILED)return GH_WINDOW_SYSTEM;
  pump_window_messages(p);
 }
 return GH_WINDOW_CLOSED;
}

static gh_window_error poll_gamepad(gh_window_host*p,gh_native_gamepad_sample&sample,bool wait_for_surface){
 if(!owner(p))return GH_WINDOW_ARGUMENT;
 pump_window_messages(p);
 if(p->closed)return GH_WINDOW_CLOSED;
 if(wait_for_surface){
  const gh_window_error status=wait_for_drawable(p);
  if(status!=GH_WINDOW_OK)return status;
 }
 XINPUT_STATE state={};
 if(p->controller>=0&&p->get_state&&p->get_state((DWORD)p->controller,&state)==ERROR_SUCCESS){
  const auto&pad=state.Gamepad;
  sample={pad.wButtons,pad.sThumbLX,pad.sThumbLY,pad.sThumbRX,pad.sThumbRY,pad.bLeftTrigger,pad.bRightTrigger,1};
 }
 return GH_WINDOW_OK;
}
extern "C" gh_window_error gh_window_poll(gh_window_host*p,gh_native_input_snapshot*out){
 if(!out)return GH_WINDOW_ARGUMENT;
 gh_native_gamepad_sample sample={};auto error=poll_gamepad(p,sample,false);if(error)return error;
 return gh_native_input_tick(&p->input,sample.buttons,out)?GH_WINDOW_OK:GH_WINDOW_ARGUMENT;
}
extern "C" gh_window_error gh_window_poll_device_observe(gh_window_host*p,const gh_boot_work*w,gh_native_input_snapshot*out,gh_native_gamepad_sample*physical){
 if(!w||!out)return GH_WINDOW_ARGUMENT;
 gh_native_gamepad_sample sample={};auto error=poll_gamepad(p,sample,true);if(error)return error;
 if(!gh_native_input_tick_device(&p->input,w,&sample,out))return GH_WINDOW_ARGUMENT;
 if(physical)*physical=sample;return GH_WINDOW_OK;
}
extern "C" gh_window_error gh_window_poll_device(gh_window_host*p,const gh_boot_work*w,gh_native_input_snapshot*out){
 return gh_window_poll_device_observe(p,w,out,nullptr);
}
extern "C" gh_window_error gh_window_present_when_ready(gh_window_host*p,const unsigned char*rgba,size_t bytes,unsigned sw,unsigned sh,unsigned an,unsigned ad){
 for(;;){
  const gh_window_error result=gh_window_present(p,rgba,bytes,sw,sh,an,ad);
  if(result!=GH_WINDOW_MINIMIZED)return result;
  const gh_window_error status=wait_for_drawable(p);
  if(status!=GH_WINDOW_OK)return status;
 }
}
extern "C" gh_window_error gh_window_present(gh_window_host*p,const unsigned char*rgba,size_t bytes,unsigned sw,unsigned sh,unsigned an,unsigned ad){
 if(!owner(p)||!rgba||!sw||!sh||sw>4096||sh>4096||bytes<(size_t)sw*sh*4||!an||!ad||an>10000||ad>10000)return GH_WINDOW_ARGUMENT;if(p->closed)return GH_WINDOW_CLOSED;RECT r;if(!GetClientRect(p->hwnd,&r))return GH_WINDOW_SYSTEM;unsigned w=(unsigned)r.right,h=(unsigned)r.bottom;if(!w||!h)return GH_WINDOW_MINIMIZED;if(w>4096||h>4096)return GH_WINDOW_ARGUMENT;
 if(w!=p->width||h!=p->height){p->uav.reset();p->target.reset();p->staging.reset();WG(p->swap.p->ResizeBuffers(0,w,h,DXGI_FORMAT_UNKNOWN,0));D3D11_TEXTURE2D_DESC td={};td.Width=w;td.Height=h;td.MipLevels=td.ArraySize=1;td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.SampleDesc.Count=1;td.Usage=D3D11_USAGE_DEFAULT;td.BindFlags=D3D11_BIND_UNORDERED_ACCESS;WG(p->device.p->CreateTexture2D(&td,nullptr,p->target.out()));WG(p->device.p->CreateUnorderedAccessView(p->target.p,nullptr,p->uav.out()));td.Usage=D3D11_USAGE_STAGING;td.BindFlags=0;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;WG(p->device.p->CreateTexture2D(&td,nullptr,p->staging.out()));p->width=w;p->height=h;}
 if(sw!=p->sw||sh!=p->sh){p->srv.reset();p->source.reset();D3D11_TEXTURE2D_DESC td={};td.Width=sw;td.Height=sh;td.MipLevels=td.ArraySize=1;td.Format=DXGI_FORMAT_R8G8B8A8_UINT;td.SampleDesc.Count=1;td.Usage=D3D11_USAGE_DEFAULT;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;WG(p->device.p->CreateTexture2D(&td,nullptr,p->source.out()));WG(p->device.p->CreateShaderResourceView(p->source.p,nullptr,p->srv.out()));p->sw=sw;p->sh=sh;}
 unsigned vw=w,vh=(unsigned)((uint64_t)w*ad/an);if(vh>h){vh=h;vw=(unsigned)((uint64_t)h*an/ad);}if(!vw||!vh)return GH_WINDOW_ARGUMENT;unsigned data[]={w,h,sw,sh,(w-vw)/2,(h-vh)/2,vw,vh};auto*c=p->context.p;c->UpdateSubresource(p->source.p,0,nullptr,rgba,sw*4,0);c->UpdateSubresource(p->constants.p,0,nullptr,data,0,0);c->CSSetShader(p->shader.p,nullptr,0);c->CSSetShaderResources(0,1,&p->srv.p);c->CSSetUnorderedAccessViews(0,1,&p->uav.p,nullptr);c->CSSetConstantBuffers(0,1,&p->constants.p);c->Dispatch((w+7)/8,(h+7)/8,1);ID3D11ShaderResourceView*empty=nullptr;ID3D11UnorderedAccessView*none=nullptr;c->CSSetShaderResources(0,1,&empty);c->CSSetUnorderedAccessViews(0,1,&none,nullptr);WP<ID3D11Texture2D>buffer;WG(p->swap.p->GetBuffer(0,__uuidof(ID3D11Texture2D),(void**)buffer.out()));c->CopyResource(buffer.p,p->target.p);capture_backbuffer(p,buffer.p);WG(p->swap.p->Present(0,0));return GH_WINDOW_OK;
}
extern "C" gh_window_error gh_window_readback(gh_window_host*p,unsigned char*out,size_t bytes,unsigned*w,unsigned*h){if(!owner(p)||!out||!w||!h||!p->target.p||bytes<(size_t)p->width*p->height*4)return GH_WINDOW_ARGUMENT;auto*c=p->context.p;c->CopyResource(p->staging.p,p->target.p);D3D11_MAPPED_SUBRESOURCE map={};WG(c->Map(p->staging.p,0,D3D11_MAP_READ,0,&map));for(unsigned y=0;y<p->height;y++)memcpy(out+(size_t)y*p->width*4,(unsigned char*)map.pData+(size_t)y*map.RowPitch,(size_t)p->width*4);c->Unmap(p->staging.p,0);*w=p->width;*h=p->height;return GH_WINDOW_OK;}
extern "C" int gh_frame_clock_init(gh_frame_clock*c,uint32_t n,uint32_t d){LARGE_INTEGER f,t;if(!c||!n||!d||n>100000||d>10000||!QueryPerformanceFrequency(&f)||!QueryPerformanceCounter(&t)||f.QuadPart>INT64_MAX/d)return 0;c->frequency=f.QuadPart;c->epoch=t.QuadPart;c->ordinal=0;c->numerator=n;c->denominator=d;return 1;}
extern "C" gh_window_error gh_window_wait_frame(gh_window_host*p,gh_frame_clock*c){if(!owner(p)||!c||c->frequency<=0||!c->numerator||!c->denominator)return GH_WINDOW_ARGUMENT;uint64_t period=(uint64_t)c->frequency*c->denominator;LARGE_INTEGER t;uint64_t next=c->ordinal+1,q=period/c->numerator,r=period%c->numerator;if(!next||c->epoch<0||(q&&next>(uint64_t)INT64_MAX/q)||(r&&next>UINT64_MAX/r))return GH_WINDOW_ARGUMENT;uint64_t whole=next*q,fraction=next*r/c->numerator;if(whole>(uint64_t)INT64_MAX-fraction||whole+fraction>(uint64_t)(INT64_MAX-c->epoch))return GH_WINDOW_ARGUMENT;uint64_t relative=whole+fraction;c->ordinal=next;for(;;){MSG m;while(PeekMessageW(&m,p->hwnd,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}if(p->closed)return GH_WINDOW_CLOSED;QueryPerformanceCounter(&t);int64_t left=c->epoch+(int64_t)relative-t.QuadPart;if(left<=0){if((uint64_t)(-left)>4*(period/c->numerator)){c->epoch=t.QuadPart;c->ordinal=0;}return GH_WINDOW_OK;}DWORD ms=(DWORD)((uint64_t)left*1000/(uint64_t)c->frequency);Sleep(ms>1?ms-1:1);}}
