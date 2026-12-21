#include "game_effects_frame.h"
#include "game_actor_two_bone.h"
#include "game_camera_envelope.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint32_t clock_word(void*raw){uint32_t*p=raw;*p+=3;return *p;}
#include "game_scene_at_geometry.h"
#include "game_camera.h"
#include "game_effect_node.h"
#include "game_esp14.h"
static void check_r607_ambient(gh_disc*d,const uint8_t *elf,size_t en,unsigned room_id)
{
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn,cn;uint8_t *raw=load(d,path,&rn),*core=load(d,"etc/core.dat",&cn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_boot_work work={0};work.room=(int16_t)room_id;work.canonical_rate574=1;
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t frontier=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,en)&&!gh_game_camera_envelope_from_elf(&envelope,elf,en,&frontier));
 globals.factor_741dc0=0x3f800000;gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame frame={0};
 gh_effects_frame_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera};

 gh_game_mt expected=init->random;gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);
 if(e)fprintf(stderr,"R607 Init%d PC%X row%u/%u\n",e,frame.frontier,frame.ambient_call.row,frame.ambient_call.count);C(!e&&!frame.stage&&effects->field414==1);
 unsigned count=0;for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,slot,&v))continue;count++;uint32_t draw;if(!v.record.bytes[0x28e])C(!gh_game_mt_next_0030f348(&expected,&draw));}
 const int yard=room_id==0x601;
 C(count==(yard?57u:43u)&&!memcmp(&expected,&init->random,sizeof(expected)));
 const unsigned radial_index[]={30,31,32,40};const uint32_t radius[]={0xbf666666,0xbf800000,0xbfc00000,0xbf666666};gh_effect_emitter_view radial[4];
 if(yard){
  for(unsigned i=0;i<2;i++){
   C(!gh_effect_create_emitter_at(effects,i+1,radial+i));
   C(gh_effect_ambient_position_bound(effects,w(radial[i].payload+0x18c),radial[i].record));
   uint8_t copy[0x2f0];memcpy(copy,radial[i].record.bytes,sizeof copy);
   C(!gh_effect_ambient_position_bound(effects,w(radial[i].payload+0x18c),(gh_effect_view){copy,sizeof copy}));
  }
 }else{
 for(unsigned i=0;i<4;i++){C(!gh_effect_create_emitter_at(effects,radial_index[i],radial+i)&&w(radial[i].payload+0xf0)==0x44fc98&&w(radial[i].payload+0x240)==radius[i]&&radial[i].record.bytes[0xbc]==2&&gh_effect_ambient_radial_row_is_bound(effects,0,radial[i].record));}
 /* Reject nonfinite radii and foreign record identities, while retaining
  * genuine negative radii from the complete owned SSD page. */
 uint8_t copy[0x2f0];memcpy(copy,radial[0].record.bytes,sizeof copy);C(!gh_effect_ambient_radial_row_is_bound(effects,0,(gh_effect_view){copy,sizeof copy}));
 uint8_t*field=(uint8_t*)radial[0].record.bytes+0x248;const uint32_t saved=w(field);const uint32_t bad[]={0x7fc00000,0x7f800000,0xff800000};for(unsigned i=0;i<3;i++){put(field,bad[i]);C(!gh_effect_ambient_radial_row_is_bound(effects,0,radial[0].record));}put(field,saved);
 }
 uint32_t seen[1024]={0};unsigned births=0;unsigned geometry=0;
 for(unsigned tick=0;tick<100;tick++){
  e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"R607 tick%u e%d PC%X emit%u/%u esp%u\n",tick,e,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_index);C(!e&&!frame.stage);
  for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||seen[slot]==v.serial)continue;seen[slot]=v.serial;births++;uint32_t draw;if(!v.record.bytes[0x28e])C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(yard&&v.emitter_slot>=1&&v.emitter_slot<=2&&v.emitter_serial==radial[v.emitter_slot-1].serial){
    C(!v.type&&v.initialized&&gh_effect_ambient_position_bound(effects,w(v.payload+0x23a),v.record));
    float pos[4];C(!gh_effect_node_world_position_native(effects,0,slot,v.serial,pos,GH_STATIC_BINARY32_REFERENCE,&frontier));
    for(unsigned k=0;k<3;k++)C(isfinite(pos[k]));
    geometry|=1u<<(v.emitter_slot-1);
   }
   if(!yard&&!tick&&v.emitter_slot==30&&v.emitter_serial==radial[0].serial){C(v.initialized&&!v.type&&v.parent_emitter==-1);float position[4];C(!gh_effect_node_world_position_native(effects,0,slot,v.serial,position,GH_STATIC_BINARY32_REFERENCE,&frontier));
    if(!geometry){float matrix[16],local[3]={0,0,0},want[4];memcpy(matrix,radial[0].payload+0xb0,64);memcpy(local+2,radius,4);C(!gh_scene_at_apply_world_001508d8(matrix,local,want));for(unsigned axis=0;axis<3;axis++)C(fabsf(position[axis]-want[axis])<.0001f);}
    geometry++;
   }
  }
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(geometry==(yard?3u:2u)&&births);unsigned stopped=0;C(!gh_game_effect_release_00306200(&b.storage,NULL,0x2200,2,&frontier,&stopped));unsigned drain=0;
 for(;drain<20;drain++){e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"R607 drain%u e%d PC%X\n",drain,e,frame.frontier);C(!e);int live=0;for(unsigned i=0;i<8;i++)live|=w(emit+0x26000+4*i)!=0;for(unsigned i=0;i<32;i++)live|=w(esp+0x100000+4*i)!=0;if(!live)break;}
 C(drain<20&&!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(init);free(effects);free(emit);free(esp);free(core);free(raw);printf(yard?"PASS R601 57SSD idle/burst 100FXframes births%u completeMT drain%u\n":"PASS R607 actual43SSD rows/4negative radial pairs/signed first spawn/100FXframes births%u/completeMT/nonfinite+identity refusals/realmode2 drain%u\n",births,drain);
}
int main(int argc,char**argv){C(argc==3&&!fesetround(FE_TONEAREST));gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check_r607_ambient(d,elf,(size_t)n,0x607);check_r607_ambient(d,elf,(size_t)n,0x601);free(elf);gh_disc_close(d);return 0;}
