#ifndef GH_NATIVE_EFFECT_SPRITE_H
#define GH_NATIVE_EFFECT_SPRITE_H
#include <stdint.h>
#include <math.h>
/* 2EC398 uses the head Q for the whole trail. Older points can have Z
 * above 0xffff. Preserve XYZF's 24 bits through interpolation, then let
 * the renderer apply its Z16 target conversion at the pixel. */
static inline int gh_native_trail_depth_fixed4(uint32_t z,int32_t *fixed4)
{
    if(!fixed4||z>0xffffffu)return 0;
    *fixed4=(int32_t)(z<<4);
    return 1;
}
/* The 2F02B8 projected fan uses the original per-corner depth. The
 * unprojected 3C00 copy and the impact pass use a fixed screen plane. */
static inline int gh_native_warp_depth_fixed4(uint32_t z,int projected,int32_t *fixed4)
{
    if(!projected&&z!=0xfff0u)return 0;
    return gh_native_trail_depth_fixed4(z,fixed4);
}
/* Equal positiveQ is an affine fan: divide ST uniformly once and pass
 * Q1 to the existing capture sampler. Keep the renderer's numeric bounds. */
static inline int gh_native_capture_warp_stq(float s,float t,float q,float common_q,float *u,float *v)
{
    if(!u||!v||!isfinite(s)||!isfinite(t)||!isfinite(q)||q!=common_q||q<.000001f||q>1000000.0f)return 0;
    volatile float x=s/q,y=t/q;
    if(!isfinite(x)||!isfinite(y)||fabsf(x)>16.0f||fabsf(y)>16.0f)return 0;
    *u=x;*v=y;return 1;
}
/* Both existing strip producers preserve their authored GS IIP bit. In
 * particular 2E1A08 emits flat54 for the grenade-gradient record as well as
 * Gouraud5C for its other gradient records. This does not rewrite PRIM. */
static inline int gh_native_effect_sprite_primitive(uint32_t callee,uint32_t prim)
{
    if(callee==0x2ec398||callee==0x2edf70||callee==0x2e1a08)
        return prim==0x54||prim==0x5c;
    return prim==((callee==0x2e4e70||callee==0x2f8f30)?0x5b:0x54);
}
#endif
