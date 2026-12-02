#include "game_player_frame.h"
#include "game_player_idle_input.h"
#include "game_enemy_factory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static void test_west31_grab_follow(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 uint8_t raw[GH_TITLE_PLAYER_BYTES],enemy_raw[GH_EM202_BYTES];
 gh_game_title_player player={0};gh_title_player_view attacker={0};gh_boot_work work={0};
 gh_game_collision_solids solids={0};
 for(unsigned escape=0;escape<2;++escape)for(unsigned mode=0;mode<11;++mode){
  memset(raw,0,sizeof(raw));memset(enemy_raw,0,sizeof(enemy_raw));
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  C(!gh_enemy202_construct_00201fa0(enemy_raw,sizeof(enemy_raw),&attacker));
  work.room=0x100;put(raw+0x2f4,escape?0x00013900:0x00010a01);put(raw+0x548,0x00010064);
  memcpy(raw+0x56e,&(uint16_t){2},2);
  put(enemy_raw+0x2fc,0x02020000);put(enemy_raw+0x564,0x200);
  memcpy(enemy_raw+0x640,&(uint16_t){31},2);enemy_raw[0x1650]=0;put(enemy_raw+0x16c4,0);
  put(enemy_raw+0x2f4,escape?0x01001d01:0x4d00);memcpy(enemy_raw+0x550,(float[3]){.25f,-.125f,.5f},12);
  gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt random=init->random;
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.current_player=&player.view,
   .grab_attacker=&attacker,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1};
  if(mode==1)work.room=0x101;
  if(mode==2)put(enemy_raw+0x564,0x203);
  if(mode==3)memcpy(enemy_raw+0x640,&(uint16_t){30},2);
  if(mode==4)enemy_raw[0x1650]=1;
  if(mode==5)put(enemy_raw+0x16c4,6);
  if(mode==6)put(enemy_raw+0x214,0x4479c0);
  if(mode==7)attacker.original_vtable214=0x4479c0;
  if(mode==8)put(enemy_raw+0x2fc,0x02030000);
  if(mode==9)attacker.size=0x16c7;
  if(mode==10)b.grab_attacker=NULL;
  uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,raw,sizeof(before));
  const uint32_t entry=escape?0x117600:0x11c348;
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=entry};
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  if(mode){C(frame.frontier==entry&&!memcmp(before,raw,sizeof(before)));}
  else{
   C(frame.frontier==0x124ec0&&frame.hurt_phase==(escape?4:5)&&raw[0x56e]==(escape?2:1)&&
     w(raw+0x54c)==0x40a00000&&w(raw+0x548)==0x00010064&&init->enemies[0x53c]==2&&
     !memcmp(player.view.alias_f0,escape?(float[3]){0,0,0}:(float[3]){.25f,-.125f,.5f},12));
   if(escape)C(w(init->enemies+0x514)>=2&&(w(raw+0x15f4)&0x80000u));
   memcpy(before,raw,sizeof(before));
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
     frame.frontier==0x124ec0&&!memcmp(before,raw,sizeof(before)));
  }
  C(!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);
 puts("PASS R100 stamp31 selectorA and117600 escape, original phase1/camera retry, unchanged1HP/MT and20 typed identity rejects");
}
typedef struct {unsigned cameras,samples;} retired_escape_probe;
static gh_player_frame_status retired_escape_camera(void *opaque,const gh_actor_model *model,uint32_t *pc)
{retired_escape_probe *p=opaque;C(model);++p->cameras;*pc=0;return GH_PLAYER_FRAME_OK;}
static gh_player_frame_status retired_escape_sample(void *opaque,const gh_player_motion_request *request,int *ended,uint32_t *pc)
{retired_escape_probe *p=opaque;C(request&&request->player&&ended);++p->samples;*pc=0x157c18;return GH_PLAYER_FRAME_UNSUPPORTED;}
static void test_retired_escape_phase1(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned trial=0;trial<4;++trial){
  uint8_t raw[GH_TITLE_PLAYER_BYTES];gh_game_title_player player={0};memset(raw,0,sizeof(raw));
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  put(raw+0x2f4,trial==2?0x00003900:0x00013900);put(raw+0x548,0x00010064);
  memcpy(raw+0x56e,&(uint16_t){3},2);memcpy(player.view.alias_f0,(float[3]){2,3,4},12);
  gh_boot_work work={.room=trial==3?0x101:0x100};gh_actor_model model={0};gh_game_collision_solids solids={0};
  retired_escape_probe probe={0};gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt random=init->random;
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.solids=&solids,.model=&model,
   .current_player=&player.view,.grab_attacker_retired=trial!=1,.grab_camera=retired_escape_camera,
   .advance_motion=retired_escape_sample,.motion_context=&probe,.elf=elf,.elf_bytes=elf_size};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x117600};
  uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,raw,sizeof(raw));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  if(trial)C(frame.frontier==0x117600&&!memcmp(before,raw,sizeof(raw))&&!probe.cameras&&!probe.samples);
  else{
   C(frame.frontier==0x157c18&&frame.hurt_phase==6&&probe.cameras==1&&probe.samples==1&&
     raw[0x56e]==3&&w(raw+0x548)==0x00010064&&!memcmp(player.view.alias_f0,(float[3]){2,3,4},12));
   memcpy(before,raw,sizeof(raw));
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x157c18&&
     probe.cameras==1&&probe.samples==2&&!memcmp(before,raw,sizeof(raw)));
  }
  C(!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS typed retired escape phase1 NULLattacker skips follow, motion frontier retry onceprefix, no fake actor/HP/MT mutation");
}
static void test_r100_roulette(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 uint8_t raw[GH_TITLE_PLAYER_BYTES],save_bytes[GH_CORE_SAVE_BYTES];
 gh_game_title_player player={0};gh_boot_work work={0};
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 gh_game_action_buttons actions={0};
 gh_player_idle_input_bindings input={.targets={.player=&player.view,.elf=elf,.elf_bytes=elf_size},
   .action_buttons=&actions};
 gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.save=save,
   .current_player=&player.view,.elf=elf,.elf_bytes=elf_size,.idle_input_bindings=&input,
   .numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 static const uint16_t rank1_ids[]={11,14,7,2,1,3,23};
 static const uint16_t rank5_ids[]={14,1,15,2,3,7,11,23,11};
 for(unsigned mode=0;mode<7;++mode){
  memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(&work,0,sizeof(work));work.room=mode==4?0x101:0x100;
  C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));
  C(!memcmp(save_bytes+0x98,(const uint8_t[]){1,2,3,7,14,23},6)&&
    save_bytes[0x156]==2&&save_bytes[0xa8]==1&&save_bytes[0xa9]==1);
  const uint16_t score=mode==1?500:4500;
  memcpy(save_bytes+0x1c,&score,2);
  if(mode==2)memset(save_bytes+0xa8,0,6);
  if(mode==3)put((uint8_t *)&work+0x58c,0x80000);
  put(raw+0x2f4,mode==5?0x01012b00:0x00012b00);
  put(raw+0x3ac,0x100);put(raw+0x15b4,1);put(raw+0x15b0,102);
  memcpy(raw+0x548,&(uint32_t){0x000c0064},4);
  put(init->heat,0x42c80000);put(init->heat+4,0x42480000);
  gh_game_mt_seed_0030f2b0(&init->random,4);
  const gh_game_mt initial=init->random;
  gh_game_mt expected=initial;uint32_t draw;
  const unsigned count=mode==1?7:9;
  for(unsigned i=0;i<count*10;++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_game_action_buttons_reset_001f72c0(&actions);
  if(mode==6){actions.entries[0].flags=1;actions.entries[0].kind=3;}
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x114608,.hurt_phase=6};
  gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b);
  if(mode>=3&&mode<=5){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==(mode==3?0x125048u:0x114608u)&&
     !w(raw+0x165c)&&!memcmp(&initial,&init->random,sizeof(initial)));
   continue;
  }
  if(mode==6){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&!w(raw+0x165c)&&
     !memcmp(&initial,&init->random,sizeof(initial)));
   gh_game_action_buttons_reset_001f72c0(&actions);
   status=gh_game_player_frame_00108ab0(&frame,&b);
  }
  fprintf(stderr,"R100 wheel mode%u status%u pc%08x phase%u handle%u timer%u rng%u/%u count%u\n",
    mode,status,frame.frontier,frame.hurt_phase,w(raw+0x165c),w(raw+0x15b0),
    init->random.index,expected.index,w(raw+0x165c)?actions.entries[w(raw+0x165c)-1].command_count:0);
  C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&frame.hurt_phase==7&&
    w(raw+0x165c)&&w(raw+0x15b0)==101&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_action_prompt *wheel=actions.entries+w(raw+0x165c)-1;
  C(wheel->command_count==count&&wheel->command_table==actions.roulette_icons&&
    wheel->id_table==actions.roulette_ids&&wheel->argument_table==actions.roulette_disabled);
  const uint16_t *ids=mode==1?rank1_ids:rank5_ids;
  for(unsigned i=0;i<count;++i){
   const unsigned id=ids[i];
   C(wheel->id_table[i]==id&&wheel->argument_table[i]==
     (id==1||id==2||id==3||id==7||id==15||(mode==2&&id==23)));
  }
  C(save_bytes[0xa8]==(mode==2?0:1)&&save_bytes[0xa9]==(mode==2?0:1)&&
    (w(raw+0x548)>>16)==12);
  const uint32_t handle=w(raw+0x165c);
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x2cba48&&w(raw+0x165c)==handle&&w(raw+0x15b0)==101&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 }
 for(unsigned mode=0;mode<3;++mode){
  memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(&work,0,sizeof(work));work.room=mode==1?0x101:0x100;
  C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));
  if(mode==2)raw[0x2f7]=1;
  memcpy(raw+0x54a,&(uint16_t){12},2);
  gh_game_player_frame shot={.b=b,.bound=1,.stage=15,.state_entry=0x112a48};
  C(gh_game_player_frame_00108ab0(&shot,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
    shot.frontier==(mode?0x112a48u:0x2a8578u)&&save_bytes[0xa8]==1&&
    save_bytes[0xa9]==(mode?1:0)&&!save_bytes[0xad]&&(w(raw+0x548)>>16)==12);
  if(!mode){
   C(shot.hurt_phase==3&&w(raw+0x54c)==0x41f00000&&w(init->enemies+0x514)>=2&&
     (w(raw+0x15f4)&0x200u));
   C(gh_game_player_frame_00108ab0(&shot,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
     shot.frontier==0x2a8578&&save_bytes[0xa8]==1&&!save_bytes[0xa9]);
  }
 }
 free(init);
 puts("PASS original R100 NewGame reels/stock -> native Roulette ordered options, rank bonus, 10-pass MT, disabled cost, command14 stock-once, scoped guards and retry");
}
int main(int argc,char**argv){C(argc==2);FILE*f=fopen(argv[1],"rb");C(f&&!fseek(f,0,SEEK_END));long bytes=ftell(f);C(bytes>52&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)bytes);C(elf&&fread(elf,1,(size_t)bytes,f)==(size_t)bytes);fclose(f);gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;uint8_t raw[GH_TITLE_PLAYER_BYTES],save[GH_CORE_SAVE_BYTES]={0},scenario[0x120]={0};gh_game_title_player player={0};gh_boot_work work={0};gh_player_frame_bindings bindings={.player=&player,.work=&work,.init=init,.camera=&camera,.save={save,sizeof(save)},.scenario={scenario,sizeof(scenario),NULL},.current_player=&player.view,.elf=elf,.elf_bytes=(size_t)bytes,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned m=0;m<4;m++){memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));memset(&work,0,sizeof(work));work.room=0x100;uint8_t*workbytes=(uint8_t*)&work;workbytes[0x1f1]=127;workbytes[0x1f2]=128;put(workbytes+8,0x90);put(raw+0x5f8,1);put(raw+0x5f4,0xabcdef12);put(raw+0x5fc,2);put(raw+0x15d0,0xbf000000);raw[0x648]=1;put(raw+0x640,0x12345678);raw[0x1600]=255;uint16_t half=0x8000;memcpy(raw+0x1616,&half,2);C(!fesetround(modes[m]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);int flags=fetestexcept(FE_ALL_EXCEPT);gh_game_player_frame frame={0};C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528&&frame.stage==9&&frame.heat_stage==5&&fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==flags);C(w(raw+0x60c)==0x467c0400&&w(raw+0x604)==0&&raw[0x61c]==1&&raw[0x61d]==1&&raw[0x61f]==1&&raw[0x61e]==1&&raw[0x620]==1&&w(raw+0x610)==0x3fc90fdb&&raw[0x628]==10&&raw[0x621]==3&&raw[0x622]==3&&w(raw+0x600)==0x3f800000&&w(raw+0x5f8)==0&&w(raw+0x5f4)==0xabcdef12&&w(raw+0x5fc)==1&&w(raw+0x15d0)==0xbfc00000&&raw[0x1600]==254&&w(raw+0x640)==0&&raw[0x648]==0&&w(raw+0x1644)==2&&w(raw+0x1658)==15);memcpy(&half,raw+0x1616,2);C(half==0x7fff);uint8_t snapshot[GH_TITLE_PLAYER_BYTES];memcpy(snapshot,raw,sizeof(raw));memset(workbytes+0x1f0,0,4);put(workbytes+8,0);C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&!memcmp(snapshot,raw,sizeof(raw)));gh_player_frame_bindings foreign=bindings;gh_boot_work other=work;foreign.work=&other;C(gh_game_player_frame_00108ab0(&frame,&foreign)==GH_PLAYER_FRAME_BUSY);}
 C(!fesetround(FE_TONEAREST));gh_game_player_frame frame={0};put((uint8_t*)&work+0x5d8,0x80000000);uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,raw,sizeof(raw));C(!gh_game_player_frame_00108ab0(&frame,&bindings)&&!frame.bound&&!memcmp(before,raw,sizeof(raw)));put((uint8_t*)&work+0x5d8,0);put(init->object_pool+0xacd0,1);C(!gh_game_player_frame_00108ab0(&frame,&bindings)&&!frame.bound&&!memcmp(before,raw,sizeof(raw)));put(init->object_pool+0xacd0,0);
 memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));put(raw+0x5fc,1);raw[0x621]=7;C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.stage==3&&frame.frontier==0x306200&&w(raw+0x5fc)==0&&raw[0x621]==6);C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306200&&raw[0x621]==6);
 /* Actual Heat ordinary no-effect branch, stage multiplier fallback and
  *158288 scalar sign. Full frame remains strict at next109928 consumer. */
 memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));memset(&work,0,sizeof(work));work.room=0x100;scenario[0x14]=1;init->enemies[0x5b4]=8;uint16_t phase=3;memcpy(raw+0x5f2,&phase,2);phase=4;memcpy(raw+0x434,&phase,2);memset(&frame,0,sizeof(frame));C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2c2490&&frame.stage==10&&frame.heat_stage==7&&w(raw+0x600)==0x4019999a&&w(raw+0x444)==0xbf800000&&w(raw+0x5dc)==0x3f800000&&w(raw+0x5a8)==0x3f800000);scenario[0x14]=0;
 /* Real heat drain/ratio classification, ready gate avoids effect when
  *phase already1. No generic success provider is supplied. */
 memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));put(raw+0x15f4,0x20);phase=1;memcpy(raw+0x5f2,&phase,2);put(init->heat,0x42c80000);put(init->heat+4,0x42a00000);put(init->heat+8,0);put(init->heat+12,0x41200000);init->heat[0x10]=1;memset(&frame,0,sizeof(frame));C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2c2490&&w(init->heat+4)<0x42a00000&&w(init->heat+0x14)==1&&w(raw+0x444)==0x3f800000);init->heat[0x10]=0; /* Real history has five slots, press10 clears before enqueue2; simultaneous
  *80+10 follows10, no invented edge/repeat event processing. */
 memset(raw+0x1644,0,24);put((uint8_t*)&work+8,0x80);for(unsigned i=0;i<7;i++)C(!gh_game_player_button_history_00126820(&player.view,&work));for(unsigned i=0;i<5;i++)C(w(raw+0x1644+i*4)==1);put((uint8_t*)&work+8,0x90);C(!gh_game_player_button_history_00126820(&player.view,&work)&&w(raw+0x1644)==2&&!w(raw+0x1648));put((uint8_t*)&work+8,0);for(unsigned i=0;i<15;i++)C(!gh_game_player_button_history_00126820(&player.view,&work));C(w(raw+0x1644)==2&&!w(raw+0x1658));C(!gh_game_player_button_history_00126820(&player.view,&work)&&!w(raw+0x1644));
 /* Shared exact-operation polynomial against independent longdouble atan2
  * for all signed pad pairs. This checks domain/quadrants, not EEbit identity. */
 test_r100_roulette(elf,(size_t)bytes);
 test_west31_grab_follow(elf,(size_t)bytes);
 test_retired_escape_phase1(elf,(size_t)bytes);
 long double max_error=0;for(int x=-128;x<=127;x++)for(int y=-128;y<=127;y++){float angle;uint32_t pc;C(!gh_game_angle_001f8180((float)x,(float)y,&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc));long double expected=(x||y)?atan2l((long double)x,(long double)y):0,error=fabsl((long double)angle-expected);if(error>max_error)max_error=error;C(error<.000002L);}float untouched=17;uint32_t pc;C(gh_game_angle_001f8180(NAN,1,&untouched,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)==GH_CAMERA_NUMERIC&&untouched==17&&pc==0x1f8180);free(init);free(elf);printf("PASS original108AB0 prefix/history/gates/timers/resume/4FEnv;65536signedpadangle oracle max%.9g; exact frontier306528\n",(double)max_error);return 0;}
