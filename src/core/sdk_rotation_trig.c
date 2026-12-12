/* Semantic reconstruction from patchedELF SDK30A5D0, no runtimeVU interpreter. */
#include "sdk_rotation_trig.h"
#include <math.h>
#include <float.h>
#include <fenv.h>
#include <string.h>
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
#endif
#if defined(__clang__)
#pragma clang fp contract(off)
#endif
static float bits(uint32_t n){float f;memcpy(&f,&n,4);return f;}
#if defined(__x86_64__) || defined(_M_X64)
static float mul(float a,float b){return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
static float add(float a,float b){return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
#else
static float mul(float a,float b){volatile float n=a*b;return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
#endif
static int normal(float n){
#if defined(__x86_64__) || defined(_M_X64)
 uint32_t raw;memcpy(&raw,&n,4);const uint32_t magnitude=raw&0x7fffffffu;
 /* Match the old DAZ comparison policy without an FP validation trap. */
 return magnitude<0x7f800000u&&(!magnitude||magnitude>=0x800000u||(_mm_getcsr()&0x40u));
#else
 return isfinite(n)&&(n==0||fabsf(n)>=FLT_MIN);
#endif
}
gh_actor_matrix_status gh_sdk_rotation_sincos_reference_0030a5d0(float theta,float*s,float*c,gh_static_transform_policy policy,uint32_t*f){
 if(!s||!c||s==c||!f)return GH_ACTOR_MATRIX_ARGUMENT;*f=0;
 if(policy!=GH_STATIC_BINARY32_REFERENCE||!normal(theta)){*f=0x30a5d0;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#if defined(__x86_64__) || defined(_M_X64)
 /* Pure SSE math: match feholdexcept + nearest without touching x87.
  * Preserve the caller's FTZ/DAZ policy and restore every MXCSR bit. */
 const unsigned saved=_mm_getcsr();
 _mm_setcsr((saved&~(_MM_EXCEPT_MASK|_MM_ROUND_MASK))|_MM_MASK_MASK);
#else
 fenv_t saved;if(feholdexcept(&saved)){*f=0x30a5d0;return GH_ACTOR_MATRIX_UNSUPPORTED;}if(fesetround(FE_TONEAREST)){fesetenv(&saved);*f=0x30a5d0;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 const uint32_t coeff[4]={0x362e9c14,0xb94fb21f,0x3c08873e,0xbe2aaaa4};
 /* The axis wrapper subtracts from pi/2 without wrapping. Original EST
  * start angle and random variation can exceed pi before the first Move. */
 float t=theta<0?add(bits(0x3fc90fdb),theta):add(bits(0x3fc90fdb),-theta),square=mul(t,t),v[4];
 /* ActualmaskedVF8 lanes produce t^9,t^7,t^5,t^3 respectively. */
 for(unsigned i=0;i<4;i++)v[i]=mul(mul(bits(coeff[i]),t),square);
 for(unsigned i=0;i<3;i++)v[i]=mul(v[i],square);float polynomial=add(t,v[3]);
 for(unsigned i=0;i<2;i++)v[i]=mul(v[i],square);polynomial=add(polynomial,v[2]);
 v[0]=mul(v[0],square);polynomial=add(polynomial,v[1]);polynomial=add(polynomial,v[0]);
 float radicand=add(1,-mul(polynomial,polynomial)),sine=0;
 gh_actor_matrix_status status=GH_ACTOR_MATRIX_OK;
 if(!normal(polynomial)||!normal(radicand)){status=GH_ACTOR_MATRIX_UNSUPPORTED;*f=0x30a5d0;}
 else {
#if defined(__x86_64__) || defined(_M_X64)
 sine=_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fabsf(radicand))));
#else
 sine=sqrtf(fabsf(radicand));
#endif
 if(theta<0)sine=-sine;if(!normal(sine)){status=GH_ACTOR_MATRIX_UNSUPPORTED;*f=0x30a5d0;}}
#if defined(__x86_64__) || defined(_M_X64)
 _mm_setcsr(saved);
#else
 if(fesetenv(&saved)){*f=0x30a5d0;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 if(!status){*s=sine;*c=polynomial;}return status;
}
