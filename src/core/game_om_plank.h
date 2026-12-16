#ifndef GH_GAME_OM_PLANK_H
#define GH_GAME_OM_PLANK_H
#include "game_om_initialize.h"

/* 196188 and 1977B0 bind the same two hitareas and ten fragment records.
 * The two kinds retain independent model data, range tables and vtables. */
typedef struct {
 gh_om_init_state common;
 gh_hitarea_object box_a;
 uint32_t stage,frontier;
 uint8_t a_created;
} gh_om_plank_state;

static inline int gh_om_plank_kind(unsigned kind)
{
 return kind==0x322||kind==0x323;
}

static inline int gh_om_plank_identity(unsigned kind,uint32_t vtable,size_t bytes)
{
 return bytes==0x9e0&&((kind==0x322&&vtable==0x424e18)||(kind==0x323&&vtable==0x424f28));
}
#endif
