/* Independently written bounded codec/Windows PCM transport. Mathematical
 * codec model evidence: pinned PCSX2 SPU2/Mixer.cpp; no emulator runtime/code
 * imported. Dry transport does not claim SPU2 interpolation/full game audio.
 * Wet sends use the separately documented native shared reverb adapter. */
#define COBJMACROS
#include "audio_events.h"
#include "test_session_volume.h"
#include <windows.h>
#include <xaudio2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int32_t floor_pow2(int32_t n,unsigned shift)
{int32_t d=(int32_t)(UINT32_C(1)<<shift);return n>=0?n/d:-((-(int64_t)n+d-1)/d);}
static void decode_blocks(const uint8_t *p,size_t blocks,int16_t *samples,int32_t *last1,int32_t *last2)
{
 static const int coefficient[5][2]={{0,0},{60,0},{115,-52},{98,-55},{122,-60}};
 int32_t h1=*last1,h2=*last2;
 for(size_t i=0;i<blocks;i++){
  const unsigned shift=p[i*16]&15,filter=p[i*16]>>4;
  for(unsigned j=0;j<28;j++){
   const unsigned nibble=(p[i*16+2+j/2]>>((j&1)*4))&15;
   const int32_t signed_nibble=nibble<8?(int32_t)nibble:(int32_t)nibble-16;
   int32_t value=floor_pow2(signed_nibble*4096,shift)+
      floor_pow2(coefficient[filter][0]*h1+coefficient[filter][1]*h2+32,6);
   if(value>32767)value=32767;
   else if(value< -32768)value=-32768;
   samples[i*28+j]=(int16_t)value;
   h2=h1;
   h1=value;
  }
 }
 *last1=h1;
 *last2=h2;
}

static gh_voice_status decode(const void *data,size_t size,gh_adpcm_pcm *out,int repeat)
{
 const uint8_t *p=data;
 size_t blocks=0,loop_start=SIZE_MAX;
 if(!p||!out)return GH_VOICE_ARGUMENT;
 *out=(gh_adpcm_pcm){0};
 unsigned flags=0;
 for(size_t i=0;i<size/16;i++){
  const unsigned format=p[i*16];
  flags=p[i*16+1];
  if((format>>4)>4||(format&15)>12)return GH_VOICE_UNSUPPORTED;
  if(repeat){
   if(flags==6&&loop_start==SIZE_MAX)loop_start=i;
   else if(flags!=2&&flags!=3&&(flags!=0||loop_start!=SIZE_MAX))return GH_VOICE_UNSUPPORTED;
  }else if(flags&~1u)return GH_VOICE_UNSUPPORTED;
  ++blocks;
  if(flags&1)break;
 }
 if(!blocks||!(flags&1))return GH_VOICE_BOUNDS;
 if(repeat&&(flags!=3||loop_start==SIZE_MAX||loop_start>=blocks))return GH_VOICE_UNSUPPORTED;
 const size_t limit=SIZE_MAX/28/sizeof(int16_t);
 const size_t loop_blocks=repeat?blocks-loop_start:0;
 if(blocks>limit||loop_blocks>limit-blocks)return GH_VOICE_BOUNDS;
 const size_t frames=(blocks+loop_blocks)*28;
 int16_t *samples=malloc(frames*sizeof(*samples));
 if(!samples)return GH_VOICE_MEMORY;
 int32_t h1=0,h2=0;
 decode_blocks(p,blocks,samples,&h1,&h2);
 if(repeat){
  const int32_t repeat_h1=h1,repeat_h2=h2;
  decode_blocks(p+loop_start*16,loop_blocks,samples+blocks*28,&h1,&h2);
  if(h1!=repeat_h1||h2!=repeat_h2){
   free(samples);
   return GH_VOICE_UNSUPPORTED;
  }
 }
 *out=(gh_adpcm_pcm){.samples=samples,.frames=frames,.source_bytes=blocks*16,
     .loop_first=repeat?blocks*28:0,.loop_frames=loop_blocks*28};
 return GH_VOICE_OK;
}

gh_voice_status gh_audio_decode_ps_adpcm(const void *data,size_t size,gh_adpcm_pcm *out)
{return decode(data,size,out,0);}

gh_voice_status gh_audio_decode_ps_adpcm_loop(const void *data,size_t size,gh_adpcm_pcm *out)
{return decode(data,size,out,1);}

void gh_audio_pcm_release(gh_adpcm_pcm *p){if(p){free(p->samples);memset(p,0,sizeof(*p));}}
typedef HRESULT (WINAPI *create_engine)(IXAudio2 **,UINT32,XAUDIO2_PROCESSOR);
typedef HRESULT (WINAPI *com_init)(LPVOID,DWORD);
typedef void (WINAPI *com_end)(void);
#define GH_AUDIO_SOURCE_MAX_RATIO 8.0f
#include "audio_reverb_xapo.inc"

typedef struct output_voice {
 IXAudio2SourceVoice *source;
 int16_t *samples;
 uint64_t frames_observed;
 uint32_t id;
 uint8_t channels,wet_bus;
#ifdef GH_NATIVE_STARTUP_QA
 uint8_t qa_looped;
#endif
} output_voice;
struct gh_audio_output {
 HMODULE dll,ole;
 IXAudio2 *engine;
 IXAudio2MasteringVoice *master;
 com_end uninit;
 int owns_com,trace;
 uint32_t next;
 output_voice voices[64];
 IXAudio2SubmixVoice *reverb_bus[2];gh_reverb_xapo *reverb_effect[2];
};

static void observe_voice_progress(const gh_audio_output *s,output_voice *voice,
 const XAUDIO2_VOICE_STATE *state)
{
 if(s->trace && state->SamplesPlayed>voice->frames_observed)
  voice->frames_observed=state->SamplesPlayed;
}

static void trace_voice_completion(const gh_audio_output *s,output_voice *voice,
 const XAUDIO2_VOICE_STATE *state)
{
 if(!s->trace || state->BuffersQueued)return;
 /* SamplesPlayed can reset at end of stream. Preserve the observed lower bound. */
 observe_voice_progress(s,voice,state);
 fprintf(stderr,"NATIVE_XAUDIO2 {\"event\":\"complete\",\"voice\":%u,\"frames_observed\":%llu}\n",
     voice->id,(unsigned long long)voice->frames_observed);
}
void gh_audio_output_destroy(gh_audio_output *s)
{
 if(!s)return;
 for(unsigned i=0;i<64;++i)if(s->voices[i].source){IXAudio2SourceVoice_DestroyVoice(s->voices[i].source);free(s->voices[i].samples);}
 for(unsigned i=0;i<2;i++){if(s->reverb_bus[i])IXAudio2SubmixVoice_DestroyVoice(s->reverb_bus[i]);if(s->reverb_effect[i])gh_reverb_release(&s->reverb_effect[i]->iface);}
 if(s->master)IXAudio2MasteringVoice_DestroyVoice(s->master);
 if(s->engine)IXAudio2_Release(s->engine);
 if(s->dll)FreeLibrary(s->dll);if(s->owns_com && s->uninit)s->uninit();if(s->ole)FreeLibrary(s->ole);free(s);
}
gh_voice_status gh_audio_output_create(gh_audio_output **out,int32_t *native)
{
 gh_audio_output *s;create_engine create;com_init init;HRESULT hr;
 if(!out || !native)return GH_VOICE_ARGUMENT;*out=0;*native=0;s=calloc(1,sizeof(*s));if(!s)return GH_VOICE_MEMORY;
 wchar_t trace[2]={0};
 s->trace=GetEnvironmentVariableW(L"GODHAND_TRACE_XAUDIO2",trace,2)==1 && trace[0]==L'1';
 s->ole=LoadLibraryExW(L"ole32.dll",0,LOAD_LIBRARY_SEARCH_SYSTEM32);s->dll=LoadLibraryExW(L"xaudio2_9.dll",0,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!s->ole || !s->dll){*native=(int32_t)GetLastError();gh_audio_output_destroy(s);return GH_VOICE_PLATFORM;}
 init=(com_init)(void *)GetProcAddress(s->ole,"CoInitializeEx");s->uninit=(com_end)(void *)GetProcAddress(s->ole,"CoUninitialize");create=(create_engine)(void *)GetProcAddress(s->dll,"XAudio2Create");
 if(!init || !s->uninit || !create){*native=(int32_t)GetLastError();gh_audio_output_destroy(s);return GH_VOICE_PLATFORM;}
 hr=init(0,COINIT_MULTITHREADED);if(SUCCEEDED(hr))s->owns_com=1;else if(hr!=RPC_E_CHANGED_MODE){*native=hr;gh_audio_output_destroy(s);return GH_VOICE_PLATFORM;}
 hr=create(&s->engine,0,XAUDIO2_DEFAULT_PROCESSOR);
 if(SUCCEEDED(hr))hr=IXAudio2_CreateMasteringVoice(s->engine,&s->master,2,48000,0,0,0,AudioCategory_GameEffects);
 if(FAILED(hr)){*native=hr;gh_audio_output_destroy(s);return GH_VOICE_PLATFORM;}
 gh_test_session_volume_observation volume;
 if(gh_test_session_volume_before_play("xaudio2",&volume)!=GH_TEST_SESSION_VOLUME_OK){
  *native=volume.native_hresult;gh_audio_output_destroy(s);return GH_VOICE_PLATFORM;
 }
 *out=s;return GH_VOICE_OK;
}
gh_voice_status gh_audio_output_set_gain(gh_audio_output *s,float gain)
{
 if(!s || !(gain>=0 && gain<=1))return GH_VOICE_ARGUMENT;
 if(FAILED(IXAudio2MasteringVoice_SetVolume(s->master,gain,0)))return GH_VOICE_PLATFORM;
 if(s->trace)fprintf(stderr,"NATIVE_XAUDIO2 {\"event\":\"gain\",\"value\":%.8g}\n",(double)gain);
 return GH_VOICE_OK;
}
gh_voice_status gh_audio_output_get_gain(gh_audio_output *s,float *gain)
{
 if(!s||!gain)return GH_VOICE_ARGUMENT;
 IXAudio2MasteringVoice_GetVolume(s->master,gain);return GH_VOICE_OK;
}

void gh_audio_output_reap(gh_audio_output *s)
{
 if(!s)return;
 for(unsigned i=0;i<64;++i){
  output_voice *voice=s->voices+i;
  if(!voice->source)continue;
  XAUDIO2_VOICE_STATE state;
  IXAudio2SourceVoice_GetState(voice->source,&state,0);
  if(state.BuffersQueued){
   observe_voice_progress(s,voice,&state);
   continue;
  }
  trace_voice_completion(s,voice,&state);
  IXAudio2SourceVoice_DestroyVoice(voice->source);
  free(voice->samples);
  memset(voice,0,sizeof(*voice));
 }
}
gh_voice_status gh_audio_output_reverb_publish(gh_audio_output *s,const gh_audio_effect_config *config,const gh_audio_spu2_reverb_preset *presets)
{
 if(!s||!config||!presets)return GH_VOICE_ARGUMENT;
 gh_audio_reverb_route route[2];const gh_audio_reverb_selection selected={.descriptor_flags0c=1,.external_index28=0xffff,.pcm_wet=1};
 for(unsigned core=0;core<2;core++){
  gh_voice_status error=gh_audio_reverb_route_000033a4(config,&selected,core*24,route+core);
  if(error)return error;
  if(!presets[core].loaded||presets[core].type!=route[core].effect.type||presets[core].work_bytes!=route[core].work_bytes)return GH_VOICE_UNSUPPORTED;
 }
 for(unsigned core=0;core<2;core++){
  if(!route[core].wet_send&&!s->reverb_bus[core])continue;
  if(!s->reverb_effect[core]){
   gh_reverb_task_alloc allocate=(gh_reverb_task_alloc)(void*)GetProcAddress(s->ole,"CoTaskMemAlloc");
   size_t maximum=8;for(unsigned type=1;type<10;type++)if(type!=7&&type!=8&&config->lookup[type]>maximum)maximum=config->lookup[type];
   gh_voice_status error=gh_reverb_xapo_create(allocate,maximum,s->reverb_effect+core);if(error)return error;
  }
  if(!s->reverb_bus[core]){
   XAUDIO2_EFFECT_DESCRIPTOR effect={(IUnknown*)&s->reverb_effect[core]->iface,TRUE,2};XAUDIO2_EFFECT_CHAIN chain={1,&effect};
   if(FAILED(IXAudio2_CreateSubmixVoice(s->engine,s->reverb_bus+core,2,48000,0,0,NULL,&chain)))return GH_VOICE_PLATFORM;
  }
  const float matrix[4]={(float)route[core].return_left_q15/32768,0,0,(float)route[core].return_right_q15/32768};
  if(FAILED(IXAudio2SubmixVoice_SetOutputMatrix(s->reverb_bus[core],(IXAudio2Voice*)s->master,2,2,matrix,0)))return GH_VOICE_PLATFORM;
  gh_voice_status error=gh_reverb_xapo_publish(s->reverb_effect[core],presets+core,route[core].work_end);if(error)return error;
 }
 return GH_VOICE_OK;
}

gh_voice_status gh_audio_output_reverb_observe(const gh_audio_output *s,unsigned core,gh_audio_reverb_observation *out)
{
 if(!s||core>=2||!out)return GH_VOICE_ARGUMENT;
 gh_reverb_xapo *effect=s->reverb_effect[core];gh_audio_reverb_observation observed={0};
 if(effect){observed.initialized=1;observed.preset_type=(uint8_t)(InterlockedCompareExchange(&effect->desired,0,0)&15);
  observed.frames=(uint64_t)InterlockedCompareExchange64(&effect->frames,0,0);
  observed.input_nonzero=(uint64_t)InterlockedCompareExchange64(&effect->input_nonzero,0,0);
  observed.wet_nonzero=(uint64_t)InterlockedCompareExchange64(&effect->wet_nonzero,0,0);}
 *out=observed;return GH_VOICE_OK;
}

static HRESULT set_voice_gain(gh_audio_output *s,output_voice *v,float left,float right)
{
 const float mono[2]={left,right};
 const float stereo[4]={left,0,0,right};
 const float *matrix=v->channels==2?stereo:mono;
 HRESULT result=IXAudio2SourceVoice_SetOutputMatrix(v->source,(IXAudio2Voice *)s->master,
     v->channels,2,matrix,0);
 if(SUCCEEDED(result)&&v->wet_bus)result=IXAudio2SourceVoice_SetOutputMatrix(v->source,(IXAudio2Voice*)s->reverb_bus[v->wet_bus-1],v->channels,2,matrix,0);
 return result;
}

static gh_voice_status play(gh_audio_output *s,const gh_adpcm_pcm *p,uint32_t rate,float ratio,
 uint8_t channels,float left,float right,uint32_t *id,unsigned wet_bus)
{
 if(!s || !p || !p->samples || !p->frames || !id || rate<1000 || rate>200000 ||
    !(left>=0 && left<=1 && right>=0 && right<=1))return GH_VOICE_ARGUMENT;
 const uint16_t block_align=(uint16_t)(channels*sizeof(int16_t));
 if(p->frames>UINT32_MAX/block_align)return GH_VOICE_BOUNDS;
 if((!p->loop_frames&&p->loop_first)||p->loop_first>p->frames||
    p->loop_frames>p->frames-p->loop_first)
     return GH_VOICE_ARGUMENT;
 const size_t bytes=p->frames*block_align;
 gh_audio_output_reap(s);
 unsigned i;
 for(i=0;i<64 && s->voices[i].source;++i){}
 if(i==64)return GH_VOICE_CAPACITY;
 output_voice *v=s->voices+i;
 v->samples=malloc(bytes);
 if(!v->samples)return GH_VOICE_MEMORY;
 memcpy(v->samples,p->samples,bytes);
 v->channels=channels;v->wet_bus=(uint8_t)wet_bus;
#ifdef GH_NATIVE_STARTUP_QA
 v->qa_looped=p->loop_frames!=0;
#endif
 WAVEFORMATEX format={0};
 format.wFormatTag=WAVE_FORMAT_PCM;
 format.nChannels=channels;
 format.nSamplesPerSec=rate;
 format.nAvgBytesPerSec=rate*block_align;
 format.nBlockAlign=block_align;
 format.wBitsPerSample=16;
 XAUDIO2_SEND_DESCRIPTOR sends[2]={{0,(IXAudio2Voice*)s->master},{0,NULL}};XAUDIO2_VOICE_SENDS routes={2,sends};
 if(wet_bus)sends[1].pOutputVoice=(IXAudio2Voice*)s->reverb_bus[wet_bus-1];
 HRESULT hr=IXAudio2_CreateSourceVoice(s->engine,&v->source,&format,0,GH_AUDIO_SOURCE_MAX_RATIO,0,wet_bus?&routes:NULL,0);
 if(SUCCEEDED(hr))hr=IXAudio2SourceVoice_SetFrequencyRatio(v->source,ratio,0);
 if(SUCCEEDED(hr))hr=set_voice_gain(s,v,left,right);
 XAUDIO2_BUFFER buffer={0};
 buffer.Flags=XAUDIO2_END_OF_STREAM;
 buffer.AudioBytes=(UINT32)bytes;
 buffer.pAudioData=(const BYTE *)v->samples;
 if(p->loop_frames){
  buffer.LoopBegin=(UINT32)p->loop_first;
  buffer.LoopLength=(UINT32)p->loop_frames;
  buffer.LoopCount=XAUDIO2_LOOP_INFINITE;
 }
 if(SUCCEEDED(hr))hr=IXAudio2SourceVoice_SubmitSourceBuffer(v->source,&buffer,0);
 if(SUCCEEDED(hr))hr=IXAudio2SourceVoice_Start(v->source,0,0);
 if(FAILED(hr)){
  if(v->source)IXAudio2SourceVoice_DestroyVoice(v->source);
  free(v->samples);
  memset(v,0,sizeof(*v));
  return GH_VOICE_PLATFORM;
 }
 if(!++s->next)++s->next;
 v->id=s->next;
 *id=v->id;
 if(s->trace){
  size_t nonzero=0;
  unsigned peak=0;
  for(size_t sample=0;sample<bytes/sizeof(*v->samples);++sample){
   const int value=v->samples[sample];
   const unsigned magnitude=(unsigned)(value<0?-value:value);
   nonzero+=magnitude!=0;
   if(magnitude>peak)peak=magnitude;
  }
  fprintf(stderr,"NATIVE_XAUDIO2 {\"event\":\"start\",\"voice\":%u,\"frames\":%zu,"
      "\"channels\":%u,\"nonzero_samples\":%zu,\"peak\":%u,\"looped\":%s}\n",
      v->id,p->frames,(unsigned)channels,nonzero,peak,p->loop_frames?"true":"false");
 }
 return GH_VOICE_OK;
}
gh_voice_status gh_audio_output_play(gh_audio_output *s,const gh_adpcm_pcm *p,uint32_t rate,float left,float right,uint32_t *id)
{return play(s,p,rate,1,1,left,right,id,0);}
gh_voice_status gh_audio_output_play_stereo(gh_audio_output *s,const gh_adpcm_pcm *p,uint32_t rate,float left,float right,uint32_t *id)
{return play(s,p,rate,1,2,left,right,id,0);}
gh_voice_status gh_audio_output_play_q12(gh_audio_output *s,const gh_adpcm_pcm *p,uint16_t pitch,float left,float right,uint32_t *id)
{
 if(pitch<1 || pitch>0x3fff)return GH_VOICE_ARGUMENT;
 if(pitch<4)return GH_VOICE_UNSUPPORTED; /* XAudio2 minimum ratio1/1024 */
 return play(s,p,48000,(float)pitch/4096.0f,1,left,right,id,0);
}
gh_voice_status gh_audio_output_play_reverb(gh_audio_output *s,const gh_adpcm_pcm *p,unsigned core,uint32_t rate,uint16_t pitch,float left,float right,uint32_t *id)
{
 if(!s||core>=2||!s->reverb_bus[core]||!s->reverb_effect[core])return GH_VOICE_ARGUMENT;
 if(pitch&&(pitch<4||pitch>0x3fff))return GH_VOICE_UNSUPPORTED;
 return play(s,p,pitch?48000:rate,pitch?(float)pitch/4096.0f:1,1,left,right,id,core+1);
}

gh_voice_status gh_audio_output_active(gh_audio_output *s,uint32_t id,int *active,uint64_t *played)
{
 if(!s || !id || !active || !played)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;++i)if(s->voices[i].id==id){
  output_voice *voice=s->voices+i;
  XAUDIO2_VOICE_STATE state;
  IXAudio2SourceVoice_GetState(voice->source,&state,0);
  observe_voice_progress(s,voice,&state);
  *active=state.BuffersQueued!=0;
  *played=state.SamplesPlayed;
  return GH_VOICE_OK;
 }
 return GH_VOICE_BOUNDS;
}
gh_voice_status gh_audio_output_stop(gh_audio_output *s,uint32_t id)
{
 if(!s || !id)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;++i)if(s->voices[i].id==id){
  if(s->trace){
   XAUDIO2_VOICE_STATE state;
   IXAudio2SourceVoice_GetState(s->voices[i].source,&state,0);
   trace_voice_completion(s,s->voices+i,&state);
  }
  IXAudio2SourceVoice_DestroyVoice(s->voices[i].source);free(s->voices[i].samples);
  memset(s->voices+i,0,sizeof(s->voices[i]));return GH_VOICE_OK;
 }
 return GH_VOICE_BOUNDS;
}

gh_voice_status gh_audio_output_voice_gain(gh_audio_output *s,uint32_t id,float left,float right)
{
 if(!s||!id||!(left>=0&&left<=1&&right>=0&&right<=1))return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;i++)if(s->voices[i].id==id)
  return SUCCEEDED(set_voice_gain(s,s->voices+i,left,right))?GH_VOICE_OK:GH_VOICE_PLATFORM;
 return GH_VOICE_BOUNDS;
}
gh_voice_status gh_audio_output_voice_pitch_ratio(gh_audio_output *s,uint32_t id,
 uint16_t target,uint16_t submitted)
{
 if(!s||!id||!target||target>0x3fff||!submitted||submitted>0x3fff)return GH_VOICE_ARGUMENT;
 float ratio=(float)target/(float)submitted;
 if(ratio<XAUDIO2_MIN_FREQ_RATIO||ratio>GH_AUDIO_SOURCE_MAX_RATIO)return GH_VOICE_UNSUPPORTED;
 for(unsigned i=0;i<64;++i)if(s->voices[i].id==id)
  return SUCCEEDED(IXAudio2SourceVoice_SetFrequencyRatio(s->voices[i].source,ratio,0))?
         GH_VOICE_OK:GH_VOICE_PLATFORM;
 return GH_VOICE_BOUNDS;
}
gh_voice_status gh_audio_output_voice_gain_query(gh_audio_output *s,uint32_t id,float *left,float *right)
{
 if(!s||!id||!left||!right)return GH_VOICE_ARGUMENT;
 for(unsigned i=0;i<64;i++)if(s->voices[i].id==id){
  output_voice *v=s->voices+i;
  float values[4];
  IXAudio2SourceVoice_GetOutputMatrix(v->source,(IXAudio2Voice *)s->master,v->channels,2,values);
  *left=values[0];
  *right=values[v->channels==2?3:1];
  return GH_VOICE_OK;
 }
 return GH_VOICE_BOUNDS;
}

#ifdef GH_NATIVE_STARTUP_QA
typedef struct {IXAudio2SourceVoice *sources[64];unsigned count;} qa_native_finite_sources;
static int qa_native_queued(void *context,unsigned index,uint32_t *queued)
{
 const qa_native_finite_sources *p=(const qa_native_finite_sources *)context;
 if(!p||index>=p->count||!p->sources[index]||!queued)return 0;
 XAUDIO2_VOICE_STATE state;
 IXAudio2SourceVoice_GetState(p->sources[index],&state,0);
 *queued=state.BuffersQueued;return 1;
}
static uint64_t qa_native_milliseconds(void *context){(void)context;return GetTickCount64();}
static void qa_native_sleep_one_ms(void *context){(void)context;Sleep(1);}
gh_voice_status gh_audio_output_qa_wait_finite_title(gh_audio_output *s,uint32_t deadline,gh_qa_finite_audio_wait *out)
{
 if(!s)return GH_VOICE_ARGUMENT;
 qa_native_finite_sources native={0};gh_qa_finite_source observed[64];
 for(unsigned i=0;i<64;++i){const output_voice *v=s->voices+i;
  if(!v->source)continue;
  const unsigned k=native.count++;native.sources[k]=v->source;
  observed[k]=(gh_qa_finite_source){v->id,v->qa_looped,v->channels};
 }
 const gh_qa_finite_wait_io io={&native,qa_native_queued,qa_native_milliseconds,qa_native_sleep_one_ms};
 const gh_qa_finite_status result=gh_qa_wait_finite_title(observed,native.count,&io,deadline,out);
 return result==GH_QA_FINITE_OK?GH_VOICE_OK:result==GH_QA_FINITE_ARGUMENT?GH_VOICE_ARGUMENT:
        result==GH_QA_FINITE_UNSUPPORTED?GH_VOICE_UNSUPPORTED:GH_VOICE_PLATFORM;
}
#endif
