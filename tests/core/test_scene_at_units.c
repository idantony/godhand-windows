#include "scene_at_units.h"
#include "../platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}

static void check_r303_post_boss(gh_disc *disc)
{
 size_t index;
 gh_disc_entry entry;
 C(!gh_disc_find(disc,"st3/r303.dat",&index)&&!gh_disc_entry_at(disc,index,&entry));
 uint8_t *data=malloc((size_t)entry.size);
 gh_bundle bundle;
 C(data&&!gh_disc_read(disc,index,0,data,(size_t)entry.size)&&
   !gh_bundle_open(data,(size_t)entry.size,&bundle));
 gh_heap *heap;
 gh_scene_at_manager manager={0};
 C(!gh_heap_create(16384,&heap)&&!gh_scene_at_initialize_units_002c0f90(&manager,&bundle,heap,0x303,1));
 const size_t before=gh_scene_at_native_unit_count(&manager);
 gh_r207_allocation area,small;
 gh_at_native_unit unit={0};
 const float spot[3]={1.5f,3,-5.5f};
 C(!gh_heap_allocate(heap,0x9c,16,&area)&&!gh_heap_allocate(heap,0x9b,16,&small));
 C(gh_scene_at_add_r303_message_002c2f90(&manager,small,spot,&unit)==GH_AT_UNSUPPORTED&&!unit.bytes);
 C(gh_scene_at_native_unit_count(&manager)==before&&!gh_heap_release(heap,small));
 C(!gh_scene_at_add_r303_message_002c2f90(&manager,area,spot,&unit)&&unit.bytes==area.pointer);
 C(unit.size==0x9c&&unit.bytes[0x35]==4&&unit.bytes[0x39]==1&&unit.bytes[0x3a]==2&&
   unit.bytes[0x3b]==8&&unit.bytes[0x5e]==3&&unit.bytes[0x5f]==0x10);
 C(word(unit.bytes+20)==0x3f000000&&word(unit.bytes+24)==0xc0d00000);
 C(gh_scene_at_add_r303_message_002c2f90(&manager,area,spot,&unit)==GH_AT_UNSUPPORTED);
 C(gh_scene_at_native_unit_count(&manager)==before+1);
 C(!gh_scene_at_units_release(&manager)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(data);
}

static void check_r200_jump_reset(gh_disc *disc)
{
 size_t index;
 gh_disc_entry entry;
 C(!gh_disc_find(disc,"st2/r200.dat",&index)&&!gh_disc_entry_at(disc,index,&entry));
 uint8_t *data=malloc((size_t)entry.size);
 gh_bundle bundle;
 C(data&&!gh_disc_read(disc,index,0,data,(size_t)entry.size)&&
   !gh_bundle_open(data,(size_t)entry.size,&bundle));

 gh_heap *heap;
 gh_scene_at_manager manager={0};
 C(!gh_heap_create(4096,&heap)&&!gh_scene_at_initialize_units_002c0f90(&manager,&bundle,heap,0x200,1));
 for(unsigned id=2;id<=3;++id){
 const uint32_t rel=id==3?0x1208:0x1340;
 gh_at_native_unit jump;
 C(!gh_scene_at_get_jump_002c2ae0(&manager,id,&jump)&&jump.bytes&&jump.bytes[0x35]==1);
 const uint8_t trigger=jump.bytes[0x3b];
 C(trigger&&!jump.bytes[0x4e]);

 C(!gh_scene_at_set_jump_info_002c2750(&manager,jump,0xff,rel,0x01020304,2));
 C(!gh_scene_at_set_jump_info_002c2750(&manager,jump,0xff,rel,0x01020304,4));
 C(jump.bytes[0x3b]==4&&jump.bytes[0x4e]==trigger);
 uint8_t expected[0x9c];
 memcpy(expected,jump.bytes,sizeof(expected));
 gh_at_native_unit foreign=jump;
 foreign.bytes++;
 C(gh_scene_at_reset_unit_002c2808(&manager,foreign)==GH_AT_ARGUMENT);
 C(!gh_scene_at_reset_unit_002c2808(&manager,(gh_at_native_unit){0}));
 C(!memcmp(expected,jump.bytes,sizeof(expected)));

 expected[0x3b]=trigger;
 expected[0x4e]=expected[0x44]=0;
 memset(expected+0x3c,0,4);
 C(!gh_scene_at_reset_unit_002c2808(&manager,jump)&&!memcmp(expected,jump.bytes,sizeof(expected)));
 C(word(jump.bytes+0x40)==0x01020304);

 C(!gh_scene_at_set_jump_info_002c2750(&manager,jump,0xff,rel,0x01020304,0));
 C(!gh_scene_at_reset_unit_002c2808(&manager,jump)&&!memcmp(expected,jump.bytes,sizeof(expected)));
 gh_at_native_unit after;
 C(!gh_scene_at_get_jump_002c2ae0(&manager,id,&after)&&after.handle==jump.handle&&after.bytes==jump.bytes);
 }
 C(!gh_scene_at_units_release(&manager)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(data);
}

int main(int argc,char**argv){gh_disc*d;size_t index;gh_disc_entry entry;C(argc==2&&!gh_disc_open(argv[1],&d)&&!gh_disc_find(d,"st1/r100.dat",&index)&&!gh_disc_entry_at(d,index,&entry));uint8_t*p=malloc((size_t)entry.size),*copy=malloc((size_t)entry.size);C(p&&copy&&!gh_disc_read(d,index,0,p,(size_t)entry.size));memcpy(copy,p,(size_t)entry.size);gh_bundle b;C(!gh_bundle_open(p,(size_t)entry.size,&b));int modes[]={FE_TONEAREST,FE_UPWARD,FE_DOWNWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++){gh_heap*heap;gh_scene_at_manager s={0};C(!gh_heap_create(4096,&heap)&&!fesetround(modes[mode]));feraiseexcept(FE_INEXACT);int before=fetestexcept(FE_ALL_EXCEPT);
  C(gh_scene_at_initialize_units_002c0f90(&s,&b,heap,0x100,0)==GH_AT_UNSUPPORTED&&s.frontier==0x1f88a8&&!s.ready&&gh_heap_used(heap)==0x138);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==before);
  C(!gh_scene_at_initialize_units_002c0f90(&s,&b,heap,0x100,1)&&s.ready&&s.units[0].count==24&&!s.units[1].count&&!s.units[2].count&&!s.units[3].count&&gh_heap_used(heap)==0x138);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==before);
  gh_at_native_unit zero,one,two,three;C(!gh_scene_at_get_jump_002c2ae0(&s,0,&zero)&&zero.bytes&&!gh_scene_at_get_jump_002c2ae0(&s,1,&one)&&one.bytes&&!gh_scene_at_get_jump_002c2ae0(&s,2,&two)&&!two.bytes&&!gh_scene_at_get_jump_002c2ae0(&s,3,&three)&&three.bytes);
  C(zero.bytes[0x39]==4&&zero.bytes[0x3a]==0x20&&zero.bytes[0x3b]==8&&one.bytes[0x39]==0&&one.bytes[0x3a]==0x31&&!one.bytes[0x3b]);C(three.bytes[0x35]==1&&three.bytes[0x79]==3&&three.bytes[0x36]==0xff&&three.bytes[0x37]==0xff&&three.bytes[0x39]==4&&s.jump_slots[0].bytes==three.bytes);
  C(three.bytes[0x45]==89&&three.bytes[0x46]==40&&word(three.bytes+20)==0x3fa66666&&word(three.bytes+24)==0xc29fe147&&word(three.bytes+36)==0x4089999a&&word(three.bytes+40)==0xc299e147);
  int original;C(!gh_scene_at_set_enabled(&s,zero,0,&original)&&original&&!(zero.bytes[0x34]&1));C(!gh_scene_at_set_enabled(&s,zero,1,&original)&&original&&(zero.bytes[0x34]&1));gh_at_native_unit foreign=zero;foreign.bytes++;C(gh_scene_at_set_enabled(&s,foreign,0,&original)==GH_AT_ARGUMENT);
  C(!gh_scene_at_set_jump_info_002c2750(&s,zero,0xff,0xa38,0,0)&&zero.bytes[0x44]==0xff&&zero.bytes[0x3c]==0x38&&zero.bytes[0x3d]==0xa&&!zero.bytes[0x40]);
  C(!memcmp(copy,p,(size_t)entry.size)&&!gh_scene_at_units_release(&s)&&!s.native_units&&!s.ready&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));feclearexcept(FE_ALL_EXCEPT);
 }
 fesetround(FE_TONEAREST);free(copy);free(p);
 C(!gh_disc_find(d,"st1/r101.dat",&index)&&!gh_disc_entry_at(d,index,&entry));
 p=malloc((size_t)entry.size);
 C(p&&!gh_disc_read(d,index,0,p,(size_t)entry.size)&&!gh_bundle_open(p,(size_t)entry.size,&b));
 gh_heap *r101_heap;gh_scene_at_manager r101={0};
 C(!gh_heap_create(4096,&r101_heap)&&!gh_scene_at_initialize_units_002c0f90(&r101,&b,r101_heap,0x101,1));
 for(uint32_t i=2;i<=3;++i){
  gh_at_native_unit jump;
  C(!gh_scene_at_get_jump_002c2ae0(&r101,i,&jump)&&jump.bytes&&jump.bytes[0x35]==1);
  uint8_t raw[0x9c];memcpy(raw,jump.bytes,sizeof(raw));
  uint32_t fn,argument;
  C(!gh_scene_at_door_func(&r101,jump,&fn,&argument)&&!fn&&!argument);
  C(!gh_scene_at_set_door_func_002c2728(&r101,jump,0x1490,i)&&
     !gh_scene_at_door_func(&r101,jump,&fn,&argument)&&fn==0x1490&&argument==i);
  C(!memcmp(raw,jump.bytes,sizeof(raw)));
 }
 C(!gh_scene_at_units_release(&r101)&&!gh_heap_destroy(r101_heap));
 free(p);check_r200_jump_reset(d);check_r303_post_boss(d);gh_disc_close(d);puts("PASS native scene AT ownership, release, and R200 JMP3/JMP2 callback reset");return 0;}
