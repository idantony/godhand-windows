#include "../../src/platform/roulette_r103_command7.h"
/* Real registered non-boss owner; controlled axis-aligned numeric inputs. */
static int check_r103_roulette_command7(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_size)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,2,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live));
 CHECK(live.enemy202&&gh_roulette_r103_owner(&live,work,init,handle)==&actor->view);
 const size_t size=actor->view.size;uint8_t *saved=malloc(size),*before=malloc(size);CHECK(saved&&before);
 memcpy(saved,actor->view.bytes,size);gh_game_mt random=init->random;
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 gh_player_tail_target_slot slot={.known=1,.view=&actor->view,.expected_guest_token=handle};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 uint8_t expected_player[GH_TITLE_PLAYER_BYTES],*expected_target=malloc(size);CHECK(expected_target);
 for(unsigned trial=0;trial<18;++trial){
  memcpy(actor->view.bytes,saved,size);memset(raw,0,sizeof(raw));
  CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);
  memcpy(raw+0x2f4,&(uint32_t){0x00012b00},4);memcpy(raw+0x640,&handle,4);
  memcpy(raw+0x165c,&(uint32_t){1},4);memcpy(raw+0x161c,&(uint32_t){99},4);
  memcpy(raw+0x104,&(float){0},4);memcpy(actor->view.bytes+0x104,&(float){0},4);
  const float target_xyz[3]={0,0,0},player_xyz[3]={0,5,trial==4?7:trial==5?7.0001f:4};
  memcpy(actor->view.alias_f0,target_xyz,12);memcpy(player.view.alias_f0,player_xyz,12);
  gh_player_tail_target_slot used=slot;gh_enemy_ems_live candidate=live;
  uint32_t token=handle;const void *image=elf;size_t bytes=elf_size;
  if(trial==6)used.known=0;
  if(trial==7)used.expected_guest_token++;
  gh_title_player_view clone=actor->view;
  if(trial==8)used.view=&clone;
  if(trial==9)candidate.model=NULL;
  if(trial==10)candidate.actor=&player;
  if(trial==11)memcpy(raw+0x698,&(uint32_t){1},4);
  if(trial==12)memcpy(raw+0x6a0,&(uint32_t){1},4);
  if(trial==13){image=NULL;bytes=0;}
  if(trial==14)memcpy(raw+0x104,&(uint32_t){0x7fc00000},4);
  if(trial==15){token=0;memset(raw+0x640,0,4);}
  if(trial==16)memcpy(raw+0x640,&(uint32_t){handle+1},4);
  if(trial==17)memcpy(raw+0x2f4,&(uint32_t){0x00012b01},4);
  uint8_t snapshot[GH_TITLE_PLAYER_BYTES];memcpy(snapshot,raw,sizeof(snapshot));memcpy(before,actor->view.bytes,size);
  const int mode=trial<4?modes[trial]:FE_TONEAREST;
  CHECK(!fesetround(mode)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  const gh_scene_step_status status=gh_roulette_r103_command7(&candidate,work,init,token,&player.view,&used,image,bytes,&pc);
  CHECK(fegetround()==mode&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO&&!memcmp(&random,&init->random,sizeof(random)));
  CHECK(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
  if(trial<5){
   CHECK(!status&&!pc&&word(raw+0x2f4)==0x2000&&!word(raw+0x165c)&&word(raw+0x640)==handle&&
    raw[0x648]==90&&word(raw+0x54c)==0x41f00000&&word(raw+0x161c)==99&&
    word(player.view.alias_f0)==0xbe0f5c29&&word(player.view.alias_f0+8)==0x3fab851f&&
    !memcmp(player.view.alias_f0+4,player_xyz+1,4));
   CHECK(fabsf(gh_rc7_float(raw+0x104))>3.14f&&gh_rc7_float(actor->view.bytes+0x104)==0);
   if(!trial){memcpy(expected_player,raw,sizeof(raw));memcpy(expected_target,actor->view.bytes,size);}
   if(trial<4)CHECK(!memcmp(expected_player,raw,sizeof(raw))&&!memcmp(expected_target,actor->view.bytes,size));
  }else if(trial==5||trial==15){
   CHECK(!status&&!pc&&!memcmp(snapshot,raw,sizeof(raw)));
   /* Distance gate's genuine GetPosition writes scratch even on far no-op. */
   if(trial==15)CHECK(!memcmp(before,actor->view.bytes,size));
  }else{
   CHECK(status&&!memcmp(snapshot,raw,sizeof(raw)));
   if(trial==11)CHECK(pc==0x12ac28);if(trial==12)CHECK(pc==0x12b928);
   if(trial>=11&&trial<=13){
    memset(raw+0x698,0,4);memset(raw+0x6a0,0,4);
    CHECK(!gh_roulette_r103_command7(&candidate,work,init,token,&player.view,&used,elf,elf_size,&pc)&&
     !pc&&word(raw+0x2f4)==0x2000&&!word(raw+0x165c)&&word(raw+0x161c)==99&&
     word(player.view.alias_f0)==0xbe0f5c29&&word(player.view.alias_f0+8)==0x3fab851f);
   }
  }
 }
 gh_game_title_player *boss=NULL;gh_enemy_ems_live boss_live={0};uint32_t boss_handle;
 CHECK(!gh_enemy_manager_get_00290868(init,0,&boss)&&boss&&
  !gh_enemy_ems_handle_for_actor(owner,boss,&boss_handle)&&!gh_enemy_ems_live_at(owner,boss_handle,&boss_live));
 memcpy(raw+0x2f4,&(uint32_t){0x00012b00},4);memcpy(raw+0x640,&boss_handle,4);
 gh_player_tail_target_slot boss_slot={.known=1,.view=&boss->view,.expected_guest_token=boss_handle};
 CHECK(gh_roulette_r103_command7(&boss_live,work,init,boss_handle,&player.view,&boss_slot,elf,elf_size,&pc)&&pc==0x125f38);
 /* No target selection or room widening is inferred from a command token. */
 const uint16_t room=work->room;work->room=0x102;
 CHECK(gh_roulette_r103_command7(&live,work,init,handle,&player.view,&slot,elf,elf_size,&pc)&&pc==0x125f38);
 work->room=room;
 memcpy(actor->view.bytes,saved,size);free(saved);free(before);free(expected_target);
 puts("PASS R103 command7 actual registered non-boss: original XZ49 gate, unchanged Y, SDK-facing +VU-bearing local(-.14,0,1.34), retained voice, fourFEnv and strict owner/aux/numeric/retry guards");
 return 0;
}
