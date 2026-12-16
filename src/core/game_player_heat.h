#ifndef GH_GAME_PLAYER_HEAT_H
#define GH_GAME_PLAYER_HEAT_H

/* 114120 and 1142E0 branch on PL00 +2F6 and use the same player DAT
 * and CORE assets. Keep the verified room scope in sync across the
 * state, the 21/22/28 effect rows and their associated voices. */
static inline int gh_player_heat_room(unsigned room)
{
    return (room>=0x100&&room<=0x103)||room==0x105;
}

#endif
