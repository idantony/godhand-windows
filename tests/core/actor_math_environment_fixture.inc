/* No callbacks are reachable from these APIs. The host's x87 state and
 * every MXCSR bit must survive their success and rejection paths. */
#include "sdk_rotation_trig.h"
#include "game_actor_matrix.h"
#include "id_layout_rotation.h"
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
static void actor_math_x87(uint16_t *control,uint16_t *status){
 __asm__ volatile("fnstcw %0":"=m"(*control));
 __asm__ volatile("fnstsw %0":"=m"(*status));
}
#endif
static int actor_math_environment_contract(void){
#if defined(__x86_64__) || defined(_M_X64)
 fenv_t saved;C(!fegetenv(&saved));C(!fesetround(FE_DOWNWARD));
 uint16_t control,status;actor_math_x87(&control,&status);
 for(unsigned round=0;round<4;round++)for(unsigned denorm=0;denorm<4;denorm++){
  const unsigned state=_MM_MASK_MASK|_MM_EXCEPT_MASK|(round<<13)|((denorm&1)?0x40u:0)|((denorm&2)?_MM_FLUSH_ZERO_MASK:0);
  for(unsigned traps=0;traps<2;traps++){
   const unsigned trig_state=state&~(traps?(_MM_MASK_INVALID|_MM_MASK_OVERFLOW|_MM_MASK_UNDERFLOW|_MM_MASK_INEXACT):0u);
   _mm_setcsr(trig_state);float sine=123,cosine=123;uint32_t pc=0;
   C(!gh_sdk_rotation_sincos_reference_0030a5d0(.25f,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc);
   C(_mm_getcsr()==trig_state);
   C(gh_sdk_rotation_sincos_reference_0030a5d0(1000,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x30a5d0);
   C(_mm_getcsr()==trig_state);
  }
  _mm_setcsr(state);uint32_t subnormal_bits=1;float subnormal;memcpy(&subnormal,&subnormal_bits,4);
  float adjusted=123;C(!gh_id_angle_reference_001f7d48(.25f,&adjusted)&&adjusted==.25f&&_mm_getcsr()==state);
  adjusted=123;C(gh_id_angle_reference_001f7d48(1e20f,&adjusted)==GH_ID_UNSUPPORTED&&adjusted==123&&_mm_getcsr()==state);
  adjusted=123;C(gh_id_angle_reference_001f7d48(subnormal,&adjusted)==GH_ID_UNSUPPORTED&&adjusted==123&&_mm_getcsr()==state);
  float ss=123,cc=123;uint32_t sub_pc=0;
  gh_actor_matrix_status sub_status=gh_sdk_rotation_sincos_reference_0030a5d0(subnormal,&ss,&cc,GH_STATIC_BINARY32_REFERENCE,&sub_pc);
  C(_mm_getcsr()==state);
  if(denorm&1)C(!sub_status&&!sub_pc);else C(sub_status==GH_ACTOR_MATRIX_UNSUPPORTED&&sub_pc==0x30a5d0&&ss==123&&cc==123);
  _mm_setcsr(state);const float p[3]={2,-4,8},angle[3]={.25f,-1,.5f},scale[3]={2,.5f,-4},bad[3]={.25f,1000,.5f};float matrix[16];uint32_t pc=0;
  C(!gh_actor_matrix_rotation_00147728(angle,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc&&_mm_getcsr()==state);
  C(!gh_actor_matrix_compose_00147a48(p,angle,scale,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc&&_mm_getcsr()==state);
  for(unsigned k=0;k<16;k++)matrix[k]=123;
  C(gh_actor_matrix_rotation_00147728(bad,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x30a5d0&&_mm_getcsr()==state);
  for(unsigned k=0;k<16;k++)C(matrix[k]==123);
  C(gh_actor_matrix_compose_00147a48(p,bad,scale,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x30a5d0&&_mm_getcsr()==state);
  for(unsigned k=0;k<16;k++)C(matrix[k]==123);
  const float bad_position[3]={subnormal,0,0};
  gh_actor_matrix_status position_status=gh_actor_matrix_compose_00147a48(bad_position,angle,scale,0,matrix,GH_STATIC_BINARY32_REFERENCE,&pc);
  C(_mm_getcsr()==state);
  if(denorm&1)C(!position_status&&!pc);else C(position_status==GH_ACTOR_MATRIX_UNSUPPORTED&&pc==0x147728);
  uint16_t after_control,after_status;actor_math_x87(&after_control,&after_status);C(after_control==control&&after_status==status);
 }
 C(!fesetenv(&saved));puts("PASS pure-math SSE scopes preserve all MXCSR bits and x87 control/status across4rounds/4FTZ-DAZ/trig trap masks, success/rejection and atomic outputs");
#endif
 return 0;
}
