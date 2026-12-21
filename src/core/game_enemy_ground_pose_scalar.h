#ifndef GH_GAME_ENEMY_GROUND_POSE_SCALAR_H
#define GH_GAME_ENEMY_GROUND_POSE_SCALAR_H
#include <stdint.h>
#include <string.h>
/* Original27581C..27585C are scalar EE COP1 operations. Exponent-zero
 * operands/results are signed zero, rather than host gradual underflow.
 * Keep this boundary on the recovered ground-pose smoothing chain only.
 * The caller retains the original FE_TOWARDZERO scope and operation order. */
static inline float gh_ground_pose_scalar_zero(float value)
{
 uint32_t raw;memcpy(&raw,&value,4);
 if(!(raw&UINT32_C(0x7f800000))){raw&=UINT32_C(0x80000000);memcpy(&value,&raw,4);}
 return value;
}
static inline float gh_ground_pose_scalar_mul(float a,float b)
{
 volatile float result=gh_ground_pose_scalar_zero(a)*gh_ground_pose_scalar_zero(b);
 return gh_ground_pose_scalar_zero(result);
}
static inline float gh_ground_pose_scalar_add(float a,float b)
{
 volatile float result=gh_ground_pose_scalar_zero(a)+gh_ground_pose_scalar_zero(b);
 return gh_ground_pose_scalar_zero(result);
}
static inline float gh_ground_pose_scalar_sub(float a,float b)
{
 volatile float result=gh_ground_pose_scalar_zero(a)-gh_ground_pose_scalar_zero(b);
 return gh_ground_pose_scalar_zero(result);
}
#endif
