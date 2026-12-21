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
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint32_t clock_word(void*raw){uint32_t*p=raw;*p+=3;return *p;}
#include "game_effects_trans.h"
#include "game_camera.h"
#include "game_camera_projection.h"
#include "native_effect_sprite.h"
typedef struct{uint64_t hash;unsigned count,all,fail,failed;} probe;
static gh_effect_status emit_packet(void*ctx,const gh_effect_trans_packet*p){probe*q=ctx;q->all++;if(p->original_callee!=0x2f34b0)return GH_EFFECT_OK;if(q->fail&&!q->failed){q->failed=1;return GH_EFFECT_UNSUPPORTED;}C(gh_native_effect_sprite_primitive(p->original_callee,p->prim)&&p->kind==GH_EFFECT_PASS_SPRITE&&p->quad_count==1&&p->prim==0x54&&p->material&&p->writes_tex0&&p->tex0==p->material->source_tex0&&p->inherited_sampler&&p->writes_clamp&&!p->clamp&&p->restores_scene_target&&p->restore_zbuf==0x3a0000f8);for(unsigned k=0;k<4;k++)C(isfinite(p->quads[0].vertices[k].q)&&p->quads[0].vertices[k].q>0&&p->quads[0].vertices[k].z<=0xffffffu);const uint8_t*b=(const uint8_t*)p;for(size_t i=0;i<sizeof(*p);i++)q->hash=(q->hash^b[i])*UINT64_C(1099511628211);q->count++;return GH_EFFECT_OK;}
static void check(gh_disc*d,const uint8_t*elf,size_t en,unsigned room_id){
 char path[32];snprintf(path,sizeof(path),"st7/r%03x.dat",room_id);size_t rn,cn;uint8_t*raw=load(d,path,&rn),*core=load(d,"etc/core.dat",&cn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);gh_boot_work work={.room=(int16_t)room_id};work.canonical_rate574=1;
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t frontier=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,en)&&!gh_game_camera_envelope_from_elf(&envelope,elf,en,&frontier));globals.factor_741dc0=0x3f800000;
 gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,en)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_camera_projection_display pd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(&camera,&pd,&frontier));
 gh_stage_textures*textures;C(!gh_stage_textures_create(&textures)&&!gh_stage_core_textures(textures,core,cn));gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame frame={0};gh_effects_frame_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera};
 gh_effects_trans_bindings draw={.storage=b.storage,.work=&work,.globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,.emit=emit_packet,.camera=&camera,.init=init,.textures=textures};unsigned born=0,packets=0,retries=0;uint32_t seen[1024]={0};
 for(unsigned tick=0;tick<100;tick++){
  gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"R%03X FX%u e%d pc%X\n",room_id,tick,e,frame.frontier);C(!e&&!frame.stage);
  float positions[1024][3];uint32_t seeds[1024]={0};uint8_t live[1024]={0};
  for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||v.type!=0x16)continue;C(gh_effect_esp_type16_copies(effects,&v)==5);if(seen[slot]!=v.serial){seen[slot]=v.serial;born++;}memcpy(positions[slot],v.payload+0x40,12);seeds[slot]=w(v.payload+0x220);live[slot]=1;}
  const gh_game_mt mt=init->random;probe baseline={.hash=UINT64_C(1469598103934665603)};draw.context=&baseline;gh_game_effects_trans trans={0};C(!gh_effects_trans_begin_002fb310(&trans));e=gh_game_effects_trans_002fb310(&trans,&draw);if(e)fprintf(stderr,"R%03X Trans%u e%d pc%X type16%u copy%u phase%u\n",room_id,tick,e,trans.frontier,trans.esp_index,trans.sprite_instance,trans.call_stage);C(!e&&trans.complete);packets+=baseline.count;
  probe retried={.hash=UINT64_C(1469598103934665603),.fail=1};draw.context=&retried;C(!gh_effects_trans_begin_002fb310(&trans));e=gh_game_effects_trans_002fb310(&trans,&draw);
  if(retried.failed){C(e==GH_EFFECT_UNSUPPORTED&&trans.frontier==0x2f34b0&&trans.pending);const gh_effect_trans_packet pending=trans.packet;const unsigned copied=trans.sprite_instance;const uint64_t saved_hash=retried.hash;retried.failed=0;C(gh_game_effects_trans_002fb310(&trans,&draw)==GH_EFFECT_UNSUPPORTED&&trans.pending&&copied==trans.sprite_instance&&saved_hash==retried.hash&&!memcmp(&pending,&trans.packet,sizeof(pending)));retried.fail=0;C(!gh_game_effects_trans_002fb310(&trans,&draw)&&trans.complete);retries++;}else C(!e&&trans.complete);
  C(retried.count==baseline.count&&retried.hash==baseline.hash&&!memcmp(&mt,&init->random,sizeof(mt)));
  if(tick==10){
   const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
   for(unsigned k=0;k<4;k++){probe tested={.hash=UINT64_C(1469598103934665603)};draw.context=&tested;C(!gh_effects_trans_begin_002fb310(&trans));C(!fesetround(modes[k])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_game_effects_trans_002fb310(&trans,&draw)&&trans.complete&&tested.count==baseline.count&&tested.hash==baseline.hash&&fegetround()==modes[k]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}C(!fesetround(FE_TONEAREST));
   for(unsigned slot=0;slot<1024;slot++)if(live[slot]){gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slot,&v));uint8_t fake[0x2f0];memcpy(fake,v.record.bytes,sizeof(fake));gh_effect_esp_view copied=v;copied.record.bytes=fake;C(!gh_effect_esp_type16_copies(effects,&copied));uint32_t n=w(v.payload+0x2b0),bad=n+1;memcpy(v.payload+0x2b0,&bad,4);C(!gh_effect_esp_type16_copies(effects,&v));memcpy(v.payload+0x2b0,&n,4);C(gh_effect_esp_type16_copies(effects,&v)==5);break;}
  }
  for(unsigned slot=0;slot<1024;slot++)if(live[slot]){gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slot,&v)&&!memcmp(positions[slot],v.payload+0x40,12)&&seeds[slot]==w(v.payload+0x220));}
 }
 C(born&&packets&&retries);unsigned stopped=0;for(unsigned group=0;group<32;group++)if(effects->field414&(UINT32_C(1)<<group))C(!gh_game_effect_release_00306200(&b.storage,NULL,(int32_t)(0x2200+group),2,&frontier,&stopped));unsigned drain;
 for(drain=0;drain<10;drain++){C(!gh_game_effects_frame_update_0030f228(&frame,&b));int live=0;for(unsigned i=0;i<8;i++)live|=w(emit+0x26000+i*4)!=0;for(unsigned i=0;i<32;i++)live|=w(esp+0x100000+i*4)!=0;if(!live)break;}
 if(drain==10)fprintf(stderr,"R%03X drain still live groups%X\n",room_id,effects->field414);C(drain<10);C(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);gh_stage_textures_destroy(textures);free(init);free(effects);free(emit);free(esp);free(core);free(raw);printf("PASS real R%03X SSD/ESP16 births%u 100FX+Trans calls %upackets %upending retries, native camera/material, pose/seed/globalMT unchanged byTrans, real mode2drain\n",room_id,born,packets,retries);
}
int main(int argc,char**argv){C(argc==3);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long en=ftell(f);C(en>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,f)==(size_t)en);fclose(f);gh_disc*d;C(!gh_disc_open(argv[1],&d));check(d,elf,(size_t)en,0x700);check(d,elf,(size_t)en,0x702);free(elf);gh_disc_close(d);return 0;}
