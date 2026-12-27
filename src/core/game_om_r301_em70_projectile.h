#ifndef GH_OM_R301_EM70_PROJECTILE_H
#define GH_OM_R301_EM70_PROJECTILE_H
#include "game_om_initialize.h"
#include "game_enemy_entry.h"
/* Original4456D0 maps native270..274 to projectile6..A. */
static inline unsigned gh_om3be_r301_em70_launch_index(unsigned type)
{
  static const uint8_t members[5] = {5, 6, 8, 7, 2};
  return type >= 6 && type <= 10 ? members[type - 6] : 0;
}
gh_scene_placement_status gh_om_factory_create_r301_em70_3be(gh_om_factory *, gh_om_runtime_create *,
                                                             const gh_enemy_entry *, gh_om_object **);
gh_scene_placement_status gh_om3be_launch_r301_em70_001bb548(gh_om3be_state *, const gh_enemy_entry *,
                                                             const float[3], const float[3], unsigned,
                                                             const gh_effect_create_bindings *);
const gh_om_object *gh_om3be_r301_em70_registered_owner(const gh_actor_model *, const gh_om_factory **);
int gh_om3be_r301_em70_launch_request(const gh_actor_model *, const gh_effect_create_call *);
int gh_om3be_r301_em70_impact_request(const gh_actor_model *, const gh_effect_create_call *);
int gh_om3be_r301_em70_give(const gh_room_pools *, const gh_boot_work *, const gh_title_player_view *);
#endif
