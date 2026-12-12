/*147A48/147728/147B60/147BF8/SDK30A650/700/7B8/870.*/
#include "game_actor_matrix.h"
#include "id_layout_rotation.h"
#include "sdk_rotation_trig.h"
#include <string.h>
#include <math.h>
#include <float.h>
#include <fenv.h>
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
#endif
#if !defined(__x86_64__) && !defined(_M_X64)
static float mul(float a,float b){volatile float n=a*b;return n;}
#endif
#if defined(__x86_64__) || defined(_M_X64)
static float add(float a,float b){return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
#else
static float add(float a,float b){volatile float n=a+b;return n;}
#endif
static int normal(float f){
#if defined(__x86_64__) || defined(_M_X64)
 uint32_t raw;memcpy(&raw,&f,4);const uint32_t magnitude=raw&0x7fffffffu;
 /* Preserve legacy DAZ acceptance, but classify before any FP operation. */
 return magnitude<0x7f800000u&&(!magnitude||magnitude>=0x800000u||(_mm_getcsr()&0x40u));
#else
 return isfinite(f)&&(f==0||fabsf(f)>=FLT_MIN);
#endif
}
static void identity(float*m){memset(m,0,64);for(unsigned j=0;j<4;j++)m[j*5]=1;}
/* Four independent rows share each binary32 operand. Keep the original
 * multiply/add sequence in every lane; never fuse or reassociate the dot. */
#if defined(__clang__)
#pragma clang fp contract(off)
#endif
static void product(float*out,const float*a,const float*b){
 float m[16];
#if defined(__x86_64__) || defined(_M_X64)
 const __m128 a0=_mm_loadu_ps(a),a1=_mm_loadu_ps(a+4),a2=_mm_loadu_ps(a+8),a3=_mm_loadu_ps(a+12);
 for(unsigned col=0;col<4;col++){
  __m128 n=_mm_mul_ps(a0,_mm_set1_ps(b[col*4]));
  n=_mm_add_ps(n,_mm_mul_ps(a1,_mm_set1_ps(b[col*4+1])));
  n=_mm_add_ps(n,_mm_mul_ps(a2,_mm_set1_ps(b[col*4+2])));
  n=_mm_add_ps(n,_mm_mul_ps(a3,_mm_set1_ps(b[col*4+3])));
  _mm_storeu_ps(m+col*4,n);
 }
#else
 for(unsigned col=0;col<4;col++)for(unsigned row=0;row<4;row++){
  float n=mul(a[row],b[col*4]);n=add(n,mul(a[4+row],b[col*4+1]));
  n=add(n,mul(a[8+row],b[col*4+2]));m[col*4+row]=add(n,mul(a[12+row],b[col*4+3]));
 }
#endif
 memcpy(out,m,64);
}

static gh_actor_matrix_status rotation_body(const float*angle,unsigned mode,float rotation[16],uint32_t*f){identity(rotation);static const unsigned orders[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
 if(mode<6)for(unsigned step=0;step<3;step++){unsigned axis=orders[mode][step];float sine,cosine;if(gh_sdk_rotation_sincos_reference_0030a5d0(angle[axis],&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,f))return GH_ACTOR_MATRIX_UNSUPPORTED;float r[16];identity(r);if(axis==0){r[5]=r[10]=cosine;r[6]=sine;r[9]=add(0,-sine);}else if(axis==1){r[0]=r[10]=cosine;r[2]=add(0,-sine);r[8]=sine;}else{r[0]=r[5]=cosine;r[1]=sine;r[4]=add(0,-sine);}product(rotation,r,rotation);}return GH_ACTOR_MATRIX_OK;}
gh_actor_matrix_status gh_actor_matrix_compose_00147a48(const float*p,const float*angle,const float*scale,unsigned mode,float*out,gh_static_transform_policy policy,uint32_t*f){if(!p||!angle||!scale||!out||!f)return GH_ACTOR_MATRIX_ARGUMENT;*f=0;if(policy!=GH_STATIC_BINARY32_REFERENCE){*f=0x147a48;return GH_ACTOR_MATRIX_UNSUPPORTED;}for(unsigned j=0;j<3;j++)if(!normal(p[j])||!normal(scale[j])||(mode<6&&!normal(angle[j]))){*f=0x147728;return GH_ACTOR_MATRIX_UNSUPPORTED;}

#if defined(__x86_64__) || defined(_M_X64)
 /* This entire call tree is pure SSE math, with no user callbacks. Match
  * the original nearest scope while preserving all other MXCSR controls. */
 const unsigned saved=_mm_getcsr();_mm_setcsr(saved&~_MM_ROUND_MASK);
#else
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST)){*f=0x147a48;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 float rotation[16];identity(rotation);gh_actor_matrix_status result=GH_ACTOR_MATRIX_OK;result=rotation_body(angle,mode,rotation,f);
 float m[16],translation[16],scaling[16];identity(translation);identity(scaling);memcpy(translation+12,p,12);for(unsigned j=0;j<3;j++)scaling[j*5]=scale[j];if(!result){product(m,translation,rotation);product(m,m,scaling);for(unsigned j=0;j<16;j++)if(!normal(m[j])){*f=0x30a2e0;result=GH_ACTOR_MATRIX_UNSUPPORTED;break;}}
#if defined(__x86_64__) || defined(_M_X64)
 _mm_setcsr(saved);
#else
 if(fesetenv(&saved)){*f=0x147a48;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 if(!result)memcpy(out,m,64);return result;
}
gh_actor_matrix_status gh_actor_euler_adjust_001f7da0(const float*in,float*out,gh_static_transform_policy policy,uint32_t*f){if(!in||!out||!f)return GH_ACTOR_MATRIX_ARGUMENT;*f=0;if(policy!=GH_STATIC_BINARY32_REFERENCE){*f=0x1f7da0;return GH_ACTOR_MATRIX_UNSUPPORTED;}float n[4];memcpy(n,in,16);for(unsigned j=0;j<3;j++)if(gh_id_angle_reference_001f7d48(in[j],n+j)){*f=0x1f7da0;return GH_ACTOR_MATRIX_UNSUPPORTED;}memcpy(out,n,16);return GH_ACTOR_MATRIX_OK;}

gh_actor_matrix_status gh_actor_matrix_rotation_00147728(const float*angle,unsigned mode,float*out,gh_static_transform_policy policy,uint32_t*f){if(!angle||!out||!f)return GH_ACTOR_MATRIX_ARGUMENT;*f=0;if(policy!=GH_STATIC_BINARY32_REFERENCE){*f=0x147728;return GH_ACTOR_MATRIX_UNSUPPORTED;}if(mode<6)for(unsigned k=0;k<3;k++)if(!normal(angle[k])){*f=0x147728;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#if defined(__x86_64__) || defined(_M_X64)
 const unsigned saved=_mm_getcsr();_mm_setcsr(saved&~_MM_ROUND_MASK);
#else
 fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST)){*f=0x147728;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 float m[16];gh_actor_matrix_status result=rotation_body(angle,mode,m,f);
#if defined(__x86_64__) || defined(_M_X64)
 _mm_setcsr(saved);
#else
 if(fesetenv(&saved)){*f=0x147728;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 if(!result)memcpy(out,m,64);return result;}

gh_actor_matrix_status gh_actor_matrix_product_00147548(const float *a,const float *b,
 float *out,gh_static_transform_policy policy,uint32_t *f)
{
 if(!a||!b||!out||!f)return GH_ACTOR_MATRIX_ARGUMENT;
 *f=0;
 if(policy!=GH_STATIC_BINARY32_REFERENCE){*f=0x147548;return GH_ACTOR_MATRIX_UNSUPPORTED;}
 float first[16],second[16];
 for(unsigned k=0;k<16;k++){
  /* Classify from binary32 storage before the first FP operation. This
   * also avoids raising host exceptions for signalling NaNs/denormals. */
  uint32_t x,y;memcpy(&x,a+k,4);memcpy(&y,b+k,4);
  const uint32_t exponent=0x7f800000u;
  if((x&exponent)==exponent||(y&exponent)==exponent){*f=0x30a2e0;return GH_ACTOR_MATRIX_UNSUPPORTED;}
  if(!(x&exponent))x&=0x80000000u;
  if(!(y&exponent))y&=0x80000000u;
  memcpy(first+k,&x,4);memcpy(second+k,&y,4);
 }
#if defined(__x86_64__) || defined(_M_X64)
 /* product() uses SSE exclusively. Mask traps and select round-to-nearest
  * with gradual underflow. Do not touch x87 or the host's saved flags. */
 const unsigned saved=_mm_getcsr();
 _mm_setcsr(_MM_MASK_MASK);
#else
 fenv_t saved;
 if(feholdexcept(&saved)){*f=0x147548;return GH_ACTOR_MATRIX_UNSUPPORTED;}
 if(fesetround(FE_TONEAREST)){fesetenv(&saved);*f=0x147548;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 float matrix[16];
 product(matrix,first,second);
 gh_actor_matrix_status status=GH_ACTOR_MATRIX_OK;
 for(unsigned k=0;k<16;k++){
  if(!normal(matrix[k])){*f=0x30a2e0;status=GH_ACTOR_MATRIX_UNSUPPORTED;break;}
 }
#if defined(__x86_64__) || defined(_M_X64)
 _mm_setcsr(saved);
#else
 if(fesetenv(&saved)){*f=0x147548;return GH_ACTOR_MATRIX_UNSUPPORTED;}
#endif
 if(!status)memcpy(out,matrix,64);
 return status;
}
