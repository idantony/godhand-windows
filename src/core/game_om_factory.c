/* Actual313A60->186738->1BBEB8->1B6E90->shared2A7338.
 * Shared room arena, serial, source registries and lists are borrowed owners. */
#include "game_om_factory.h"
#include "game_object_sounds.h"
#include "game_om3b3.h"
#include "game_om300_retire.h"
#include "game_om3bb.h"
#include "game_om371.h"
#include "game_om350.h"
#include "game_om3b5.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_em11_child.h"
#include "game_om_initialize.h"
#include "game_om303.h"
#include "game_om_fragments.h"
#include "game_om311.h"
#include "game_om304.h"
#include "game_om305.h"
#include "game_om31a.h"
#include "game_om31f.h"
#include "game_om307.h"
#include "game_om30a.h"
#include "game_om30e.h"
#include "game_om310.h"
#include "game_om320.h"
#include "game_om322.h"
#include "game_om323.h"
#include "game_om324.h"
#include "game_om339.h"
#include "game_om33f.h"
#include "game_om346.h"
#include "game_om354.h"
#include "game_om355.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_om382.h"
#include "game_om_r700_373_launch.h"
#include "game_actor_external_parent.h"
#include "game_om309.h"
#include "game_om_base.h"
#include "game_om3eb.h"
#include "game_om_card.h"
#include "game_om3ea.h"
#include "game_om041c.h"
#include "game_ol1b.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static uint32_t word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(uint8_t*p,size_t o,uint32_t n){memcpy(p+o,&n,4);}
static void half(uint8_t*p,size_t o,uint16_t n){memcpy(p+o,&n,2);}
static void vf0(uint8_t*p,size_t o){memset(p+o,0,12);put(p,o+12,0x3f800000);}
static gh_scene_placement_status fail(gh_om_factory*f,uint32_t pc,uint32_t detail,gh_scene_placement_status e){f->frontier=pc;f->detail=detail;return e;}
static uint32_t creator(uint32_t type){
 if(type==0x3ea)return 0x3167e0;
 if(gh_om_placed_weapon_kind(type))return 0x316150;
 const gh_om_fragment_profile *fragment=gh_om_fragment_profile_for(type);
 if(fragment)return fragment->creator;
 switch (type) {
 case 0x300:
   return 0x313a60;
 case 0x301:
   return 0x313ad0;
 case 0x303:
   return 0x313bb0;
 case 0x304:
   return 0x313c20;
 case 0x305:
   return 0x313c90;
 case 0x307:
   return 0x313d70;
 case 0x308:
   return 0x313de0;
 case 0x309:
   return 0x313e50;
 case 0x30a:
   return 0x313ec0;
 case 0x30b:
   return 0x313f30;
 case 0x30c:
   return 0x313fa0;
 case 0x30e:
   return 0x314080;
 case 0x30f:
   return 0x3140f0;
 case 0x310:
   return 0x314160;
 case 0x311:
   return 0x3141d0;
 case 0x313:
   return 0x3142b0;
 case 0x314:
   return 0x314320;
 case 0x317:
   return 0x314400;
 case 0x318:
   return 0x314470;
 case 0x319:
   return 0x3144e0;
 case 0x31a:
   return 0x314550;
 case 0x31f:
   return 0x314780;
 case 0x320:
   return 0x3147f0;
 case 0x322:
   return 0x314860;
 case 0x323:
   return 0x3148d0;
 case 0x324:
   return 0x314940;
 case 0x325:
   return 0x3149b0;
 case 0x326:
   return 0x314a20;
 case 0x431:
   return 0x317c00;
 case 0x330:
   return 0x314e80;
 case 0x331:
   return 0x314ef0;
 case 0x332:
   return 0x314f60;
 case 0x333:
   return 0x314fd0;
 case 0x338:
   return 0x315200;
 case 0x339:
   return 0x315270;
 case 0x34f:
   return 0x3159e0;
 case 0x351:
   return 0x315ac0;
 case 0x33f:
   return 0x315510;
 case 0x346:
   return 0x315820;
 case 0x354:
   return 0x315c10;
 case 0x355:
   return 0x315c80;
 case 0x356:
   return 0x315cf0;
 case 0x358:
   return 0x315dd0;
 case 0x35a:
   return 0x315eb0;
 case 0x416:
   return 0x317180;
 case 0x35b:
 case 0x34e:
 case 0x40b:
 case 0x40f:
 case 0x41e:
   return 0x314390;
 case 0x357:
   return 0x315d60;
 case 0x3d0:
 case 0x3d9:
 case 0x3e1:
 case 0x3e2:
 case 0x3da:
 case 0x3db:
 case 0x3dc:
 case 0x3dd:
   return 0x316540;
 case 0x35d:
   return 0x315f90;
 case 0x35e:
   return 0x316000;
 case 0x35f:
   return 0x316070;
 case 0x382:
 case 0x3b4:
 case 0x3a9:
 case 0x3aa:
   return 0x316150;
 case 0x406:
   return 0x316b60;
 case 0x407:
   return 0x316bd0;
 case 0x408:
   return 0x316c40;
 case 0x409:
   return 0x316cb0;
 case 0x40a:
   return 0x316d20;
 case 0x40d:
   return 0x316e00;
 case 0x41d:
   return 0x317490;
 case 0x426:
   return 0x317810;
 case 0x429:
   return 0x3178f0;
 case 0x420:
   return 0x317570;
 case 0x421:
   return 0x3175e0;
 case 0x422:
   return 0x317650;
 case 0x423:
   return 0x3176c0;
 case 0x424:
   return 0x317730;
 case 0x428:
   return 0x317880;
 case 0x42c:
   return 0x3179d0;
 case 0x42b:
   return 0x317960;
 case 0x42d:
   return 0x317a40;
 case 0x40e:
   return 0x316e70;
 case 0x40c:
   return 0x316d90;
 case 0x425:
   return 0x3177a0;
 case 0x410:
   return 0x316ee0;
 case 0x419:
   return 0x3172d0;
 case 0x41a:
   return 0x317340;
 case 0x41f:
   return 0x317500;
 case 0x42e:
   return 0x317ab0;
 case 0x41b:
   return 0x3173b0;
 case 0x430:
   return 0x317b90;
 case 0x411:
   return 0x316f50;
 case 0x412:
   return 0x316fc0;
 case 0x413:
   return 0x317030;
 case 0x41c:
   return 0x317420;
 case 0x3b0:
   return 0x3162a0;
 case 0x3b5:
   return 0x3163f0;
 case 0x3d3:
 case 0x3d4:
 case 0x3d5:
   return 0x316540;
 default:
   return 0x30fe68;
 }
}
static gh_scene_placement_status construct(uint8_t*p,size_t n,gh_title_player_view*out){
 if(gh_om_base_construct_001b6e90(p,n,out)!=GH_PLACE_OK)return GH_PLACE_BOUNDS;
 /* 1BBEB8 */put(p,0x214,0x4292f0);vf0(p,0x610);put(p,0x620,0);put(p,0x634,0);half(p,0x630,0);put(p,0x644,0);
 /* 186738 seven0x60 records; only first5VF0 andbyte54 written. */
 put(p,0x214,0x422f90);for(unsigned i=0;i<7;i++){size_t o=0x650+(size_t)i*0x60;for(unsigned j=0;j<5;j++)vf0(p,o+j*16);p[o+0x54]=0;}
 out->original_vtable214=0x422f90;out->original_kind4ac=0x4289f0;out->initial_memory=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;return GH_PLACE_OK;
}
/* 3140F0 ->18EEA8: identical seven-record door base, distinct class VT. */
static gh_scene_placement_status construct_om30f(uint8_t *p,size_t n,gh_title_player_view *out)
{
 gh_scene_placement_status status=construct(p,n,out);
 if(!status){put(p,0x214,0x423d40);out->original_vtable214=0x423d40;}
 return status;
}
/* Native bindings for the original creator/vtable targets. Unknown classes
 * have no allocation/empty virtual substitute. */
static size_t class_bytes(uint32_t type)
{
  if(type==0x3ea)return 0x610;
  if (type == 0x416)
    return 0x610;
  if (type == 0x42c)
    return 0x780;
  if (type == 0x42b)
    return 0xa30;
  if (type == 0x421)
    return 0x680;
  if (type == 0x422)
    return 0x780;
  if (type == 0x426)
    return 0x610;
  if (type == 0x429)
    return 0x770;
  if (type == 0x420 || type == 0x42d || type == 0x423 || type == 0x428)
    return 0x6b0;
  if (gh_om_placed_weapon_kind(type))
    return 0x790;
  const gh_om_fragment_profile *fragment = gh_om_fragment_profile_for(type);
  if (fragment)
    return fragment->bytes;
  switch (type) {
  case 0x300:
  case 0x30f:
    return 0x8f0;
  case 0x301:
    return 0x8a0;
  case 0x303:
    return 0x9e0;
  case 0x304:
    return 0x850;
  case 0x305:
    return 0x860;
  case 0x307:
    return 0xce0;
  case 0x30a:
    return 0x9c0;
  case 0x30b:
  case 0x30c:
  case 0x332:
    return 0x8a0;
  case 0x30e:
    return 0x610;
  case 0x310:
    return 0x920;
  case 0x311:
    return GH_OM311_BYTES;
  case 0x313:
    return 0x8f0;
  case 0x317:
  case 0x318:
    return 0x860;
  case 0x319:
    return 0x800;
  case 0x31a:
    return GH_OM31A_BYTES;
  case 0x31f:
    return 0xb30;
  case 0x320:
    return 0x800;
  case 0x322:
    return 0x9e0;
  case 0x323:
    return 0x9e0;
  case 0x324:
  case 0x326:
    return 0x610;
  case 0x325:
    return 0x9c0;
  case 0x338:
    return GH_OM338_BYTES;
  case 0x339:
    return GH_OM339_BYTES;
  case 0x331:
  case 0x333:
    return 0x8f0;
  case 0x33f:
    return 0xb40;
  case 0x351:
    return 0x690;
  case 0x346:
    return 0xda0;
  case 0x314:
  case 0x354:
    return 0x6b0;
  case 0x355:
    return GH_OM355_BYTES;
  case 0x356:
  case 0x358:
  case 0x35b:
  case 0x34e:
  case 0x40b:
  case 0x40f:
  case 0x41e:
    return 0x600;
  case 0x34f:
  case 0x35a:
    return 0x7a0;
  case 0x357:
    return GH_OM357_BYTES;
  case 0x35d:
    return 0xb00;
  case 0x35e:
    return 0x630;
  case 0x35f:
  case 0x40a:
  case 0x40d:
  case 0x41d:
  case 0x424:
    return 0x780;
  case 0x382:
  case 0x3b4:
  case 0x3a9:
  case 0x3aa:
    return 0x790;
  case 0x3b0:
    return 0x640;
  case 0x3b5:
    return 0x860;
  case 0x308:
    return 0x910;
  case 0x309:
    return 0x9c0;
  case 0x330:
  case 0x431:
  case 0x406:
  case 0x407:
  case 0x408:
  case 0x409:
    return 0x610;
  case 0x40e:
    return 0xdb0;
  case 0x40c:
    return GH_OM40C_BYTES;
  case 0x425:
    return 0x600;
  case 0x410:
  case 0x419:
  case 0x41f:
  case 0x42e:
    return 0x8a0;
  case 0x41a:
    return 0x9c0;
  case 0x41b:
    return 0x8e0;
  case 0x411:
    return 0xb40;
  case 0x412:
  case 0x413:
    return 0xd40;
  case 0x41c:
    return GH_OM041C_BYTES;
  case 0x430:
    return GH_OL30_BYTES;
  case 0x3d0:
  case 0x3d9:
  case 0x3e1:
  case 0x3e2:
  case 0x3da:
  case 0x3db:
  case 0x3dc:
  case 0x3dd:
  case 0x3d3:
  case 0x3d4:
  case 0x3d5:
    return 0x690;
  default:
    return 0;
  }
}
/* 316310 allocates/zeroes770 before original OM3B2 1B36E0.
 * SQC2 VF0 writes fourteen (0,0,0,1) vectors, not integer zero quads. */
static gh_scene_placement_status construct_r501_3b2(void *memory, size_t size, gh_title_player_view *out)
{
  if (size < 0x770)
    return GH_PLACE_BOUNDS;
  gh_scene_placement_status status = gh_om_base_construct_001b6e90(memory, size, out);
  if (status)
    return status;
  uint8_t *p = memory;
  put(p, 0x214, 0x428650);
  out->original_vtable214 = 0x428650;
  for (unsigned off = 0x660; off <= 0x730; off += 16) {
    memset(p + off, 0, 12);
    put(p, off + 12, 0x3f800000);
  }
  p[0x610] = p[0x611] = p[0x612] = 0;
  const unsigned words[] = {0x600, 0x614, 0x618, 0x640, 0x644, 0x648, 0x64c, 0x740, 0x744, 0x748, 0x74c};
  for (unsigned i = 0; i < sizeof(words) / sizeof(*words); i++)
    put(p, words[i], 0);
  memset(p + 0x61c, 0, 8 * 4);
  return GH_PLACE_OK;
}
/* 315BA0 zeroes 0x630 bytes before invoking 1A7788. */
static gh_scene_placement_status construct_om353(void *memory,size_t size,gh_title_player_view *out)
{
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,size,out);
 if(status)return status;
 uint8_t *actor=memory;
 out->original_vtable214=0x4275c8;
 put(actor,0x214,out->original_vtable214);
 memset(actor+0x600,0xff,16);
 memset(actor+0x610,0,3);
 actor[0x614]=0;
 actor[0x615]=0;
 return GH_PLACE_OK;
}

static gh_scene_placement_status construct_om356(void *memory,size_t size,gh_title_player_view *out)
{
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,size,out);
 if(status)return status;
 out->original_vtable214=0x427880; /* 1A86F8 */
 put(memory,0x214,out->original_vtable214);
 return GH_PLACE_OK;
}

/* Original315DD0/1A9688: cOm58 adds only its vtable to cOm.
 * 35B dispatches312548 ->314390 ->1B6E90, the genuine base cOm. */
static gh_scene_placement_status construct_om358(void *memory,size_t size,gh_title_player_view *out)
{
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,size,out);
 if(status)return status;
 put(memory,0x214,0x427b20);out->original_vtable214=0x427b20;return GH_PLACE_OK;
}
static gh_scene_placement_status initialize_om358(gh_om_init_state *state,gh_om_object *object,
 const gh_om_initializer_bindings *bindings,int *original)
{
 /* Matched1A96E8: commonInit, then original +250 bit10000. */
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(state,object,bindings,original);
 if(!status&&*original)put(object->view.bytes,0x250,word(object->view.bytes+0x250)|0x10000u);
 return status;
}

static gh_scene_placement_status construct_class(uint32_t type, void *p, size_t bytes,
                                                 gh_title_player_view *out)
{
 if(type==0x3ea)return gh_om3ea_construct_001be8b0(p,bytes,out);
  if (type == 0x416) {
    /* 317180 -> 178810. OL16 and OM16 share the low byte only. */
    if (bytes < 0x610)
      return GH_PLACE_BOUNDS;
    gh_scene_placement_status e = gh_om_base_construct_001b6e90(p, bytes, out);
    if (e)
      return e;
    put((uint8_t *)p, 0x214, 0x421590);
    out->original_vtable214 = 0x421590;
    return GH_PLACE_OK;
  }
  if (type == 0x42c)
    return gh_ol2c_construct_001808e8(p, bytes, out);
  if (type == 0x42b)
    return gh_ol2b_construct_0017fb48(p, bytes, out);
  if (type == 0x421)
    return gh_ol21_construct_0017d5d0(p, bytes, out);
  if (type == 0x422)
    return gh_ol22_construct_0017e0f8(p, bytes, out);
  if (type == 0x426)
    return gh_ol26_construct_0017ee40(p, bytes, out);
  if (type == 0x429)
    return gh_ol29_construct_0017f4e0(p, bytes, out);
  if (type == 0x420 || type == 0x42d || type == 0x423 || type == 0x428)
    return gh_om_single_door_construct(type, p, bytes, out);
  if (gh_om_placed_weapon_kind(type))
    return gh_om382_construct_001c9140(p, bytes, out);
  const gh_om_fragment_profile *fragment = gh_om_fragment_profile_for(type);
  if (fragment)
    return gh_om_fragment_construct(fragment, p, bytes, out);
  switch (type) {
  case 0x41b:
    return gh_ol1b_construct_0017aad8(p, bytes, out);
  case 0x425:
    return gh_ol25_construct_0017ec08(p, bytes, out);
  case 0x300:
    return construct(p, bytes, out);
  case 0x30f:
    return construct_om30f(p, bytes, out);
  case 0x301:
    return gh_om301_construct_00186998(p, bytes, out);
  case 0x303:
    return gh_om303_construct_001879c8(p, bytes, out);
  case 0x304:
    return gh_om304_construct_00187c88(p, bytes, out);
  case 0x305:
    return gh_om305_construct_00188a68(p, bytes, out);
  case 0x307:
    return gh_om307_construct_00188f80(p, bytes, out);
  case 0x30b:
    return gh_om30b_construct_0018cea0(p, bytes, out);
  case 0x30c:
    return gh_om30c_construct_0018dc58(p, bytes, out);
  case 0x332:
    return gh_om332_construct_0019c588(p, bytes, out);
  case 0x30a:
    return gh_om30a_construct_0018c098(p, bytes, out);
  case 0x411:
    return gh_ol11_construct_001747a8(p, bytes, out);
  case 0x410:
  case 0x419:
  case 0x41a:
  case 0x41f:
  case 0x42e:
    return gh_ol10_19_construct(type, p, bytes, out);
  case 0x30e:
    return gh_om30e_construct_0018ec98(p, bytes, out);
  case 0x330:
  case 0x431:
  case 0x406:
  case 0x407:
  case 0x408:
  case 0x409:
    return gh_om_simple_box_construct(type, p, bytes, out);
  case 0x313:
  case 0x331:
  case 0x333:
    return gh_om_r101_door_construct(type, p, bytes, out);
  case 0x351:
    return gh_om351_construct_001a5fd8(p, bytes, out);
  case 0x317:
  case 0x318:
  case 0x319:
    return gh_om_r101_fragment_construct(type, p, bytes, out);
  case 0x310:
    return gh_om310_construct_0018f110(p, bytes, out);
  case 0x311:
    return gh_om311_construct_001901c8(p, bytes, out);
  case 0x31a:
    return gh_om31a_construct_001931f0(p, bytes, out);
  case 0x31f:
    return gh_om31f_construct_00193ea8(p, bytes, out);
  case 0x320:
    return gh_om320_construct_00195c20(p, bytes, out);
  case 0x322:
    return gh_om322_construct_00196058(p, bytes, out);
  case 0x323:
    return gh_om323_construct_00197680(p, bytes, out);
  case 0x324:
    return gh_om324_construct_00198ca8(p, bytes, out);
  case 0x325:
    return gh_om325_construct_00198fb8(p, bytes, out);
  case 0x326:
    return gh_om326_construct_00199dc0(p, bytes, out);
  case 0x338:
    return gh_om338_construct_0019ded0(p, bytes, out);
  case 0x339:
    return gh_om339_construct_0019e1c0(p, bytes, out);
  case 0x33f:
    return gh_om33f_construct_0019f0a8(p, bytes, out);
  case 0x346:
    return gh_om346_construct_001a0d68(p, bytes, out);
  case 0x412:
  case 0x413:
    return gh_ol12_pair_construct(type, p, bytes, out);
  case 0x34f:
    return gh_om34f_construct_001a42e8(p, bytes, out);
  case 0x314:
    return gh_om_single_door_construct(type, p, bytes, out);
  case 0x354:
    return gh_om354_construct_001a8150(p, bytes, out);
  case 0x357:
    return gh_om357_construct_001a88b0(p, bytes, out);
  case 0x355:
    return gh_om355_construct_001a8348(p, bytes, out);
  case 0x356:
    return construct_om356(p, bytes, out);
  case 0x358:
    return construct_om358(p, bytes, out);
  case 0x35a:
    return gh_om35a_construct_001abd40(p, bytes, out);
  case 0x35b:
  case 0x34e:
  case 0x40b:
  case 0x40f:
  case 0x41e:
    return gh_om_base_construct_001b6e90(p, bytes, out);
  case 0x35d:
    return gh_om35d_construct_001ae798(p, bytes, out);
  case 0x35e:
    return gh_om35e_construct_001b0290(p, bytes, out);
  case 0x35f:
    return gh_om35f_construct_001b0b70(p, bytes, out);
  case 0x40a:
  case 0x40d:
  case 0x41d:
  case 0x424:
    return gh_om_door2_construct(type, p, bytes, out);
  case 0x382:
  case 0x3b4:
  case 0x3a9:
  case 0x3aa:
    return gh_om382_construct_001c9140(p, bytes, out);
  case 0x3b0:
    return gh_om3b0_construct_001b24e8(p, bytes, out);
  case 0x3b5:
    return gh_om3b5_construct_001b56d8(p, bytes, out);
  case 0x308:
    return gh_om308_construct_0018a598(p, bytes, out);
  case 0x309:
    return gh_om309_construct_0018b290(p, bytes, out);
  case 0x3d0:
  case 0x3d9:
  case 0x3e1:
  case 0x3e2:
  case 0x3da:
  case 0x3db:
  case 0x3dc:
  case 0x3dd:
  case 0x3d3:
  case 0x3d4:
  case 0x3d5:
    return gh_om_r101_item_construct_001c0068(p, bytes, out);
  case 0x40e:
    return gh_ol0e_construct_00171c90(p, bytes, out);
  case 0x40c:
    return gh_om40c_construct_00171070(p, bytes, out);
  case 0x41c:
    return gh_om041c_construct_0017b870(p, bytes, out);
  case 0x430:
    return gh_ol30_construct_00182888(p, bytes, out);
  default:
    return GH_PLACE_UNSUPPORTED;
  }
}
static size_t state_bytes(uint32_t type)
{
  if(type==0x3ea)return sizeof(gh_om_init_state);
  if (type == 0x416)
    return sizeof(gh_ol16_state);
  if (type == 0x42c)
    return sizeof(gh_om_init_state);
  if (type == 0x42b)
    return sizeof(gh_om_init_state);
  if (type == 0x421)
    return sizeof(gh_ol21_state);
  if (type == 0x422)
    return sizeof(gh_ol22_state);
  if (type == 0x429)
    return sizeof(gh_ol29_state);
  if (type == 0x426 || type == 0x420 || type == 0x42d || type == 0x423 || type == 0x428)
    return sizeof(gh_om_init_state);
  if (gh_om_placed_weapon_kind(type))
    return sizeof(gh_om382_state);
  if (type == 0x41b)
    return sizeof(gh_ol1b_state);
  if (gh_om_fragment_effect_bank(type))
    return sizeof(gh_om_ol_fragment_state);
  return type == 0x40e   ? sizeof(gh_ol0e_state)
         : type == 0x425 ? sizeof(gh_ol25_state)
         : type == 0x31f ? sizeof(gh_om31f_state)
         : type == 0x34f ? sizeof(gh_om34f_state)
         : (type == 0x35e || type == 0x35f || type == 0x40a || type == 0x40d || type == 0x41d ||
            type == 0x424)
             ? sizeof(gh_om35ef_state)
         : type == 0x3b0                                                      ? sizeof(gh_om3b0_state)
         : type == 0x3b5                                                      ? sizeof(gh_om3b5_state)
         : type == 0x311                                                      ? sizeof(gh_om311_state)
         : (type == 0x41c || type == 0x357 || type == 0x40c || type == 0x430) ? sizeof(gh_om041c_state)
         : (type == 0x382 || type == 0x3b4 || type == 0x3a9 || type == 0x3aa) ? sizeof(gh_om382_state)
         : type == 0x35a                                                      ? sizeof(gh_om35a_state)
         : type == 0x35d                                                      ? sizeof(gh_om35d_state)
         : (type == 0x346 || type == 0x412 || type == 0x413)                  ? sizeof(gh_om346_state)
         : type == 0x323                                                      ? sizeof(gh_om323_state)
         : type == 0x322                                                      ? sizeof(gh_om322_state)
         : type == 0x310                                                      ? sizeof(gh_om310_state)
         : (type == 0x300 || type == 0x30f || type == 0x313 || type == 0x331 || type == 0x333 ||
            type == 0x351 || type == 0x34f || type == 0x314 || type == 0x354 || type == 0x355 ||
            type == 0x356 || type == 0x358 || type == 0x35b || type == 0x34e || type == 0x40b ||
            type == 0x40f || type == 0x41e || type == 0x3d0 || type == 0x3d9 || type == 0x3e1 ||
            type == 0x3e2 || type == 0x3da || (type >= 0x3db && type <= 0x3dd) ||
            (type >= 0x3d3 && type <= 0x3d5))
             ? sizeof(gh_om_init_state)
         : type == 0x307 ? sizeof(gh_om307_state)
                         : sizeof(gh_om303_state);
}
static uint32_t state_frontier(const gh_om_object *o)
{
  if(o->source.type==0x3ea)return o->initialization->frontier;
  if (o->source.type == 0x416)
    return o->initialization->frontier;
  if (o->source.type == 0x42c)
    return o->initialization->frontier;
  if (o->source.type == 0x42b)
    return o->initialization->frontier;
  if (o->source.type == 0x421 || o->source.type == 0x422)
    return o->initialization->frontier;
  if (o->source.type == 0x426 || o->source.type == 0x429 || o->source.type == 0x420 ||
      o->source.type == 0x42d || o->source.type == 0x423 || o->source.type == 0x428)
    return o->initialization->frontier;
  if (gh_om_placed_weapon_kind(o->source.type))
    return ((gh_om382_state *)o->initialization)->frontier;
  return o->source.type == 0x40e   ? ((gh_ol0e_state *)o->initialization)->frontier
         : o->source.type == 0x425 ? o->initialization->frontier
         : o->source.type == 0x31f ? o->initialization->frontier
         : (o->source.type == 0x35e || o->source.type == 0x35f || o->source.type == 0x40a ||
            o->source.type == 0x40d || o->source.type == 0x41d || o->source.type == 0x424)
             ? ((gh_om35ef_state *)o->initialization)->frontier
         : o->source.type == 0x3b0 ? o->initialization->frontier
         : o->source.type == 0x3b5 ? o->initialization->frontier
         : o->source.type == 0x311 ? ((gh_om311_state *)o->initialization)->frontier
         : (o->source.type == 0x41c || o->source.type == 0x357 || o->source.type == 0x40c ||
            o->source.type == 0x430)
             ? ((gh_om041c_state *)o->initialization)->frontier
         : (o->source.type == 0x382 || o->source.type == 0x3b4 || o->source.type == 0x3a9 ||
            o->source.type == 0x3aa)
             ? ((gh_om382_state *)o->initialization)->frontier
         : o->source.type == 0x35a ? ((gh_om35a_state *)o->initialization)->common.frontier
         : o->source.type == 0x35d ? ((gh_om35d_state *)o->initialization)->frontier
         : (o->source.type == 0x346 || o->source.type == 0x412 || o->source.type == 0x413)
             ? ((gh_om346_state *)o->initialization)->frontier
         : o->source.type == 0x323 ? ((gh_om323_state *)o->initialization)->frontier
         : o->source.type == 0x322 ? ((gh_om322_state *)o->initialization)->frontier
         : (o->source.type == 0x300 || o->source.type == 0x30f || o->source.type == 0x313 ||
            o->source.type == 0x331 || o->source.type == 0x333 || o->source.type == 0x351 ||
            o->source.type == 0x34f || o->source.type == 0x314 || o->source.type == 0x354 ||
            o->source.type == 0x355 || o->source.type == 0x356 || o->source.type == 0x358 ||
            o->source.type == 0x35b || o->source.type == 0x34e || o->source.type == 0x40b ||
            o->source.type == 0x40f || o->source.type == 0x41e || o->source.type == 0x3d0 ||
            o->source.type == 0x3d9 || o->source.type == 0x3e1 || o->source.type == 0x3e2 ||
            o->source.type == 0x3da || (o->source.type >= 0x3db && o->source.type <= 0x3dd) ||
            (o->source.type >= 0x3d3 && o->source.type <= 0x3d5))
             ? o->initialization->frontier
         : o->source.type == 0x307 ? ((gh_om307_state *)o->initialization)->frontier
                                   : ((gh_om303_state *)o->initialization)->frontier;
}
static gh_scene_placement_status initialize_class(gh_om_factory*f,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
  if (o->source.type == 0x3ea) {
    if (!b || !b->work || b->work->room != 1 || !gh_om3ea_resource(o))
      return GH_PLACE_ARGUMENT;
    gh_scene_placement_status status = gh_om_common_initialize_001b6fb8(o->initialization, o, b, out);
    if (!status && *out)
      put(o->view.bytes, 0x5b8, word(o->view.bytes + 0x5b8) | 8u);
    return status;
  }

 if(o->source.type==0x42c)return gh_ol2c_initialize_00180a10(o->initialization,o,b,out);
 if(o->source.type==0x42b)return gh_ol2b_initialize_0017fc58(o->initialization,o,b,out);
 if(o->source.type==0x421)return gh_ol21_initialize_0017d680((gh_ol21_state*)o->initialization,o,b,out);if(o->source.type==0x422)return gh_ol22_initialize_0017e1e8((gh_ol22_state*)o->initialization,o,b,out);
 if(o->source.type==0x426)return gh_ol26_initialize_0017eea0(o->initialization,o,b,out);
 if(o->source.type==0x429)return gh_ol29_initialize_0017f5d0(o->initialization,o,b,out);if(o->source.type==0x420||o->source.type==0x42d||o->source.type==0x423||o->source.type==0x428)return gh_om_single_door_initialize(o->initialization,o,b,out);
 if(gh_om_placed_weapon_kind(o->source.type))return gh_om382_initialize_001c9268((gh_om382_state*)o->initialization,o,b,out);
 const gh_om_fragment_profile *fragment=gh_om_fragment_profile_for(o->source.type);
 if(fragment)return gh_om_fragment_initialize(fragment,(gh_om303_state*)o->initialization,o,b,out);
 switch (o->source.type) {
 case 0x40e:
   return gh_ol0e_initialize_00171de8((gh_ol0e_state *)o->initialization, o, b, out);
 case 0x41b:
   return gh_ol1b_initialize_0017ac90((gh_om303_state *)o->initialization, o, b, out);
 case 0x425:
   return gh_ol25_initialize_0017ec98((gh_ol25_state *)o->initialization, o, b, out);
 case 0x31f:
   return gh_om31f_initialize_00194080((gh_om31f_state *)o->initialization, o, b, out);
 case 0x3b0:
   return gh_om3b0_initialize_001b2548((gh_om3b0_state *)o->initialization, o, b, out);
 case 0x3b5:
   return gh_om3b5_initialize_001b57e8((gh_om3b5_state *)o->initialization, o, b, f, out);
 case 0x351:
   return gh_om351_initialize_001a6098(o->initialization, o, b, out);
 case 0x300:
 case 0x30f:
 case 0x313:
 case 0x331:
 case 0x333:
   return gh_om_door_initialize_001b7118(o->initialization, o, b, out);
 case 0x301:
   return gh_om301_initialize_00186a80((gh_om309_state *)o->initialization, o, b, out);
 case 0x303:
   return gh_om303_initialize_00187a78((gh_om303_state *)o->initialization, o, b, out);
 case 0x304:
   return gh_om304_initialize_00187d88((gh_om304_state *)o->initialization, o, b, out);
 case 0x305:
   return gh_om305_initialize_00188b50((gh_om305_state *)o->initialization, o, b, out);
 case 0x307:
   return gh_om307_initialize_001890b0((gh_om307_state *)o->initialization, o, b, out);
 case 0x30b:
   return gh_om30b_initialize_0018cf88((gh_om309_state *)o->initialization, o, b, out);
 case 0x30c:
   return gh_om30c_initialize_0018dd40((gh_om309_state *)o->initialization, o, b, out);
 case 0x332:
   return gh_om332_initialize_0019c670((gh_om309_state *)o->initialization, o, b, out);
 case 0x30a:
   return gh_om30a_initialize_0018c180((gh_om30a_state *)o->initialization, o, b, out);
 case 0x411:
   return gh_ol11_initialize_00174890((gh_om30a_state *)o->initialization, o, b, out);
 case 0x410:
 case 0x419:
 case 0x41a:
 case 0x41f:
 case 0x42e:
   return gh_ol10_19_initialize((gh_om30a_state *)o->initialization, o, b, out);
 case 0x30e:
   return gh_om30e_initialize_0018ed30((gh_om30e_state *)o->initialization, o, b, out);
 case 0x330:
 case 0x431:
 case 0x406:
 case 0x407:
 case 0x408:
 case 0x409:
   return gh_om_simple_box_initialize((gh_om30e_state *)o->initialization, o, b, out);
 case 0x310:
   return gh_om310_initialize_0018f218((gh_om310_state *)o->initialization, o, b, out);
 case 0x311:
   return gh_om311_initialize_001902f8((gh_om311_state *)o->initialization, o, b, out);
 case 0x317:
 case 0x318:
 case 0x319:
 case 0x31a:
   return gh_om31a_initialize_001932d8((gh_om303_state *)o->initialization, o, b, out);
 case 0x320:
   return gh_om320_initialize_00195d08((gh_om320_state *)o->initialization, o, b, out);
 case 0x322:
   return gh_om322_initialize_00196188((gh_om322_state *)o->initialization, o, b, out);
 case 0x323:
   return gh_om323_initialize_001977b0((gh_om323_state *)o->initialization, o, b, out);
 case 0x324:
   return gh_om324_initialize_00198d40((gh_om324_state *)o->initialization, o, b, out);
 case 0x325:
   return gh_om325_initialize_001990a0((gh_om309_state *)o->initialization, o, b, out);
 case 0x326:
   return gh_om326_initialize_00199e58((gh_om30e_state *)o->initialization, o, b, out);
 case 0x338:
   return gh_om338_initialize_0019dfb8((gh_om303_state *)o->initialization, o, b, out);
 case 0x339:
   return gh_om339_initialize_0019e2a8((gh_om303_state *)o->initialization, o, b, out);
 case 0x33f:
   return gh_om33f_initialize_0019f190((gh_om33f_state *)o->initialization, o, b, out);
 case 0x346:
   return gh_om346_initialize_001a0e98((gh_om346_state *)o->initialization, o, b, out);
 case 0x412:
 case 0x413:
   return gh_ol12_pair_initialize((gh_om346_state *)o->initialization, o, b, out);
 case 0x34f:
   return gh_om34f_initialize_001a4430(o->initialization, o, b, out);
 case 0x314:
   return gh_om_single_door_initialize(o->initialization, o, b, out);
 case 0x354:
   return gh_om354_initialize_001a8200(o->initialization, o, b, out);
 case 0x355:
   return gh_om355_initialize_001a83e0(o->initialization, o, b, out);
 case 0x416: {
   /* 178870: clear the fall velocity only after the base model is bound. */
   gh_scene_placement_status e = gh_om_common_initialize_001b6fb8(o->initialization, o, b, out);
   if (!e && *out)
     put(o->view.bytes, 0x600, 0);
   return e;
 }
 case 0x358:return initialize_om358(o->initialization,o,b,out);
 case 0x35b:case 0x34e:case 0x40b:case 0x40f:case 0x41e:return gh_om_common_initialize_001b6fb8(o->initialization,o,b,out);
 case 0x356:return gh_om_common_initialize_001b6fb8(o->initialization,o,b,out); /* 1A8758 */case 0x35a:return gh_om35a_initialize_001abe80((gh_om35a_state*)o->initialization,o,b,out);
 case 0x40a:case 0x40d:case 0x41d:case 0x424:return gh_om_door2_initialize((gh_om_door2_state*)o->initialization,o,b,out);case 0x35e:case 0x35f:return gh_om35ef_initialize((gh_om35ef_state*)o->initialization,o,b,out);case 0x35d:return gh_om35d_initialize_001ae928((gh_om35d_state*)o->initialization,o,b,out);case 0x382:case 0x3b4:case 0x3a9:case 0x3aa:return gh_om382_initialize_001c9268((gh_om382_state*)o->initialization,o,b,out);case 0x308:return gh_om308_initialize_0018a680((gh_om309_state*)o->initialization,o,b,out);case 0x309:return gh_om309_initialize_0018b378((gh_om309_state*)o->initialization,o,b,out);case 0x3d0:case 0x3d9:case 0x3e1:case 0x3e2:case 0x3da:case 0x3db:case 0x3dc:case 0x3dd:case 0x3d3:case 0x3d4:case 0x3d5:return gh_om_r101_item_initialize_001c0128(o->initialization,o,b,out);case 0x40c:return gh_om40c_initialize_00171140((gh_om041c_state*)o->initialization,o,b,out);case 0x430:return gh_ol30_initialize_00182958((gh_om041c_state*)o->initialization,o,b,out);case 0x357:case 0x41c:return gh_om041c_initialize_0017b940((gh_om041c_state*)o->initialization,o,b,out);default:return GH_PLACE_UNSUPPORTED;
 }
}
static gh_scene_placement_status abort_class(gh_om_object *o)
{
  if(o->source.type==0x3ea)return gh_om_initialize_abort(o->initialization);
  if (o->source.type == 0x416)
    return gh_om_initialize_abort(o->initialization);
  if (o->source.type == 0x42c)
    return gh_om_initialize_abort(o->initialization);
  if (o->source.type == 0x42b)
    return gh_om_initialize_abort(o->initialization);
  if (o->source.type == 0x421)
    return gh_ol21_abort((gh_ol21_state *)o->initialization);
  if (o->source.type == 0x422)
    return gh_om_initialize_abort(o->initialization);
  if (o->runtime_created) {
    if (o->runtime_kind == 0x350)
      return gh_om350_abort((gh_om350_state *)o->initialization);
    if (o->runtime_kind == 0x371)
      return gh_om371_abort((gh_om371_state *)o->initialization);
    if (o->runtime_kind == 0x359)
      return gh_om359_abort((gh_om359_state *)o->initialization);
    if (o->runtime_kind == 0x3b3)
      return gh_om3b3_abort((gh_om3b3_state *)o->initialization);
    if (o->runtime_kind == 0x3b2 || o->runtime_kind == 0x427 || o->runtime_kind == 0x3c7)
      return gh_om_initialize_abort(o->initialization);
    if (o->runtime_kind == 0x3b6)
      return gh_om_initialize_abort(o->initialization);
    if (o->runtime_kind == 0x3bb)
      return gh_om3bb_abort((gh_om3bb_state *)o->initialization);
    if (o->runtime_kind == 0x35c || o->runtime_kind == 0x3bd || o->runtime_kind == 0x3eb ||
        gh_om_card_resource(o) ||
        o->runtime_kind == 0x353 || o->runtime_kind == 0x3da ||
        (o->runtime_kind >= 0x3d3 && o->runtime_kind <= 0x3d5) || gh_om_runtime_field_item(o->runtime_kind))
      return gh_om_initialize_abort(o->initialization);
    if (o->runtime_kind == 0x364)
      return gh_om364_abort((gh_om364_state *)o->initialization);
    if (o->runtime_kind == 0x3be)
      return gh_om3be_abort((gh_om3be_state *)o->initialization);
    if (o->runtime_kind == 0x376 || o->runtime_kind == 0x363 || o->runtime_kind == 0x365 ||
        o->runtime_kind == 0x373 || o->runtime_kind == 0x36a || o->runtime_kind == 0x36e ||
        o->runtime_kind == 0x37a || o->runtime_kind == 0x37e || o->runtime_kind == 0x3b1 ||
        o->runtime_kind == 0x3b8) {
      /* Host owner cleanup may follow an already completed original mark. End
   * the pending bank only while the real child model is still registered. */
      if (o->runtime_kind == 0x3b8 && o->em11_deferred_effects) {
        uint32_t at = 0;
        if (gh_om3b8_finish_deferred_bank(o, o->em11_deferred_effects, &at))
          return GH_PLACE_BUSY;
      }
      if (o->initialization->model.external_owner &&
          gh_actor_model_clear_external_parent(&o->initialization->model, o))
        return GH_PLACE_BUSY;
      gh_scene_placement_status status = gh_om382_abort((gh_om382_state *)o->initialization);
      if (status)
        return status;
      return o->runtime_kind == 0x3b8 ? gh_om3b8_release_bank_pin(o) : GH_PLACE_OK;
    }
    return GH_PLACE_UNSUPPORTED;
  }
  if (o->source.type == 0x426 || o->source.type == 0x429 || o->source.type == 0x420 ||
      o->source.type == 0x42d || o->source.type == 0x423 || o->source.type == 0x428)
    return gh_om_initialize_abort(o->initialization);
  if (gh_om_placed_weapon_kind(o->source.type))
    return gh_om382_abort((gh_om382_state *)o->initialization);
  if (gh_om_fragment_effect_bank(o->source.type))
    return gh_om_ol_fragment_abort((gh_om_ol_fragment_state *)o->initialization);
  if (gh_om_fragment_profile_for(o->source.type))
    return gh_om303_abort((gh_om303_state *)o->initialization);
  switch (o->source.type) {
  case 0x40e:
    return gh_ol0e_abort((gh_ol0e_state *)o->initialization);
  case 0x3b0:
    return gh_om3b0_abort((gh_om3b0_state *)o->initialization);
  case 0x41b:
    return gh_om303_abort((gh_om303_state *)o->initialization);
  case 0x425:
    return gh_ol25_abort((gh_ol25_state *)o->initialization);
  case 0x31f:
    return gh_om31f_abort((gh_om31f_state *)o->initialization);
  case 0x300:
  case 0x30f:
  case 0x313:
  case 0x331:
  case 0x333:
  case 0x351:
  case 0x3d0:
  case 0x3d9:
  case 0x3e1:
  case 0x3e2:
  case 0x3da:
  case 0x3db:
  case 0x3dc:
  case 0x3dd:
  case 0x3d3:
  case 0x3d4:
  case 0x3d5:
    return gh_om_initialize_abort(o->initialization);
  case 0x303:
    return gh_om303_abort((gh_om303_state *)o->initialization);
  case 0x304:
    return gh_om304_abort((gh_om304_state *)o->initialization);
  case 0x305:
    return gh_om305_abort((gh_om305_state *)o->initialization);
  case 0x307:
    return gh_om307_abort((gh_om307_state *)o->initialization);
  case 0x30a:
  case 0x411:
  case 0x410:
  case 0x419:
  case 0x41a:
  case 0x41f:
  case 0x42e:
    return gh_om30a_abort((gh_om30a_state *)o->initialization);
  case 0x30e:
  case 0x326:
  case 0x330:
  case 0x431:
  case 0x406:
  case 0x407:
  case 0x408:
  case 0x409:
    return gh_om30e_abort((gh_om30e_state *)o->initialization);
  case 0x310:
    return gh_om310_abort((gh_om310_state *)o->initialization);
  case 0x311:
    return gh_om311_abort((gh_om311_state *)o->initialization);
  case 0x317:
  case 0x318:
  case 0x319:
  case 0x31a:
    return gh_om303_abort((gh_om303_state *)o->initialization);
  case 0x320:
    return gh_om320_abort((gh_om320_state *)o->initialization);
  case 0x322:
    return gh_om322_abort((gh_om322_state *)o->initialization);
  case 0x323:
    return gh_om323_abort((gh_om323_state *)o->initialization);
  case 0x324:
    return gh_om324_abort((gh_om324_state *)o->initialization);
  case 0x338:
  case 0x339:
    return gh_om303_abort((gh_om303_state *)o->initialization);
  case 0x33f:
    return gh_om33f_abort((gh_om33f_state *)o->initialization);
  case 0x346:
  case 0x412:
  case 0x413:
    return gh_om346_abort((gh_om346_state *)o->initialization);
  case 0x314:
  case 0x354:
    return gh_om354_abort(o->initialization);
  case 0x34f:
  case 0x355:
  case 0x356:
  case 0x358:
  case 0x35b:
  case 0x34e:
  case 0x40b:
  case 0x40f:
  case 0x41e:
  case 0x3b5:
    return gh_om_initialize_abort(o->initialization);
  case 0x35a:
    return gh_om35a_abort((gh_om35a_state *)o->initialization);
  case 0x40a:
  case 0x40d:
  case 0x41d:
  case 0x424:
    return gh_om_door2_abort((gh_om_door2_state *)o->initialization);
  case 0x35e:
  case 0x35f:
    return gh_om35ef_abort((gh_om35ef_state *)o->initialization);
  case 0x35d:
    return gh_om35d_abort((gh_om35d_state *)o->initialization);
  case 0x382:
  case 0x3b4:
  case 0x3a9:
  case 0x3aa:
    return gh_om382_abort((gh_om382_state *)o->initialization);
  case 0x301:
  case 0x308:
  case 0x309:
  case 0x30b:
  case 0x30c:
  case 0x325:
  case 0x332:
    return gh_om309_abort((gh_om309_state *)o->initialization);
  case 0x430:
  case 0x40c:
  case 0x357:
  case 0x41c:
    return gh_om041c_abort((gh_om041c_state *)o->initialization);
  default:
    return GH_PLACE_UNSUPPORTED;
  }
}
gh_scene_placement_status gh_om_factory_bind(gh_om_factory*f,const gh_om_factory_bindings*b,size_t capacity){
 if(!f||!b||!b->pools||!b->pools->initialized||!b->work||!b->room_state||!b->room_state->active||!b->objects||!b->room_objects||!capacity||capacity>65535)return GH_PLACE_ARGUMENT;
 if(f->bound||f->objects)return GH_PLACE_BUSY;gh_om_object*o=calloc(capacity,sizeof(*o));if(!o)return GH_PLACE_MEMORY;
 f->objects=o;f->capacity=capacity;f->bindings=*b;f->bound=1;return GH_PLACE_OK;
}
/* The 2C3 item indirection uses the *ready* room list, in slot order.
 * 292AF0 rechecks the count after each rejected entry. With no match
 * 1C3E38 bypasses both the load and the extra bank request. */
static gh_scene_placement_status box_enemy_resource_00292af0(gh_om_factory *f)
{
 const gh_om_factory_bindings *b=&f->bindings;
 if(!b->resources)return fail(f,0x292af0,0,GH_PLACE_UNSUPPORTED);
 for(int i=0;;i++){
  uint32_t pc=0,kind;
  int count;
  gh_object_status e=gh_game_objects_ready_count_0028fe58(b->room_objects,b->resources,&count,&pc);
  if(e)return fail(f,pc?pc:0x28fe58,e,GH_PLACE_UNSUPPORTED);
  if(i>=count)return GH_PLACE_OK;
  e=gh_game_objects_ready_kind_0028fed8(b->room_objects,b->resources,i,&kind,&pc);
  if(e)return fail(f,pc?pc:0x28fed8,e,GH_PLACE_UNSUPPORTED);
  /* 292AF0 selects the first eligible ready physical resource and
   * supplies a separate dependency for the enemy hidden in an OMS 2C3
   * container. 1C3E40 keeps the physical resource as the bank owner. */
  uint32_t dependency;
  switch(kind){
  case 0x202:
  case 0x208:
  case 0x278:
    dependency = 0x20f;
    break;
  case 0x207:
  case 0x20d:
  case 0x270:
    dependency = 0x210;
    break;
  case 0x21d:
  case 0x276:
    dependency = 0x226;
    break;
  default:
    continue;
  }
  int ready = 0;
  e = gh_game_objects_check_ready_001ff238(b->room_objects, kind, b->resources, &ready, &pc);
  if (e || !ready)
    return fail(f, pc ? pc : 0x1fe9b8, kind, GH_PLACE_UNSUPPORTED);
  if (b->resources->sound_check != gh_enemy_se_object_sound_check || !b->resources->sound_context)
    return fail(f, 0x1feaa0, kind, GH_PLACE_UNSUPPORTED);
  gh_object_sound_load bank = {0};
  e = gh_game_object_sounds_001feaa0(&bank, b->room_objects, kind, dependency, 0, b->work,
                                     b->resources->sound_context, b->resources->threads, &pc);
  if (e || bank.missing)
    return fail(f, pc ? pc : 0x1feaa0, e, GH_PLACE_UNSUPPORTED);
  return GH_PLACE_OK;
 }
}

gh_scene_placement_status gh_om_factory_create_record(gh_om_factory*f,const gh_om_placement_record*r,int*out){
 if(!f||!f->bound||!r||!r->bytes||r->size<64||!out)return GH_PLACE_ARGUMENT;*out=0;f->frontier=0;f->detail=0;
 /* OM and OL share the low byte. Reject a mismatched decoded kind before
  * allocating or issuing a serial, including on partial Init retries. */
 if(r->version>=2&&r->type!=gh_om_record_type(r->bytes,r->version))
  return fail(f,0x30fe68,r->type,GH_PLACE_UNSUPPORTED);
 /* This slice retains the current partialobject atcount; virtualInit hasnot
  * returned, so the originalouterloop mustnot advance pastit. */
 if(f->runtime_pending){
  const gh_om3b5_state *parent=f->placement_pending?(const gh_om3b5_state*)f->placement_pending->initialization:NULL;
  if(!parent||f->placement_pending->source.type!=0x3b5||
     (f->runtime_pending!=parent->create&&f->runtime_pending!=parent->create+1))return GH_PLACE_BUSY;
 }
 if(!f->placement_pending&&f->count>=f->capacity)return GH_PLACE_MEMORY;
 gh_om_object*o=f->placement_pending?f->placement_pending:f->objects+f->count;
 if(o->stage&&o->source.bytes!=r->bytes)return GH_PLACE_BUSY;
 if(!o->stage){
  const gh_room_vector *all,*om;if(gh_room_registry_view(f->bindings.pools,0x754c30,&all)||gh_room_registry_view(f->bindings.pools,0x754c58,&om))return fail(f,0x30fb70,0,GH_PLACE_ARGUMENT);
  if(all->count>=all->capacity||om->count>=om->capacity)return GH_PLACE_OK;
  size_t object_bytes=class_bytes(r->type);if(!object_bytes)return fail(f,creator(r->type),r->type,GH_PLACE_UNSUPPORTED);
  uint32_t flags=word((const uint8_t*)f->bindings.work+0x594);if(flags&0x10000)return GH_PLACE_OK;
  gh_room_pool_status pe=gh_room_arena_allocate_002a9538(f->bindings.pools,0x754c10,flags,object_bytes,16,&o->allocation);
  if(pe)return fail(f,0x2a9538,pe,GH_PLACE_MEMORY);if(!o->allocation.pointer)return GH_PLACE_OK;
  memset(o->allocation.pointer,0,object_bytes);gh_scene_placement_status e=construct_class(r->type,o->allocation.pointer,object_bytes,&o->view);if(e)return e;o->view.initial_memory=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;o->source=*r;o->stage=1;
 }
 uint8_t*p=o->view.bytes;
 if(o->stage==1){if(!f->bindings.factory_serial)return fail(f,0x30fe68,0,GH_PLACE_UNSUPPORTED);
  p[0x2fc]=*f->bindings.factory_serial;*f->bindings.factory_serial=(uint8_t)(*f->bindings.factory_serial+1u);
  half(p,0x2fe,(uint16_t)r->type);put(p,0x2d0,0x20000000);half(p,0x300,(uint16_t)r->type);o->stage=2;
 }
 if(o->stage==2){
  gh_object_view existing;gh_object_status e=gh_game_objects_find(f->bindings.room_objects,r->type,&existing);
  if(e==GH_OBJECT_MISSING){
   if(!f->bindings.resources)return fail(f,0x1fe8a0,r->type,GH_PLACE_UNSUPPORTED);
   uint32_t frontier=0;e=gh_game_objects_load_wait_001fe8a0(&o->resource_load,f->bindings.objects,r->type,f->bindings.resources,1,&o->resource,&frontier);
   if(e)return fail(f,frontier?frontier:0x1fe8a0,e,GH_PLACE_UNSUPPORTED);
   if(!o->resource.bytes)return fail(f,0x1fe8a0,r->type,GH_PLACE_MEMORY);
   o->resource_manager=f->bindings.objects;
  }else{
   if(e!=GH_OBJECT_OK)return fail(f,0x1fea48,e,GH_PLACE_BOUNDS);
   e=gh_game_objects_acquire_001fea48(f->bindings.room_objects,r->type,&o->resource);if(e)return fail(f,0x1fea48,e,GH_PLACE_BOUNDS);
   o->resource_manager=f->bindings.room_objects;
  }
  o->acquired=1;/* raw304/2C8 guestpointers stayzero; typedresource retained. */o->stage=3;
 }
 if(o->stage==3){gh_room_pool_status e=gh_room_object_register(f->bindings.pools,o,f,GH_ROOM_OBJECT_OM,9,&o->handle);if(e)return fail(f,0x30fcc0,e,GH_PLACE_MEMORY);o->registered=1;o->stage=4;}
 /* Actualdoorvtable422F90+9C resolves1B7118 with thisadjust0. Required
  * OMSInitialize is not implied by constructor/resource/list readiness. */
 if(!f->bindings.initializer)return fail(f,0x1b7118,r->index,GH_PLACE_UNSUPPORTED);
 if(f->bindings.initializer->work!=(const void*)f->bindings.work)return GH_PLACE_ARGUMENT;
 if(o->stage==4&&(r->type==0x425||r->type==0x3b5||r->type==0x31f)&&!f->placement_pending){
  if(o!=f->objects+f->count)return GH_PLACE_BUSY;f->placement_pending=o;f->count++;
 }
 if(!o->initialization){o->initialization=calloc(1,state_bytes(r->type));if(!o->initialization)return GH_PLACE_MEMORY;}
 /* Capture the actual placed factory before Init; it remains a placed OMS,
  * never a runtime drop. The registered owner validates this witness later. */
 if(r->type==0x3e1&&f->bindings.work->room==0x302)o->item_factory=f;
 /* Original 1C3DA4..1C3DC0: item OMS identity precedes virtual Init9C. */
 if(!o->initialization->stage&&gh_om_placed_item_class(o,f->bindings.work->room)){
  put(p,0x5b0,word(p+0x5b0)|0x20u);
  gh_scene_placement_status fixed=gh_om_r101_item_fix_position_001c25f0(
      o->initialization,o,f->bindings.initializer);
  if(fixed)return fail(f,0x1c25f0,r->index,fixed);
 }
 int initialized=0;gh_scene_placement_status status=initialize_class(f,o,f->bindings.initializer,&initialized);if(status)return fail(f,state_frontier(o),r->index,status);

 if(!initialized)return GH_PLACE_OK;
 if(o->stage==4)o->stage=5;
 if(o->stage==5&&(r->type==0x41c||r->type==0x357||r->type==0x40c||r->type==0x430)){
  gh_om041c_state *state=(gh_om041c_state *)o->initialization;
  status=gh_om041c_set_position_0017c3a0(state,r->bytes);
  if(!status)status=gh_om041c_set_euler_0017c408(state,r->bytes+0x10);
  if(status)return fail(f,state->frontier,r->index,status);
  o->stage=6;
 }
 if(o->stage==5&&gh_om_placed_item_class(o,f->bindings.work->room)){
  status=gh_om_r101_item_position_001c2630(o->initialization,r->bytes);
  if(status)return fail(f,o->initialization->frontier,r->index,status);
  memcpy(p+0x100,r->bytes+0x10,12);
  o->stage=6;
 }
 if(o->stage==5){/*Actual1C3CB8 doorvirtual+74/+7C, after1B7118.*/if(gh_om_fragment_profile_for(r->type)||r->type==0x303||r->type==0x305||r->type==0x317||r->type==0x318||r->type==0x319||r->type==0x31a||r->type==0x320||r->type==0x338||r->type==0x339){gh_om303_state*state=(gh_om303_state*)o->initialization;gh_scene_placement_status e=gh_om303_set_position_001c3778(state,r->bytes);if(e)return fail(f,state->frontier,r->index,e);e=gh_om303_set_euler_001c3988(state,r->bytes+0x10);if(e)return fail(f,state->frontier,r->index,e);}else{memcpy(p+0x490,r->bytes,12);memcpy(o->view.alias_f0,p+0x490,12);put(p,0x5b8,word(p+0x5b8)|0x10u);memcpy(p+0x100,r->bytes+0x10,12);put(p,0x5b8,word(p+0x5b8)|0x10u);}o->stage=6;}
 if(o->stage==6){if(word(r->bytes+0x20)==0x2c3){
   gh_scene_placement_status e=box_enemy_resource_00292af0(f);
   if(e)return e;
  }
  if(r->version){float field2ae;memcpy(&field2ae,r->bytes+0x28,4);if(!isfinite(field2ae)||field2ae>=2147483648.0f)return fail(f,0x1c3cb8,r->index,GH_PLACE_UNSUPPORTED);if(field2ae>.001f)half(p,0x2ae,(uint16_t)(int32_t)field2ae);if(r->version>=2){memcpy(p+0x538,r->bytes+0x30,8);memcpy(p+0x540,r->bytes+0x38,8);p[0x2fd]=r->bytes[0x2f];}}o->stage=7;}
 if(f->placement_pending==o)f->placement_pending=NULL;else f->count++;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_object_view(const gh_om_factory*f,uint32_t handle,gh_title_player_view*out){
 if(!f||!f->bound||!out||!handle)return GH_PLACE_ARGUMENT;void*object=NULL;
 if(gh_room_object_lookup(f->bindings.pools,handle,GH_ROOM_OBJECT_OM,f,&object)!=GH_POOL_OK)return GH_PLACE_BOUNDS;
 const gh_om_object*o=object;*out=o->view;return GH_PLACE_OK;
}

unsigned gh_om_placed_currency_value(int16_t room,uint32_t kind)
{
 if(room!=0x101)return 0;
 switch(kind){
 case 0x3d3:case 0x3d4:return 200;
 case 0x3d5:return 1000;
 default:return 0;
 }
}

int gh_om_currency_item(const gh_om_object *o,int16_t room)
{
 if(!o||!o->view.bytes||o->view.size<0x690||
    o->view.original_vtable214!=0x429b88||o->view.original_kind4ac!=0x4298b0||
    word(o->view.bytes+0x4ac)!=0x4298b0)return 0;
 const uint32_t kind=o->runtime_created?o->runtime_kind:o->source.type;
 if(!gh_om_placed_currency_value(room,kind))return 0;
 uint16_t actual;memcpy(&actual,o->view.bytes+0x2fe,2);
 if(actual!=kind)return 0;
 return !o->runtime_created||(!o->source.bytes&&o->runtime_resource_id==0xffff);
}

int gh_om_placed_item_class(const gh_om_object *o,int16_t room)
{
 if(!o||o->runtime_created)return 0;
 if(gh_om_currency_item(o,room))return 1;
 /* Same316540/1C0068 item OMS class; neither payout nor pickup approval.
  * A different encoded OL/OM, parameter or host actor cannot borrow it. */
 if(!o->source.bytes||o->source.size<64||o->source.version<2||
    gh_om_record_type(o->source.bytes,o->source.version)!=o->source.type||
    !o->view.bytes||o->view.size!=0x690||o->view.original_vtable214!=0x429b88||
    o->view.original_kind4ac!=0x4298b0||word(o->view.bytes+0x4ac)!=0x4298b0||
    (word(o->view.bytes+0x2fc)>>16)!=o->source.type)return 0;
 const uint32_t parameter=word(o->source.bytes+0x20);
 /* 4298C0[3DB..3DD-3BC] all branch to1C01D8, like3DA:
  * fixed1.5 scale/action0. No currency payout or pickup is implied. */
 if(o->source.type==0x3d0||o->source.type==0x3d9||o->source.type==0x3e1||o->source.type==0x3e2||
    (o->source.type>=0x3db&&o->source.type<=0x3dd))return !parameter;
 /* R206 uses D0, R301 uses 2C3, R802 uses E1. The other three omit the ID. */
 return o->source.type==0x3da&&((room==0x206&&parameter==0xd0)||(room==0x301&&parameter==0x2c3)||
                              (room==0x802&&parameter==0xe1)||
                              ((room==0x302||room==0x604||room==0x700)&&!parameter));
}

unsigned gh_om_roulette_orbs(uint32_t kind)
{
 return kind==0x3e0?1u:kind==0x3e1?2u:kind==0x3de?3u:0u;
}

/* Runtime drops which already share the cOmItem constructor, frame and cleanup. */
int gh_om_runtime_field_item(uint32_t kind)
{
 switch(kind){
 case 0x3c1: case 0x3c2: case 0x3c3: case 0x3c4: case 0x3c8:
 case 0x3d0: case 0x3d1: case 0x3d2: case 0x3d6: case 0x3d7: case 0x3d8: case 0x3d9:
 case 0x3dc:
 case 0x3df: case 0x3e2: case 0x3e3:
  return 1;
 default:
  return gh_om_roulette_orbs(kind)!=0;
 }
}

int gh_om_item_factory_class(uint16_t kind)
{
 /* The registered 316540 / 1C0068 factory supplies these global DATs. */
 return kind == 0x3c1 || kind == 0x3c8 || kind == 0x3d0 || kind == 0x3d1 || kind == 0x3d2 ||
        kind == 0x3c2 || kind == 0x3c3 || kind == 0x3c4 || kind == 0x3d6 || kind == 0x3d7 ||
        /* Original30FE68/310D40 ->312238 ->316540 ->1C0068.
         * D8/D9 use the same0x690 allocation, registered factory owner,
         * acquired DAT generation and429B88/4298B0 identity throughout
         * model initialization, position/save, pickup and retirement. */
        kind == 0x3d8 || kind == 0x3d9 || kind == 0x3dc || kind == 0x3e2 || gh_om_roulette_orbs(kind);
}

int gh_om_runtime_item_class(const gh_om_object *o)
{
 if(!o||!o->runtime_created||o->source.bytes||!gh_om_item_factory_class(o->runtime_kind)||
    o->runtime_resource_id!=UINT16_MAX||o->item_kind!=o->runtime_kind||
    o->item_creator!=0x316540||o->item_constructor!=0x1c0068||!o->item_factory)return 0;
 const gh_om_factory *f=o->item_factory;
 if(!f->bound||!f->objects||f->count>f->capacity)return 0;
 for(size_t i=0;i<f->count;++i)if(f->objects+i==o)
  return o->allocation.pools==f->bindings.pools&&o->allocation.pointer==o->view.bytes&&
         o->allocation.bytes==0x690&&o->view.size==0x690&&
         o->view.original_vtable214==0x429b88&&o->view.original_kind4ac==0x4298b0;
 return 0;
}

int gh_om_runtime_item_resource(const gh_om_object *o)
{
 if(!gh_om_runtime_item_class(o)||!o->registered||o->stage!=4||!o->acquired)return 0;
 const gh_om_factory *f=o->item_factory;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o||
    !o->resource_manager||!o->resource.bytes||o->resource.kind!=o->item_kind||
    o->resource.source.kind!=o->item_kind||!o->resource.file_extent_known||
    !o->resource.file_extent||word(o->view.bytes+0x214)!=0x429b88||
    (word(o->view.bytes+0x2fc)>>16)!=o->item_kind||
    (o->resource_manager!=f->bindings.objects&&o->resource_manager!=f->bindings.room_objects))return 0;
 if(o->initialization&&o->initialization->model.ready){
  const gh_actor_model *model=&o->initialization->model;
  if(o->initialization->object!=o||o->initialization->bindings!=f->bindings.initializer||
     model->native_identity!=model||model->pools!=f->bindings.pools||
     model->root.bytes!=o->view.bytes||model->root.size!=o->view.size)return 0;
 }
 return !gh_game_objects_validate_source(o->resource_manager,&o->resource.source,
                                        o->resource.bytes,o->resource.file_extent);
}

static int r704_37e_view(const gh_object_view *r)
{
  if (!r || r->kind != 0x37e || !r->bytes || !r->file_extent_known || r->file_extent != 7680u ||
      r->file_extent > r->size || r->source.kind != 0x37e || !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 7680; i++)
    hash = (hash ^ r->bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x82ddb6f377326235);
}
int gh_om_r704_37e_resource(const gh_om_object *o)
{
  return o && o->runtime_created && o->runtime_kind == 0x37e && o->runtime_resource_id == UINT16_MAX &&
         !o->source.bytes && o->registered && o->acquired && o->resource_manager &&
         o->resource.source.owner == o->resource_manager && r704_37e_view(&o->resource);
}
/*292048(9C2) selects the real green cOmItem;292644 retains9C2 in560.
 *This certificate is independent of the retired boss and its EM76 DAT.*/
/*1C0128 dispatch4298C0[3DC-3BC] selects1C01D8 before1FB3F0
 * restores saved560. The actual item/resource exists independently of9C2. */
/*REL12D8's native red reward keeps its own factory/model/OMDA epoch.
 *It is a casket action0; this identity never grants a normal item award. */
/* R500 REL08B4 publishes911 only after real3DA Init/SetPos. */
int gh_om_red_book_ticket(const gh_om_object *o)
{
  return gh_om_r204_reward_ticket(o) || gh_om_r500_rescue_ticket(o);
}
int gh_om_r500_rescue_ticket(const gh_om_object *o)
{
  const gh_om_factory *f = o ? o->item_factory : NULL;
  void *same = NULL;
  if (!f || !f->bound || !f->bindings.work || f->bindings.work->room != 0x500 || !o->runtime_created ||
      o->runtime_kind != 0x3da || o->runtime_resource_id != 0xffff || o->source.bytes || !o->registered ||
      !o->handle || o->stage != 4 || o->item_creator != 0x316540 || o->item_constructor != 0x1c0068 ||
      o->item_kind != 0x3da || !o->view.bytes || o->view.size != 0x690 ||
      o->view.original_vtable214 != 0x429b88 || word(o->view.bytes + 0x214) != 0x429b88 ||
      (word(o->view.bytes + 0x2fc) >> 16) != 0x3da || word(o->view.bytes + 0x560) != 0x911 ||
      word(o->view.bytes + 0x670) ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o ||
      !o->initialization || o->initialization->stage != 4 || o->initialization->object != o ||
      o->initialization->bindings != f->bindings.initializer || !o->resource_manager ||
      o->resource.kind != 0x3da || !o->resource.file_extent_known || o->resource.file_extent != 18368u ||
      o->resource.size < 18368u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return 0;
  const gh_actor_model *m = &o->initialization->model;
  if (m->native_identity != m || !m->bound || !m->ready || !m->parts_ready ||
      m->root.bytes != o->view.bytes || m->work != f->bindings.work || m->pools != f->bindings.pools)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 18368u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x9e6c63a2357bdcba);
}
int gh_om_r204_reward_ticket(const gh_om_object *o)
{
  const gh_om_factory *f = o ? o->item_factory : NULL;
  void *same = NULL;
  if (!f || !f->bound || !f->bindings.work || f->bindings.work->room != 0x204 || !o->runtime_created ||
      o->runtime_kind != 0x3da || o->runtime_resource_id != 0xffff || o->source.bytes || !o->registered ||
      !o->handle || o->stage != 4 || o->item_creator != 0x316540 || o->item_constructor != 0x1c0068 ||
      o->item_kind != 0x3da || !o->view.bytes || o->view.size != 0x690 ||
      o->view.original_vtable214 != 0x429b88 || word(o->view.bytes + 0x214) != 0x429b88 ||
      (word(o->view.bytes + 0x2fc) >> 16) != 0x3da || word(o->view.bytes + 0x560) != 0x904 ||
      word(o->view.bytes + 0x670) ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o ||
      !o->initialization || o->initialization->stage != 4 || o->initialization->object != o ||
      o->initialization->bindings != f->bindings.initializer || !o->resource_manager ||
      o->resource.kind != 0x3da || !o->resource.file_extent_known || o->resource.file_extent != 18368u ||
      o->resource.size < 18368u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return 0;
  const gh_actor_model *m = &o->initialization->model;
  if (m->native_identity != m || !m->bound || !m->ready || !m->parts_ready ||
      m->root.bytes != o->view.bytes || m->work != f->bindings.work || m->pools != f->bindings.pools)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 18368u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x9e6c63a2357bdcba);
}
/* REL1418 assigns3D9 to the actual placed tre00, not to tre01.
 * Its object/resource generation survives the lid animation unchanged. */
const gh_om_object *gh_om_r301_ball_sound_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->ready || !m->parts_ready || !m->work || m->work->room != 0x301 ||
      !m->pools || !m->pools->initialized || !m->pools->objects ||
      m->pools->object_slots > m->pools->object_capacity)
    return NULL;
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *r = m->pools->objects + i;
    if (r->kind != GH_ROOM_OBJECT_OM || !r->owner || !r->object)
      continue;
    const gh_om_factory *f = r->owner;
    const gh_om_object *o = r->object;
    gh_actor_model *actual = NULL;
    if (!f->bound || f->bindings.work != m->work || f->bindings.pools != m->pools || !o->runtime_created ||
        o->runtime_kind != 0x3b2 || o->runtime_resource_id != 0xffff || o->source.bytes || !o->registered ||
        !o->handle || o->handle != r->handle || !o->acquired || !o->view.bytes || o->view.size != 0x770 ||
        o->view.original_vtable214 != 0x428650 || word(o->view.bytes + 0x214) != 0x428650 ||
        (word(o->view.bytes + 0x2fc) >> 16) != 0x3b2 || o->view.bytes != m->root.bytes ||
        !o->initialization || &o->initialization->model != m || o->initialization->object != o ||
        o->initialization->bindings != f->bindings.initializer ||
        gh_om_factory_model_at(f, o->handle, &actual) || actual != m || !o->resource_manager ||
        o->resource.kind != 0x3b2 || !o->resource.file_extent_known || o->resource.file_extent != 9440u ||
        o->resource.size < 9440u ||
        gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 9440u))
      continue;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t n = 0; n < 9440u; n++)
      hash = (hash ^ o->resource.bytes[n]) * UINT64_C(1099511628211);
    if (hash != UINT64_C(0x073a68d57ddff54f))
      return NULL;
    if (factory)
      *factory = f;
    return o;
  }
  return NULL;
}
int gh_om_r301_ball_sound_request(const gh_actor_model *m, const struct gh_motion_sound_request *q)
{
  const gh_om_object *o = gh_om_r301_ball_sound_owner(m, NULL);
  return o && q && q == o->r301_ball_sound_call && !o->r301_ball_sound_complete && q->model == m &&
         q->actor == &o->view && !q->bank && q->program == 0x104 && !q->part && !q->other_actor &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !q->sequence_surface && !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
int gh_om_r301_key_casket(const gh_om_object *o)
{
  if (!o || o->runtime_created || o->source.type != 0x3da || !o->source.bytes || o->source.size < 64 ||
      o->source.version < 2 || word(o->source.bytes + 0x20) != 0x2c3 ||
      memcmp(o->source.bytes + 0x30, "tre00\0\0\0", 8) ||
      memcmp(o->source.bytes + 0x38, "tre00\0\0\0", 8) || !o->registered || o->stage != 7 || !o->handle ||
      !o->view.bytes || o->view.size != 0x690 || o->view.original_vtable214 != 0x429b88 ||
      word(o->view.bytes + 0x214) != 0x429b88 || (word(o->view.bytes + 0x2fc) >> 16) != 0x3da ||
      word(o->view.bytes + 0x560) != 0x3d9 || word(o->view.bytes + 0x670) || !o->initialization ||
      o->initialization->stage != 4 || o->initialization->object != o || !o->initialization->bindings ||
      !o->acquired || !o->resource_manager || o->resource.kind != 0x3da || !o->resource.file_extent_known ||
      o->resource.file_extent != 18368u || o->resource.size < 18368u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 18368u))
    return 0;
  const gh_om_initializer_bindings *b = o->initialization->bindings;
  const gh_actor_model *m = &o->initialization->model;
  if (!b->work || b->work->room != 0x301 || !m->pools || !m->ready || !m->parts_ready ||
      m->native_identity != m || m->root.bytes != o->view.bytes || m->work != b->work ||
      !gh_om_placed_item_class(o, 0x301))
    return 0;
  const gh_room_pools *pools = m->pools;
  if (pools->object_slots > pools->object_capacity)
    return 0;
  int registered = 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *r = pools->objects + i;
    if (r->kind == GH_ROOM_OBJECT_OM && r->object == o && r->handle == o->handle && r->owner) {
      const gh_om_factory *f = r->owner;
      registered = f->bound && f->bindings.pools == pools && f->bindings.work == b->work &&
                   f->bindings.initializer == b;
      break;
    }
  }
  if (!registered)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 18368u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x9e6c63a2357bdcba);
}
int gh_om_r700_reward_casket_resource(const gh_om_object *o)
{
  if (!gh_om_runtime_item_resource(o) || o->runtime_kind != 0x3dc || !o->item_factory->bindings.work ||
      o->item_factory->bindings.work->room != 0x700 ||
      o->resource.file_extent != 18272u || o->resource.size < 18272u)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 18272u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0xabe60fff35774d71);
}
int gh_om_r700_reward_casket(const gh_om_object *o)
{
  return gh_om_r700_reward_casket_resource(o) && word(o->view.bytes + 0x560) == 0x9c2 &&
         !word(o->view.bytes + 0x670);
}
int gh_om_runtime_pickup_supported(int16_t room,uint16_t kind)
{
 /* The currency sizes share a constructor. Track pickup coverage separately. */
 if(kind==0x3dc)return room==0x700;
 if(kind==0x3c2)return room==0x203;
 if(kind==0x3c3)return (room>=0x101&&room<=0x103)||room==0x105||room==0x203||room==0x301||room==0x302||room==0x600||room==0x702||room==0x802||room==0x803;
 if(kind==0x3c4)
   return (room >= 0x100 && room <= 0x105) || (room >= 0x201 && room <= 0x204) || room == 0x300 || room == 0x301 || room == 0x302 ||
          room == 0x400 || room == 0x401 || room == 0x501 ||
          /* 1FB4D8 moves uncollected deck drops through the connected rooms.
           * 1FB330 restores the same serial with the common 316540 constructor. */
          (room >= 0x503 && room <= 0x506) || room == 0x600 || room == 0x602 || room == 0x701 ||
          room == 0x702 || room == 0x703 || room == 0x704 || room == 0x801 || room == 0x802 ||
          room == 0x803 || room == 0x804 || room == 0x805 || room == 0x806;
 /* Class identity is independent of producer/pickup coverage.
  * R506 REL0720 gives the second-wave stamp2 its authored D8 drop. */
 return ((kind != 0x3d8 && kind != 0x3d9) && gh_om_item_factory_class(kind)) ||
        /* R802 fallback drops share the 316540 item producer with R702. */
        /* R804's registered221 child reaches25F900/273D30 and the
         * original lottery selected3D8. This is the same global316540 /
         * 1C0068 cOmItem; producer receipt, DAT generation, native model,
         * Init/pickup/save/sound and destructor remain independently checked. */
        ((room == 0x100 || room == 0x102 || room == 0x103 || room == 0x105 || room == 0x506 ||
          room == 0x702 || room == 0x802 || room == 0x804) &&
         kind == 0x3d8) ||
        /* 310D60/310D64 dispatch the authored R600 death drop03DF through
         * 312238 -> 316540 -> 1C0068, the same cOmItem as the covered rooms.
         * Keep its acquired DAT reference through initialization, pickup and
         * the ordinary OM destructor; this is not an enemy-owned resource. */
        ((room == 0x100 || room == 0x101 || room == 0x102 || room == 0x103 || room == 0x105 ||
          room == 0x300 || room == 0x301 || room == 0x302 || room == 0x506 || room == 0x600 ||
          room == 0x702 || room == 0x802) &&
         kind == 0x3df) ||
        /*R701's real room-drop override selects the same global3E3 DAT.
         *316540/1C0068 and1C0128 already supply its native cOmItem life,
         *MD0 packet binding and531=1 presentation; retain those owners. */
        ((room == 0x101 || room == 0x701) && kind == 0x3e3) ||
        /* R204 REL14D4/1724 creates the same real global key after the
         * original bomb result event; retain the ordinary item factory. */
        ((room == 0x200 || room == 0x201 || room == 0x204 || room == 0x205 || room == 0x300 ||
          room == 0x301 || room == 0x303 || room == 0x506 || room == 0x603) &&
         kind == 0x3d9);
}

/* Original R302 placed3E1: action31 dispatch4299F0 selects2DB8B8,
 * then the real Circle callback1C24E8. Keep its fixed OMS key/generation. */
int gh_om_r302_placed_roulette(const gh_om_object *o)
{
  const gh_om_factory *f = o ? o->item_factory : NULL;
  void *live = NULL;
  if (!f || !f->bound || !f->bindings.work || f->bindings.work->room != 0x302 || !f->objects ||
      f->count > f->capacity || o->runtime_created || o->stage != 7 || !o->registered || !o->acquired ||
      !o->handle || o->source.type != 0x3e1 || !gh_om_placed_item_class(o, 0x302) || !o->source.key ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &live) || live != o ||
      !o->initialization || o->initialization->stage != 4 || o->initialization->object != o ||
      o->initialization->bindings != f->bindings.initializer || !o->resource_manager ||
      !o->resource.bytes || o->resource.kind != 0x3e1 || !o->resource.file_extent_known ||
      !o->resource.file_extent || o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return 0;
  int member = 0;
  for (size_t i = 0; i < f->count; i++)
    if (f->objects + i == o) {
      member = 1;
      break;
    }
  const gh_actor_model *m = &o->initialization->model;
  uint64_t key;
  memcpy(&key, o->view.bytes + 0x538, 8);
  return member && key == o->source.key && m->native_identity == m && m->ready && m->parts_ready &&
         m->root.bytes == o->view.bytes && m->root.alias_f0 == o->view.alias_f0 &&
         m->work == f->bindings.work && m->pools == f->bindings.pools;
}
int gh_om_factory_runtime_item_owner(const gh_om_factory *f,const gh_title_player_view *view,
 uint16_t kind,const gh_om_object **out)
{
 if(out)*out=NULL;
 if(!f||!f->bound||!f->bindings.work||!f->objects||f->count>f->capacity||!view||!out||
    (!gh_om_runtime_pickup_supported(f->bindings.work->room,kind)&&!gh_om_item_factory_class(kind)))return 0;
 for(size_t i=0;i<f->count;++i){
  const gh_om_object *o=f->objects+i;
  if(!o->registered||!o->runtime_created||o->runtime_kind!=kind||o->runtime_resource_id!=UINT16_MAX||
     o->view.bytes!=view->bytes||o->stage!=4)continue;
  if(gh_om_item_factory_class(kind)&&!gh_om_runtime_item_resource(o))return 0;
  void *live=NULL;
  /* Establish registry ownership before inspecting actor/resource memory. */
  if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&live)||live!=o)return 0;
  if(!view->bytes||o->allocation.pointer!=view->bytes||o->allocation.bytes<0x690||
     view->size<0x690||view->alias_f0!=o->view.alias_f0||view->original_vtable214!=0x429b88||
     view->original_kind4ac!=0x4298b0||word(view->bytes+0x214)!=0x429b88||
     (word(view->bytes+0x2fc)>>16)!=kind||!o->acquired||!o->initialization||
     o->initialization->object!=o||o->initialization->bindings!=f->bindings.initializer||
     !o->initialization->model.ready||o->initialization->model.root.bytes!=view->bytes||
     !o->resource.bytes||!o->resource.file_extent_known||!o->resource.file_extent||
     (o->resource_manager!=f->bindings.objects&&o->resource_manager!=f->bindings.room_objects))return 0;
  gh_object_view resource;
  if(gh_game_objects_find(o->resource_manager,kind,&resource)||resource.bytes!=o->resource.bytes||
     resource.file_extent!=o->resource.file_extent||!resource.use_count)return 0;
  *out=o;return 1;
 }
 return 0;
}

static gh_scene_placement_status create_runtime(gh_om_factory*f,gh_om_runtime_create*c,
 uint16_t kind,uint16_t id,gh_om_object**out,int transform_shot){
 if(!f||!f->bound||!c||!out)return GH_PLACE_ARGUMENT;*out=NULL;f->frontier=0;f->detail=0;
 if(c->bound&&(c->factory!=f||c->kind!=kind||c->resource_id!=id))return GH_PLACE_BUSY;
 if(c->complete){*out=c->object;return GH_PLACE_OK;}
 if(f->runtime_pending&&f->runtime_pending!=c)return GH_PLACE_BUSY;
 const int16_t room=f->bindings.work->room;
 const int em11_child=transform_shot==2&&kind==0x3b8&&room==0x605;
 const int paper=kind==0x376&&gh_om376_paper_room_supported(room);
 const int room_weapon=(kind==0x363&&room==0x102)||(kind==0x3b1&&room==0x500);
 const int r202_dagger =
     (kind == 0x365 && (room == 0x201 || room == 0x202 || room == 0x206 || room == 0x700)) || (kind == 0x37a && room == 0x506);
 if (kind == 0x37a && room == 0x506) {
   gh_object_view v = {0};
   if (gh_game_objects_find(f->bindings.room_objects, kind, &v) || v.file_extent != 61952 ||
       !v.file_extent_known)
     return fail(f, 0x312778, kind, GH_PLACE_UNSUPPORTED);
   uint64_t h = UINT64_C(14695981039346656037);
   for (size_t i = 0; i < v.file_extent; i++)
     h = (h ^ v.bytes[i]) * UINT64_C(1099511628211);
   if (h != UINT64_C(0x8bd43d5fee4b1978))
     return fail(f, 0x312778, kind, GH_PLACE_UNSUPPORTED);
 }
 const int native373 = kind == 0x373 && room == 0x700;
 if (native373) {
   gh_object_view pinned = {0};
   if (gh_game_objects_find(f->bindings.room_objects, kind, &pinned) || !gh_om_r700_373_view(&pinned))
     return fail(f, 0x312778, kind, GH_PLACE_UNSUPPORTED);
 }
 const int native36a = kind == 0x36a && (room == 0x700 || room == 0x401);
 if (native36a) {
   gh_object_view pinned = {0};
   if (gh_game_objects_find(f->bindings.room_objects, kind, &pinned) || !gh_om_r700_36a_view(&pinned))
     return fail(f, 0x312778, kind, GH_PLACE_UNSUPPORTED);
 }
 const int ev7b_36e=kind==0x36e&&room==0x700;
 const int r704_dart = kind == 0x37e && room == 0x704;
 /* 207EE0 has already pinned the exact DAT@371C in the room manager.
  * Do not silently substitute a global or independently loaded OM resource. */
 if (r704_dart) {
   gh_object_view pinned = {0};
   if (gh_game_objects_find(f->bindings.room_objects, 0x37e, &pinned) || !r704_37e_view(&pinned))
     return fail(f, 0x312778, kind, GH_PLACE_UNSUPPORTED);
 }
 const int em0f_throw=kind==0x364&&(room==0x101||room==0x700);
 const int mount=kind==0x353&&(room==0x102||room==0x304||room==0x600);
 const int ticket=kind==0x3da&&(room==0x102||room==0x104||room==0x204||room==0x500);
 const int catapult=kind==0x3bd&&room==0x200;
 const int r204_fire=kind==0x3bb&&room==0x204;
 const int falling350=kind==0x350;
 const int chihuahua=kind==0x371;
 const int child_b6=kind==0x3b6;
 const int r501_3b2=(room==0x501||room==0x301)&&kind==0x3b2;
 const int r300_3b3=room==0x300&&kind==0x3b3;
 const int card=room==7&&kind>=0x3e4&&kind<=0x3e8;
 const int r501_427=room==0x501&&kind==0x427;
 const int r204_book=(room==0x204||room==0x500)&&kind==0x3c7;
 const int parent35c=kind==0x35c&&room==0x201;
 const int r201_arm=kind==0x359&&room==0x201;
 const int projectile=kind==0x3be&&(transform_shot||room==0x100||room==0x103||room==0x104||room==0x200);
 const int item=gh_om_placed_currency_value(room,kind)||gh_om_runtime_pickup_supported(room,kind);
 if (id != 0xffff || (kind != 0x3eb && !paper && !room_weapon && !r202_dagger && !r704_dart && !native373 &&
                      !native36a && !ev7b_36e && !em0f_throw && !mount && !catapult && !r204_fire &&
                      !child_b6 && !chihuahua && !falling350 && !r201_arm && !em11_child && !projectile &&
                      !item && !ticket && !parent35c && !r501_3b2 && !r501_427 && !r204_book && !r300_3b3 && !card))
   return fail(f, 0x30fe68, kind, GH_PLACE_UNSUPPORTED);
 const int weapon=paper||room_weapon||r202_dagger||r704_dart||native373||native36a||ev7b_36e||em11_child;
 const size_t bytes = r300_3b3 ? 0x970 : r501_3b2                             ? 0x770
                      : (r501_427 || r204_book)             ? 0x600
                      : falling350                         ? 0x8d0
                      : child_b6                           ? 0x630
                      : r201_arm                           ? 0xa00
                      : weapon                             ? 0x790
                      : em0f_throw                         ? 0x680
                      : catapult                           ? 0x640
                      : (mount || projectile || parent35c) ? 0x630
                      : (item || ticket)                   ? 0x690
                                                           : 0x610;
 const uint32_t constructor = card ? 0x1c8f80 : r300_3b3 ? 0x1b39d0 : r501_3b2           ? 0x1b36e0
                              : (r501_427 || r204_book) ? 0x1b6e90
                              : falling350       ? 0x1a5100
                              : chihuahua        ? 0x1b1b38
                              : child_b6         ? 0x1b6710
                              : r201_arm         ? 0x1a9858
                              : weapon           ? 0x1c9140
                              : em0f_throw       ? 0x1b0ce8
                              : catapult         ? 0x1b87a8
                              : r204_fire        ? 0x1b8108
                              : parent35c        ? 0x1adb88
                              : mount            ? 0x1a7788
                              : projectile       ? 0x1b8ff8
                              : (item || ticket) ? 0x1c0068
                                                 : 0x1bf478;
 const uint32_t creator = card ? 0x316700 : r300_3b3 ? 0x316380 : r501_3b2           ? 0x316310
                          : (r501_427 || r204_book) ? 0x314390
                          : falling350       ? 0x315a50
                          : chihuahua        ? 0x3161c0
                          : child_b6         ? 0x316460
                          : r201_arm         ? 0x315e40
                          : weapon           ? 0x316150
                          : em0f_throw       ? 0x3160e0
                          : catapult         ? 0x3165b0
                          : r204_fire        ? 0x3164d0
                          : parent35c        ? 0x315f20
                          : mount            ? 0x315ba0
                          : projectile       ? 0x316620
                          : (item || ticket) ? 0x316540
                                             : 0x316850;
 if(!c->bound){c->factory=f;c->kind=kind;c->resource_id=id;c->bound=1;}
 if(!c->object){const gh_room_vector*all,*om;if(gh_room_registry_view(f->bindings.pools,0x754c30,&all)||gh_room_registry_view(f->bindings.pools,0x754c58,&om))return fail(f,0x30fb70,0,GH_PLACE_ARGUMENT);
  if(all->count>=all->capacity||om->count>=om->capacity){c->complete=1;return GH_PLACE_OK;}
  uint32_t flags=word((const uint8_t*)f->bindings.work+0x594);if(flags&0x10000){c->complete=1;return GH_PLACE_OK;}
  size_t slot=f->count;
  if(projectile){
   for(size_t i=0;i<f->count;i++)if(!f->objects[i].stage){slot=i;break;}
  }
  if(slot>=f->capacity)return fail(f,creator,kind,GH_PLACE_MEMORY);
  gh_om_object*o=f->objects+slot;if(o->stage)return GH_PLACE_BUSY;
  gh_room_pool_status pe=gh_room_arena_allocate_002a9538(f->bindings.pools,0x754c10,flags,bytes,16,&o->allocation);if(pe)return fail(f,0x2a9538,pe,GH_PLACE_MEMORY);
  if(!o->allocation.pointer){c->complete=1;return GH_PLACE_OK;}
  memset(o->allocation.pointer,0,bytes);
  gh_scene_placement_status e =
      card ? gh_om_card_construct_001c8f80(o->allocation.pointer,bytes,&o->view) :
      r300_3b3 ? gh_om3b3_construct_001b39d0(o->allocation.pointer,bytes,&o->view) :
      r501_3b2           ? construct_r501_3b2(o->allocation.pointer, bytes, &o->view)
      : (r501_427 || r204_book) ? gh_om_base_construct_001b6e90(o->allocation.pointer, bytes, &o->view)
      : falling350       ? gh_om350_construct_001a5100(o->allocation.pointer, bytes, &o->view)
      : chihuahua        ? gh_om371_construct_001b1b38(o->allocation.pointer, bytes, &o->view)
      : child_b6         ? gh_om3b6_construct_001b6710(o->allocation.pointer, bytes, &o->view)
      : r201_arm         ? gh_om359_construct_001a9858(o->allocation.pointer, bytes, &o->view)
      : weapon           ? gh_om382_construct_001c9140(o->allocation.pointer, bytes, &o->view)
      : catapult         ? gh_om3bd_construct_001b87a8(o->allocation.pointer, bytes, &o->view)
      : r204_fire        ? gh_om3bb_construct_001b8108(o->allocation.pointer, bytes, &o->view)
      : parent35c        ? gh_om35c_construct_001adb88(o->allocation.pointer, bytes, &o->view)
      : em0f_throw       ? gh_om364_construct_001b0ce8(o->allocation.pointer, bytes, &o->view)
      : mount            ? construct_om353(o->allocation.pointer, bytes, &o->view)
      : projectile       ? gh_om3be_construct_001b8ff8(o->allocation.pointer, bytes, &o->view)
      : (item || ticket) ? gh_om_r101_item_construct_001c0068(o->allocation.pointer, bytes, &o->view)
                         : gh_om3eb_construct_001bf478(o->allocation.pointer, bytes, &o->view);
  if(e)return fail(f,constructor,kind,e);
  o->view.initial_memory=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;o->runtime_created=1;o->runtime_kind=kind;o->runtime_resource_id=id;o->stage=1;
  if(r204_book)o->r204_book_factory=f;
  if(r501_3b2)o->cannon3b2_factory=f;
  if(r300_3b3)o->r300_3b3_factory=f;
  if(card)o->r007_card_factory=f;
  if(item||(ticket&&(room==0x204||room==0x500))){o->item_factory=f;o->item_creator=creator;o->item_constructor=constructor;o->item_kind=kind;}
  c->object=o;f->runtime_pending=c;
 }
 gh_om_object*o=c->object;uint8_t*p=o->view.bytes;
 if(o->stage==1){if(!f->bindings.factory_serial)return fail(f,0x30fe68,kind,GH_PLACE_UNSUPPORTED);p[0x2fc]=*f->bindings.factory_serial;*f->bindings.factory_serial=(uint8_t)(*f->bindings.factory_serial+1u);half(p,0x2fe,kind);put(p,0x2d0,0x20000000);half(p,0x300,kind);o->stage=2;}
 if(o->stage==2){gh_object_view resource;gh_object_status e=gh_game_objects_find(f->bindings.room_objects,kind,&resource);
  if(e==GH_OBJECT_MISSING){if(!f->bindings.resources)return fail(f,0x1fe8a0,kind,GH_PLACE_UNSUPPORTED);uint32_t pc=0;e=gh_game_objects_load_wait_001fe8a0(&o->resource_load,f->bindings.objects,kind,f->bindings.resources,1,&o->resource,&pc);if(e)return fail(f,pc?pc:0x1fe8a0,e,GH_PLACE_UNSUPPORTED);o->resource_manager=f->bindings.objects;put(p,0x250,word(p+0x250)|0x2000000u);}
  else {if(e!=GH_OBJECT_OK)return fail(f,0x1fea48,e,GH_PLACE_BOUNDS);e=gh_game_objects_acquire_001fea48(f->bindings.room_objects,kind,&o->resource);if(e)return fail(f,0x1fea48,e,GH_PLACE_BOUNDS);o->resource_manager=f->bindings.room_objects;}
  if(!o->resource.bytes)return fail(f,0x312778,kind,GH_PLACE_UNSUPPORTED);o->acquired=1;o->stage=3;
 }
 if(ev7b_36e&&o->stage==3&&!gh_om_ev7b_36e_view(&o->resource))return fail(f,0x312778,kind,GH_PLACE_UNSUPPORTED);
 if(o->stage==3){gh_room_pool_status e=gh_room_object_register(f->bindings.pools,o,f,GH_ROOM_OBJECT_OM,9,&o->handle);if(e)return fail(f,0x30fcc0,e,GH_PLACE_MEMORY);o->registered=1;o->stage=4;}
 /* Original30FA98 ends at registration. The caller, not this constructor,
  * next invokes vtable+44. Never execute OMS placement initialization here. */
 c->complete=1;f->runtime_pending=NULL;
 if(o==f->objects+f->count)f->count++;
 *out=o;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_create_0030fa98(gh_om_factory*f,gh_om_runtime_create*c,uint16_t kind,uint16_t id,gh_om_object**out){
 return create_runtime(f,c,kind,id,out,0);
}

/* 2269F0 -> 26BEF0. The registered transformation can move with the
 * encounter. Its launch does not admit other OM3BE callers in this room. */
/* 225E30's original subtype4 projectile uses the same actual constructor. */
gh_scene_placement_status gh_om_factory_create_r605_em11_3b8(gh_om_factory *f, gh_om_runtime_create *c,
                                                             const gh_enemy_entry *e, gh_om_object **out)
{
  if (!f || !e || !e->object.view.bytes || e->object.view.size < 0x1978 || !e->b.work ||
      e->b.work->room != 0x605 || e->b.work != f->bindings.work || e->b.pools != f->bindings.pools ||
      e->request.dependency_kind != 0x211 ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x605, word(e->object.view.bytes + 0x564)) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
    return GH_PLACE_ARGUMENT;
  gh_scene_placement_status status = create_runtime(f, c, 0x3b8, 0xffff, out, 2);
  if (status || !*out)
    return status;
  gh_om_object *o = *out;
  if (o->em11_parent && o->em11_parent != e)
    return GH_PLACE_BUSY;
  o->em11_parent = e;
  o->em11_parent_handle = e->handle;
  o->em11_factory = f;
  if (!o->em11_bank_owner) {
    gh_game_objects *holder = e->resource.source.owner == e->b.room_objects     ? e->b.room_objects
                              : e->resource.source.owner == e->b.global_objects ? e->b.global_objects
                                                                                : NULL;
    gh_object_view pin;
    if (!holder || gh_game_objects_acquire_001fea48(holder, 0x211, &pin))
      return GH_PLACE_ARGUMENT;
    if (pin.bytes != e->resource.bytes || pin.file_extent != e->resource.file_extent ||
        pin.source.generation != e->resource.source.generation) {
      (void)gh_game_objects_release_reference_001ff0b0(holder, 0x211);
      return GH_PLACE_ARGUMENT;
    }
    o->em11_bank_owner = holder;
    o->em11_bank_resource = pin;
  }
  return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_create_r203_em0b_3be(gh_om_factory*f,
 gh_om_runtime_create*c,const gh_enemy_entry*e,gh_om_object**out)
{
 if(!f||!f->bound||!c||!out)return GH_PLACE_ARGUMENT;
 *out=NULL;const gh_actor_motion*m=e?e->initialize.model.model.motion_owner:NULL;
 if(!e||!m||!gh_om3be_em0b_launch_source(e)||e->b.work!=f->bindings.work||
    e->b.pools!=f->bindings.pools||word(e->object.view.bytes+0x2f4)!=0x11f00u||
    !(e->object.view.bytes[0x3ac]&2u)||word(e->object.view.bytes+0x5f8)!=1)
  return fail(f,0x26bef0,0x3be,GH_PLACE_UNSUPPORTED);
 return create_runtime(f,c,0x3be,0xffff,out,1);
}

#include "game_actor_motion_r801_projectile.h"
#include "game_actor_motion_r801_a6.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a45.h"
gh_scene_placement_status gh_om_factory_create_r801_3be(gh_om_factory*f,gh_om_runtime_create*c,const gh_enemy_entry*e,gh_om_object**out)
{
 if(!f||!f->bound||!c||!out)return GH_PLACE_ARGUMENT;*out=NULL;
 if ((!gh_r801_projectile_source(e) && !gh_r801_a6_source(e) && !gh_r801_a3_source(e) &&
      !gh_r801_aaab_source(e) && !gh_r801_a8_source(e) && !gh_r801_a4_source(e)) ||
     e->b.work != f->bindings.work || e->b.pools != f->bindings.pools)
   return fail(f, 0x26db00, 0x3be, GH_PLACE_UNSUPPORTED);
 return create_runtime(f,c,0x3be,0xffff,out,1);
}
gh_scene_placement_status gh_om_factory_create_em0d25_3be(gh_om_factory *f, gh_om_runtime_create *c,
                                                          const gh_enemy_entry *e, gh_om_object **out)
{
  if (!f || !f->bound || !c || !out)
    return GH_PLACE_ARGUMENT;
  *out = NULL;
  if (!gh_om3be_em0d25_launch_source(e) || e->b.work != f->bindings.work || e->b.pools != f->bindings.pools)
    return fail(f, 0x26bef0, 0x3be, GH_PLACE_UNSUPPORTED);
  return create_runtime(f, c, 0x3be, 0xffff, out, 1);
}

#include "game_om_r301_em70_projectile.h"
#include "game_enemy_r301_em70_shot.h"
gh_scene_placement_status gh_om_factory_create_r301_em70_3be(gh_om_factory *f, gh_om_runtime_create *c,
                                                             const gh_enemy_entry *e, gh_om_object **out)
{
  if (!f || !f->bound || !c || !out)
    return GH_PLACE_ARGUMENT;
  *out = NULL;
  if (!gh_enemy_r301_em70_shot_source(e) || e->b.work != f->bindings.work ||
      e->b.pools != f->bindings.pools)
    return fail(f, 0x26bef0, 0x3be, GH_PLACE_UNSUPPORTED);
  return create_runtime(f, c, 0x3be, 0xffff, out, 1);
}
gh_scene_placement_status gh_om_factory_create_r704_3be(gh_om_factory *f, gh_om_runtime_create *c,
                                                        const gh_enemy_entry *e, gh_om_object **out)
{
  if (!f || !f->bound || !c || !out)
    return GH_PLACE_ARGUMENT;
  *out = NULL;
  if (!gh_om3be_r704_launch_source(e) || e->b.work != f->bindings.work || e->b.pools != f->bindings.pools)
    return fail(f, 0x26bef0, 0x3be, GH_PLACE_UNSUPPORTED);
  return create_runtime(f, c, 0x3be, 0xffff, out, 1);
}

gh_scene_placement_status gh_om_factory_create_em60_3be(gh_om_factory *f, gh_om_runtime_create *c,
                                                        const gh_enemy_entry *e, gh_om_object **out)
{
  if (!f || !f->bound || !c || !out)
    return GH_PLACE_ARGUMENT;
  *out = NULL;
  if (!gh_om3be_em60_launch_source(e) || e->b.work != f->bindings.work || e->b.pools != f->bindings.pools)
    return fail(f, 0x26bef0, 0x3be, GH_PLACE_UNSUPPORTED);
  return create_runtime(f, c, 0x3be, 0xffff, out, 1);
}

gh_scene_placement_status gh_om_factory_create_r406_3be(gh_om_factory*f,gh_om_runtime_create*c,const gh_enemy_entry*e,gh_om_object**out)
{
 if(!f||!f->bound||!c||!out)return GH_PLACE_ARGUMENT;*out=NULL;
 if(!gh_om3be_r406_launch_source(e)||e->b.work!=f->bindings.work||e->b.pools!=f->bindings.pools)
  return fail(f,0x26bef0,0x3be,GH_PLACE_UNSUPPORTED);
 return create_runtime(f,c,0x3be,0xffff,out,1);
}

gh_scene_placement_status gh_om_factory_create_r202_em50_3be(gh_om_factory *factory,
 gh_om_runtime_create *call,const gh_enemy_entry *entry,gh_om_object **out)
{
 if(!factory||!factory->bound||!call||!out)return GH_PLACE_ARGUMENT;
 *out=NULL;
 if(!gh_om3be_r202_em50_launch_source(entry)||entry->b.work!=factory->bindings.work||
    entry->b.pools!=factory->bindings.pools)return fail(factory,0x26bef0,0x3be,GH_PLACE_UNSUPPORTED);
 return create_runtime(factory,call,0x3be,0xffff,out,1);
}

gh_scene_placement_status gh_om_factory_create_transform_3be(gh_om_factory *f,
 gh_om_runtime_create *c,const gh_enemy_entry *entry,gh_om_object **out)
{
 if(!f||!f->bound||!c||!out)return GH_PLACE_ARGUMENT;
 *out=NULL;
 if(!entry||entry->b.work!=f->bindings.work||entry->b.pools!=f->bindings.pools||
    !gh_enemy_entry_has_registered_transform_resource(entry))
  return fail(f,0x26bef0,0x3be,GH_PLACE_UNSUPPORTED);
 return create_runtime(f,c,0x3be,0xffff,out,1);
}
gh_scene_placement_status gh_om_factory_initialize_runtime_359(gh_om_factory *f,gh_om_object *o,const gh_effect_create_bindings *effects)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x359||!o->registered||o->runtime_resource_id!=0xffff||o->stage!=4||!o->acquired)return GH_PLACE_ARGUMENT;
 void *same=NULL;if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *b=f->bindings.initializer;if(!b||b->work!=f->bindings.work||!b->work||b->work->room!=0x201)return GH_PLACE_ARGUMENT;
 if(!o->initialization){o->initialization=calloc(1,sizeof(gh_om359_state));if(!o->initialization)return GH_PLACE_MEMORY;}
 int original=0;gh_om359_state*s=(gh_om359_state*)o->initialization;
 /* Caller can supply the shared FX environment before this model exists.
  * Derive the exact receiver model here; never replace a different owner. */
 gh_effect_create_bindings own_effects;const gh_effect_create_bindings *bound_effects=effects;
 if(effects){if(effects->model&&effects->model!=&s->common.model)return GH_PLACE_ARGUMENT;own_effects=*effects;own_effects.model=&s->common.model;bound_effects=&own_effects;}
 gh_scene_placement_status e=gh_om359_initialize_001a9a30(s,o,b,bound_effects,&original);
 return e||!original?fail(f,s->common.frontier?s->common.frontier:0x1a9a30,0x359,e?e:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_35c(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x35c||!o->registered||
    o->runtime_resource_id!=0xffff||o->stage!=4||!o->acquired)return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o||
    !f->bindings.initializer||f->bindings.initializer->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){o->initialization=calloc(1,sizeof(gh_om35c_state));if(!o->initialization)return GH_PLACE_MEMORY;}
 int original=0;gh_om35c_state *s=(gh_om35c_state *)o->initialization;
 gh_scene_placement_status status=gh_om35c_initialize_001adbe8(s,o,f->bindings.initializer,&original);
 return status||!original?fail(f,s->common.frontier?s->common.frontier:0x1adbe8,0x35c,
    status?status:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_350(gh_om_factory*f,gh_om_object*o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x350||o->runtime_resource_id!=0xffff||!o->registered||o->stage!=4||!o->acquired||o->source.bytes)return GH_PLACE_ARGUMENT;
 void*same=NULL;if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings*b=f->bindings.initializer;if(!b||b->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){o->initialization=calloc(1,sizeof(gh_om350_state));if(!o->initialization)return GH_PLACE_MEMORY;}
 int made=0;gh_om350_state*s=(gh_om350_state*)o->initialization;gh_scene_placement_status e=gh_om350_initialize_001a5208(s,o,b,&made);
 return e||!made?fail(f,s->common.frontier?s->common.frontier:0x1a5208,0x350,e?e:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_371(gh_om_factory*f,gh_om_object*o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x371||o->runtime_resource_id!=0xffff||!o->registered||o->stage!=4||!o->acquired)return GH_PLACE_ARGUMENT;
 void*same=NULL;if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings*b=f->bindings.initializer;if(!b||b->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){o->initialization=calloc(1,sizeof(gh_om371_state));if(!o->initialization)return GH_PLACE_MEMORY;}
 int original=0;gh_om371_state*s=(gh_om371_state*)o->initialization;gh_scene_placement_status e=gh_om371_initialize_001b1bd0(s,o,b,&original);
 return e||!original?fail(f,s->common.frontier?s->common.frontier:0x1b1bd0,0x371,e?e:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_3bb(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x3bb||!o->registered||
    o->runtime_resource_id!=0xffff||o->stage!=4||!o->acquired)return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)
  return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *b=f->bindings.initializer;
 if(!b||b->work!=f->bindings.work||!b->work||b->work->room!=0x204)return GH_PLACE_ARGUMENT;
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(gh_om3bb_state));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 int original=0;gh_om3bb_state *s=(gh_om3bb_state *)o->initialization;
 gh_scene_placement_status status=gh_om3bb_initialize_001b81a8(s,o,b,&original);
 return status||!original?fail(f,s->common.frontier?s->common.frontier:0x1b81a8,
   0x3bb,status?status:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_3bd(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x3bd||!o->registered)
  return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)
  return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *b=f->bindings.initializer;
 if(!b||b->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(*o->initialization));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 int original=0;
 gh_scene_placement_status status=gh_om3bd_initialize_001b8868(o->initialization,o,b,&original);
 return status||!original?fail(f,o->initialization->frontier?o->initialization->frontier:0x1b8868,
  0x3bd,status?status:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_364(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x364||!o->registered)
  return GH_PLACE_ARGUMENT;
 void *registered=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&registered)||registered!=o)
  return GH_PLACE_ARGUMENT;
 if(!f->bindings.initializer)return fail(f,0x1b0de8,0x364,GH_PLACE_UNSUPPORTED);
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(gh_om364_state));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 gh_om364_state *state=(gh_om364_state *)o->initialization;
 const gh_scene_placement_status status=gh_om364_initialize_001b0de8(state,o,f->bindings.initializer);
 return status?fail(f,state->common.frontier?state->common.frontier:0x1b0de8,0x364,status):GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_card_001c8ff0(gh_om_factory *f, gh_om_object *o,
                                                                         unsigned rank, int *out)
{
  if (!f || !o || !out || o->r007_card_factory != f || !gh_om_card_resource(o))
    return GH_PLACE_ARGUMENT;
  if (!f->bindings.initializer)
    return fail(f, 0x1c8ff0, o->runtime_kind, GH_PLACE_UNSUPPORTED);
  if (!o->initialization) {
    o->initialization = calloc(1, sizeof *o->initialization);
    if (!o->initialization)
      return GH_PLACE_MEMORY;
  }
  gh_scene_placement_status e =
      gh_om_card_initialize_001c8ff0(o->initialization, o, f->bindings.initializer, rank, out);
  return e ? fail(f, o->initialization->frontier ? o->initialization->frontier : 0x1c8ff0, o->runtime_kind,
                  e)
           : GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_3eb(gh_om_factory*f,gh_om_object*o,int*out){
 if(!f||!f->bound||!o||!out||!o->runtime_created||o->runtime_kind!=0x3eb||!o->registered)return GH_PLACE_ARGUMENT;
 void*same=NULL;if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)return GH_PLACE_ARGUMENT;
 if(!f->bindings.initializer)return fail(f,0x1bf4e0,0x3eb,GH_PLACE_UNSUPPORTED);
 if(f->bindings.initializer->work!=(const void*)f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){o->initialization=calloc(1,sizeof(*o->initialization));if(!o->initialization)return GH_PLACE_MEMORY;}
 gh_scene_placement_status e=gh_om3eb_initialize_001bf4e0(o->initialization,o,f->bindings.initializer,out);if(e)return fail(f,o->initialization->frontier?o->initialization->frontier:0x1bf4e0,0x3eb,e);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_initialize_runtime_ticket_001c0128(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x3da||!o->registered)
  return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)
  return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *bindings=f->bindings.initializer;
 if(!bindings)return fail(f,0x1c0128,0x3da,GH_PLACE_UNSUPPORTED);
 if(bindings->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(*o->initialization));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 uint8_t *actor=o->view.bytes;
 if(bindings->work->room==0x102)put(actor,0x560,0x905);
 int returned=0;
 gh_scene_placement_status status=gh_om_r101_item_initialize_001c0128(o->initialization,o,bindings,&returned);
 return status||!returned?fail(f,o->initialization->frontier?o->initialization->frontier:0x1c0128,
  0x3da,status?status:GH_PLACE_UNSUPPORTED):GH_PLACE_OK;
}

/* Original R501 REL2FC/368 invokes virtualInit only after CreateObj has
 * completed registration. Retry common Init without reacquire or republish. */
static gh_scene_placement_status initialize_r501_runtime(gh_om_factory *f, gh_om_object *o, uint16_t kind)
{
  if (!f || !f->bound || !f->bindings.work || (f->bindings.work->room != 0x501 &&
       !(f->bindings.work->room == 0x301 && kind == 0x3b2)) || !o ||
      !o->runtime_created || o->runtime_kind != kind || o->runtime_resource_id != 0xffff ||
      o->source.bytes || o->stage != 4 || !o->registered || !o->acquired || !o->view.bytes ||
      o->view.size != (kind == 0x3b2 ? 0x770u : 0x600u) ||
      o->view.original_vtable214 != (kind == 0x3b2 ? 0x428650u : 0x428a20u) ||
      word(o->view.bytes + 0x214) != o->view.original_vtable214 || !f->bindings.initializer ||
      f->bindings.initializer->work != f->bindings.work)
    return GH_PLACE_ARGUMENT;
  void *same = NULL;
  if (gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return GH_PLACE_ARGUMENT;
  if (!o->initialization) {
    o->initialization = calloc(1, sizeof(*o->initialization));
    if (!o->initialization)
      return GH_PLACE_MEMORY;
  }
  int original = 0;
  const gh_scene_placement_status status =
      gh_om_common_initialize_001b6fb8(o->initialization, o, f->bindings.initializer, &original);
  if (status || !original)
    return fail(f, o->initialization->frontier ? o->initialization->frontier : 0x1b6fb8, kind,
                status ? status : GH_PLACE_UNSUPPORTED);
  if (kind == 0x3b2)
    o->view.bytes[0x2f4] = 0; /* 1B37E4, then return1. */
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_initialize_runtime_3b3_001b3ab8(gh_om_factory *f, gh_om_object *o)
{
  if (!f || !f->bound || !o || o->r300_3b3_factory != f || !gh_om3b3_resource(o) || o->stage != 4 ||
      !o->registered || !f->bindings.initializer)
    return GH_PLACE_ARGUMENT;
  void *same = NULL;
  if (gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return GH_PLACE_ARGUMENT;
  if (!o->initialization) {
    o->initialization = calloc(1, sizeof(gh_om3b3_state));
    if (!o->initialization)
      return GH_PLACE_MEMORY;
  }
  int returned = 0;
  gh_om3b3_state *s = (gh_om3b3_state *)o->initialization;
  gh_scene_placement_status status = gh_om3b3_initialize_001b3ab8(s, o, f->bindings.initializer, &returned);
  return status || !returned ? fail(f, s->common.frontier ? s->common.frontier : 0x1b3ab8, 0x3b3,
                                    status ? status : GH_PLACE_UNSUPPORTED)
                             : GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_initialize_runtime_3b2_001b37d0(gh_om_factory *f, gh_om_object *o)
{
  return initialize_r501_runtime(f, o, 0x3b2);
}

static int cannon3b2_object(const gh_om_object *o)
{
  const gh_om_factory *f = o ? o->cannon3b2_factory : NULL;
  if (!f || !f->bound || !f->bindings.work ||
      (f->bindings.work->room != 0x301 && f->bindings.work->room != 0x501) || !o->runtime_created ||
      o->runtime_kind != 0x3b2 || o->runtime_resource_id != 0xffff || o->source.bytes || o->stage != 4 ||
      !o->registered || !o->acquired || !o->initialization || o->initialization->stage != 3 ||
      !o->view.bytes || o->view.size != 0x770 || o->view.original_vtable214 != 0x428650 ||
      word(o->view.bytes + 0x214) != 0x428650 || !o->resource_manager || !o->resource.file_extent_known ||
      o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return 0;
  const gh_actor_model *m = &o->initialization->model;
  void *same = NULL;
  return m->native_identity == m && m->ready && m->parts_ready && m->root.bytes == o->view.bytes &&
         m->root.alias_f0 == o->view.alias_f0 && m->work == f->bindings.work &&
         m->pools == f->bindings.pools &&
         !gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) && same == o;
}
gh_scene_placement_status gh_om3b2_set_move_001b3910(gh_om_object *o, const float rotation[4],
                                                     const float velocity[4], float fall, uint32_t *pc)
{
  if (!pc)
    return GH_PLACE_ARGUMENT;
  *pc = 0x1b3910;
  if (!cannon3b2_object(o) || !rotation || !velocity)
    return GH_PLACE_ARGUMENT;
  uint8_t *p = o->view.bytes;
  if (p[0x2f4] > 1)
    return GH_PLACE_ARGUMENT;
  /* 1B3910 copies XYZ Euler first, then original SubInit2 with floor -50
  * and bounce0. State1 is valid here: REL23A8 reflects an already live ball. */
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(rotation[i]) || !isfinite(velocity[i]))
      return GH_PLACE_ARGUMENT;
  if (!isfinite(fall))
    return GH_PLACE_ARGUMENT;
  memmove(p + 0x100, rotation, 12);
  gh_actor_motion_status status = gh_om_sub_ballistic_init_001c6b68(
      &o->cannon3b2_motion, p + 0x610, GH_OM_SUB_BYTES, &o->initialization->model, velocity, fall, pc);
  if (status)
    return status == GH_ACTOR_MOTION_ARGUMENT ? GH_PLACE_ARGUMENT : GH_PLACE_UNSUPPORTED;
  p[0x2f4] = 1;
  *pc = 0;
  return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_427_001b6fb8(gh_om_factory *f, gh_om_object *o)
{
  return initialize_r501_runtime(f, o, 0x427);
}

static const gh_om_factory *r204_book_factory(const gh_om_object *o, int initialized)
{
  if (!o || !o->r204_book_factory)
    return NULL;
  const gh_om_factory *f = o->r204_book_factory;
  void *same = NULL;
  if (!f->bound || !f->bindings.work || (f->bindings.work->room != 0x204 && f->bindings.work->room != 0x500) || !o->runtime_created ||
      o->runtime_kind != 0x3c7 || o->runtime_resource_id != 0xffff || o->source.bytes || o->stage != 4 ||
      !o->registered || !o->acquired || !o->view.bytes || o->view.size != 0x600 ||
      o->view.original_vtable214 != 0x428a20 || word(o->view.bytes + 0x214) != 0x428a20 ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o ||
      !o->resource_manager || !o->resource.bytes || !o->resource.file_extent_known ||
      !o->resource.file_extent || o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    return NULL;
  if (initialized) {
    if (!o->initialization || o->initialization->stage != 3)
      return NULL;
    const gh_actor_model *m = &o->initialization->model;
    if (m->native_identity != m || !m->ready || !m->parts_ready || m->root.bytes != o->view.bytes ||
        m->root.alias_f0 != o->view.alias_f0 || m->pools != f->bindings.pools ||
        m->work != f->bindings.work)
      return NULL;
  }
  return f;
}
const gh_om_factory *gh_om_r204_book_owner(const gh_om_object *o)
{
  return r204_book_factory(o, 1);
}

gh_scene_placement_status gh_om_factory_initialize_runtime_book_001b6fb8(gh_om_factory *f, gh_om_object *o,
                                                                         uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (r204_book_factory(o, 0) != f || !f || !f->bindings.initializer ||
      f->bindings.initializer->work != f->bindings.work)
    return GH_PLACE_ARGUMENT;
  if (!o->initialization) {
    o->initialization = calloc(1, sizeof(*o->initialization));
    if (!o->initialization)
      return GH_PLACE_MEMORY;
  }
  int original = 0;
  gh_scene_placement_status status =
      gh_om_common_initialize_001b6fb8(o->initialization, o, f->bindings.initializer, &original);
  if (status || !original) {
    if (pc)
      *pc = o->initialization->frontier ? o->initialization->frontier : 0x1b6fb8;
    return status ? status : GH_PLACE_UNSUPPORTED;
  }
  return GH_PLACE_OK;
}
static int r204_book_parent(const gh_om_object *book, const gh_om_object *parent)
{
  const gh_om_factory *f = gh_om_r204_book_owner(book);
  /* After publication the captured generation is sufficient; the box can be marked first. */
  return f && parent && book != parent && book->r204_book_parent == parent->handle &&
         parent->item_factory == f && gh_om_red_book_ticket(parent);
}
gh_scene_placement_status gh_om_r204_book_configure(gh_om_object *book, const gh_om_object *parent,
                                                    uint32_t *pc)
{
  if (pc)
    *pc = 0;
  const gh_om_factory *f = gh_om_r204_book_owner(book);
  if (!f || !parent || book == parent || parent->item_factory != f || !gh_om_red_book_ticket(parent) ||
      !parent->view.alias_f0 || !book->view.alias_f0)
    return GH_PLACE_ARGUMENT;
  if (book->r204_book_parent)
    return r204_book_parent(book, parent) ? GH_PLACE_OK : GH_PLACE_ARGUMENT;
  uint8_t *p = book->view.bytes;
  memcpy(book->view.alias_f0, parent->view.alias_f0, 12);
  memcpy(p + 0x490, parent->view.alias_f0, 12);
  put(p, 0x100, 0x3f490fdb);
  put(p, 0x104, 0xbf490fdb);
  put(p, 0x5b8, (word(p + 0x5b8) & ~0x40u) | 0x10u);
  book->r204_book_parent = parent->handle;
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_r204_book_lift(gh_om_object *book, const gh_om_object *parent, uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (!r204_book_parent(book, parent) || !book->view.alias_f0)
    return GH_PLACE_ARGUMENT;
  float y;
  memcpy(&y, book->view.alias_f0 + 4, 4);
  /* One original single-precision ADD.S, not a tick multiplier. */
  volatile float next = y + 0.18f;
  float result = next;
  memcpy(book->view.alias_f0 + 4, &result, 4);
  put(book->view.bytes, 0x5b8, word(book->view.bytes + 0x5b8) | 0x10u);
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_r204_book_mark(gh_om_object *book, const gh_om_object *parent,
                                               struct gh_se_voice_engine *voices, uint32_t *pc)
{
  if (pc)
    *pc = 0;
  if (!r204_book_parent(book, parent))
    return GH_PLACE_ARGUMENT;
  const gh_room_pool_status status =
      gh_om_retire_mark_00312708(book->r204_book_factory, book->handle, voices, pc);
  return status ? GH_PLACE_UNSUPPORTED : GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_mount_001a7820(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x353||!o->registered)
  return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)
  return GH_PLACE_ARGUMENT;
 if(!f->bindings.initializer)return fail(f,0x1a7820,0x353,GH_PLACE_UNSUPPORTED);
 if(f->bindings.initializer->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(*o->initialization));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 gh_om_init_state *state=o->initialization;
 int original=0;
 const gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(state,o,f->bindings.initializer,&original);
 if(status||!original)return fail(f,state->frontier?state->frontier:0x1a7820,0x353,status?status:GH_PLACE_UNSUPPORTED);
 if(state->stage==3){
  uint8_t *actor=o->view.bytes;
  put(actor,0x5a0,word(actor+0x5a0)|1u);
  put(actor,0x628,0x1c2); /* 1A80F0 */
  put(actor,0x620,0); /* 1A80F8 */
  actor[0x613]=0;
  put(actor,0x5b8,word(actor+0x5b8)|8u);
  state->stage=4;
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_weapon_001c9268(gh_om_factory *f,gh_om_object *o)
{
  if (!f || !f->bound || !o || !o->runtime_created ||
      (o->runtime_kind != 0x376 && o->runtime_kind != 0x363 &&
       !(o->runtime_kind == 0x365 && f->bindings.work &&
         (f->bindings.work->room == 0x201 || f->bindings.work->room == 0x202 ||
          f->bindings.work->room == 0x206 || f->bindings.work->room == 0x700)) &&
       !gh_om_r506_37a_resource(o) && !gh_om_r700_373_resource(o) && !gh_om_r700_36a_resource(o) &&
       !gh_om_ev7b_36e_resource(o) &&
       !(f->bindings.work && f->bindings.work->room == 0x704 && gh_om_r704_37e_resource(o)) &&
       !gh_om3b8_parent(o) &&
       !(o->runtime_kind == 0x3b1 && f->bindings.work && f->bindings.work->room == 0x500 && o->stage == 4 &&
         o->runtime_resource_id == 0xffff && o->acquired && o->resource.kind == 0x3b1)) ||
      !o->registered)
    return GH_PLACE_ARGUMENT;
  void *same = NULL;
  if (gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return GH_PLACE_ARGUMENT;
  if (!f->bindings.initializer)
    return fail(f, 0x1c9268, o->runtime_kind, GH_PLACE_UNSUPPORTED);
  if (f->bindings.initializer->work != f->bindings.work)
    return GH_PLACE_ARGUMENT;
  if (!o->initialization) {
    o->initialization = calloc(1, sizeof(gh_om382_state));
    if (!o->initialization)
      return GH_PLACE_MEMORY;
  }
 gh_om382_state *state=(gh_om382_state *)o->initialization;
 int initialized=0;
 gh_scene_placement_status status=gh_om382_initialize_001c9268(state,o,f->bindings.initializer,&initialized);
 if(status||!initialized)return fail(f,state->frontier?state->frontier:0x1c9268,o->runtime_kind,status?status:GH_PLACE_UNSUPPORTED);
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_376(gh_om_factory *factory,gh_om_object *paper)
{
 if(!paper||paper->runtime_kind!=0x376)return GH_PLACE_ARGUMENT;
 return gh_om_factory_initialize_runtime_weapon_001c9268(factory,paper);
}

gh_scene_placement_status gh_om_factory_initialize_runtime_3be(gh_om_factory *f,gh_om_object *o)
{
 if(!f||!f->bound||!o||!o->runtime_created||o->runtime_kind!=0x3be||!o->registered)return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)
  return GH_PLACE_ARGUMENT;
 if(!f->bindings.initializer||f->bindings.initializer->work!=f->bindings.work)
  return fail(f,0x1b90d0,0x3be,GH_PLACE_UNSUPPORTED);
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(gh_om3be_state));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 gh_om3be_state *state=(gh_om3be_state *)o->initialization;
 gh_scene_placement_status status=gh_om3be_initialize_001b90d0(state,o,f->bindings.initializer);
 if(status)return fail(f,state->common.frontier?state->common.frontier:0x1b90d0,0x3be,status);
 return GH_PLACE_OK;
}



gh_scene_placement_status gh_om_factory_initialize_runtime_item_001c0128(gh_om_factory *f,gh_om_object *o,int *out)
{
 if(!f||!f->bound||!o||!out||!o->runtime_created||!o->registered||
    o->runtime_resource_id!=0xffff||!f->bindings.initializer||
    f->bindings.initializer->work!=f->bindings.work)return GH_PLACE_ARGUMENT;
 const int16_t room=f->bindings.work->room;
 const uint16_t kind=o->runtime_kind;
 if(gh_om_item_factory_class(kind)&&!gh_om_runtime_item_resource(o))return GH_PLACE_ARGUMENT;
 if(!gh_om_currency_item(o,room)&&!gh_om_runtime_pickup_supported(room,kind))
  return GH_PLACE_ARGUMENT;
 void *same=NULL;
 if(gh_room_object_lookup(f->bindings.pools,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)return GH_PLACE_ARGUMENT;
 if(!o->initialization){
  o->initialization=calloc(1,sizeof(*o->initialization));
  if(!o->initialization)return GH_PLACE_MEMORY;
 }
 gh_scene_placement_status status=gh_om_r101_item_initialize_001c0128(o->initialization,o,f->bindings.initializer,out);
 if(status)return fail(f,o->initialization->frontier?o->initialization->frontier:0x1c0128,kind,status);
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_initialize_runtime_3d6(gh_om_factory *f,gh_om_object *o,int *out)
{
 if(!o||o->runtime_kind!=0x3d6)return GH_PLACE_ARGUMENT;
 return gh_om_factory_initialize_runtime_item_001c0128(f,o,out);
}

/* Native failed-Init unwind only. Never present this constructor prefix
 * as a completed original1C91B0 destructor or fabricate model readiness. */
gh_scene_placement_status gh_om_ev7b_36e_abort_prefix(gh_om_factory *f, gh_om_object *o)
{
  if (!f || !f->bound || !f->bindings.work || f->bindings.work->room != 0x700 ||
      !gh_om_ev7b_36e_resource(o) || o->stage != 4 || (o->initialization && o->initialization->stage >= 6))
    return GH_PLACE_ARGUMENT;
  size_t i = 0;
  while (i < f->count && f->objects + i != o)
    i++;
  void *same = NULL;
  if (i == f->count || !o->registered ||
      gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &same) || same != o)
    return GH_PLACE_ARGUMENT;
  if (o->initialization) {
    if (o->initialization->model.external_owner || o->initialization->model.external_borrowers ||
        o->initialization->model.sound_borrowers)
      return GH_PLACE_BUSY;
    gh_scene_placement_status st = abort_class(o);
    if (st)
      return st;
    free(o->initialization);
    o->initialization = NULL;
  }
  if (gh_room_object_unregister(f->bindings.pools, o->handle, f))
    return GH_PLACE_BUSY;
  o->registered = 0;
  if (o->acquired) {
    if (gh_game_objects_release_reference_001ff0b0(o->resource_manager, 0x36e))
      return GH_PLACE_BUSY;
    o->acquired = 0;
  }
  if (o->allocation.pointer && gh_room_arena_free_002a9680(f->bindings.pools, o->allocation))
    return GH_PLACE_MEMORY;
  *o = (gh_om_object){0};
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_factory_release(gh_om_factory*f){
 if(!f)return GH_PLACE_ARGUMENT;
 for(size_t i=0;i<f->capacity;i++){gh_om_object*o=f->objects+i;
  if(o->initialization){gh_scene_placement_status status=abort_class(o);if(status)return status;free(o->initialization);o->initialization=NULL;}
  if(o->em11_bank_owner&&gh_om3b8_release_bank_pin(o))return GH_PLACE_BUSY;
  if(o->registered){if(gh_room_object_unregister(f->bindings.pools,o->handle,f)!=GH_POOL_OK)return GH_PLACE_BUSY;o->registered=0;}
  if(o->acquired){if(gh_game_objects_release_reference_001ff0b0(o->resource_manager,o->runtime_created?o->runtime_kind:o->source.type)!=GH_OBJECT_OK)return GH_PLACE_BUSY;o->acquired=0;}
  if(o->allocation.pointer){if(gh_room_arena_free_002a9680(f->bindings.pools,o->allocation)!=GH_POOL_OK)return GH_PLACE_MEMORY;o->allocation=(gh_room_arena_allocation){0};}
 }
 free(f->objects);*f=(gh_om_factory){0};return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_factory_release_retired(gh_om_factory *factory)
{
 if(!factory||(factory->capacity&&!factory->objects)||factory->count>factory->capacity)
  return GH_PLACE_ARGUMENT;
 if(factory->runtime_pending)return GH_PLACE_BUSY;
 for(size_t i=0;i<factory->capacity;i++){
  const gh_om_object *object=&factory->objects[i];
  if(object->registered||object->acquired||object->allocation.pointer||
     object->initialization||object->view.bytes)return GH_PLACE_BUSY;
 }
 free(factory->objects);
 *factory=(gh_om_factory){0};
 return GH_PLACE_OK;
}


const gh_om_object *gh_om_landing_363_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!actor||model->native_identity!=model||!model->bound||!model->ready||!model->parts_ready||
    !model->pools||!model->work||!model->root.bytes||model->root.size<0x790||
    model->root.original_vtable214!=0x42aa98||model->external_parent||model->external_owner||
    model->external_parent_bytes||model->external_parent_handle||model->external_child_handle)return NULL;
 const gh_room_pools *pools=model->pools;
 if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_factory *factory=binding->owner;const gh_om_object *object=binding->object;
  if(!factory->bound||!factory->objects||factory->count>factory->capacity||factory->bindings.work!=model->work||factory->bindings.pools!=pools||
     !object->registered||!object->runtime_created||object->runtime_kind!=0x363||object->source.bytes||
     object->runtime_resource_id!=UINT16_MAX||object->stage!=4||object->handle!=binding->handle||
     !object->initialization||object->view.bytes!=model->root.bytes||
     (actor!=&object->view&&actor!=&model->root))continue;
  gh_actor_model *registered=NULL;
  if(gh_om_factory_model_at(factory,object->handle,&registered)||registered!=model)return NULL;
  const gh_om382_state *state=(const gh_om382_state *)object->initialization;
  const uint8_t *p=object->view.bytes;
  if(state->common.object!=object||state->common.bindings!=factory->bindings.initializer||state->common.stage!=6||
     word(p+0x214)!=0x42aa98||(word(p+0x2fc)>>16)!=0x363||word(p+0x2f4)!=0x00010000u||
     word(p+0x600)||word(p+0x630)||p[0x531]!=2)return NULL;
  const gh_object_view *r=&object->resource;
  if(!object->acquired||!r->bytes||r->kind!=0x363||!r->file_extent_known||!r->file_extent||r->file_extent>r->size||
     !object->resource_manager||(object->resource_manager!=factory->bindings.objects&&object->resource_manager!=factory->bindings.room_objects)||
     gh_game_objects_validate_source(object->resource_manager,&r->source,r->bytes,r->file_extent))return NULL;
  return object;
 }
 return NULL;
}
