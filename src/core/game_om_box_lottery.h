#ifndef GH_GAME_OM_BOX_LOTTERY_H
#define GH_GAME_OM_BOX_LOTTERY_H
#include "game_om_frame.h"

/* Revalidate the pool owner before committing a pending box drop. */
int gh_om_box_lottery_owner(const gh_om_frame_state *frame);

#endif
