#include "game_prepare.h"
#include "room_save_reset.h"
#include <string.h>
static void zero16(uint8_t *p){p[0]=p[1]=0;}
void gh_room_save_system_init_002beb80(gh_game_prepare *storage)
{
 /* cRoomSave_systemInit in the pinned source clears the seven saved pages,
  * the spare page and the current page pointer. The page index survives. */
 memset(storage->fields+0x1660,0,0x9c30);
 memset(storage->fields+8,0,0x1650);
 memset(storage->fields,0,4);
}
const gh_stage_route *gh_game_stage_route(unsigned cleared)
{
 static const gh_stage_route routes[]={
  {0x200,7,8,3},{0x300,0x11,0x12,3},{0x400,0x15,0x16,4},
  {0x500,0x19,0x20,8},{0x600,0x23,0x24,4},{0x700,0x27,0x28,4},
  /* The last two destinations use different results paths. */
  {0x802,0,0,0},{0x806,0,0,0}
 };
 return cleared&&cleared<=sizeof(routes)/sizeof(routes[0])?routes+cleared-1:NULL;
}

uint32_t gh_game_stage_clear_mask_001fbf90(unsigned cleared)
{
 /* SetClearStage accumulates bits zero through the given index. */
 return cleared>=31?UINT32_MAX:(UINT32_C(2)<<cleared)-1;
}

gh_init_status gh_game_stage_clear_002bf8c8(gh_game_prepare *s,gh_core_save_view save,int16_t room){
 if(!s||(!save.bytes&&save.size)||(save.bytes&&save.size<GH_CORE_SAVE_BYTES))return GH_INIT_ARGUMENT;
 /* Original CoreSave1F9B10, in original call order. */
 if(save.bytes){
  for(unsigned i=0;i<5;i++)zero16(save.bytes+0x8c+i*2); /*1FBDD0*/
  zero16(save.bytes+0x96); /*1FBEB8*/zero16(save.bytes+0x12); /*1FBF60*/
  for(unsigned i=0;i<128;i++){uint8_t *p=save.bytes+0x28a+i*0x10;p[0]=p[1]=255;} /*1FAFA8*/
  save.bytes[0x288]=1;save.bytes[0x289]=0;
 }
 s->global_0061a994=0; /*2D9D48(61A990,0) writes+4 only*/
 if(room!=0x20&&save.bytes)memcpy(save.bytes+0x84,save.bytes+0x80,4); /*1FAC80/1FAC98*/
 gh_room_save_system_init_002beb80(s);
 return GH_INIT_OK;
}

gh_init_status gh_game_prepare_002a5d40(gh_game_prepare *s,gh_core_save_view save,int16_t room,uint8_t *state){
 if(!state)return GH_INIT_ARGUMENT;
 const gh_init_status status=gh_game_stage_clear_002bf8c8(s,save,room);
 if(status)return status;
 /*2CABE0 is verified jr ra;nop, not an unimplemented successful callback. */
 *state=3;return GH_INIT_OK;
}
