#ifndef GH_SCENE_AT_UNITS_H
#define GH_SCENE_AT_UNITS_H
#include "game_scene_at.h"
#include "../platform/memory.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {uint8_t *bytes;size_t size;uint32_t handle;} gh_at_native_unit;
/* Verify the active room and the same bundle backing its native regions. */
int gh_scene_at_owns_room(const gh_scene_at_manager *, uint16_t room, const gh_bundle *);
/* A retained unit must still be linked to this room's AT manager. */
int gh_scene_at_unit_linked(const gh_scene_at_manager *, uint16_t room, gh_at_native_unit);
/* Copies original mutable9C units into owned native state, typed links replace
 * taggedguest pointers. Reference arithmetic is explicit, saves fullFEnv. */
gh_scene_at_status gh_scene_at_initialize_units_002c0f90(gh_scene_at_manager *,const gh_bundle *,gh_heap *,uint16_t current_room,int binary32_reference);
gh_scene_at_status gh_scene_at_get_jump_002c2ae0(gh_scene_at_manager *,uint32_t,gh_at_native_unit *);
gh_scene_at_status gh_scene_at_set_enabled(gh_scene_at_manager *,gh_at_native_unit,int enabled,int *original_return);
gh_scene_at_status gh_scene_at_set_jump_info_002c2750(gh_scene_at_manager *,gh_at_native_unit,uint8_t state,uint32_t function_id,uint32_t arg,uint8_t trigger);
/* Restore a unit's saved trigger and clear the temporary jump callback. */
gh_scene_at_status gh_scene_at_reset_unit_002c2808(gh_scene_at_manager *,gh_at_native_unit);
/* Original 2C2728 writes only the type-1 unit's door callback and argument.
 * A native module-relative ID is kept in the canonical unit's sidecar. */
gh_scene_at_status gh_scene_at_set_door_func_002c2728(gh_scene_at_manager *,gh_at_native_unit,
 uint32_t relative_entry,uint32_t argument);
gh_scene_at_status gh_scene_at_door_func(gh_scene_at_manager *,gh_at_native_unit,
 uint32_t *relative_entry,uint32_t *argument);
/* Originalslot15 (owner+5C) and taggednext traversal, preserving sourceunit
 * handles/identity. Invalid links are errors, never an empty-list success. */
gh_scene_at_status gh_scene_at_first_unit_002c30c0(gh_scene_at_manager *,gh_at_native_unit *);
gh_scene_at_status gh_scene_at_next_unit_002c30c8(gh_scene_at_manager *,gh_at_native_unit,gh_at_native_unit *);
/* Original indexed search, through the canonical linked AT units. Missing
 * IDs return a null unit. The original selector FFFFF bypasses the search. */
gh_scene_at_status gh_scene_at_find_id_002c3118(gh_scene_at_manager *,uint32_t id,gh_at_native_unit *);
/* Common first-containing-unit search for 2C2490/2568/2638. Kinds 11
 * and 12 require the enabled bit. Kind 13 deliberately ignores it. */
gh_scene_at_status gh_scene_at_find_region(gh_scene_at_manager *, const float point[3], unsigned kind,
                                           gh_at_native_unit *match, uint32_t *frontier);
gh_scene_at_status gh_scene_at_type12_region_002c2638(gh_scene_at_manager *, const float point[3],
                                                      float center[3], uint32_t *parameter, int *hit,
                                                      uint32_t *frontier);
/* Original2C2568: first containing kind13, even if disabled; optionalXYZ
 * output5C is unchanged on miss. Positive attachments remain2C1D68. */
gh_scene_at_status gh_scene_at_type13_region_002c2568(gh_scene_at_manager *,
 const float point[3],float output[3],int *original_hit,uint32_t *frontier);
/* Original area center wrapper leaves the destination unchanged when inactive. */
gh_scene_at_status gh_scene_at_center_002c0e78(gh_at_native_unit,float destination[3]);
/* A missing AT leaves the destination unchanged. Scripts that depend on
 * the presence of the unit can require it explicitly. */
typedef enum { GH_AT_OPTIONAL, GH_AT_REQUIRED } gh_at_presence;
gh_scene_at_status gh_scene_at_center_by_id_002c2a48(gh_scene_at_manager *, uint32_t id,
                                                     float destination[3], gh_at_presence);
/* Register the two original post-arena message areas and take ownership
 * of their 0x138-byte room allocation on success. */
gh_scene_at_status gh_scene_at_add_r001_message_002c2f90(gh_scene_at_manager *, gh_r207_allocation,
    unsigned index, const float position[3], int cleared, gh_at_native_unit *);
gh_scene_at_status gh_scene_at_add_r103_messages_002c2f90(gh_scene_at_manager *,
 gh_r207_allocation,const float positions[2][3],gh_at_native_unit output[2]);
/* REL0760 transfers its single 9C-byte post-boss message area on success. */
gh_scene_at_status gh_scene_at_add_r303_message_002c2f90(gh_scene_at_manager *,
 gh_r207_allocation,const float position[3],gh_at_native_unit *);
/* R603 REL3B8 uses all five original2x2 messages in its30C allocation. */
gh_scene_at_status gh_scene_at_add_r603_messages_002c2f90(gh_scene_at_manager *,
 gh_r207_allocation,const float positions[5][3],gh_at_native_unit output[5]);
/* R803/804/805 transfer 9C, 2x2 message1000; R605 uses message1001. */
gh_scene_at_status gh_scene_at_add_boss_message_002c2f90(gh_scene_at_manager *,
 uint16_t room,gh_r207_allocation,const float position[3],gh_at_native_unit *);
/* R604 RELA60: borrowed work+4, original world2x2/type4/trigger8/action2. */
gh_scene_at_status gh_scene_at_add_r604_message_002c2f90(gh_scene_at_manager *,
 gh_r207_allocation,const float position[3],int used,gh_at_native_unit *);
/* R501 REL27F8 owns an unattached message1005 area following stamp15.
 * Registered memory transfers to canonical room-lifetime ownership. */
gh_scene_at_status gh_scene_at_add_r501_villager_002c2f90(gh_scene_at_manager *, gh_r207_allocation,
                                                          const float[3], gh_at_native_unit *);
gh_scene_at_status gh_scene_at_move_r501_villager_002c0da8(gh_scene_at_manager *, gh_at_native_unit,
                                                           const float[3]);
gh_scene_at_status gh_scene_at_unlink_r501_villager_002c2fd8(gh_scene_at_manager *, gh_at_native_unit);
/* R506 owns three persistent cSceAtUnit objects inside its 1D4 work.
 * Registration borrows this allocation; room teardown remains its owner. */
gh_scene_at_status gh_scene_at_add_r506_room_area_002c2f90(gh_scene_at_manager *, gh_r207_allocation,
                                                           unsigned, const float[3], gh_at_native_unit *);
gh_scene_at_status gh_scene_at_unlink_r506_room_area_002c2fd8(gh_scene_at_manager *, gh_at_native_unit);
size_t gh_scene_at_native_unit_count(const gh_scene_at_manager *);
/* Native ownership cleanup at proven room lifetime boundary. Includes isolated
 * allocation made by originalself-destination JMP path; no destructor ack. */
gh_scene_at_status gh_scene_at_units_release(gh_scene_at_manager *);
/* Actual 2C1270: release known JMP allocations in eight-slot order. Retire
 * the native list companion at this room-exit lifetime boundary. */
gh_scene_at_status gh_scene_at_quit_002c1270(gh_scene_at_manager *,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif
