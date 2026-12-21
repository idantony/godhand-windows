#define COBJMACROS
#include <windows.h>
#include <xaudio2.h>
#include "audio_events.h"
#include "audio_effect_config.h"
#include "audio_startup.h"
#include "audio_reverb_xapo.inc"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static uint8_t *load(gh_disc *d,const char *name,size_t *n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,name,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t *p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static void hand_network_test(void)
{
 gh_audio_spu2_reverb_preset p={.loaded=1,.type=1,.work_bytes=256};
 p.registers[0]=p.registers[1]=1;p.registers[2]=p.registers[3]=p.registers[8]=p.registers[9]=0x4000;
 for(unsigned side=0;side<2;side++){
  p.registers[10+side]=(uint16_t)(1+side);p.registers[18+side]=(uint16_t)(3+side);
  p.registers[12+side]=(uint16_t)(9+side);p.registers[26+side]=(uint16_t)(17+side);p.registers[28+side]=(uint16_t)(19+side);p.registers[30+side]=0x7fff;
 }
 gh_spu2_reverb kernel={0};C(!gh_spu2_reverb_create(&kernel,256)&&!gh_spu2_reverb_configure(&kernel,&p));
 kernel.ram[36]=1000;kernel.ram[40]=-1000;kernel.ram[64]=200;kernel.ram[68]=400;kernel.ram[72]=600;kernel.ram[76]=800;
 const int32_t in[2]={4000,-4000};int16_t out[2];gh_spu2_reverb_tick(&kernel,in,out);
 /* Independent closed form: COMB=(500,-500), first APF=(400,50),
  * second APF=(650,625); IIR(.5) stores(1999,-2000). */
 C(out[0]==650&&out[1]==625&&kernel.ram[4]==1999&&kernel.ram[8]==-2000&&kernel.ram[12]==1999&&kernel.ram[16]==-2000);
 C(gh_reverb_mul(0x4000,-3)==-2&&gh_reverb_clamp(40000)==32767&&gh_reverb_clamp(-40000)==-32768);gh_spu2_reverb_release(&kernel);
 puts("PASS independent closed-form Q15 IIR/COMB/twoAPF, signed floor and saturation");
}
static void kernel_test(const gh_audio_spu2_reverb_preset *preset)
{
 const size_t frames=96000;float *input=calloc(frames*2,sizeof(float)),*whole=calloc(frames*2,sizeof(float)),*chunks=calloc(frames*2,sizeof(float));C(input&&whole&&chunks);input[0]=.75f;input[1]=-.25f;
 gh_spu2_reverb a={0},b={0};C(!gh_spu2_reverb_create(&a,0x200000)&&!gh_spu2_reverb_create(&b,0x200000)&&!gh_spu2_reverb_configure(&a,preset)&&!gh_spu2_reverb_configure(&b,preset));
 C(!gh_spu2_reverb_process(&a,input,whole,frames));
 size_t at=0;while(at<frames){size_t n=1+(at*7+13)%503;if(n>frames-at)n=frames-at;C(!gh_spu2_reverb_process(&b,input+at*2,chunks+at*2,n));at+=n;}
 C(!memcmp(whole,chunks,frames*2*sizeof(float))&&whole[0]==0&&whole[1]==0);
 size_t delayed=0;for(size_t n=1000;n<frames*2;n++){C(isfinite(whole[n])&&fabsf(whole[n])<=1);delayed+=whole[n]!=0;}
 C(delayed>100);gh_audio_spu2_reverb_preset bad=*preset;bad.type=7;const size_t cursor=a.cursor;C(gh_spu2_reverb_configure(&a,&bad)==GH_VOICE_UNSUPPORTED&&a.cursor==cursor);
 C(!gh_spu2_reverb_configure(&a,preset)&&a.cursor==cursor); /* same publication retains history */
 const gh_audio_spu2_reverb_preset off={.loaded=1};C(!gh_spu2_reverb_configure(&a,&off)&&!gh_spu2_reverb_process(&a,input,chunks,frames));for(size_t n=0;n<frames*2;n++)C(chunks[n]==0);
 C(!gh_spu2_reverb_configure(&a,preset));memset(chunks,0,frames*2*sizeof(float));C(!gh_spu2_reverb_process(&a,input,chunks,frames)&&!memcmp(whole,chunks,frames*2*sizeof(float)));
 gh_spu2_reverb_release(&a);gh_spu2_reverb_release(&b);free(input);free(whole);free(chunks);
 puts("PASS native wet kernel actual type4/24k network, delayed tail, arbitrary chunks, idempotent publish, clear/OFF, reentry, invalid mode");
}
static void xapo_test(const gh_audio_spu2_reverb_preset *preset)
{
 HMODULE ole=LoadLibraryExW(L"ole32.dll",NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);C(ole);
 gh_reverb_task_alloc allocate=(gh_reverb_task_alloc)(void*)GetProcAddress(ole,"CoTaskMemAlloc");gh_reverb_xapo *fx=NULL;C(!gh_reverb_xapo_create(allocate,0x200000,&fx)&&!gh_reverb_xapo_publish(fx,preset,0x1fffff));
 WAVEFORMATEX format={.wFormatTag=WAVE_FORMAT_IEEE_FLOAT,.nChannels=2,.nSamplesPerSec=48000,.nAvgBytesPerSec=384000,.nBlockAlign=8,.wBitsPerSample=32};
 const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS lock={&format,512};C(SUCCEEDED(IXAPO_LockForProcess(&fx->iface,1,&lock,1,&lock)));
 float input[1024]={0},output[1024];input[0]=input[1]=.5f;
 XAPO_PROCESS_BUFFER_PARAMETERS in={input,XAPO_BUFFER_VALID,512},out={output,XAPO_BUFFER_SILENT,0};
 IXAPO_Process(&fx->iface,1,&in,1,&out,TRUE);C(out.ValidFrameCount==512&&out.BufferFlags==XAPO_BUFFER_VALID);
 in.BufferFlags=XAPO_BUFFER_SILENT;
 for(unsigned i=0;i<100;i++)IXAPO_Process(&fx->iface,1,&in,1,&out,TRUE);
 C(fx->frames==101*512&&fx->input_nonzero==2&&fx->wet_nonzero>100);
 const LONG64 tail=fx->wet_nonzero;C(!gh_reverb_xapo_publish(fx,preset,0x1dffff));IXAPO_Process(&fx->iface,1,&in,1,&out,TRUE);C(fx->wet_nonzero==tail); /* new original work area clears the old history */
 IXAPO_UnlockForProcess(&fx->iface);C(!gh_reverb_release(&fx->iface));FreeLibrary(ole);
 puts("PASS real IXAPO interface offline silent-buffer tail; no device/dummy source acknowledgement");
}
static void transport_test(gh_disc *disc,const gh_audio_effect_config *initial,const gh_audio_spu2_reverb_preset pair[2],const gh_adpcm_pcm *pcm,uint32_t rate)
{
 gh_audio_output *output=NULL;int32_t native=0;const gh_voice_status created=gh_audio_output_create(&output,&native);
 if(created)fprintf(stderr,"real XAudio2 create status%u native%X\n",created,(unsigned)native);C(!created&&!gh_audio_output_set_gain(output,0));
 gh_audio_effect_config config=*initial;gh_audio_reverb_observation observation;
 C(gh_audio_output_reverb_publish(output,&config,pair)==GH_VOICE_UNSUPPORTED&&!gh_audio_output_reverb_observe(output,0,&observation)&&!observation.initialized);
 C(!gh_audio_effect_select_002ca390(&config,3)&&!gh_audio_effect_publish_00374b00(&config)&&!gh_audio_output_reverb_publish(output,&config,pair));
 uint32_t dry=0,one=0,two=0,other=0;C(!gh_audio_output_play(output,pcm,rate,.1f,.2f,&dry));
 float left,right;C(!gh_audio_output_voice_gain_query(output,dry,&left,&right)&&left==.1f&&right==.2f);
 C(!gh_audio_output_play_reverb(output,pcm,0,rate,0,.1f,.2f,&one)&&!gh_audio_output_play_reverb(output,pcm,0,rate,0,.05f,.05f,&two)&&!gh_audio_output_play_reverb(output,pcm,1,rate,0,.1f,.1f,&other));
 C(!gh_audio_output_voice_gain_query(output,one,&left,&right)&&left==.1f&&right==.2f);
 const uint64_t deadline=GetTickCount64()+3000;int active=1;uint64_t played=0;
 while(GetTickCount64()<deadline){C(!gh_audio_output_reverb_observe(output,0,&observation));if(observation.wet_nonzero&&observation.input_nonzero)break;Sleep(1);}
 C(observation.wet_nonzero&&observation.input_nonzero&&observation.preset_type==4);
 C(!gh_audio_output_stop(output,one)); /* stopping one source must not reset its peers/bus */
 while(GetTickCount64()<deadline){C(!gh_audio_output_active(output,two,&active,&played));if(!active)break;Sleep(1);}C(!active);
 Sleep(30);C(!gh_audio_output_reverb_observe(output,0,&observation));const uint64_t input=observation.input_nonzero,tail=observation.wet_nonzero;
 Sleep(60);C(!gh_audio_output_reverb_observe(output,0,&observation)&&observation.input_nonzero==input&&observation.wet_nonzero>tail);
 gh_audio_reverb_observation second;C(!gh_audio_output_reverb_observe(output,1,&second)&&second.input_nonzero&&second.wet_nonzero);
 C(!gh_audio_output_reverb_publish(output,&config,pair)); /* unchanged preset retains tail */
 C(!gh_audio_effect_select_002ca390(&config,1)&&!gh_audio_effect_publish_00374b00(&config));gh_audio_spu2_reverb_preset off[2];for(unsigned core=0;core<2;core++)C(!gh_audio_reverb_preset_from_disc(disc,0,off+core));
 C(!gh_audio_output_reverb_publish(output,&config,off));Sleep(30);C(!gh_audio_output_reverb_observe(output,0,&observation));const uint64_t silence=observation.wet_nonzero;Sleep(30);C(!gh_audio_output_reverb_observe(output,0,&observation)&&observation.wet_nonzero==silence&&observation.preset_type==0);
 C(!gh_audio_output_stop(output,dry)&&!gh_audio_output_stop(output,two)&&!gh_audio_output_stop(output,other));
 C(!gh_audio_effect_group0_002ca390(&config)&&!gh_audio_effect_publish_00374b00(&config));gh_audio_spu2_reverb_preset defaults[2];
 for(unsigned core=0;core<2;core++)C(!gh_audio_reverb_preset_from_disc(disc,config.published[core].type,defaults+core));
 const gh_voice_status restored=gh_audio_output_reverb_publish(output,&config,defaults);fprintf(stderr,"DEFAULT restore%u type%u,%u flags%u,%u end%X,%X size%u,%u\n",restored,config.published[0].type,config.published[1].type,config.published[0].flags,config.published[1].flags,config.published[0].mask,config.published[1].mask,defaults[0].work_bytes,defaults[1].work_bytes);
 C(!restored&&!gh_audio_output_play_reverb(output,pcm,0,rate,0,.1f,.1f,&one));
 const uint64_t resumed_deadline=GetTickCount64()+2000;const uint64_t before_input=observation.input_nonzero,before_wet=observation.wet_nonzero;
 do{C(!gh_audio_output_reverb_observe(output,0,&observation));if(observation.input_nonzero>before_input&&observation.wet_nonzero>before_wet)break;Sleep(1);}while(GetTickCount64()<resumed_deadline);
 C(observation.input_nonzero>before_input&&observation.wet_nonzero>before_wet&&observation.preset_type==defaults[0].type);
 C(!gh_audio_output_stop(output,one));gh_audio_output_destroy(output);
 puts("PASS actual muted XAudio2 shared two-core wet submix/CORE53 PCM/multiple sends/dry gains unchanged/stop preserves peer+tail/OFF/shutdown");
}
int main(int argc,char **argv)
{
 C(argc>=2&&argc<=3);const int hardware=argc==3;if(hardware)C(!strcmp(argv[2],"--hardware-audio"));gh_disc *disc=NULL;C(!gh_disc_open(argv[1],&disc));gh_audio_effect_config config={0};C(!gh_audio_effect_config_from_disc(&config,disc));
 gh_audio_spu2_reverb_preset preset={0};C(!gh_audio_reverb_preset_from_disc(disc,4,&preset)&&preset.work_bytes==28640);hand_network_test();kernel_test(&preset);xapo_test(&preset);
 gh_audio_registry *registry=NULL;C(!gh_audio_registry_create(&registry));size_t bytes;uint8_t *ses=load(disc,"se/core.ses",&bytes);gh_audio_token token;C(!gh_audio_commit_se(registry,0,ses,bytes,&token));free(ses);
 uint8_t descriptor[48];C(!gh_audio_get_program(registry,0,0x53,0,descriptor));gh_audio_reverb_selection selected={0};C(!gh_audio_reverb_select_002ce618(descriptor,5,0,1,&selected)&&selected.pcm_wet&&!selected.external&&selected.external_index28==0xffff&&selected.seh_selected);
 gh_sound_span sample,tail;C(!gh_audio_sample_at(registry,0,descriptor[4]|(unsigned)descriptor[5]<<8,&sample,&tail)&&word(sample.data+4)==14000);
 gh_adpcm_pcm pcm={0};C(!gh_audio_decode_ps_adpcm(tail.data,tail.size,&pcm));const gh_audio_spu2_reverb_preset pair[2]={preset,preset};if(hardware)transport_test(disc,&config,pair,&pcm,word(sample.data+4));
 gh_audio_pcm_release(&pcm);gh_audio_registry_destroy(registry);gh_disc_close(disc);puts("PASS reverb shared consumer; native wet acoustics use explicit box/linear rate bridge, not hardware FIR equivalence");return 0;
}
