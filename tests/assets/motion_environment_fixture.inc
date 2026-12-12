/* Sampling has no host callbacks. Preserve the complete caller environment,
 * including deliberately different x87/SSE rounding, on every result arm. */
#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>
static void motion_environment_contract(const gh_motion_view *real)
{
 fenv_t saved;C(!fegetenv(&saved)&&!fesetround(FE_DOWNWARD)&&!feraiseexcept(FE_DIVBYZERO));
 uint16_t control,status;__asm__ volatile("fnstcw %0":"=m"(control));__asm__ volatile("fnstsw %0":"=m"(status));
 for(unsigned env=0;env<16;env++){
  const unsigned csr=_MM_MASK_MASK|_MM_EXCEPT_MASK|((env&3)<<13)|((env&4)?0x40u:0)|((env&8)?_MM_FLUSH_ZERO_MASK:0);
  for(unsigned arm=0;arm<5;arm++){
   _mm_setcsr(csr);gh_motion_view view=*real;float out=123;gh_motion_cache cache,before;uint32_t pc=0x123;
   memset(&cache,0xa5,sizeof(cache));before=cache;
   if(arm==2)view.size=view.offset+8; /* Valid call, truncated track. */
   const gh_motion_status result=gh_motion_sample_reference(&view,arm==3?80:0,arm==1?-.5f:arm==4?(float)(view.frames-1):2.5f,&out,&cache,&pc);
   C(_mm_getcsr()==csr);
   if(!arm||arm==4)C(!result&&!pc&&isfinite(out)&&cache.method==1);
   else C(result==(arm==1?GH_MOTION_ARGUMENT:arm==2?GH_MOTION_BOUNDS:GH_MOTION_UNSUPPORTED)&&
          pc==(arm==1?0x123u:arm==2?0u:0x3bd910u)&&out==123&&!memcmp(&cache,&before,sizeof(cache)));
   uint16_t cw,sw;__asm__ volatile("fnstcw %0":"=m"(cw));__asm__ volatile("fnstsw %0":"=m"(sw));C(cw==control&&sw==status);
  }
 }
 C(!fesetenv(&saved));puts("PASS scalar motion sampling preserves complete MXCSR/x87 across4rounds/4FTZ-DAZ, success/argument/bounds/sentinel and atomic output/cache");
}
#else
static void motion_environment_contract(const gh_motion_view *real){(void)real;}
#endif
