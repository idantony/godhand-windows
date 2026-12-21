/* The Windows SDK publishes XAPO parameter records at pack1. MinGW's
 * generated header omits that pragma; pin the real ABI without changing our
 * own8-aligned state/Interlocked fields below. */
#pragma pack(push,1)
#include <xapo.h>
#pragma pack(pop)
_Static_assert(sizeof(XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS)==12,"XAPO lock ABI");
_Static_assert(sizeof(XAPO_PROCESS_BUFFER_PARAMETERS)==16,"XAPO process ABI");
#include "audio_spu2_reverb.h"
typedef void *(WINAPI *gh_reverb_task_alloc)(SIZE_T);
typedef struct {
 IXAPO iface;LONG references,desired,available[10],applied;uint32_t work_end,epoch;uint8_t end_known;gh_reverb_task_alloc allocate;
 gh_audio_spu2_reverb_preset presets[10];gh_spu2_reverb kernel;LONG64 frames,input_nonzero,wet_nonzero;UINT32 maximum_frames;uint8_t locked;
} gh_reverb_xapo;
static const GUID gh_reverb_xapo_iid={0xa410b984,0x9839,0x4819,{0xa0,0xbe,0x28,0x56,0xae,0x6b,0x3a,0xdb}};
static const GUID gh_reverb_unknown_iid={0,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static ULONG STDMETHODCALLTYPE gh_reverb_addref(IXAPO *self){return (ULONG)InterlockedIncrement(&((gh_reverb_xapo*)self)->references);}
static ULONG STDMETHODCALLTYPE gh_reverb_release(IXAPO *self){gh_reverb_xapo *s=(gh_reverb_xapo*)self;const LONG n=InterlockedDecrement(&s->references);if(!n){gh_spu2_reverb_release(&s->kernel);free(s);}return (ULONG)n;}
static HRESULT STDMETHODCALLTYPE gh_reverb_query(IXAPO *self,REFIID id,void **out)
{
 if(!out)return E_POINTER;*out=NULL;
 if(!id||(memcmp(id,&gh_reverb_xapo_iid,sizeof(*id))&&memcmp(id,&gh_reverb_unknown_iid,sizeof(*id))))return E_NOINTERFACE;
 *out=self;gh_reverb_addref(self);return S_OK;
}
static HRESULT STDMETHODCALLTYPE gh_reverb_properties(IXAPO *self,XAPO_REGISTRATION_PROPERTIES **out)
{
 gh_reverb_xapo *s=(gh_reverb_xapo*)self;if(!out)return E_POINTER;*out=NULL;
 XAPO_REGISTRATION_PROPERTIES *p=s->allocate(sizeof(*p));if(!p)return E_OUTOFMEMORY;
 memset(p,0,sizeof(*p));p->clsid=(GUID){0x9cff7c42,0x283c,0x454d,{0xa8,0xb5,0xca,0x1f,0x29,0x06,0x62,0x74}};
 wcscpy(p->FriendlyName,L"God Hand native SPU2 wet network");wcscpy(p->CopyrightInfo,L"Independently written native platform DSP");
 p->MajorVersion=1;p->Flags=XAPO_FLAG_CHANNELS_MUST_MATCH|XAPO_FLAG_FRAMERATE_MUST_MATCH|XAPO_FLAG_BITSPERSAMPLE_MUST_MATCH|XAPO_FLAG_BUFFERCOUNT_MUST_MATCH|XAPO_FLAG_INPLACE_SUPPORTED;
 p->MinInputBufferCount=p->MaxInputBufferCount=p->MinOutputBufferCount=p->MaxOutputBufferCount=1;*out=p;return S_OK;
}
static int gh_reverb_float_format(const WAVEFORMATEX *f)
{
 if(!f||f->nChannels!=2||f->nSamplesPerSec!=48000||f->wBitsPerSample!=32||f->nBlockAlign!=8)return 0;
 if(f->wFormatTag==WAVE_FORMAT_IEEE_FLOAT)return 1;
 if(f->wFormatTag==WAVE_FORMAT_EXTENSIBLE&&f->cbSize>=22){
  static const GUID ieee={3,0,0x10,{0x80,0,0,0xaa,0,0x38,0x9b,0x71}};
  const WAVEFORMATEXTENSIBLE *e=(const WAVEFORMATEXTENSIBLE*)f;
  return !memcmp(&e->SubFormat,&ieee,sizeof(ieee))&&e->Samples.wValidBitsPerSample==32;
 }
 return 0;
}
static HRESULT STDMETHODCALLTYPE gh_reverb_format(IXAPO *self,const WAVEFORMATEX *other,const WAVEFORMATEX *candidate,WAVEFORMATEX **suggested)
{(void)self;if(suggested)*suggested=NULL;return gh_reverb_float_format(candidate)&&(!other||gh_reverb_float_format(other))?S_OK:E_INVALIDARG;}
static HRESULT STDMETHODCALLTYPE gh_reverb_initialize(IXAPO *self,const void *data,UINT32 bytes){(void)self;(void)data;return bytes?E_INVALIDARG:S_OK;}
static void STDMETHODCALLTYPE gh_reverb_reset(IXAPO *self)
{
 gh_spu2_reverb *s=&((gh_reverb_xapo*)self)->kernel;
 if(s->preset.loaded){const gh_audio_spu2_reverb_preset p=s->preset;s->preset.loaded=0;(void)gh_spu2_reverb_configure(s,&p);}
}
static HRESULT STDMETHODCALLTYPE gh_reverb_lock(IXAPO *self,UINT32 ins,const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *in,UINT32 outs,const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS *out)
{
 gh_reverb_xapo *s=(gh_reverb_xapo*)self;
 if(s->locked||ins!=1||outs!=1||!in||!out)return E_INVALIDARG;
 /* Windows may pass the SDK's packed12-byte lock descriptors at4-byte
  * alignment. Copy individual fields; never dereference a host8-aligned
  * MinGW struct view over that ABI boundary. */
 XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS incoming={0},outgoing={0};
 memcpy(&incoming.pFormat,in,sizeof(incoming.pFormat));memcpy(&incoming.MaxFrameCount,(const uint8_t*)in+8,4);
 memcpy(&outgoing.pFormat,out,sizeof(outgoing.pFormat));memcpy(&outgoing.MaxFrameCount,(const uint8_t*)out+8,4);
 if(!gh_reverb_float_format(incoming.pFormat)||!gh_reverb_float_format(outgoing.pFormat)||!incoming.MaxFrameCount||incoming.MaxFrameCount!=outgoing.MaxFrameCount)return E_INVALIDARG;
 s->maximum_frames=incoming.MaxFrameCount;s->locked=1;return S_OK;
}
static void STDMETHODCALLTYPE gh_reverb_unlock(IXAPO *self){((gh_reverb_xapo*)self)->locked=0;}
static void STDMETHODCALLTYPE gh_reverb_process(IXAPO *self,UINT32 ins,const XAPO_PROCESS_BUFFER_PARAMETERS *in,UINT32 outs,XAPO_PROCESS_BUFFER_PARAMETERS *out,WINBOOL enabled)
{
 gh_reverb_xapo *s=(gh_reverb_xapo*)self;
 if(ins!=1||outs!=1||!in||!out)return;
 XAPO_PROCESS_BUFFER_PARAMETERS incoming,outgoing;memcpy(&incoming,in,16);memcpy(&outgoing,out,16);
 if(!outgoing.pBuffer)return;
 const UINT32 frames=incoming.ValidFrameCount;const XAPO_BUFFER_FLAGS silent=XAPO_BUFFER_SILENT;
 memcpy((uint8_t*)out+12,&frames,4);memcpy((uint8_t*)out+8,&silent,4);
 if(!s->locked||frames>s->maximum_frames)return;
 const LONG request=InterlockedCompareExchange(&s->desired,0,0);const LONG type=request&15;
 if(!enabled||request<0||type>=10||!InterlockedCompareExchange(s->available+type,0,0)){
  memset(outgoing.pBuffer,0,(size_t)frames*8);return;
 }
 if(s->applied!=request){s->kernel.preset.loaded=0;s->applied=request;}
 LONG64 input_nonzero=0;const float *source_samples=incoming.pBuffer;
 if(incoming.BufferFlags==XAPO_BUFFER_VALID&&source_samples)for(size_t n=0;n<(size_t)frames*2;n++)input_nonzero+=source_samples[n]!=0;
 if(gh_spu2_reverb_configure(&s->kernel,s->presets+type)||gh_spu2_reverb_process(&s->kernel,
      incoming.BufferFlags==XAPO_BUFFER_VALID?incoming.pBuffer:NULL,outgoing.pBuffer,frames)){
  memset(outgoing.pBuffer,0,(size_t)frames*8);return;
 }
 /* An empty input quantum must still consume and return the bus tail. */
 LONG64 nonzero=0;const float *rendered=outgoing.pBuffer;for(size_t n=0;n<(size_t)frames*2;n++)nonzero+=rendered[n]!=0;
 InterlockedExchangeAdd64(&s->frames,frames);InterlockedExchangeAdd64(&s->input_nonzero,input_nonzero);InterlockedExchangeAdd64(&s->wet_nonzero,nonzero);
 const XAPO_BUFFER_FLAGS valid=XAPO_BUFFER_VALID;memcpy((uint8_t*)out+8,&valid,4);
}
static UINT32 STDMETHODCALLTYPE gh_reverb_frames(IXAPO *self,UINT32 n){(void)self;return n;}
static IXAPOVtbl gh_reverb_vtable={gh_reverb_query,gh_reverb_addref,gh_reverb_release,gh_reverb_properties,
 gh_reverb_format,gh_reverb_format,gh_reverb_initialize,gh_reverb_reset,gh_reverb_lock,gh_reverb_unlock,gh_reverb_process,gh_reverb_frames,gh_reverb_frames};
static gh_voice_status gh_reverb_xapo_create(gh_reverb_task_alloc allocate,size_t maximum_bytes,gh_reverb_xapo **out)
{
 if(!allocate||!out)return GH_VOICE_ARGUMENT;*out=NULL;gh_reverb_xapo *s=calloc(1,sizeof(*s));if(!s)return GH_VOICE_MEMORY;
 s->iface.lpVtbl=&gh_reverb_vtable;s->references=1;s->desired=-1;s->applied=-1;s->allocate=allocate;
 gh_voice_status error=gh_spu2_reverb_create(&s->kernel,maximum_bytes);if(error){free(s);return error;}*out=s;return GH_VOICE_OK;
}
/* One immutable slot per actual fixed preset. Main-thread publication uses
 * atomics; the audio callback alone resets/mutates DSP history. No allocation,
 * mutex, owner/model lookup or file IO occurs in Process. */
static gh_voice_status gh_reverb_xapo_publish(gh_reverb_xapo *s,const gh_audio_spu2_reverb_preset *p,uint32_t work_end)
{
 if(!s||!p||!p->loaded||p->type>9||p->type==7||p->type==8||p->work_bytes/2>s->kernel.capacity||p->work_bytes%8||(!p->work_bytes&&p->type))return GH_VOICE_UNSUPPORTED;
 if(InterlockedCompareExchange(s->available+p->type,0,0)){
  if(memcmp(s->presets+p->type,p,sizeof(*p)))return GH_VOICE_UNSUPPORTED;
 }else{s->presets[p->type]=*p;InterlockedExchange(s->available+p->type,1);}
 if(s->end_known&&s->work_end!=work_end)s->epoch=(s->epoch+1u)&0x07ffffffu;
 s->work_end=work_end;s->end_known=1;
 InterlockedExchange(&s->desired,(LONG)(s->epoch*16u+p->type));return GH_VOICE_OK;
}
