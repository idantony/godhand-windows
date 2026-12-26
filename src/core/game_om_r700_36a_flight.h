#ifndef GH_OM_R700_36A_FLIGHT_H
#define GH_OM_R700_36A_FLIGHT_H
#include "game_om382.h"
const gh_om_object *gh_om_r700_36a_registered_owner(const gh_actor_model *, const gh_om_factory **);
int gh_om_r700_36a_give(const gh_room_pools *, const gh_boot_work *, const gh_title_player_view *);
int gh_om_r700_36a_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
#endif
