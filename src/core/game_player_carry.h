#ifndef GH_GAME_PLAYER_CARRY_H
#define GH_GAME_PLAYER_CARRY_H
#include "game_player_frame.h"
#include <string.h>

/* 10C3E8, 10C6E8 and 10C9DC bind the held object before PL00.
 * Only the player's two offsets are adjacent on every path. */
typedef enum { GH_CARRY_WALK, GH_CARRY_RUN, GH_CARRY_BACK, GH_CARRY_COUNT } gh_carry_step;
typedef struct { unsigned object_motion,object_sequence,player_motion; } gh_carry_rows;
static const gh_carry_rows gh_player_carry_rows[GH_CARRY_COUNT]={
 {0x370,0x38c,0x34c},{0x4b4,0x4b8,0x4ac},{0x374,0x390,0x354}
};

static inline gh_player_frame_status gh_player_carry_begin(
 const gh_player_frame_bindings *b,gh_carry_step step,uint32_t *pc)
{
 const gh_carry_rows rows=gh_player_carry_rows[step];
 *pc=0x2a8578;
 if(!b->aux_6a0||!b->interact_prop)return GH_PLAYER_FRAME_UNSUPPORTED;
 if(!b->resource||b->resource_bytes<rows.object_sequence+4)return GH_PLAYER_FRAME_ARGUMENT;
 const unsigned offsets[]={rows.object_motion,rows.object_sequence,rows.player_motion,rows.player_motion+4};
 for(unsigned i=0;i<4;i++){
  uint32_t value;
  memcpy(&value,b->resource+offsets[i],4);
  if(value>=b->resource_bytes)return GH_PLAYER_FRAME_ARGUMENT;
 }
 return b->interact_prop(b->motion_context,0,b->aux_6a0,b,rows.object_motion,rows.object_sequence,pc);
}
#endif
