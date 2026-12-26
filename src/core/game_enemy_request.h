#ifndef GH_GAME_ENEMY_REQUEST_H
#define GH_GAME_ENEMY_REQUEST_H
#include "game_enemy_actor.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Actual294CA0 RoomSave24B row->SET_EM_DATA. Skips saved/dead andsignflag
 * rows before conversions. ExplicitPCSX2ChopZero reference; no hostFEnv. */
gh_scene_placement_status gh_enemy_request_from_room_00294ca0(const gh_room_state *,unsigned index,gh_em_numeric_policy,gh_enemy_request *,int *original_should_spawn,int16_t *saved_vitality,uint32_t *frontier);
/* Actual294CA0 after successfulEntryEm: positiveRoomSave.vitality clamps
 * current54A tooriginalmax548; nonpositive leavesinitializedHP unchanged. */
gh_actor_motion_status gh_enemy_apply_saved_vitality_00294f34(gh_game_title_player *,int16_t saved_vitality);
/* 2956F0 stores live EM20/23 actors outside the ordinary RoomSave rows. */
gh_scene_placement_status gh_enemy_store_survivor_002956f0(gh_em_scene_placements *,
    uint8_t scenario14,const gh_title_player_view *,uint32_t *frontier);
/* 295380 replaces XYZ in the first matching saved EMS row. */
gh_actor_motion_status gh_enemy_set_data_position_00295380(const gh_room_state *,
    uint16_t stamp,const float position[3]);
/* 295400 replaces yaw in the first matching saved EMS row. */
gh_actor_motion_status gh_enemy_set_data_rotation_00295400(const gh_room_state *,
    uint16_t stamp,uint32_t yaw_bits);
/* 295458 changes only appearance in the first matching saved EMS row. */
gh_actor_motion_status gh_enemy_set_data_appearance_00295458(const gh_room_state *,
    uint16_t stamp,uint8_t appearance);
/* 295498 replaces the flags of the same saved EMS row. */
gh_actor_motion_status gh_enemy_set_data_flags_00295498(const gh_room_state *,
    uint16_t stamp,uint32_t flags);
/* 2736F8 clears the two actor placement flags, then 295498 mirrors the
 * word into the first stamp match in the current RoomSave page. */
gh_actor_motion_status gh_enemy_clear_set_flags_002736f8(const gh_title_player_view *,
    const gh_room_state *,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
