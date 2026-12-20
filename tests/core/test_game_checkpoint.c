#include "game_checkpoint.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t u32(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
int main(void){gh_game_checkpoint s={0};gh_boot_work w={.room=0x20};gh_checkpoint_bindings b={.work=&w};w.flags598=0x800;CHECK(gh_game_checkpoint_002bf8f8(&s,&b)==GH_CHECKPOINT_SKIPPED&&s.last_skipped&&!s.captured);w.flags598=0;w.flags=0x08000000;CHECK(gh_game_checkpoint_002bf8f8(&s,&b)==GH_CHECKPOINT_SKIPPED);w.flags=0;
 uint8_t*save=malloc(GH_CORE_SAVE_BYTES),*dst=malloc(GH_CHECKPOINT_BYTES);gh_game_prepare*prepare=calloc(1,sizeof(*prepare));gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(save&&dst&&prepare&&init);memset(save,0x9a,GH_CORE_SAVE_BYTES);save[0x154]=3;memset(dst,0xde,GH_CHECKPOINT_BYTES);for(unsigned i=0;i<sizeof(prepare->fields);i++)prepare->fields[i]=(uint8_t)(i*17+3);
 uint16_t stage_b=0x1234;memcpy((uint8_t*)&w+0x5b6,&stage_b,2);put(init->heat,0x42f00000);put(init->heat+4,0x41a00000);
 gh_heap*h;CHECK(gh_heap_create(GH_TITLE_PLAYER_BYTES,&h)==GH_MEM_OK);gh_game_title_player player={0};CHECK(gh_game_title_player_create_0031c4e0(&player,h,&w)==GH_PLAYER_OK);
 b=(gh_checkpoint_bindings){&w,{save,GH_CORE_SAVE_BYTES},prepare,init,&player.view,dst,GH_CHECKPOINT_BYTES};
 CHECK(gh_game_checkpoint_002bf8f8(&s,&b)==GH_CHECKPOINT_UNSUPPORTED&&s.frontier==0x1f9bec&&!s.captured);CHECK(u32(save+0x80)==160&&u32(save+0x84)==0x9a9a9a9a);for(unsigned i=0;i<GH_CHECKPOINT_BYTES;i++)CHECK(dst[i]==0xde);
 CHECK(gh_game_title_player_release(&player)==GH_PLAYER_OK);uint8_t input[GH_TITLE_PLAYER_BYTES];memset(input,0x5a,sizeof(input));input[0x54a]=0xd2;input[0x54b]=4;gh_title_memory_profile profile={GH_TITLE_MEMORY_PROVIDED_BYTES,input,sizeof(input)};
 CHECK(gh_game_title_player_create_reference_0031c4e0(&player,h,&w,&profile)==GH_PLAYER_OK);
 put(player.view.alias_f0,0x3f800000);put(player.view.alias_f0+4,0xc0000000);put(player.view.alias_f0+8,0x40400000);put(player.view.bytes+0x100,0x3e800000);
 CHECK(gh_game_checkpoint_002bf8f8(&s,&b)==GH_CHECKPOINT_OK&&s.captured&&!s.last_skipped&&!s.frontier);
 CHECK(u32(save+0xc)==0x12340020&&u32(save+0x80)==160&&u32(save+0x84)==1234&&u32(save)==0x9a9a9a9a&&save[0x1f]==0x9a);
 CHECK(!memcmp(dst,save,GH_CORE_SAVE_BYTES)&&!memcmp(dst+0x14a0,prepare->fields+0x1660,0x9c30)&&!memcmp(dst+0xb0d0,&s.tail,0x20));
 CHECK(s.tail.position[0]==0x3f800000&&s.tail.position[1]==0xc0000000&&s.tail.position[2]==0x40400000&&s.tail.rotation[0]==0x3e800000&&s.tail.heat==0x41a00000&&s.tail.heat_max==0x42f00000);
 /* R303 REL44C: retry at the authored camera-facing pose, with live vitality. */
 const uint32_t entry[3]={0x42b2999a,0x40400000,0xc2166666},yaw[3]={0,0xc03cc65a,0};
 const gh_checkpoint_tail32 live=s.tail;
 for(unsigned mask=1;mask<4;mask++){
  CHECK(!gh_game_checkpoint_pose_002c05b0(&s,&b,mask&1?entry:NULL,mask&2?yaw:NULL));
  CHECK(!memcmp(s.tail.position,mask&1?entry:live.position,12)&&!memcmp(s.tail.rotation,mask&2?yaw:live.rotation,12));
  CHECK(!memcmp(player.view.alias_f0,live.position,12)&&!memcmp(player.view.bytes+0x100,live.rotation,12));
  CHECK(!memcmp(dst+0xb0d0,&s.tail,0x20)&&s.tail.heat==live.heat&&s.tail.heat_max==live.heat_max);
 }
 /* R509 REL63C: full save metadata, but use the checkpoint pose on retry. */
 {
  const uint32_t pose[]={0x40070a3d,0x409c28f6,0x42833333},angle[]={0,0,0};
  const uint8_t door[24]={1,2,3,4,5};
  uint8_t before[GH_CORE_SAVE_BYTES];memcpy(before,save,sizeof(before));
  CHECK(gh_game_checkpoint_full_pose_002c05b0(&s,&b,NULL,1,pose,angle)==GH_CHECKPOINT_ARGUMENT);
  CHECK(!memcmp(before,save,sizeof(before)));
  CHECK(!gh_game_checkpoint_full_pose_002c05b0(&s,&b,door,1,pose,angle));
  CHECK(!memcmp(dst+0x15c,door,16)&&u32(dst+0x170)==1&&!memcmp(save,dst,sizeof(before)));
  CHECK(!memcmp(dst+0xb0d0,pose,12)&&!memcmp(dst+0xb0dc,angle,12));
  CHECK(!memcmp(player.view.alias_f0,live.position,12)&&!memcmp(player.view.bytes+0x100,live.rotation,12));
  memcpy(save,before,sizeof(before));
 }
 CHECK(gh_game_title_player_release(&player)==GH_PLAYER_OK);profile=(gh_title_memory_profile){GH_TITLE_MEMORY_ZERO_REFERENCE,0,0};CHECK(gh_game_title_player_create_reference_0031c4e0(&player,h,&w,&profile)==GH_PLAYER_OK);w.flags598=0x08000000u;
 CHECK(gh_game_checkpoint_002bf8f8(&s,&b)==GH_CHECKPOINT_OK&&save[0x154]==13&&u32(save+0x80)==360&&u32(save+0x84)==1);
 put(save+0x20,123);put(save+0x14,0x10000020);
 save[0x12]=9;save[0x13]=0;save[0x14]=0x20;
 save[0xbb8]=21;save[0xbb9]=0;
 memset(save+0x1b0,0x3c,0xd8);save[0x288]=0x33;
 memset(save+0xb0,0x2c,0x80);save[0x150]=0x33;
 put(player.view.bytes+0x6a8,1);put(player.view.alias_f0,0x42c80000);
 memset(prepare->fields+0x1660,0,sizeof(prepare->fields)-0x1660);
 CHECK(!fesetround(FE_UPWARD)&&gh_game_checkpoint_restore_retry_002bf948(&s,&b)==GH_CHECKPOINT_OK&&
   !s.frontier&&fegetround()==FE_UPWARD&&!fesetround(FE_TONEAREST));
 CHECK(u32(save+0x84)==360&&u32(save+0x20)==123&&save[0x12]==9&&save[0x13]==0&&save[0xbb8]==21&&save[0xbb9]==0);
 CHECK((u32(save+0x14)&0x10000000u)&&save[0x1b0]==0x3c&&save[0x287]==0x3c&&save[0x288]==0x9a&&save[0xb0]==0x2c&&save[0x12f]==0x2c&&save[0x150]==0x9a);
 CHECK(save[0x157]==1&&!memcmp(prepare->fields+0x1660,dst+0x14a0,0x9c30));
 CHECK(!memcmp(player.view.alias_f0,s.tail.position,12)&&!memcmp(player.view.bytes+0x490,s.tail.position,12)&&
   !memcmp((uint8_t*)&w+0x5c0,s.tail.position,12)&&u32((uint8_t*)&w+0x5d0)==s.tail.rotation[1]);
 CHECK(u32(init->heat)==0x43870000&&u32(init->heat+4)==0x41a00000&&u32(init->heat+0x14)==0);
 CHECK(gh_game_title_player_release(&player)==GH_PLAYER_OK&&gh_heap_destroy(h)==GH_MEM_OK);free(save);free(dst);free(prepare);free(init);puts("PASS actualcheckpoint full0 gates/canonicalcopies/suppliedHP1234/zero-referenceHP1/nohostgarbage");return 0;}
