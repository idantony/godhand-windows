#ifndef GH_GAME_EFFECT_EVENT_CURVE_H
#define GH_GAME_EFFECT_EVENT_CURVE_H
#include "game_effects.h"
/* Bank 6 event sprites with authored scale keys and no actor part. */
int gh_effect_event_curve_bound(const gh_game_effects *,uint32_t tag,uint32_t mode,gh_effect_view);
/* EV4A exact parentless world groups; the attached EST3 prefix is excluded. */
int gh_effect_ev4a_world_row_bound(const gh_game_effects *,uint32_t,uint32_t,gh_effect_view);
/* Original EV6B world-space ESP14 rings, EST2/4 row2, alternate axis2. */
int gh_effect_ev6b_world_ring_bound(const gh_game_effects *,uint32_t tag,uint32_t mode,gh_effect_view);
#endif
