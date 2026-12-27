#ifndef GH_SCENE_AT_UNITS_R606_H
#define GH_SCENE_AT_UNITS_R606_H
#include "../core/scene_at_units.h"
#include "../core/game_title_player.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef gh_scene_at_status (*gh_at_parent_matrix)(void *, uint32_t handle, float matrix[16]);
gh_scene_at_status gh_scene_at_attached_shape_002c1d68(gh_scene_at_manager *, gh_at_native_unit,
                                                       uint8_t shape[0x30]);
/* R606 REL1428 embeds message1002 at roomwork+8, attached to real EMA2.
 * The room owns the allocation and resolves the current parent on each query. */
gh_scene_at_status gh_scene_at_add_r606_hm_message_002c2f90(gh_scene_at_manager *, gh_r207_allocation,
                                                            const gh_title_player_view *, uint32_t, void *,
                                                            gh_at_parent_matrix, gh_at_native_unit *);
/* R205 REL0C58 borrows the whole original9C room work allocation. */
gh_scene_at_status gh_scene_at_add_r205_escape_message_002c2f90(gh_scene_at_manager *, gh_r207_allocation,
                                                                const gh_title_player_view *, uint32_t,
                                                                void *, gh_at_parent_matrix,
                                                                gh_at_native_unit *);
gh_scene_at_status gh_scene_at_unlink_r205_escape_message_002c2fd8(gh_scene_at_manager *,
                                                                   gh_at_native_unit);
gh_scene_at_status gh_scene_at_add_r600_civilian_002c2f90(gh_scene_at_manager *,gh_r207_allocation,
 unsigned,const gh_title_player_view *,uint32_t,void *,gh_at_parent_matrix,gh_at_native_unit *);
#ifdef __cplusplus
}
#endif
#endif
