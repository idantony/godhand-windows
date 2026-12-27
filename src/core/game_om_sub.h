#ifndef GH_GAME_OM_SUB_H
#define GH_GAME_OM_SUB_H
#include "game_actor_motion.h"
#ifdef __cplusplus
extern "C" {
#endif
#include "game_scene_meshes.h"
#define GH_OM_SUB_BYTES 0x158u
typedef struct {float value[2][3];uint8_t relative[2],count,moving;} gh_om_sub_output;
typedef struct {
 gh_actor_model *model;const uint8_t *root_identity;const gh_actor_part *part;
 uint8_t *position,*angles,*record;size_t record_bytes;int32_t part_index;
 uint32_t count,offset_bits[3],ramp_bits[2];float initial[3];uint8_t stage;
} gh_om_sub_binding;
/* A single evaluated original angular Move retains its MT/numeric result
 * across hierarchy retries. Self identity rejects copied pending calls. */
typedef struct {const void *native_identity;gh_om_sub_binding *binding;gh_om_sub_output output;uint8_t pending,applied,flags;} gh_om_sub_rotation_call;
gh_actor_motion_status gh_om_sub_position_move_001c3f38(gh_om_sub_binding *,gh_om_sub_rotation_call *,float,float,gh_game_mt *,int *,uint32_t *);
gh_actor_motion_status gh_om_sub_ballistic_init_001c6b68(gh_om_sub_binding *, uint8_t *, size_t,
                                                         gh_actor_model *, const float[3], float,
                                                         uint32_t *);
/* Original SubInit2 vertical boundary offset and rebound coefficient. */
gh_actor_motion_status gh_om_sub_ballistic_init_parameters_001c6b68(gh_om_sub_binding *, uint8_t *, size_t,
                                                                    gh_actor_model *, const float[3], float,
                                                                    float, float, uint32_t *);
gh_actor_motion_status gh_om_sub_ballistic_move_001c3f38(gh_om_sub_binding *, gh_om_sub_rotation_call *,
                                                         float, float, int *, uint32_t *);
gh_actor_motion_status gh_om_sub_rotation_move_001c3f38(gh_om_sub_binding *,gh_om_sub_rotation_call *,float,float,gh_game_mt *,int *,uint32_t *);

typedef struct {
 const gh_scene_meshes *meshes;const uint8_t *root_identity,*scp_identity;uint32_t handle;
 uint8_t *record;size_t record_bytes;unsigned count;uint32_t offset_bits[3],ramp_bits[2];
 gh_om_sub_output output;uint8_t stage,pending,applied;
} gh_om_sub_scroll_binding;
gh_actor_motion_status gh_om_sub_scroll_init_position_001c6898(gh_om_sub_scroll_binding *,uint8_t *,size_t,const gh_scene_meshes *,uint32_t,unsigned,const float[3],float,float,uint32_t *);
gh_actor_motion_status gh_om_sub_scroll_init_rotation_001c6988(gh_om_sub_scroll_binding *,uint8_t *,size_t,const gh_scene_meshes *,uint32_t,unsigned,const float[3],float,float,uint32_t *);
gh_actor_motion_status gh_om_sub_scroll_reverse_rotation_001c7ca0(gh_om_sub_scroll_binding *,int,uint32_t *);
gh_actor_motion_status gh_om_sub_scroll_reverse_position_001c7ca0(gh_om_sub_scroll_binding *,int,uint32_t *);
gh_actor_motion_status gh_om_sub_scroll_ride_001c3f38(gh_om_sub_scroll_binding *, const gh_title_player_view *,
    const gh_title_player_view *, const uint32_t[5], float, gh_game_mt *, int *,uint32_t *);
gh_actor_motion_status gh_om_sub_scroll_move_001c3f38(gh_om_sub_scroll_binding *,float,gh_game_mt *,int *,uint32_t *);
/* Part>=0 selects its original D0 alias; -1 selects the model's F0 alias.
 * Host ownership is retained semantically, never stored as guest pointers.
 * Nonzero guest mount words remain unsupported; R105 retains its typed mount adapter. */
gh_actor_motion_status gh_om_sub_init_position_001c6898(gh_om_sub_binding *,uint8_t *,size_t,
 gh_actor_model *,int32_t,unsigned,const float[3],float,float,uint32_t *);
/* Original angular-only Init1C6988 (flags2), sharing the numeric ramp
 * with position1/9 while publishing Euler2/A through1F7DA0. */
gh_actor_motion_status gh_om_sub_init_rotation_001c6988(gh_om_sub_binding *,uint8_t *,size_t,
 gh_actor_model *,int32_t,unsigned,const float[3],float,float,uint32_t *);
gh_actor_motion_status gh_om_sub_apply_rotation(gh_om_sub_binding *,const float[3],int,int,uint32_t *);
gh_actor_motion_status gh_om_sub_apply_translation(gh_om_sub_binding *,const float[3],int,int,uint32_t *);
gh_actor_motion_status gh_om_sub_vibration_001c7d50(uint8_t *,size_t,int,int,float,float,float,uint32_t *);
/* Raw original numeric record only; native actor/part references stay typed. */
gh_actor_motion_status gh_om_sub_reverse_001c7ca0(uint8_t *,size_t,int,float[3],uint32_t *);
/* One evaluation commits its original MT and numeric record. Retain output
 * across downstream retries; apply its ordered absolute/relative writes once. */
gh_actor_motion_status gh_om_sub_step_001c3fc0(uint8_t *,size_t,float,float,gh_game_mt *,gh_om_sub_output *,uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
