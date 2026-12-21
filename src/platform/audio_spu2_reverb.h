#ifndef GH_AUDIO_SPU2_REVERB_H
#define GH_AUDIO_SPU2_REVERB_H
#include "audio_effect_config.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
/* Native shared wet-only adaptation of SPU2's 24k Schroeder network. Exact
 * imported Q15 coefficients/delay addresses and saturating RAM writes. The
 * 48k bridge uses box low-pass/linear reconstruction, not hardware FIR or
 * a claim of sample-identical SPU2 output. No dry signal is returned here. */
typedef struct {
 int16_t *ram;size_t capacity,words,cursor;
 gh_audio_spu2_reverb_preset preset;
 float input[2];int16_t previous[2],current[2];unsigned phase;
} gh_spu2_reverb;
static inline int32_t gh_reverb_clamp(int64_t x){return x>32767?32767:x< -32768?-32768:(int32_t)x;}
static inline int32_t gh_reverb_mul(int32_t a,int64_t b){const int64_t n=(int64_t)a*b;return (int32_t)(n>=0?n/32768:-((-n+32767)/32768));}
static inline gh_voice_status gh_spu2_reverb_create(gh_spu2_reverb *s,size_t maximum_bytes)
{
 if(!s||s->ram||maximum_bytes<8||maximum_bytes>0x200000||maximum_bytes%8)return GH_VOICE_ARGUMENT;
 int16_t *p=calloc(maximum_bytes/2,sizeof(*p));if(!p)return GH_VOICE_MEMORY;
 *s=(gh_spu2_reverb){.ram=p,.capacity=maximum_bytes/2};return GH_VOICE_OK;
}
static inline void gh_spu2_reverb_release(gh_spu2_reverb *s){if(s){free(s->ram);memset(s,0,sizeof(*s));}}
static inline gh_voice_status gh_spu2_reverb_configure(gh_spu2_reverb *s,const gh_audio_spu2_reverb_preset *p)
{
 if(!s||!s->ram||!p||!p->loaded||p->type>9||p->type==7||p->type==8||p->work_bytes%8||
    p->work_bytes/2>s->capacity||(!p->work_bytes&&p->type))return GH_VOICE_UNSUPPORTED;
 if(!memcmp(&s->preset,p,sizeof(*p)))return GH_VOICE_OK;
 s->preset=*p;s->words=p->work_bytes/2;s->cursor=0;s->phase=0;
 memset(s->ram,0,s->capacity*sizeof(*s->ram));memset(s->input,0,sizeof(s->input));
 memset(s->previous,0,sizeof(s->previous));memset(s->current,0,sizeof(s->current));return GH_VOICE_OK;
}
static inline size_t gh_reverb_address(const gh_spu2_reverb *s,int64_t offset)
{
 int64_t n=((int64_t)s->cursor+offset)%(int64_t)s->words;if(n<0)n+=(int64_t)s->words;return (size_t)n;
}
static inline int32_t gh_reverb_read(const gh_spu2_reverb *s,int64_t at){return s->ram[gh_reverb_address(s,at)];}
static inline void gh_spu2_reverb_tick(gh_spu2_reverb *s,const int32_t input[2],int16_t output[2])
{
 if(!s->preset.type||!s->words){output[0]=output[1]=0;return;}
 const uint16_t *r=s->preset.registers;int32_t coefficient[10];
 for(unsigned i=2;i<10;i++)coefficient[i]=(int16_t)r[i];
 int32_t same[2],diff[2],apf1[2],apf2[2];
 /* Read the previous RAM generation for both channels before the writeback.
  * Registers carrying addresses/delays are8-byte units (four16-bit words). */
 for(unsigned side=0;side<2;side++){
  const int32_t in=gh_reverb_mul((int16_t)r[30+side],input[side]);
  const int32_t prior_same=gh_reverb_read(s,(int64_t)r[10+side]*4-1);
  const int32_t prior_diff=gh_reverb_read(s,(int64_t)r[18+side]*4-1);
  const int64_t a=in+gh_reverb_mul(coefficient[7],gh_reverb_read(s,(int64_t)r[16+side]*4))-prior_same;
  const int64_t b=in+gh_reverb_mul(coefficient[7],gh_reverb_read(s,(int64_t)r[24+(1-side)]*4))-prior_diff;
  same[side]=prior_same+gh_reverb_mul(coefficient[2],a);diff[side]=prior_diff+gh_reverb_mul(coefficient[2],b);
  int64_t comb=0;const unsigned comb_address[4]={12,14,20,22};
  for(unsigned k=0;k<4;k++)comb+=gh_reverb_mul(coefficient[3+k],gh_reverb_read(s,(int64_t)r[comb_address[k]+side]*4));
  const int32_t delayed1=gh_reverb_read(s,((int64_t)r[26+side]-r[0])*4);
  apf1[side]=(int32_t)comb-gh_reverb_mul(coefficient[8],delayed1);
  const int32_t stage1=delayed1+gh_reverb_mul(coefficient[8],apf1[side]);
  const int32_t delayed2=gh_reverb_read(s,((int64_t)r[28+side]-r[1])*4);
  apf2[side]=stage1-gh_reverb_mul(coefficient[9],delayed2);
  output[side]=(int16_t)gh_reverb_clamp(delayed2+gh_reverb_mul(coefficient[9],apf2[side]));
 }
 for(unsigned side=0;side<2;side++){
  s->ram[gh_reverb_address(s,(int64_t)r[10+side]*4)]=(int16_t)gh_reverb_clamp(same[side]);
  s->ram[gh_reverb_address(s,(int64_t)r[18+side]*4)]=(int16_t)gh_reverb_clamp(diff[side]);
  s->ram[gh_reverb_address(s,(int64_t)r[26+side]*4)]=(int16_t)gh_reverb_clamp(apf1[side]);
  s->ram[gh_reverb_address(s,(int64_t)r[28+side]*4)]=(int16_t)gh_reverb_clamp(apf2[side]);
 }
 if(++s->cursor==s->words)s->cursor=0;
}
/* Arbitrary frame chunks share one continuous bus clock/history. Input may be
 * NULL (real silence); output may alias input. Tails continue after source EOS. */
static inline gh_voice_status gh_spu2_reverb_process(gh_spu2_reverb *s,const float *input,float *out,size_t frames)
{
 if(!s||!s->ram||!s->preset.loaded||!out)return GH_VOICE_ARGUMENT;
 for(size_t frame=0;frame<frames;frame++){
  float sample[2]={0,0};if(input){sample[0]=input[frame*2];sample[1]=input[frame*2+1];}
  for(unsigned side=0;side<2;side++){if(!isfinite(sample[side]))sample[side]=0;sample[side]=fmaxf(-1,fminf(1,sample[side]));}
  if(!s->phase){s->input[0]=sample[0];s->input[1]=sample[1];out[frame*2]=(float)s->current[0]/32768;out[frame*2+1]=(float)s->current[1]/32768;}
  else{
   int32_t in[2];for(unsigned side=0;side<2;side++)in[side]=(int32_t)((s->input[side]+sample[side])*16384);
   memcpy(s->previous,s->current,sizeof(s->current));gh_spu2_reverb_tick(s,in,s->current);
   for(unsigned side=0;side<2;side++)out[frame*2+side]=(float)((int32_t)s->previous[side]+s->current[side])/65536;
  }
  s->phase^=1;
 }
 return GH_VOICE_OK;
}
#endif
