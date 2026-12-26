#ifndef GH_GAME_OM_R700_373_LAUNCH_H
#define GH_GAME_OM_R700_373_LAUNCH_H
#include "game_om382.h"
#include "game_om_r202_dagger.h"
#ifdef __cplusplus
extern "C" {
#endif
int gh_om_r700_373_view(const gh_object_view *);
int gh_om_r700_373_resource(const gh_om_object *);
int gh_om_r700_373_effect_request(const gh_actor_model *, const gh_effect_create_call *);
int gh_om_r700_373_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
gh_effect_status gh_effect_create_om373_impact_begin_00306838(gh_effect_create_call *, const uint32_t[3]);

const gh_om_object *gh_om_r700_373_registered_owner(const gh_actor_model *, const gh_om_factory **);
gh_actor_motion_status gh_om_r700_native373_0026bdd0(gh_om_r202_dagger_call *, gh_om_factory *,
                                                     gh_enemy_entry *, uint32_t *);
#ifdef __cplusplus
}
#endif
#endif
