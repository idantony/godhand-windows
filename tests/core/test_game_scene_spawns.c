#include "game_scene_spawns.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void h(uint8_t*p,uint16_t x){p[0]=(uint8_t)x;p[1]=(uint8_t)(x>>8);}
/* Independent oracle: exact dyadic product in long double, RN conversion,
 * then one-ULP correction only when RN rounded away from zero. All products
 * here need <=39 significand bits, within even double precision. */
static uint32_t reference_chop(int value,uint32_t factor_bits)
{
 float factor;memcpy(&factor,&factor_bits,4);
 volatile long double exact=(long double)value*(long double)factor;
 volatile float rounded=(float)exact;
 uint32_t bits;memcpy(&bits,(const void *)&rounded,4);
 if((exact>0&&(long double)rounded>exact)||(exact<0&&(long double)rounded<exact))bits--;
 return bits;
}
static void check_pose(void)
{
 fenv_t original;CHECK(!fegetenv(&original));
 CHECK(!fesetround(FE_TONEAREST));
 uint32_t *coordinates=malloc(65536*sizeof(*coordinates)),headings[256];
 CHECK(coordinates);
 for(unsigned i=0;i<65536;i++)coordinates[i]=reference_chop((int)i-32768,0x3dcccccd);
 for(unsigned i=0;i<256;i++)headings[i]=reference_chop(((int)i-128)*2,0x3c8efa35);
 /* Actual saved item, plus explicit RN/RZ distinctions and signed endpoints. */
 CHECK(coordinates[-137+32768]==0xc15b3333&&coordinates[5+32768]==0x3f000000&&
       coordinates[-261+32768]==0xc1d0cccd&&headings[44+128]==0x3fc49808);
 CHECK(coordinates[3+32768]==0x3e999999&&coordinates[-3+32768]==0xbe999999);
 CHECK(headings[-44+128]==0xbfc49808&&headings[0]==0xc08efa35&&headings[255]==0x408ddc40);
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++){
  CHECK(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&
        !feraiseexcept(FE_INVALID|FE_DIVBYZERO|FE_INEXACT));
  const int flags=fetestexcept(FE_ALL_EXCEPT);
  for(unsigned i=0;i<65536;i++){
   gh_saved_item_spawn item={0};const int value=(int)i-32768;
   item.position_tenths[0]=(int16_t)value;item.position_tenths[1]=0;
   item.position_tenths[2]=32767;item.yaw_two_degrees=(int8_t)((int)(i&255)-128);
   uint32_t xyz[3],yaw;
   CHECK(gh_saved_item_decode_pose(&item,xyz,&yaw)==GH_SPAWN_OK&&
         xyz[0]==coordinates[i]&&!xyz[1]&&xyz[2]==coordinates[65535]&&yaw==headings[i&255]);
   CHECK(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags);
  }
  const gh_saved_item_spawn actual={.position_tenths={-137,5,-261},.yaw_two_degrees=44};
  uint32_t xyz[3]={11,22,33},yaw=44;
  CHECK(gh_saved_item_decode_pose(NULL,xyz,&yaw)==GH_SPAWN_ARGUMENT&&xyz[0]==11&&xyz[1]==22&&xyz[2]==33&&yaw==44);
  CHECK(gh_saved_item_decode_pose(&actual,NULL,&yaw)==GH_SPAWN_ARGUMENT&&yaw==44);
  CHECK(gh_saved_item_decode_pose(&actual,xyz,NULL)==GH_SPAWN_ARGUMENT&&xyz[0]==11&&xyz[1]==22&&xyz[2]==33);
  CHECK(gh_saved_item_decode_pose(&actual,xyz,&yaw)==GH_SPAWN_OK&&
        xyz[0]==0xc15b3333&&xyz[1]==0x3f000000&&xyz[2]==0xc1d0cccd&&yaw==0x3fc49808);
  CHECK(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags);
 }
 free(coordinates);CHECK(!fesetenv(&original));
 puts("PASS saved-item ChopZero reference: actual pose, all signed16/signed8, RN/RZ distinction, 4 FENV/flags and argument atomicity; not PS2 hardware proof");
}
int main(void){check_pose();uint32_t frontier=99;gh_saved_item_spawn request;CHECK(gh_core_save_spawn_items_001fb330((gh_core_save_view){0},0x20,&request,&frontier)==GH_SPAWN_OK&&!frontier);CHECK(gh_core_save_spawn_items_001fb330((gh_core_save_view){0},0x120,&request,&frontier)==GH_SPAWN_OK);
 uint8_t*save=calloc(1,GH_CORE_SAVE_BYTES);CHECK(save);for(unsigned i=0;i<128;i++)h(save+0x28a+i*16,0xffff);
 gh_core_save_view v={save,GH_CORE_SAVE_BYTES};CHECK(gh_core_save_spawn_items_001fb330(v,0x120,&request,&frontier)==GH_SPAWN_OK);
 uint8_t*p=save+0x28a+127*16;h(p,0x120);h(p+2,0x777);p[4]=0xa5;p[5]=0xff;h(p+6,0x1234);h(p+8,0xffff);h(p+10,200);h(p+12,0x8000);h(p+14,0x9876);
 /* itemNum remains0: actualfunctionstillscans all128slots. */
 CHECK(gh_core_save_spawn_items_001fb330(v,0x120,&request,&frontier)==GH_SPAWN_UNSUPPORTED&&frontier==0x30fa98&&request.index==127&&request.kind==0x777&&request.serial==0x1234&&request.extra==0x9876&&request.flags==0xa5&&request.yaw_two_degrees==-1);
 CHECK(request.position_tenths[0]==-1&&request.position_tenths[1]==200&&request.position_tenths[2]==-32768);
 h(save+0x28a+5*16,0x120);CHECK(gh_core_save_spawn_items_001fb330(v,0x120,&request,&frontier)==GH_SPAWN_UNSUPPORTED&&request.index==5);
 CHECK(gh_core_save_next_room_item(v,0x120,6,&request)==GH_SPAWN_FOUND&&request.index==127);
 CHECK(gh_core_save_next_room_item(v,0x120,128,&request)==GH_SPAWN_OK);
 CHECK(gh_core_save_next_room_item(v,0x120,129,&request)==GH_SPAWN_BOUNDS);
 CHECK(gh_core_save_spawn_items_001fb330((gh_core_save_view){save,1},0x120,&request,&frontier)==GH_SPAWN_BOUNDS);
 CHECK(gh_core_save_spawn_items_001fb330((gh_core_save_view){save,1},0x20,&request,&frontier)==GH_SPAWN_OK);
 /* R503 translation also scans slot 127. Keep row metadata and other rooms intact. */
 {
  uint8_t *row=save+0x28a+127*16,*first=save+0x28a;
  const float m[16]={0,0,-1,0,0,1,0,0,1,0,0,0,5,1,-2,1};
  h(row,0x501);h(row+8,10);h(row+10,20);h(row+12,(uint16_t)-30);
  memcpy(first,row,16);
  CHECK(!gh_core_save_translate_items_001fb4d8(v,0x503,0x501,m,&frontier)&&!frontier);
  CHECK(!memcmp(first,row,16));
  CHECK(gh_core_save_next_room_item(v,0x503,1,&request)==GH_SPAWN_FOUND&&request.index==127&&
    request.serial==0x1234&&request.extra==0x9876&&request.yaw_two_degrees==-1&&request.flags==0xa5);
  CHECK(request.position_tenths[0]==20&&request.position_tenths[1]==30&&request.position_tenths[2]==-30);
  CHECK(gh_core_save_next_room_item(v,0x120,0,&request)==GH_SPAWN_FOUND&&request.index==5);
  CHECK(!gh_core_save_translate_items_001fb4d8(v,0x503,0x501,m,&frontier));
  CHECK(gh_core_save_next_room_item(v,0x501,0,&request)==GH_SPAWN_OK);
 }
 free(save);puts("PASS originalroomhighbytegate/128slotfilter/signeditemdata/exactCreateObjfrontier");return 0;}
