#include "game_actor_matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#include <float.h>
#include <time.h>
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
#endif
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t bits(float f){uint32_t n;memcpy(&n,&f,4);return n;}
static void rotate(long double*v,unsigned axis,long double a){unsigned i=(axis+1)%3,j=(axis+2)%3;long double x=v[i],y=v[j];v[i]=cosl(a)*x-sinl(a)*y;v[j]=sinl(a)*x+cosl(a)*y;}

static uint32_t matrix_word(uint32_t *state){*state=*state*1664525u+1013904223u;return *state;}
static void scalar_product(float *out,const float *a,const float *b){
 for(unsigned c=0;c<4;c++)for(unsigned r=0;r<4;r++){
  volatile float m0=a[r]*b[4*c],m1=a[4+r]*b[4*c+1],m2=a[8+r]*b[4*c+2],m3=a[12+r]*b[4*c+3];
  volatile float s0=m0+m1,s1=s0+m2,s2=s1+m3;out[4*c+r]=s2;
 }
}
static void matrix_product_differential(void){
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint32_t state=0x214750u;
 for(unsigned trial=0;trial<8192;trial++){
  float a[16],b[16],first[16],second[16],expected[16],out[16],left[16],right[16];
  for(unsigned k=0;k<32;k++){
   uint32_t u=matrix_word(&state),word=(u&0x807fffffu)|((uint32_t)(47+(u>>24)%161)<<23);
   if((trial+k)%11==0)word=u&0x80000000u;
   if((trial+k)%23==0)word=(u&0x807fffffu); /* Signed zero/subnormal operand flush domain. */
   if((trial+k)%97==0)word=(u&0x80000000u)|0x7f7fffffu;
   memcpy(k<16?a+k:b+k-16,&word,4);
  }
  if(trial<4)for(unsigned k=0;k<16;k++){a[k]=trial&1?-0.0f:0.0f;b[k]=trial&2?-1.0f:1.0f;}
  if(trial==4)for(unsigned k=0;k<16;k++){a[k]=FLT_MIN;b[k]=.125f;}
  for(unsigned k=0;k<16;k++){first[k]=fabsf(a[k])<FLT_MIN?copysignf(0,a[k]):a[k];second[k]=fabsf(b[k])<FLT_MIN?copysignf(0,b[k]):b[k];}
  C(!fesetround(FE_TONEAREST));scalar_product(expected,first,second);int valid=1;
  for(unsigned k=0;k<16;k++)valid&=isfinite(expected[k])&&(expected[k]==0||fabsf(expected[k])>=FLT_MIN);
  const int exception_flags=trial&1?FE_DIVBYZERO:FE_ALL_EXCEPT;
  C(!fesetround(modes[trial%4])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(exception_flags));
  for(unsigned k=0;k<16;k++)out[k]=123;memcpy(left,a,64);memcpy(right,b,64);
#if defined(__x86_64__) || defined(_M_X64)
  const unsigned csr=_mm_getcsr();
  const unsigned requested=csr|((trial&4u)?_MM_FLUSH_ZERO_MASK:0u);
  _mm_setcsr(requested);
#endif
  uint32_t pc=0;gh_actor_matrix_status result=gh_actor_matrix_product_00147548(a,b,out,GH_STATIC_BINARY32_REFERENCE,&pc);
#if defined(__x86_64__) || defined(_M_X64)
  C(_mm_getcsr()==requested);
  _mm_setcsr(csr);
#endif
  if(valid){C(!result&&!pc&&!memcmp(expected,out,64));
   C(!gh_actor_matrix_product_00147548(left,b,left,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(expected,left,64));
   C(!gh_actor_matrix_product_00147548(a,right,right,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(expected,right,64));
  }else{C(result==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x30a2e0);for(unsigned k=0;k<16;k++)C(out[k]==123);}
  C(fegetround()==modes[trial%4]&&fetestexcept(FE_ALL_EXCEPT)==exception_flags);
 }
 C(!fesetround(FE_TONEAREST));puts("PASS 8192 scalar binary32 bitwise products: signed zero, operand subnormals, extremes, atomic rejection, both aliases and4FEnv");
}
static void matrix_hot_benchmark(void){
 if(!getenv("GODHAND_MATRIX_HOT_BENCH"))return;
 float a[16],b[16],out[16];for(unsigned k=0;k<16;k++){a[k]=(float)((int)k-8)*.125f;b[k]=(float)((int)(k%5)-2)*.25f;}
 volatile uint32_t checksum=0;const clock_t start=clock();uint32_t pc=0;
 for(unsigned i=0;i<4000000;i++){C(!gh_actor_matrix_product_00147548(a,b,out,GH_STATIC_BINARY32_REFERENCE,&pc));checksum+=bits(out[i&15]);}
 printf("MATRIX_HOT_BENCH iterations4000000 seconds%.6f checksum%08X\n",(double)(clock()-start)/CLOCKS_PER_SEC,(unsigned)checksum);
}

#include "actor_math_environment_fixture.inc"
static void rotation_corpus(void){
 const char *path=getenv("GODHAND_ROTATION_CORPUS");FILE *out=path?fopen(path,"wb"):NULL;C(!path||out);
 uint64_t hash=UINT64_C(1469598103934665603);uint32_t random=23456;fenv_t saved;C(!fegetenv(&saved));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned i=0;i<8192;i++){
  C(!fesetround(modes[i&3]));float p[3],a[3],scale[3],matrix[16];
  for(unsigned k=0;k<3;k++){random=random*1664525u+1013904223u;p[k]=(float)((int)(random&255)-128)*.125f;
   a[k]=(float)((int)((random>>8)&1023)-512)*.03125f;scale[k]=(float)((int)((random>>18)&31)-16)*.125f;}
  if(i%127==0)memset(a,0,sizeof(a));
  for(unsigned kind=0;kind<2;kind++){
   for(unsigned k=0;k<16;k++)matrix[k]=123;uint32_t pc=0;
   unsigned status=kind?gh_actor_matrix_compose_00147a48(p,a,scale,i%7,matrix,GH_STATIC_BINARY32_REFERENCE,&pc):
    gh_actor_matrix_rotation_00147728(a,i%7,matrix,GH_STATIC_BINARY32_REFERENCE,&pc);
   uint32_t words[18]={status,pc};for(unsigned k=0;k<16;k++)words[k+2]=bits(matrix[k]);
   for(unsigned k=0;k<18;k++)for(unsigned byte=0;byte<4;byte++){hash^=(words[k]>>(byte*8))&255;hash*=UINT64_C(1099511628211);}
   if(out)C(fwrite(words,sizeof(words),1,out)==1);
  }
 }
 if(out)C(!fclose(out));C(!fesetenv(&saved));C(hash==UINT64_C(0xc755f980af7dba1f));printf("ROTATION_CORPUS8192 %016llX\n",(unsigned long long)hash);
}
static void rotation_hot_benchmark(void){
 if(!getenv("GODHAND_ROTATION_HOT_BENCH"))return;
 const float p[3]={2,-4,8},a[3]={.25f,-1,.5f},scale[3]={2,.5f,-4};float out[16];uint32_t pc=0;volatile uint32_t checksum=0;
 for(unsigned kind=0;kind<2;kind++){
  clock_t start=clock();
  for(unsigned i=0;i<4000000;i++){
   if(kind)C(!gh_actor_matrix_compose_00147a48(p,a,scale,i%6,out,GH_STATIC_BINARY32_REFERENCE,&pc));
   else C(!gh_actor_matrix_rotation_00147728(a,i%6,out,GH_STATIC_BINARY32_REFERENCE,&pc));
   checksum+=bits(out[i&15]);
  }
  printf("ROTATION_HOT_BENCH kind%u iterations4000000 seconds%.6f checksum%08X\n",kind,(double)(clock()-start)/CLOCKS_PER_SEC,(unsigned)checksum);
 }
}
int main(void){C(!actor_math_environment_contract());rotation_corpus();rotation_hot_benchmark();matrix_product_differential();matrix_hot_benchmark();const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const unsigned order[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};float p[3]={2,-4,8},a[3]={.25f,-1,.5f},scale[3]={2,.5f,-4},m[16],golden[7][16];uint32_t f;unsigned checked=0;
 for(unsigned rounding=0;rounding<4;rounding++){C(!fesetround(modes[rounding])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));for(unsigned mode=0;mode<7;mode++){C(!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_actor_matrix_compose_00147a48(p,a,scale,mode,m,GH_STATIC_BINARY32_REFERENCE,&f)&&!f);C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);if(!rounding)memcpy(golden[mode],m,sizeof(m));else C(!memcmp(golden[mode],m,sizeof(m)));
 // Independent highprecision point rotation (Rodrigues in axis planes), no
 // matrix multiplication or original polynomial mirrored in this oracle.
 for(unsigned test=0;test<8;test++){long double v[3]={(test&1)?1.5L:-.5L,(test&2)?2.L:-1.L,(test&4)?.25L:-2.L},o[3];for(unsigned k=0;k<3;k++){o[k]=v[k];v[k]*=scale[k];}if(mode<6)for(unsigned s=0;s<3;s++)rotate(v,order[mode][s],a[order[mode][s]]);for(unsigned k=0;k<3;k++){v[k]+=p[k];long double got=(long double)m[k]*o[0]+(long double)m[4+k]*o[1]+(long double)m[8+k]*o[2]+m[12+k];C(fabsl(got-v[k])<.00005L);checked++;}}
 }
 // Captured offline original VU scalar polynomial vectors, propagated through
 // real SDK Y-axis construction; exactbits distinguish libc trig substitution.
 C(!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));float z[3]={0,0,0},yaw[3]={0,.25f,0},unit[3]={1,1,1};C(!gh_actor_matrix_compose_00147a48(z,yaw,unit,0,m,GH_STATIC_BINARY32_REFERENCE,&f));float pure[16];C(!gh_actor_matrix_rotation_00147728(yaw,0,pure,GH_STATIC_BINARY32_REFERENCE,&f));C(!memcmp(pure,m,64));C(bits(m[0])==0x3f780aa6&&bits(m[2])==0xbe7d5767&&bits(m[8])==0x3e7d5767&&bits(m[10])==0x3f780aa6);
 float raw[4]={7,-7,0,123},wrapped[4];C(!gh_actor_euler_adjust_001f7da0(raw,wrapped,GH_STATIC_BINARY32_REFERENCE,&f)&&wrapped[3]==123&&wrapped[0]>0&&wrapped[0]<1&&wrapped[1]<0&&wrapped[1]>-1&&wrapped[2]==0);C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 float before[16];for(unsigned k=0;k<16;k++)m[k]=before[k]=123;a[1]=1000;C(gh_actor_matrix_compose_00147a48(p,a,scale,0,m,GH_STATIC_BINARY32_REFERENCE,&f)==GH_ACTOR_MATRIX_UNSUPPORTED&&f==0x30a5d0&&!memcmp(before,m,sizeof(m)));a[1]=-1;C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
 }
 for(unsigned rounding=0;rounding<4;rounding++){float a[16],b[16],m[16],before[16];for(unsigned i=0;i<16;i++){a[i]=(float)((int)i-8)*.125f;b[i]=(float)((int)(i%5)-2)*.25f;m[i]=before[i]=123;}C(!fesetround(modes[rounding])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));uint32_t pc;C(!gh_actor_matrix_product_00147548(a,b,m,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc);C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned c=0;c<4;c++)for(unsigned r=0;r<4;r++){long double expected=0;for(unsigned k=0;k<4;k++)expected+=(long double)a[k*4+r]*b[c*4+k];C((long double)m[c*4+r]==expected);}float alias[16];memcpy(alias,a,64);C(!gh_actor_matrix_product_00147548(alias,b,alias,GH_STATIC_BINARY32_REFERENCE,&pc)&&!memcmp(alias,m,64));uint32_t nan=0x7fc00000;memcpy(a+5,&nan,4);C(gh_actor_matrix_product_00147548(a,b,before,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x30a2e0);for(unsigned k=0;k<16;k++)C(before[k]==123);C(fegetround()==modes[rounding]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}
 C(!fesetround(FE_TONEAREST));printf("PASS %u independentlongdouble point coordinates, all6 SDKorders/nonuniformnegativeScale/bitgoldenYaw/defaultidentity/atomicout/4FEnv; binary32reference notEEbitexact\n",checked);return 0;}
