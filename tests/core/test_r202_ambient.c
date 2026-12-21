#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_camera.h"
#include "game_esp14.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint32_t tick(void*opaque){return ++*(uint32_t*)opaque;}
static void check_ambient(gh_disc *d,uint8_t *core,size_t cn,const char *path,
                          unsigned count,unsigned first,unsigned last,uint32_t tag)
{
 size_t rn;
 uint8_t *raw=load(d,path,&rn);
 gh_bundle room;
 C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_effect_view ssd=effects->ssd;
 unsigned found=0;
 for(size_t off=0;off+16+count*0x2f0<=ssd.size;off+=4){
  const uint8_t *est=ssd.bytes+off;
  if(w(est)!=0x545345||w(est+4)!=count)continue;
  for(unsigned i=first;i<=last;i+=3){
   gh_effect_view row={est+16+i*0x2f0,0x2f0};
   C(gh_effect_ambient_position_bound(effects,tag,row));
   C(!gh_effect_ambient_position_bound(effects,tag^0x10000u,row));
   C(!gh_effect_ambient_position_bound(effects,tag^1u,row));
   uint8_t *amp=(uint8_t *)row.bytes+0x2a4;
   *amp^=1;
   C(!gh_effect_ambient_position_bound(effects,tag,row));
   *amp^=1;
   ++found;
  }
 }
 C(found==(last-first)/3+1);
 gh_effect_create_forget_on_owner_destroy(effects);
 free(effects);free(esp);free(emit);free(raw);
}
int main(int argc,char**argv)
{
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d),rn,cn;
 uint8_t*elf=malloc(en),*raw=load(d,"st2/r202.dat",&rn),*core=load(d,"etc/core.dat",&cn);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);gh_boot_work work={.room=0x202,.canonical_rate574=1};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));memcpy(player.alias_f0,(const float[4]){0,0,10,1},16);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,en)&&!gh_game_camera_envelope_from_elf(&envelope,elf,en,&pc));globals.factor_741dc0=0x3f800000;
 gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame frame={0};gh_effects_frame_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=tick,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera};
 gh_game_mt expected=init->random;C(!gh_game_effects_frame_update_0030f228(&frame,&b)&&!frame.stage);
 gh_effect_emitter_view target={0};for(unsigned i=0;i<3;i++){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&!v.actor&&!v.selector&&!v.model&&!v.part&&w(v.payload+0x18c)==3&&w(v.payload+0x110)==0x2200);uint32_t seed;if(!v.record.bytes[0x28e])C(!gh_game_mt_next_0030f348(&expected,&seed));if(i==2)target=v;}
 C(!memcmp(&expected,&init->random,sizeof(expected))&&gh_effect_ambient_position_bound(effects,3u,target.record)&&w(target.record.bytes+4)==0xa00000);
 uint8_t copied[0x2f0];memcpy(copied,target.record.bytes,sizeof(copied));C(!gh_effect_ambient_position_bound(effects,3u,(gh_effect_view){copied,sizeof(copied)}));
 uint8_t*amplitude=(uint8_t*)target.record.bytes+0x2a4;const uint32_t authored=w(amplitude);put(amplitude,0x41000000);C(!gh_effect_ambient_position_bound(effects,3u,target.record));
 gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"R202 paused status%d pc%X emitter%u/%u esp%u/%u\n",e,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_call.slot,frame.esp_call.stage);
 C(e==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x301c20&&frame.emitter_index==2&&frame.esp_call.stage==6);
 const gh_game_mt paused=init->random;const gh_esp_create_call pending=frame.esp_call;uint8_t payload[0x400];memcpy(payload,esp+frame.esp_call.slot*0x400,0x400);
 for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&b)==e&&frame.frontier==0x301c20&&!memcmp(&paused,&init->random,sizeof(paused))&&!memcmp(&pending,&frame.esp_call,sizeof(pending))&&!memcmp(payload,esp+frame.esp_call.slot*0x400,0x400));
 put(amplitude,authored);uint32_t seen[1024]={0};unsigned radial_born=0,all_born=0;
 for(unsigned age=0;age<40;age++){
  e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"R202 age%u status%d pc%X emitter%u/%u esp%u/%u\n",age,e,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_stage);C(!e&&!frame.stage);
  for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,i,&v)||seen[i]==v.serial)continue;seen[i]=v.serial;all_born++;if(!v.record.bytes[0x28e]){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));}C(v.initialized&&v.actor==NULL&&v.selector==NULL);if(v.emitter_slot==2&&v.emitter_serial==target.serial){C(!v.type&&v.record.bytes==target.record.bytes&&w(v.payload+0x26c)==0x3f800000&&w(v.payload+0x270)==0x3c23d70a);radial_born++;for(unsigned axis=0;axis<3;axis++){float f;memcpy(&f,v.payload+0x40+4*axis,4);C(isfinite(f));}}}
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(radial_born&&all_born>radial_born);fprintf(stderr,"R20240frames all%u radial%u\n",all_born,radial_born);
 unsigned stopped=0;C(!gh_game_effect_release_00306200(&b.storage,NULL,0x2200,2,&pc,&stopped));unsigned drain=0;
 for(;drain<10;drain++){C(!gh_game_effects_frame_update_0030f228(&frame,&b));int live=0;for(unsigned i=0;i<8;i++)live|=w(emit+0x26000+4*i)!=0;for(unsigned i=0;i<32;i++)live|=w(esp+0x100000+4*i)!=0;if(!live)break;}
 C(drain<10&&!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(init);free(effects);free(emit);free(esp);
 check_ambient(d,core,cn,"st5/r504.dat",59,25,28,0x10003u);
 check_ambient(d,core,cn,"st8/r801.dat",34,5,5,3u);
 free(core);free(raw);free(elf);gh_disc_close(d);puts("PASS realR202 ownedSSD0 radial3rdrow/native3emitters+40FXframes/copiedrow+schema refusal+samecursor resume/exactglobalMT/native mode2 drain");return 0;
}
