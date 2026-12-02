#ifndef GH_ROOM_SAVE_RESET_H
#define GH_ROOM_SAVE_RESET_H
#include "game_room_state.h"
#ifdef __cplusplus
extern "C" {
#endif

void gh_room_save_system_init_002beb80(gh_game_prepare *storage);

/* The record belongs to the scenario table. Only the selected save page
 * mirrors cRoomSave::data and becomes invalid when that pointer is cleared. */
static inline void gh_room_state_forget_page(gh_room_state *room)
{
    room->active = NULL;
    room->size = 0;
    room->native_handle = 0;
}

#ifdef __cplusplus
}
#endif
#endif
