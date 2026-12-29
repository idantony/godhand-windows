#include "../../src/platform/roulette_r103_command7.h"
typedef struct roulette_sound_probe { unsigned calls,reject; } roulette_sound_probe;
static gh_scene_step_status roulette_mock_end_sound(void *ctx,uint8_t *player,uint32_t *pc)
{
 roulette_sound_probe *probe=ctx;
 ++probe->calls;
 if(probe->reject){*pc=0x2cbba0;return GH_SCENE_STEP_UNSUPPORTED;}
 memset(player+0x161c,0,4);
 return GH_SCENE_STEP_OK;
}
/* Exercise both registered bosses and a regular fighter on the same XZ boundary. */
static int check_registered_roulette(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_size,unsigned stamp)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live));
 CHECK(live.enemy202&&gh_roulette_target_owner(&live,work,init,handle)==&actor->view);
 const size_t size=actor->view.size;uint8_t *saved=malloc(size),*before=malloc(size);CHECK(saved&&before);
 memcpy(saved,actor->view.bytes,size);gh_game_mt random=init->random;
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 gh_player_tail_target_slot slot={.known=1,.view=&actor->view,.expected_guest_token=handle};
 const gh_player_target_bindings targets={.player=&player.view,.init=init,.elf=elf,.elf_bytes=elf_size};
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 uint8_t expected_player[GH_TITLE_PLAYER_BYTES],*expected_target=malloc(size);CHECK(expected_target);
 for(unsigned trial=0;trial<(stamp<2?21u:19u);++trial){
  memcpy(actor->view.bytes,saved,size);memset(raw,0,sizeof(raw));
  CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);
  memcpy(raw+0x2f4,&(uint32_t){0x00012b00},4);memcpy(raw+0x640,&handle,4);
  memcpy(raw+0x165c,&(uint32_t){1},4);memcpy(raw+0x161c,&(uint32_t){99},4);
  memcpy(raw+0x104,&(float){0},4);memcpy(actor->view.bytes+0x104,&(float){0},4);
  const float target_xyz[3]={0,0,0},player_xyz[3]={0,5,trial==4?7:trial==5?7.0001f:4};
  memcpy(actor->view.alias_f0,target_xyz,12);memcpy(player.view.alias_f0,player_xyz,12);
  gh_player_tail_target_slot used=slot;gh_enemy_ems_live candidate=live;
  uint32_t token=handle;gh_player_target_bindings bound=targets;
  if(trial==6)used.known=0;
  if(trial==7)used.expected_guest_token++;
  gh_title_player_view clone=actor->view;
  if(trial==8)used.view=&clone;
  if(trial==9)candidate.model=NULL;
  if(trial==10)candidate.actor=&player;
  if(trial==11)memcpy(raw+0x698,&(uint32_t){1},4);
  if(trial==12)memcpy(raw+0x6a0,&(uint32_t){1},4);
  if(trial==13){bound.elf=NULL;bound.elf_bytes=0;}
  if(trial==14)memcpy(raw+0x104,&(uint32_t){0x7fc00000},4);
  if(trial==15){token=0;memset(raw+0x640,0,4);}
  if(trial==16)memcpy(raw+0x640,&(uint32_t){handle+1},4);
  if(trial==17)memcpy(raw+0x2f4,&(uint32_t){0x00012b01},4);
  if(trial==18)actor->view.bytes[0x214]^=1;
  if(trial==19)actor->view.bytes[0x564]^=1;
  if(trial==20)actor->view.bytes[0x640]^=1;
  uint8_t snapshot[GH_TITLE_PLAYER_BYTES];memcpy(snapshot,raw,sizeof(snapshot));memcpy(before,actor->view.bytes,size);
  const int mode=trial<4?modes[trial]:FE_TONEAREST;
  CHECK(!fesetround(mode)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  const gh_scene_step_status status=gh_roulette_command_00125f38(7,NULL,NULL,&candidate,work,token,&used,&bound,&pc);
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
   if(trial>=18)CHECK(pc==0x125f38&&!memcmp(before,actor->view.bytes,size));
   if(trial==11)CHECK(pc==0x12ac28);if(trial==12)CHECK(pc==0x12b928);
   if(trial>=11&&trial<=13){
    memset(raw+0x698,0,4);memset(raw+0x6a0,0,4);
    CHECK(!gh_roulette_command_00125f38(7,NULL,NULL,&candidate,work,token,&used,&targets,&pc)&&
     !pc&&word(raw+0x2f4)==0x2000&&!word(raw+0x165c)&&word(raw+0x161c)==99&&
     word(player.view.alias_f0)==0xbe0f5c29&&word(player.view.alias_f0+8)==0x3fab851f);
   }
  }
 }
 memcpy(actor->view.bytes,saved,size);
 const struct {unsigned command,action;float z;} choices[]={
  {1,0x18,2.5f},{2,0x1d,3.3f},{3,0x19,7.0f},{15,0x2a,2.0f}};
 for(unsigned i=0;i<sizeof(choices)/sizeof(choices[0]);++i){
  const unsigned cmd=choices[i].command;
  for(unsigned trial=0;trial<4;++trial){
   memcpy(actor->view.bytes,saved,size);memset(raw,0,sizeof(raw));
   CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
   memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x12b00},4);
   memcpy(raw+0x640,&handle,4);memcpy(raw+0x165c,&(uint32_t){1},4);
   memcpy(raw+0x161c,&(uint32_t){99},4);
   memcpy(raw+0x104,&(float){0},4);memcpy(actor->view.bytes+0x104,&(float){.25f},4);
   memset(actor->view.alias_f0,0,12);
   const float pos[3]={0,5,trial==1?7.0001f:7.0f};
   memcpy(player.view.alias_f0,pos,12);
   if(trial==2)memcpy(raw+0x698,&(uint32_t){1},4);
   uint8_t prior[GH_TITLE_PLAYER_BYTES];memcpy(prior,raw,sizeof(raw));
   roulette_sound_probe sound={.reject=trial==3};
   const gh_scene_step_status result=gh_roulette_command_00125f38(cmd,roulette_mock_end_sound,&sound,
    &live,work,handle,&slot,&targets,&pc);
   CHECK(!memcmp(&random,&init->random,sizeof(random)));
   CHECK(sound.calls==(cmd==15&&(trial==0||trial==3)));
   if(trial==1||trial==2||(trial==3&&cmd==15)){
    CHECK((trial==1?!result&&!pc:result&&pc==(trial==2?0x12ac28u:0x2cbba0u))&&
     !memcmp(prior,raw,sizeof(raw))&&gh_rc7_float(actor->view.bytes+0x104)==.25f);
    continue;
   }
   CHECK(!result&&!pc&&word(raw+0x2f4)==(choices[i].action<<8)&&!word(raw+0x165c)&&
    word(raw+0x161c)==(cmd==15?0u:99u)&&word(raw+0x54c)==0x41f00000&&raw[0x648]==0x5a);
   CHECK(gh_rc7_float(player.view.alias_f0)==0&&gh_rc7_float(player.view.alias_f0+4)==5&&
    gh_rc7_float(player.view.alias_f0+8)==choices[i].z);
   if(cmd==3)CHECK(!word(raw+0x104)&&gh_rc7_float(actor->view.bytes+0x104)==.25f);
   else CHECK(fabsf(gh_rc7_float(raw+0x104))>3.14f&&fabsf(gh_rc7_float(actor->view.bytes+0x104))<.0001f);
  }
 }
 /* Independent expected action bytes for the actual disc's 31 selections.
  * Exercise the same implementation with a close, far and absent target. */
 static const uint8_t actions[31] = {0x27, 0x18, 0x1d, 0x19, 0x1c, 0x1a, 0x1e, 0x20, 0x28, 0x28, 0x21,
                                     0x29, 0x24, 0x22, 0x23, 0x2a, 0x25, 0x1b, 0x24, 0x24, 0x24, 0x24,
                                     0x24, 0x1f, 0x1e, 0x26, 0x18, 0x1d, 0x19, 0x23, 0x27};
 for (unsigned cmd = 0; cmd < GH_REEL_EMPTY; cmd++) {
   const int range =
       (cmd >= 1 && cmd <= 5) || cmd == 7 || cmd == 10 || cmd == 12 || (cmd >= 15 && cmd <= 22);
   const int clear = cmd == 0 || cmd == 8 || cmd == 9 || cmd == 30;
   const int stop = clear || (cmd >= 10 && cmd <= 16) || (cmd >= 18 && cmd <= 23) || cmd == 25 || cmd == 29;
   const unsigned variant = cmd >= 18 && cmd <= 22 ? cmd - 17 : (unsigned)(cmd == 9 || cmd >= 26);
   for (unsigned distance = 0; distance < 3; distance++) {
     const uint32_t token = distance == 2 ? 0 : handle;
     const int skipped = (!token && (range || cmd == 25)) || (range && distance == 1);
     memcpy(actor->view.bytes, saved, size);
     memset(raw, 0, sizeof(raw));
     CHECK(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
     memcpy(raw + 0x2fe, &(uint16_t){0x100}, 2);
     memcpy(raw + 0x2f4, &(uint32_t){0x12b00}, 4);
     memcpy(raw + 0x640, &token, 4);
     memcpy(raw + 0x165c, &(uint32_t){1}, 4);
     raw[0x648] = 13;
     memcpy(raw + 0x161c, &(uint32_t){99}, 4);
     memset(actor->view.alias_f0, 0, 12);
     memcpy(actor->view.bytes + 0x104, &(float){.25f}, 4);
     const float pos[3] = {0, 5, distance ? 12 : 4};
     memcpy(player.view.alias_f0, pos, 12);
     uint8_t prior[GH_TITLE_PLAYER_BYTES];
     memcpy(prior, raw, sizeof(raw));
     roulette_sound_probe sound = {0};
     CHECK(!gh_roulette_command_00125f38(cmd, roulette_mock_end_sound, &sound, &live, work, token, &slot,
                                         &targets, &pc) &&
           !pc);
     CHECK(!memcmp(&random, &init->random, sizeof(random)) && sound.calls == (stop && !skipped));
     if (skipped) {
       CHECK(!memcmp(prior, raw, sizeof(raw)));
       continue;
     }
     CHECK(word(raw + 0x2f4) == ((uint32_t)actions[cmd] << 8 | (uint32_t)variant << 24) &&
           !word(raw + 0x165c) && word(raw + 0x54c) == 0x41f00000 &&
           word(raw + 0x640) == (clear ? 0 : token) && raw[0x648] == (token && !clear ? 90 : 13) &&
           word(raw + 0x161c) == (stop ? 0u : 99u) && gh_rc7_float(player.view.alias_f0 + 4) == 5);
     if (!token)
       CHECK(!memcmp(player.view.alias_f0, pos, 12));
     if (token && (cmd == 26 || cmd == 27))
       CHECK(gh_rc7_float(player.view.alias_f0 + 8) == (cmd == 26 ? 2.5f : 3.3f));
   }
 }
 gh_reel_cast invalid;
 CHECK(!gh_reel_cast_lookup(elf, elf_size, 31, &invalid) &&
       !gh_reel_cast_lookup(elf, elf_size, UINT32_MAX, &invalid) &&
       !gh_reel_cast_lookup(elf, 16, 3, &invalid));
 /* Change both scene and generation independently. Neither can reuse the slot. */
 const uint32_t saved_flags = live.enemy202->entry.initialize.request.flags;
 live.enemy202->entry.initialize.request.flags ^= 1;
 CHECK(!gh_roulette_target_owner(&live, work, init, handle));
 live.enemy202->entry.initialize.request.flags = saved_flags;
 CHECK(gh_roulette_target_owner(&live, work, init, handle) == &actor->view);

 memcpy(raw + 0x2f4, &(uint32_t){0x12b00}, 4);
 memcpy(raw + 0x165c, &(uint32_t){1}, 4);
 memcpy(raw + 0x640, &handle, 4);
 const uint16_t room=work->room;work->room=0x102;
 CHECK(!gh_roulette_target_owner(&live,work,init,handle));
 CHECK(gh_roulette_command_00125f38(7,NULL,NULL,&live,work,handle,&slot,&targets,&pc)&&pc==0x125f38);
 work->room=room;
 memcpy(actor->view.bytes,saved,size);free(saved);free(before);free(expected_target);
 printf(
     "PASS 31 Roulette commands close/far/absent on registered stamp %u: original XZ49 gate, unchanged Y, SDK-facing +VU-bearing local(-.14,0,1.34), retained voice, fourFEnv and strict owner/aux/numeric/retry guards\n",
     stamp);
 return 0;
}
