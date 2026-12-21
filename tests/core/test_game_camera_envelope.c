#include "game_camera_follow.h"
#include "game_camera_envelope.h"
#include "game_enemy_factory.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x)do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t x;memcpy(&x,p,4);return x;}
static void put(void*p,uint32_t x){memcpy(p,&x,4);}
static float number(const void*p){float x;memcpy(&x,p,4);return x;}
static void store(void*p,float x){memcpy(p,&x,4);}
typedef struct{unsigned calls;int fail_first;} observer;
static gh_scene_ray_status ray(void*ctx,gh_game_scene_tables*t,const gh_scene_ray_request*r,int*hit,uint32_t*f){observer*o=ctx;o->calls++;if(o->fail_first){*f=0x131e10;return GH_RAY_UNSUPPORTED;}return gh_scene_ray_query_00131e10(t,r,hit,f);}
#include "r101_camera_object_position_fixture.inc"
static void camera_placed_position_fixture(const uint8_t *elf,size_t elf_bytes)
{
 static const struct {unsigned room,kind,dependency,stamp,appearance,flags;} rows[]={
  {0x202,0x203,0x251,0,11,0},{0x202,0x203,0x205,1,0,0x04000000},
  {0x202,0x203,0x205,2,0,0x04000000},
  {0x203,0x206,0x20b,0,0,0x80000},{0x203,0x206,0x208,1,12,0x10000000},
  {0x203,0x206,0x21c,2,12,0x10000008},{0x604,0x225,0x204,0,0,0x44020000},
  {0x608,0x214,0x20a,0,23,0x04020000}};
 for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i){
  uint8_t actor[GH_EM202_BYTES]={0},player_bytes[GH_TITLE_PLAYER_BYTES]={0};
  gh_title_player_view target={0},player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xb0};
  C(!gh_enemy202_construct_00201fa0(actor,sizeof(actor),&target));
  gh_player_target_bindings bindings={.resolve=camera_object_resolve,.context=&target,.player=&player,.elf=elf,.elf_bytes=elf_bytes};
  gh_boot_work work={0};work.room=(uint16_t)rows[i].room;
  gh_actor_model model={.work=&work,.root=player};
  gh_game_pl_camera camera={.policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  gh_camera_follow follow={.bound=1,.stage=6,.camera=&camera,.player=&player};
  gh_camera_envelope envelope={.loaded=1,.smoothing=.9f};
  C(!gh_game_camera_envelope_bind_model(&envelope,&model));
  put(player_bytes+0x640,265);put(camera.fields+0x51c,1);put(actor+0x214,0x4479c8);
  put(actor+0x2fc,rows[i].kind<<16);put(actor+0x564,rows[i].dependency);
  put(actor+0x1648,rows[i].dependency);put(actor+0x1644,rows[i].flags);
  put(actor+0x640,rows[i].stamp);actor[0x1650]=(uint8_t)rows[i].appearance;actor[0x1651]=(uint8_t)rows[i].stamp;
  store(target.alias_f0,1.f);store(target.alias_f0+4,2.f);store(actor+0x1680,-99.f);
  uint32_t pc=0;
  const unsigned bad[]={0x640,0x1648,0x1651,0x1644,0x214};
  for(unsigned k=0;k<sizeof(bad)/sizeof(bad[0]);++k){
   actor[bad[k]]^=1;
   C(gh_game_camera_finish_follow_target_00139c88(&envelope,&follow,&bindings,NULL,NULL,&pc)==GH_CAMERA_UNSUPPORTED&&
     pc==0x13a73c&&envelope.stage==1&&number(actor+0x1680)==-99.f);
   actor[bad[k]]^=1;
  }
  C(!gh_game_camera_finish_follow_target_00139c88(&envelope,&follow,&bindings,NULL,NULL,&pc)&&
    !pc&&!envelope.stage&&!follow.stage&&!memcmp(actor+0x1680,target.alias_f0,12));
 }
}

static void camera_devil_position_fixture(const uint8_t *elf,size_t elf_bytes)
{
 uint8_t actor[GH_EM202_BYTES]={0},player_bytes[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view target={0};
 C(!gh_enemy202_construct_00201fa0(actor,sizeof(actor),&target));
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),
                             .alias_f0=player_bytes+0xb0};
 gh_player_target_bindings bindings={.resolve=camera_object_resolve,.context=&target,
                                     .player=&player,.elf=elf,.elf_bytes=elf_bytes};
 put(player_bytes+0x640,265);
 put(actor+0x2fc,0x2200000);
 store(target.alias_f0+4,2.f);
 gh_boot_work work={0};
 gh_actor_model model={.work=&work,.root=player};
 for(unsigned variant=0;variant<17;++variant){
  const int alternate=variant>=6,distant=variant==1||variant==7||variant==14;
  gh_game_pl_camera camera={.policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  put(camera.fields+0x51c,1);
  gh_camera_follow follow={.bound=1,.stage=6,.camera=&camera,.player=&player};
  gh_camera_envelope envelope={.loaded=1,.smoothing=.9f};
  uint32_t pc=0;
  work.room=variant==9||variant==16?0x100:0x101;
  if(alternate)C(!gh_game_camera_envelope_bind_model(&envelope,&model));
  store(target.alias_f0,distant?4.f:1.f);
  put(actor+0x214,variant==2||variant==10?0:0x4479c8);
  put(actor+0x564,variant==3||alternate?0x221:0x220);
  put(actor+0x1644,variant==15?0x03000000u:variant>=13?0x02000000u:alternate&&variant!=8?0x01000000u:0);
  put(actor+0x640,variant==4||variant==11?1:0xff);
  bindings.elf_bytes=variant==5||variant==12?51:elf_bytes;
  store(actor+0x1680,-99.f);
  gh_camera_status status=gh_game_camera_finish_follow_target_00139c88(
      &envelope,&follow,&bindings,NULL,NULL,&pc);
  if((variant>=2&&variant<6)||(variant>=8&&variant<=12)||variant>=15){
   C(status==GH_CAMERA_UNSUPPORTED&&pc==0x13a73c&&envelope.stage==1);
   C(number(actor+0x1680)==-99.f);
   uint32_t fov=word(camera.fields+0x250);
   put(actor+0x214,0x4479c8);
   put(actor+0x564,alternate?0x221:0x220);
   if(alternate){work.room=0x101;put(actor+0x1644,0x01000000u);}
   put(actor+0x640,0xff);
   bindings.elf_bytes=elf_bytes;
   status=gh_game_camera_finish_follow_target_00139c88(&envelope,&follow,&bindings,NULL,NULL,&pc);
   C(word(camera.fields+0x250)==fov);
  }
  C(!status&&!pc&&!envelope.stage&&!follow.stage);
  C(!memcmp(actor+0x1680,target.alias_f0,12));
  C(number(camera.fields+0x510)==(distant?0.f:1.f));
 }
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;size_t i;gh_disc_entry e;C(!gh_disc_open(argv[1],&d)&&!gh_disc_find(d,"st1/r100.dat",&i)&&!gh_disc_entry_at(d,i,&e));uint8_t*raw=malloc((size_t)e.size);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(raw&&elf&&!gh_disc_read(d,i,0,raw,(size_t)e.size)&&!gh_disc_read_boot_elf(d,0,elf,en));size_t pl_index;gh_disc_entry pl_file;C(!gh_disc_find(d,"pl/pl00.dat",&pl_index)&&!gh_disc_entry_at(d,pl_index,&pl_file));uint8_t*pl_raw=malloc((size_t)pl_file.size);C(pl_raw&&!gh_disc_read(d,pl_index,0,pl_raw,(size_t)pl_file.size));gh_disc_close(d);camera_object_position_fixture(elf,en);gh_bundle room;C(!gh_bundle_open(raw,(size_t)e.size,&room));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_boot_work work={0};work.room=0x100;gh_game_title_player player={0};int nonnull;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&nonnull)&&nonnull&&player.view.initial_memory==GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO);
 /* Explicit outside-grid pose fixture on actual312F00/107E40-owned player.
  * It is not the runtime spawn31C5C0 result or a successful R100 frame. */
 uint8_t*p=player.view.bytes;for(unsigned a=0;a<3;a++){store(player.view.alias_f0+4*a,10000.f+10*a);store(p+0x80+48+4*a,10000.f+10*a);}store(p+0x104,.5f);store(p+0x15f0,.25f);
 gh_game_init_state init;gh_game_init_state_initialize(&init);init.active_camera=&init.camera;gh_game_pl_camera c={0};C(!gh_game_camera_construct_pl_00139bc8(&c,&init.camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));gh_camera_follow follow={0};uint32_t f;put(c.fields+0x520,1);put(c.fields+0x3dc,0xaabbccdd);
 const int modes[4]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint8_t reference[0x530];for(unsigned mode=0;mode<4;mode++){put(c.fields+0x520,1);C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_game_camera_bind_default_00139db8(&follow,&c,&init,&player.view,&work,elf,en,&f)&&!f&&follow.bound&&follow.player==&player.view&&follow.camera==&c&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(word(c.fields+0x524)==1&&word(c.fields+0x520)==0&&word(c.fields+0x3f0)==0&&word(c.fields+0x430)==0&&word(c.fields+0x250)==0x41f80000&&word(c.fields+0x3dc)==0xaabbccdd);if(!mode)memcpy(reference,c.fields,sizeof(reference));else C(!memcmp(reference,c.fields,sizeof(reference)));}
 C(!fesetround(FE_TONEAREST));
 // Independent double trigonometric geometry check for the initial target.
 double sx=sin(.5),cx=cos(.5),x=10000+cx*(-.2),y=10010+1.06,z=10020-sx*(-.2);C(fabs(number(c.fields+0x200)-x)<.003&&fabs(number(c.fields+0x204)-y)<.003&&fabs(number(c.fields+0x208)-z)<.003);C(fabs(number(c.fields+0x210)-number(c.fields+0x200))>1);
 put(c.fields+0x518,3);store(c.fields+0x200,9990);store(c.fields+0x204,9990);store(c.fields+0x208,9990);observer o={0,1};C(gh_game_camera_follow_00139ff8(&follow,&tables,ray,&o,&f)==GH_CAMERA_UNSUPPORTED&&f==0x131e10&&follow.stage==2&&word(c.fields+0x518)==2&&o.calls==1);uint8_t prefix[0x530];memcpy(prefix,c.fields,sizeof(prefix));C(gh_game_camera_follow_00139ff8(&follow,&tables,ray,&o,&f)==GH_CAMERA_UNSUPPORTED&&f==0x131e10&&!memcmp(prefix,c.fields,sizeof(prefix))&&o.calls==2);
 C(follow.ray.mask==1&&follow.ray.segmented==1&&follow.ray.report_limit==0&&fabsf(follow.ray.from[1]-10010.3f)<.001f&&follow.ray.to[1]==10011);
 o.fail_first=0;uint64_t queries=tables.ray.native_queries;C(!fesetround(FE_UPWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(gh_game_camera_follow_00139ff8(&follow,&tables,ray,&o,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a3c0&&follow.stage==6&&word(c.fields+0x518)==2&&tables.ray.native_queries==queries+2&&tables.ray.mask174==7&&tables.ray.mode181==1&&fegetround()==FE_UPWARD&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(!fesetround(FE_TONEAREST));memcpy(prefix,c.fields,sizeof(prefix));C(gh_game_camera_follow_00139ff8(&follow,&tables,NULL,NULL,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a3c0&&!memcmp(prefix,c.fields,sizeof(prefix))&&tables.ray.native_queries==queries+2);
 camera_placed_position_fixture(elf,en);
 camera_devil_position_fixture(elf,en);
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,en,&f)&&envelope.mode==0&&envelope.loaded);C(gh_game_camera_envelope_from_elf(&envelope,elf,en,&f)==GH_CAMERA_BUSY);
 gh_game_pl_camera base_camera=c;gh_camera_follow base_follow=follow;gh_camera_envelope base_envelope=envelope;uint8_t completed[0x530];
 for(unsigned mode=0;mode<4;mode++){c=base_camera;follow=base_follow;envelope=base_envelope;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)&&!f&&!follow.stage&&!envelope.stage&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);if(!mode)memcpy(completed,c.fields,sizeof(completed));else C(!memcmp(completed,c.fields,sizeof(completed)));}
 C(!fesetround(FE_TONEAREST));double dx=(double)number(c.fields+0x210)-number(c.fields+0x200),dy=(double)number(c.fields+0x214)-number(c.fields+0x204),dz=(double)number(c.fields+0x218)-number(c.fields+0x208);C(fabs(number(c.fields+0x224)-atan2(dx,dz))<.001&&fabs(number(c.fields+0x220)+atan2(dy,sqrt(dx*dx+dz*dz)))<.001&&word(c.fields+0x228)==0);
 /* Pitch easing toward zero must not leak a host subnormal into the
  * next eye-position rotation. A normal result at FLT_MIN must survive. */
 for(unsigned sign=0;sign<2;sign++)for(unsigned normal=0;normal<2;normal++){
  c=base_camera;follow=base_follow;envelope=base_envelope;
  put(c.fields+0x518,0);put(c.fields+0x51c,0);envelope.smoothing=.5f;
  put(c.fields+0x410,(sign<<31)|(normal?0x01000000u:0x00f7ca88u));
  put(c.fields+0x450,sign<<31);
  C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f));
  C(word(c.fields+0x410)==((sign<<31)|(normal?0x00800000u:0u)));
 }
 /* Actualflags select preset4 after8/13 in source order, countdown1->0.
  * The expected preset fields come directly from independent ELF offsets. */
 c=base_camera;follow=base_follow;envelope=base_envelope;put(c.fields+0x518,0);put(p+0x15f4,0x1101000);uint32_t oldx=word(c.fields+0x400);C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)&&envelope.mode==4&&word(c.fields+0x51c)==0&&word(c.fields+0x400)!=oldx);put(p+0x15f4,0);
 float actual_preset;memcpy(&actual_preset,elf+(0x3bd548u-0xff000u)+4*12,4);float old_target;memcpy(&old_target,&oldx,4);double expected_preset=(double)old_target*(double)base_envelope.smoothing+(double)actual_preset*(1-(double)base_envelope.smoothing);C(fabs(number(c.fields+0x400)-expected_preset)<.00001);
 c=base_camera;follow=base_follow;envelope=base_envelope;put(c.fields+0x518,0);put(p+0x690,1);C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f));double expected_angle=(double)number(base_camera.fields+0x414)*base_envelope.smoothing+((double)number(base_camera.fields+0x454)+base_envelope.high_offset)*(1-(double)base_envelope.smoothing);C(fabs(number(c.fields+0x414)-expected_angle)<.00001);put(p+0x690,0);
 c=base_camera;follow=base_follow;envelope=base_envelope;put(p+0x640,123);C(gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a70c&&envelope.stage==1);uint32_t fov=word(c.fields+0x250);C(gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&word(c.fields+0x250)==fov);put(p+0x640,0);C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f));
 c=base_camera;follow=base_follow;envelope=base_envelope;p[0x2b4]=1;C(gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a7d8);p[0x2b4]=0;
 c=base_camera;follow=base_follow;envelope=base_envelope;put(c.fields+0x528,2);C(gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a600&&!envelope.stage);put(c.fields+0x528,0);
 work.room=0x104;C(!gh_game_camera_bind_default_00139db8(&follow,&c,&init,&player.view,&work,elf,en,&f)&&word(c.fields+0x444)==0x3f947ae1&&word(c.fields+0x450)==0x3d4ccccd);init.active_camera=NULL;memcpy(prefix,c.fields,sizeof(prefix));C(gh_game_camera_bind_default_00139db8(&follow,&c,&init,&player.view,&work,elf,en,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13b9b8&&!memcmp(prefix,c.fields,sizeof(prefix))); /* ActualPL00 model constructor prefix supplies32 parts from SAMEpool0 and
  * SAMEplayer. Not a second skeleton or a model-ready/render success claim. */
 gh_bundle pl_bundle;gh_bundle_entry md,tm3;C(!gh_bundle_open(pl_raw,(size_t)pl_file.size,&pl_bundle)&&!gh_bundle_find(&pl_bundle,"MD",0,&md)&&!gh_bundle_find(&pl_bundle,"TM3",0,&tm3));for(unsigned j=0;j<3;j++)store(p+0x100+j*4,0);gh_actor_model model={0};int model_return;C(gh_actor_model_initialize_00149738(&model,&player.view,&work,&pools,&md,&tm3,0,0,GH_STATIC_BINARY32_REFERENCE,&model_return)==GH_ACTOR_MODEL_UNSUPPORTED&&model.frontier==0x148420&&model.parts_ready&&model.part_count==32&&p[0x2b4]==32);const gh_actor_part*part0;C(!gh_actor_model_part_at(&model,0,&part0));float original_part_y=number(part0->alias_f0+4),player_y=number(player.view.alias_f0+4);
 c=base_camera;follow=base_follow;envelope=base_envelope;C(gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a7d8&&envelope.stage==1);uint32_t fov_once=word(c.fields+0x250);C(!gh_game_camera_envelope_bind_model(&envelope,&model)&&!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)&&word(c.fields+0x250)==fov_once);double height=(double)original_part_y-1.5-player_y;if(height<0)height=0;if(height>3)height=3;C(fabs(number(c.fields+0x510)-height)<.000001);
 gh_actor_model foreign=model;foreign.root.bytes++;c=base_camera;follow=base_follow;envelope=base_envelope;C(!gh_game_camera_envelope_bind_model(&envelope,&foreign)&&gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)==GH_CAMERA_UNSUPPORTED&&f==0x13a7d8);
 const float separation[3]={1,3.5f,10};for(unsigned h=0;h<3;h++)for(unsigned mode=0;mode<4;mode++){store(part0->alias_f0+4,player_y+separation[h]);c=base_camera;follow=base_follow;envelope=base_envelope;C(!gh_game_camera_envelope_bind_model(&envelope,&model));C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_game_camera_finish_follow_00139c88(&envelope,&follow,&f)&&fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(number(c.fields+0x510)==(h==0?0:h==1?2:3));}C(!fesetround(FE_TONEAREST));store(part0->alias_f0+4,original_part_y);C(!gh_game_camera_envelope_bind_model(&envelope,NULL)&&!gh_actor_model_release(&model));free(pl_raw);
C(!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_title_player_release(&player)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(raw);free(elf);puts("PASS actualELF +R100-owned outside-grid camera prefix->envelope state/FOV/presets->original138358 aim; actualPL00 32parts firstpart height/clamp/identity/providerretry,independent double aim,4FEnv,orderedflags,target/parts-provider/fovmode frontiers/retry. Numeric pose fixture, not R100 production/gameframe");return 0;}
