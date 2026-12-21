#include "game_cockpit.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint16_t half(const uint8_t*p){return (uint16_t)(p[0]|p[1]<<8);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static gh_id_base*base(gh_game_cockpit*s,unsigned off){gh_id_base*b;C(!gh_game_cockpit_base(s,off,&b));return b;}
static gh_id_entry*entry(gh_game_cockpit*s,unsigned off,int id){gh_id_base*b=base(s,off);for(unsigned i=0;i<b->entry_count;i++)if((b->entries[i].flags&0x80000000u)&&b->entries[i].id==id)return b->entries+i;C(0);return NULL;}
static void move(gh_game_cockpit*s,gh_cockpit_frame_callbacks*cb,int rounding,const gh_game_mt*expected,gh_game_mt*random){
 C(!fesetround(rounding)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));gh_id_error status=gh_game_cockpit_scroll_move_00146a18(s,cb);if(status)fprintf(stderr,"scroll Move%d pc%X\n",status,gh_game_cockpit_frontier(s));C(!status&&fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO&&!memcmp(expected,random,sizeof(*random)));
}
int main(int argc,char**argv){
 C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t ln,rn;uint8_t*language=load(d,"etc/core_usa.bin",&ln),*room_bytes=load(d,"st8/r801.dat",&rn),*immutable=malloc(ln);C(immutable);memcpy(immutable,language,ln);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long en=ftell(f);C(en>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,f)==(size_t)en&&!fclose(f));gh_bundle room,lang;gh_bundle_entry idd;C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned round=0;round<4;round++){
  gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
  gh_id_state*manager=calloc(1,sizeof(*manager));C(manager&&!gh_id_system_init_002acc70(manager,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(manager,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,1);memcpy(init->heat,&(float){120},4);
  gh_boot_work work={0};uint8_t save_bytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={save_bytes,sizeof(save_bytes)};C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));work.room=0x801;gh_game_cockpit*s;C(!gh_game_cockpit_create(runtime,manager,&init->random,&s)&&!gh_game_cockpit_initialize_00140c88(s,save)&&!gh_game_cockpit_room_reset_00140de0(s,save,&work,init->heat)&&!gh_game_cockpit_bind_frame_elf(s,elf,(size_t)en));gh_menu_state menu={0};C(!gh_menu_load_tables_002ae990(&menu,&lang));gh_cockpit_frame_callbacks cb={.save=save,.menu=&menu};
  gh_cockpit_gameplay_bindings gameplay={.init=init,.pools=&pools,.player_known=1};C(!gh_game_cockpit_bind_gameplay(s,&gameplay));
  size_t fields_size;const uint8_t*fields=gh_game_cockpit_fields(s,&fields_size);C(fields_size==0x23c0);const unsigned o=0x1cb0;gh_id_base*a=base(s,o),*b=base(s,o+0xa0);C(a->id==29&&b->id==30&&a->entry_count==5&&b->entry_count==5);const gh_game_mt expected=init->random;const uint32_t pool=manager->pool_used,jobs=manager->job_count;
  C(gh_game_cockpit_on_scroll_00146978(s,0x18,2)==GH_ID_ARGUMENT&&!half(fields+o+0x100));
  C(!gh_game_cockpit_on_scroll_00146978(s,0x18,0)&&half(fields+o+0x100)==1&&half(fields+o+0xf0)==0x30e9&&!fields[o+0x79]);
  /* Actual R801 REL OnScroll(18,0), dispatched through native Cockpit Move. */
  C(!gh_game_cockpit_move_00140e58(s,&work,&cb)&&fields[o+0x79]==1&&half(fields+o+0x100)==1);C(!memcmp(&expected,&init->random,sizeof(expected)));
  const float y=entry(s,o,0)->pos_y;move(s,&cb,modes[round],&expected,&init->random);C(entry(s,o,0)->pos_y==y+10.0f);
  unsigned ticks=0;while(fields[o+0x79]!=3&&ticks++<100)move(s,&cb,modes[round],&expected,&init->random);C(ticks<100&&half(fields+o+0x102)==90&&entry(s,o,1)->scale_x==1.3f);
  cb.menu=NULL;uint16_t af=a->frame,bf=b->frame;C(gh_game_cockpit_scroll_move_00146a18(s,&cb)==GH_ID_UNSUPPORTED&&gh_game_cockpit_frontier(s)==0x146c2c&&half(fields+o+0x102)==90&&a->frame==af&&b->frame==bf);C(gh_game_cockpit_scroll_move_00146a18(s,&cb)==GH_ID_UNSUPPORTED&&half(fields+o+0x102)==90&&a->frame==af);cb.menu=&menu;
  move(s,&cb,modes[round],&expected,&init->random);C(menu.current_message==0x30e9&&half(fields+o+0x102)==89&&entry(s,o,2)->message==0x30f0&&entry(s,o,3)->message==0x30f1);
  ticks=0;while(half(fields+o+0x100)&&ticks++<300)move(s,&cb,modes[round],&expected,&init->random);C(ticks<300&&!fields[o+0x79]&&!half(fields+o+0x100)&&entry(s,o,0)->pos_y==-50&&entry(s,o+0xa0,0)->pos_y==-50);
  C(menu.current_message==0x30e9);af=a->frame;bf=b->frame;move(s,&cb,modes[round],&expected,&init->random);C(a->frame==af&&b->frame==bf);
  /* Both original kinds, four FIFO slots, and a fifth silent capacity return. */
  static const uint16_t input[4]={0x18,0,0x19,1},kind[4]={0,1,0,1},published[4]={0x30e9,0x304e,0x30ea,0x304f};
  for(unsigned i=0;i<4;i++)C(!gh_game_cockpit_on_scroll_00146978(s,input[i],kind[i])&&half(fields+o+0xf0+i*2)==published[i]&&half(fields+o+0xf8+i*2)==kind[i]);
  uint8_t queued[0x105];memcpy(queued,fields+o,sizeof(queued));C(!gh_game_cockpit_on_scroll_00146978(s,0xffff,0)&&!memcmp(queued,fields+o,sizeof(queued)));
  unsigned completed=0,seen=0;uint8_t previous=0;
  for(ticks=0;completed<4&&ticks<1500;ticks++){
   const uint16_t count=half(fields+o+0x100);const unsigned selected=kind[completed]?o+0xa0:o;af=a->frame;bf=b->frame;
   move(s,&cb,modes[round],&expected,&init->random);const unsigned state=fields[o+0x79];
   if(previous==3){C(menu.current_message==published[completed]);seen|=1u<<completed;}
   if(state&&state!=6){C(base(s,selected)->frame==(uint16_t)((kind[completed]?bf:af)+(base(s,selected)->playing?1:0)));C((kind[completed]?a->frame:b->frame)==(kind[completed]?af:bf));}
   else C(a->frame==af&&b->frame==bf);
   if(half(fields+o+0x100)!=count){C(half(fields+o+0x100)==count-1&&previous==6&&state==0);completed++;if(completed<4)C(half(fields+o+0xf0)==published[completed]);}
   previous=(uint8_t)state;
  }C(completed==4&&seen==15&&!half(fields+o+0x100));for(unsigned i=0;i<4;i++)C(!half(fields+o+0xf0+i*2)&&!half(fields+o+0xf8+i*2));
  /* Original1469E0 modifies localX38, while the rolling entry's Y3C stays. */
  uint8_t*request=(uint8_t*)fields;request[o+0x104]|=2;gh_id_entry*cached;C(!gh_game_cockpit_entry_at(s,o+0x90,&cached));const float x=cached->pos_x,prior_y=cached->pos_y;C(!gh_game_cockpit_on_scroll_00146978(s,0x18,0)&&cached->pos_x==x+50&&cached->pos_y==prior_y&&!(fields[o+0x104]&2));
  ticks=0;while(half(fields+o+0x100)&&ticks++<400)move(s,&cb,modes[round],&expected,&init->random);C(ticks<400);
  C(manager->pool_used==pool&&manager->job_count==jobs&&!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(immutable,language,ln));C(!fesetround(FE_TONEAREST)&&!gh_game_cockpit_destroy(s)&&!manager->pool_used&&!manager->job_count&&!gh_id_runtime_destroy(runtime));free(manager);free(init);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 gh_disc_close(d);free(elf);free(immutable);free(language);free(room_bytes);puts("PASS realUSA ID29/30 R801 OnScroll18 native dispatch,7states/FIFO4/overflow,menuBEE/message/91tickhold,missingmenu2retry/bothkinds,38Xcorrection,4FEnv/noMT/noalloc/leakfree");return 0;
}
