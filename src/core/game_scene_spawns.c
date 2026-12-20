/* Actual1FB330 branch/filter; MIT LICENSE.upstream. */
#include "game_scene_spawns.h"
#include "game_saved_scalar.h"
#include "game_scene_at_geometry.h"
#include <math.h>
#include <string.h>
static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static int16_t sh(const uint8_t*p){unsigned n=h(p);return (int16_t)(n<32768?(int)n:(int)n-65536);}
gh_saved_item_spawn_status gh_core_save_next_room_item(gh_core_save_view save,uint16_t room,
 unsigned first_slot,gh_saved_item_spawn *pending){
 if(pending)*pending=(gh_saved_item_spawn){0};
 if(first_slot>128)return GH_SPAWN_BOUNDS;
 if(!(room>>8)||!save.bytes)return GH_SPAWN_OK;
 if(save.size<GH_CORE_SAVE_BYTES)return GH_SPAWN_BOUNDS;
 for(unsigned i=first_slot;i<128;i++){
  const uint8_t*p=save.bytes+0x28a+(size_t)i*16;
  if(h(p)!=room)continue;
  if(pending){pending->index=i;pending->stage=(uint16_t)h(p);pending->kind=(uint16_t)h(p+2);
   pending->flags=p[4];pending->yaw_two_degrees=(int8_t)(p[5]<128?(int)p[5]:(int)p[5]-256);
   pending->serial=(uint16_t)h(p+6);pending->extra=(uint16_t)h(p+14);
   for(unsigned j=0;j<3;j++)pending->position_tenths[j]=sh(p+8+j*2);
  }
  return GH_SPAWN_FOUND;
 }
 return GH_SPAWN_OK;
}

gh_saved_item_spawn_status gh_core_save_spawn_items_001fb330(gh_core_save_view save,
 uint16_t room,gh_saved_item_spawn *pending,uint32_t *frontier)
{
 const gh_saved_item_spawn_status status=gh_core_save_next_room_item(save,room,0,pending);
 if(frontier)*frontier=status==GH_SPAWN_FOUND?0x30fa98:0;
 return status==GH_SPAWN_FOUND?GH_SPAWN_UNSUPPORTED:status;
}

gh_saved_item_spawn_status gh_saved_item_decode_pose(const gh_saved_item_spawn *item,
 uint32_t xyz[3],uint32_t *yaw)
{
 if(!item||!xyz||!yaw)return GH_SPAWN_ARGUMENT;
 uint32_t position[3];
 for(unsigned i=0;i<3;i++)
  position[i]=gh_saved_s16_scaled_chopzero((uint16_t)item->position_tenths[i],0x3dcccccdu);
 const uint32_t heading=gh_saved_s16_scaled_chopzero((uint16_t)((int)item->yaw_two_degrees*2),0x3c8efa35u);
 memcpy(xyz,position,sizeof(position));
 *yaw=heading;
 return GH_SPAWN_OK;
}

/* REL R503 moves surviving pickups out of R501. The matrix affects only
 * the position, never the encoded yaw, serial or pickup attributes. */
gh_saved_item_spawn_status gh_core_save_translate_items_001fb4d8(gh_core_save_view save,
 uint16_t destination,uint16_t source,const float matrix[16],uint32_t *frontier)
{
 if(!frontier||!matrix||!(source>>8))return GH_SPAWN_ARGUMENT;
 *frontier=0;
 if(!(destination>>8)||!save.bytes)return GH_SPAWN_OK;
 if(save.size<GH_CORE_SAVE_BYTES)return GH_SPAWN_BOUNDS;
 gh_saved_item_spawn item;
 unsigned cursor=0;
 for(;;){
  gh_saved_item_spawn_status status=gh_core_save_next_room_item(save,source,cursor,&item);
  if(status!=GH_SPAWN_FOUND)return status;
  cursor=item.index+1;
  uint32_t bits[3],yaw;float pos[3],out[4];
  if(gh_saved_item_decode_pose(&item,bits,&yaw))return GH_SPAWN_ARGUMENT;
  memcpy(pos,bits,sizeof(pos));
  if(gh_scene_at_apply_world_001508d8(matrix,pos,out)){
   *frontier=0x30a2b0;return GH_SPAWN_UNSUPPORTED;
  }
  uint16_t quantized[3];
  for(unsigned i=0;i<3;i++){
   /* At magnitudes below 2^24, rounding a product toward zero before
    * truncation gives the same integer as truncating its exact value. */
   const double value=(double)out[i]*10.0;
   if(!isfinite(value)||value<=-16777216.0||value>=16777216.0){
    *frontier=0x1fb620;return GH_SPAWN_UNSUPPORTED;
   }
   quantized[i]=(uint16_t)(int32_t)value;
  }
  uint8_t *row=save.bytes+0x28a+(size_t)item.index*16;
  memcpy(row,&destination,2);
  memcpy(row+8,quantized,6);
 }
}
