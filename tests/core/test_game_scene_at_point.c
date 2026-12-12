/* Standalone differential/short benchmark for the sprite1508D8 hot leaf.
 * Compile with game_scene_at_geometry.c, -O2 -ffp-contract=off -fno-fast-math.
 * Optional argument --bench runs five 4M-call measurements of both versions. */
#include "game_scene_at_geometry.h"
#include <windows.h>
#include <xmmintrin.h>
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"point line%d: %s\n",__LINE__,#x);exit(1);}}while(0)
static float mul(float a,float b){volatile float v=a*b;return v;}
static float add(float a,float b){volatile float v=a+b;return v;}
/* Unchanged pre-optimization general reference, including its checks and
 * fenv calls. Volatile temporaries retain every original binary32 rounding. */
__attribute__((noinline)) static gh_scene_at_status reference(const float*m,const float*p,float*out)
{
 if(!m||!p||!out)return GH_AT_ARGUMENT;
 for(unsigned i=0;i<16;i++)if(!isfinite(m[i]))return GH_AT_UNSUPPORTED;
 for(unsigned i=0;i<3;i++)if(!isfinite(p[i]))return GH_AT_UNSUPPORTED;
 fenv_t e;if(feholdexcept(&e))return GH_AT_BOUNDS;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&e);return GH_AT_BOUNDS;}
 float v[4];int good=1;for(unsigned i=0;i<4;i++){
  float x=mul(m[i],p[0]);x=add(x,mul(m[4+i],p[1]));x=add(x,mul(m[8+i],p[2]));
  v[i]=add(x,m[i+12]);if(!isfinite(v[i]))good=0;
 }
 if(fesetenv(&e))return GH_AT_BOUNDS;if(!good)return GH_AT_UNSUPPORTED;
 memcpy(out,v,sizeof(v));return GH_AT_OK;
}
static uint32_t seed=0x2147528u;
static uint32_t next(void){seed=seed*1664525u+1013904223u;return seed;}
static uint32_t bits(float x){uint32_t n;memcpy(&n,&x,4);return n;}
static void check(const float *matrix,const float *point,unsigned csr)
{
 float a[24],b[24],pa[4],pb[4];
 for(unsigned alias=0;alias<4;alias++){
  const unsigned offset=alias==3?1:0;
  memset(a,0xa5,sizeof(a));memcpy(a+offset,matrix,64);memcpy(b,a,sizeof(a));
  memcpy(pa,point,12);pa[3]=123;memcpy(pb,pa,sizeof(pa));
  float *oa=alias==1?a+1:alias==2?pa:a+20,*ob=alias==1?b+1:alias==2?pb:b+20;
  _mm_setcsr(csr);fenv_t before={0},expected_env={0},after={0};C(!fegetenv(&before));
  gh_scene_at_status expected=reference(a+offset,pa,oa);unsigned expected_csr=_mm_getcsr();
  C(!fegetenv(&expected_env)&&!fesetenv(&before));
  gh_scene_at_status actual=gh_scene_at_apply_world_001508d8(b+offset,pb,ob);
  C(actual==expected&&_mm_getcsr()==expected_csr);
  C(!fegetenv(&after)&&!memcmp(&expected_env,&after,sizeof(after)));
  C(!memcmp(a,b,sizeof(a))&&!memcmp(pa,pb,sizeof(pa)));
 }
}
typedef gh_scene_at_status (*point_fn)(const float*,const float*,float*);
static volatile uint32_t sink;
static LONG WINAPI trap_exit(EXCEPTION_POINTERS *info)
{ExitProcess(info->ExceptionRecord->ExceptionCode);}
static double bench(point_fn fn,unsigned count)
{
 const float m[16]={1,.25f,-.5f,0, -.125f,1,.5f,0, .5f,0,1,0, 4,8,12,1},p[3]={.5f,-2,3};float out[4];
 LARGE_INTEGER frequency,start,end;C(QueryPerformanceFrequency(&frequency)&&QueryPerformanceCounter(&start));
 for(unsigned i=0;i<count;i++){C(fn(m,p,out)==GH_AT_OK);sink^=bits(out[i&3u]);}
 C(QueryPerformanceCounter(&end));return (double)(end.QuadPart-start.QuadPart)/(double)frequency.QuadPart;
}
int main(int argc,char **argv)
{
 if(argc==2&&(!strcmp(argv[1],"--trap-ref")||!strcmp(argv[1],"--trap-opt"))){
  SetErrorMode(SEM_NOGPFAULTERRORBOX|SEM_FAILCRITICALERRORS);SetUnhandledExceptionFilter(trap_exit);
  float m[16]={0},p[3]={0},out[4]={1,2,3,4};
  uint32_t max=0x7f7fffff;memcpy(m,&max,4);memcpy(p,&max,4);memcpy(p+1,&max,4);
  max|=0x80000000u;memcpy(m+4,&max,4);
  _mm_setcsr((_mm_getcsr()|_MM_MASK_MASK)&~(_MM_MASK_INVALID|_MM_EXCEPT_MASK));
  return (!strcmp(argv[1],"--trap-ref")?reference:gh_scene_at_apply_world_001508d8)(m,p,out);
 }
 fenv_t saved;C(!fegetenv(&saved));const unsigned oldcsr=_mm_getcsr();
 const int rounding[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const uint32_t special[]={0,0x80000000u,1,0x80000001u,0x007fffffu,0x00800000u,0x7f7fffffu,0xff7fffffu,0x7f800000u,0xff800000u,0x7fc00001u,0x7f800001u};
 for(unsigned mode=0;mode<4;mode++){
  _mm_setcsr(oldcsr);C(!fesetround(rounding[mode]));unsigned base=_mm_getcsr()|_MM_MASK_MASK;
  for(unsigned denormal=0;denormal<4;denormal++)for(unsigned traps=0;traps<2;traps++){
   unsigned csr=(base&~(0x8040u|0x3fu))|(denormal&1?0x8000u:0)|(denormal&2?0x40u:0)|0x25u;
   if(traps)csr&=~(_MM_MASK_INVALID|_MM_MASK_DIV_ZERO);
   for(unsigned sample=0;sample<8192;sample++){
    float matrix[16],point[3];
    int nan_input=0;
    for(unsigned i=0;i<19;i++){
     uint32_t value=sample<64?special[(sample+i)%12]:sample<6144?
      ((next()&0x807fffffu)|((120u+next()%13u)<<23)):next();
     memcpy(i<16?matrix+i:point+i-16,&value,4);
     if((value&0x7f800000u)==0x7f800000u&&(value&0x007fffffu))nan_input=1;
    }
    /* Original unmasked invalid can trap on sNaN classification or finite
     * extreme arithmetic. Child modes separately compare that trap path. */
    if(traps&&(nan_input||sample>=6144))continue;
    check(matrix,point,(csr&~0x3fu)|(sample&0x3fu));
   }
  }
 }
 _mm_setcsr(oldcsr);C(!fesetenv(&saved));
 float m[16]={0},p[3]={0},out[4]={1,2,3,4};
 C(gh_scene_at_apply_world_001508d8(NULL,p,out)==GH_AT_ARGUMENT&&gh_scene_at_apply_world_001508d8(m,NULL,out)==GH_AT_ARGUMENT&&gh_scene_at_apply_world_001508d8(m,p,NULL)==GH_AT_ARGUMENT&&out[0]==1);
 puts("PASS point8192 masked +6080 bounded-unmasked x4round x4FTZ/DAZ x4alias/unaligned: exact status/bytes/x87+MXCSR, finite/negative-zero/subnormal/NaN/Inf/overflow and failure no-write");
 if(argc==2&&!strcmp(argv[1],"--bench"))for(unsigned trial=0;trial<5;trial++){
  double a=bench(reference,4000000),b=bench(gh_scene_at_apply_world_001508d8,4000000);
  printf("POINT_BENCH 4M trial%u reference%.9f optimized%.9f sink%08X\n",trial,a,b,(unsigned)sink);
 }
 C(!fesetenv(&saved));return 0;
}
