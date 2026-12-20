#ifndef GH_GAME_OM041C_H
#define GH_GAME_OM041C_H

#include "game_om_initialize.h"
#include "game_object_step.h"
#include "game_actor_motion_ik.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {GH_OM041C_BYTES=0x1db0,GH_OM357_BYTES=0x1e70,GH_OM40C_BYTES=0x2b10,GH_OL30_BYTES=0x1b40};
typedef struct {
    gh_om_init_state common;
    const uint8_t *part_bases,*point_setup,*spring_setup;
    uint32_t spring_coefficients[2],frontier;
    float gravity,drag,force_cap;
    uint8_t initialized;
} gh_om041c_state;

gh_scene_placement_status gh_ol30_construct_00182888(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_ol30_initialize_00182958(gh_om041c_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
/* R507 CF0 passes the SAME current root position/rotation to182FF8. */
gh_scene_placement_status gh_ol30_reset_pose_00182ff8(gh_om041c_state *);
gh_scene_placement_status gh_ol30_set_position_00183240(gh_om041c_state *,const void *);
gh_scene_placement_status gh_ol30_set_euler_001832a8(gh_om041c_state *,const void *);
gh_scene_placement_status gh_ol30_move_00182ae0(gh_om041c_state *,const gh_motion_ik_globals *,uint8_t *);

gh_scene_placement_status gh_om357_construct_001a88b0(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om041c_construct_0017b870(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om041c_initialize_0017b940(gh_om041c_state *,gh_om_object *,
    const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om041c_set_position_0017c3a0(gh_om041c_state *,const void *);
gh_scene_placement_status gh_om041c_set_euler_0017c408(gh_om041c_state *,const void *);
gh_scene_placement_status gh_om041c_add_wind_002ae218(gh_om041c_state *,const float center[3],
    const float direction[3],float radius,float strength);
/* The caller owns the invocation phase. Phase 1 resumes bone publication
 * after the once-per-frame original cloth integration has committed. */
gh_scene_placement_status gh_om041c_move_0017baf0(gh_om041c_state *,const gh_motion_ik_globals *,uint8_t *phase);
gh_scene_placement_status gh_om357_move_001a8b38(gh_om041c_state *,const gh_motion_ik_globals *,
    const gh_room_pools *,gh_object_move_resolve,void *,uint8_t *);
gh_scene_placement_status gh_om041c_abort(gh_om041c_state *);
gh_scene_placement_status gh_om40c_construct_00171070(void *,size_t,gh_title_player_view *);
gh_scene_placement_status gh_om40c_initialize_00171140(gh_om041c_state *,gh_om_object *,const gh_om_initializer_bindings *,int *);
gh_scene_placement_status gh_om40c_set_position_00171a08(gh_om041c_state *,const void *);
gh_scene_placement_status gh_om40c_set_euler_00171a70(gh_om041c_state *,const void *);
gh_scene_placement_status gh_om40c_move_001712c8(gh_om041c_state *,const gh_motion_ik_globals *,uint8_t *);

#ifdef __cplusplus
}
#endif
#endif
