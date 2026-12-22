#ifndef GH_GAME_ACTOR_TWO_BONE_H
#define GH_GAME_ACTOR_TWO_BONE_H
#include "game_actor_motion_ik.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Actual153158 reference. Borrows SAME canonical3BD8A0 vector and actual
 *42C350 polynomial coefficients (camera_envelope.atan_coeff), neverreseeded.
 *3A19F8 sine fastpath |halfangle|<=pi/4; largerangles retain that frontier.
 * Writes SAME two parts/worldposes only after complete numeric validation. */
/* Actual147C88 mode0 and150138 local rebuild after solvedworld→local.
 * Same original3A2558 rational asinf and1F8180 coefficientborrow. */
/* Shared unchanged SDK math kernels, finite/atomic/reference policy. */
gh_actor_motion_status gh_actor_sine_small_003a19f8(float,float *,gh_static_transform_policy,uint32_t *frontier);
gh_actor_motion_status gh_actor_quaternion_matrix_001478a8(const float quaternion[4],float matrix[16],gh_static_transform_policy,uint32_t *frontier);
gh_actor_motion_status gh_actor_part_extract_rebuild_00147c88(gh_actor_model *,unsigned,const float atan_coeff[8],gh_static_transform_policy,uint32_t *frontier);
/* Pure original147C88 mode0 extraction; reuses the exact part helper kernel,
 * no actor/part mutation, finite atomic output and caller FEnv preserved. */
/* Original quaternion rolling chain; bounded small Euler halves and finite displacement. */
gh_actor_motion_status gh_actor_roll_euler_0015a590(const float angles[3],const float displacement[3],float radius,const float atan_coeff[8],float output[3],gh_static_transform_policy,uint32_t *frontier);
/* Same original148160 columnlength kernel; zero scales remain zero. */
gh_actor_motion_status gh_actor_matrix_extract_scale_00148160(const float matrix[16],float out_xyz[3],gh_static_transform_policy,uint32_t *frontier);

/* Actual15A878 shortest-vector quaternion then15A3E8 XYZ extraction.
 * Uses the same original asin/atan kernels, including gimbal branches. */
gh_actor_motion_status gh_actor_vector_rotation_euler_0015a878(const float from[3], const float to[3],
                                                               const float atan_coeff[8], float out[3],
                                                               gh_static_transform_policy,
                                                               uint32_t *frontier);
gh_actor_motion_status gh_actor_matrix_extract_euler_00147c88(const float matrix[16],const float atan_coeff[8],float out_xyz[3],gh_static_transform_policy,uint32_t *frontier);
gh_actor_motion_status gh_actor_part_rebuild_00150138(gh_actor_model *,unsigned,gh_static_transform_policy,uint32_t *frontier);
gh_actor_motion_status gh_actor_two_bone_00153158(gh_actor_model *,unsigned first_part,const gh_boot_work *,const gh_motion_ik_globals *,const float atan_coeff[8],gh_static_transform_policy,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
