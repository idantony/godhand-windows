#include "game_scene_at_geometry.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
#endif
#if defined(__clang__)
#pragma clang fp contract(off)
#endif
static float number(const uint8_t*p){float x;memcpy(&x,p,4);return x;}
static float add(float a,float b){volatile float x=a+b;return x;}
static float sub(float a,float b){volatile float x=a-b;return x;}
static float mul(float a,float b){volatile float x=a*b;return x;}
static int begin(fenv_t*e){if(feholdexcept(e))return 0;if(fesetround(FE_TONEAREST)){(void)fesetenv(e);return 0;}return 1;}
gh_scene_at_status gh_scene_at_apply_world_001508d8(const float*m,const float*p,float*out){
 if(!m||!p||!out)return GH_AT_ARGUMENT;
 for(unsigned i=0;i<16;i++)if(!isfinite(m[i]))return GH_AT_UNSUPPORTED;
 for(unsigned i=0;i<3;i++)if(!isfinite(p[i]))return GH_AT_UNSUPPORTED;
#if defined(__x86_64__) || defined(_M_X64)
 /* The four rows are independent SSE lanes, preserving each original
  * mul/add rounding and the caller's FTZ/DAZ. No x87 work or callback occurs.
  * Restore every MXCSR bit, including original exception flags/trap masks. */
 const unsigned saved=_mm_getcsr();
 if((saved&_MM_MASK_MASK)==_MM_MASK_MASK){
 _mm_setcsr((saved&~(_MM_ROUND_MASK|_MM_EXCEPT_MASK))|_MM_MASK_MASK);
 __m128 value=_mm_mul_ps(_mm_loadu_ps(m),_mm_set1_ps(p[0]));
 value=_mm_add_ps(value,_mm_mul_ps(_mm_loadu_ps(m+4),_mm_set1_ps(p[1])));
 value=_mm_add_ps(value,_mm_mul_ps(_mm_loadu_ps(m+8),_mm_set1_ps(p[2])));
 value=_mm_add_ps(value,_mm_loadu_ps(m+12));
 float v[4];_mm_storeu_ps(v,value);
 _mm_setcsr(saved);
 for(unsigned i=0;i<4;i++){uint32_t bits;memcpy(&bits,v+i,4);if((bits&0x7f800000u)==0x7f800000u)return GH_AT_UNSUPPORTED;}
 memcpy(out,v,sizeof(v));return GH_AT_OK;
 }
#endif
 /* Preserve the original unmasked-exception path and non-x64 fallback. */
 fenv_t e;if(!begin(&e))return GH_AT_BOUNDS;
 float v[4];int good=1;for(unsigned i=0;i<4;i++){float x=mul(m[i],p[0]);x=add(x,mul(m[4+i],p[1]));x=add(x,mul(m[8+i],p[2]));v[i]=add(x,m[i+12]);if(!isfinite(v[i]))good=0;}
 if(fesetenv(&e))return GH_AT_BOUNDS;if(!good)return GH_AT_UNSUPPORTED;
 memcpy(out,v,sizeof(v));return GH_AT_OK;
}

static int quad(const uint8_t*s,const float*p){float ax=number(s+0),az=number(s+4),dx=sub(p[0],ax),dz=sub(p[2],az),bx=sub(number(s+8),ax),bz=sub(number(s+12),az),cx=sub(number(s+16),ax),cz=sub(number(s+20),az),ex=sub(number(s+24),ax),ez=sub(number(s+28),az);return mul(bx,dz)<=mul(bz,dx)&&mul(ez,dx)<=mul(ex,dz)&&mul(sub(bz,cz),sub(dx,cx))<=mul(sub(bx,cx),sub(dz,cz))&&mul(sub(ex,cx),sub(dz,cz))<=mul(sub(ez,cz),sub(dx,cx));}

/* 2C0A98 takes a different layout from 1F83E8. Its vertical bounds
 * are absolute and the radius includes points on the boundary. */
gh_scene_at_status gh_scene_at_volume_contains_002c0a98(const uint8_t *s,const float *p,int active_only,int *out)
{
 if(!s||!p||!out)return GH_AT_ARGUMENT;
 const unsigned shape=s[0x29]&6;
 if((active_only==1&&!(s[0x29]&1))||shape==6){*out=0;return GH_AT_OK;}
 for(unsigned i=0;i<3;i++)if(!isfinite(p[i]))return GH_AT_UNSUPPORTED;
 for(unsigned i=0;i<(shape?12u:32u);i+=4)if(!isfinite(number(s+i)))return GH_AT_UNSUPPORTED;
 const float lower=number(s+0x20);
 if(!isfinite(lower)||(shape!=4&&!isfinite(number(s+0x24))))return GH_AT_UNSUPPORTED;
 fenv_t env;if(!begin(&env))return GH_AT_BOUNDS;
 int inside=0;
 if(shape==4||(p[1]>=lower&&p[1]<=number(s+0x24))){
  if(!shape)inside=quad(s,p);
  else{
   const float dx=sub(p[0],number(s)),dz=sub(p[2],number(s+4));
   float d=mul(dx,dx);
   if(shape==4){const float dy=sub(p[1],lower);d=add(d,mul(dy,dy));}
   inside=sqrtf(add(d,mul(dz,dz)))<=number(s+8);
  }
 }
 if(fesetenv(&env))return GH_AT_BOUNDS;
 *out=inside;return GH_AT_OK;
}
gh_scene_at_status gh_scene_at_region_contains_001f83e8(const uint8_t*s,const float*p,int*out){if(!s||!p||!out)return GH_AT_ARGUMENT;if(s[1]!=1&&s[1]!=2){*out=0;return GH_AT_OK;}for(unsigned i=0;i<3;i++)if(!isfinite(p[i]))return GH_AT_UNSUPPORTED;for(unsigned i=4;i<0x30;i+=4)if(!isfinite(number(s+i)))return GH_AT_UNSUPPORTED;fenv_t env;if(!begin(&env))return GH_AT_BOUNDS;float base=number(s+4),height=number(s+8);int inside=0;if(base<=p[1]&&p[1]<=add(base,height)){if(s[1]==1)inside=quad(s+0x10,p);else{float dx=sub(p[0],number(s+0x10)),dz=sub(p[2],number(s+0x14));inside=sqrtf(add(mul(dx,dx),mul(dz,dz)))<number(s+0xc);}}if(fesetenv(&env))return GH_AT_BOUNDS;*out=inside;return GH_AT_OK;}
