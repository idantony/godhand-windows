/* Reuse the genuine exchanged factory + runtime363 pickup in the attack
 * fixture. No second resource/registry setup and no enemy-wrapper casts. */
static int check_registered_em27_room363_chase(gh_enemy_actor *enemy,gh_om_object *weapon,
 gh_game_title_player *player,const gh_scene_nearcheck *navigation,
 const gh_object_opacity_environment *opacity,const gh_effect_create_bindings *effects,const uint8_t *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;gh_game_init_state *init=enemy->b.entry.init;
 uint8_t *p=enemy->entry.object.view.bytes;const size_t bytes=enemy->entry.object.view.size;
 uint8_t *saved=malloc(bytes);CHECK(saved);memcpy(saved,p,bytes);
 const gh_actor_motion saved_motion=*motion;const gh_game_mt random=init->random;
 const gh_enemy_timers timers=enemy->timers;const gh_object_source_witness source=weapon->resource.source;
 const uint8_t published=enemy->entry.published;float player_position[3];memcpy(player_position,player->view.alias_f0,12);
 for(unsigned approach=0;approach<=1;approach++)for(unsigned trial=0;trial<7;trial++){
  init->random=random;
  const unsigned row=approach?0x4b8:0x45c;
  memcpy(p,saved,bytes);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;enemy->entry.published=published;
  memcpy(p+0x2f4,&(uint32_t){approach?0x600:0x700},4);memcpy(p+0x16d8,&(uint32_t){approach?0:100},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x618,&(float){approach?25:4},4);
  memset(p+0x6ec,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=approach?5:2;
  memcpy(player->view.alias_f0,target,12);memcpy(p+0x16a0,target,12);
  if(trial==1)enemy->timers.room_weapon_stage=4;
  if(trial==2)enemy->timers.room_weapon_handle++;
  if(trial==3)weapon->resource.source.generation++;
  if(trial==4)enemy->entry.published=0;
  if(trial==5)p[0x17c3]^=1;
  if(trial==6)memcpy(p+0x6ec,&(uint32_t){1},4);
  gh_enemy202_move move={0};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,effects));
  move.stage=10;
  const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(trial){CHECK(status&&!move.substate67_motion.active&&!memcmp(&before,&init->random,sizeof(before)));continue;}
  if(status)fprintf(stderr,"EM27 chase status%u pc%08X stage%u handler%u\n",status,move.frontier,move.stage,move.substate67_stage);
  gh_game_mt expected=before;uint32_t draw;
  if(approach)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&word(p+0x5f4)==120+draw%60u);
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==(approach?0x213710:0x213ea8)&&p[0x2f6]==1&&
    move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+row)&&
    move.substate67_motion.candidate_offset==word(enemy->entry.resource.bytes+row+4)&&
    move.substate67_motion.blend_frames==10&&!memcmp(&expected,&init->random,sizeof(before)));
  const gh_actor_motion_invocation issued=motion->original_call;
  motion->original_call.release_previous=0;gh_enemy202_move retry={0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.frontier==(approach?0x213a58:0x2140e8)&&
    !memcmp(&expected,&init->random,sizeof(before)));
  motion->original_call=issued;retry=(gh_enemy202_move){0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(!gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.original_returned&&
    !retry.substate67_motion.active&&motion->original_call.motion_offset==issued.motion_offset&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  if(approach){
   /* At rank three the first comparison is strict. Crossing it runs
    * 2705D8 and 262AA8 in the same update on the already issued walk. */
   memcpy(p+0x16d8,&(uint32_t){3},4);p[0x1864]=0;
   for(unsigned inside=0;inside<2;inside++){
    memcpy(p+0x618,&(float){inside?48.0f:49.0f},4);
    gh_enemy202_move tail={0};
    CHECK(!gh_enemy202_move_bind_opacity(&tail,opacity)&&!gh_enemy202_move_bind_navigation(&tail,navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&tail,NULL)&&!gh_enemy202_move_bind_impact(&tail,effects));
    tail.stage=10;
    const unsigned remaining=word(p+0x5f0);
    status=gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size);
    if(status)fprintf(stderr,"attached walk tail pc%X substage%u action%X\n",
        tail.frontier,tail.substate67_stage,word(p+0x2f4));
    CHECK(!status&&tail.original_returned&&tail.pending_ai_pc==0x213710&&
      word(p+0x2f4)==(inside?0u:0x10600u)&&word(p+0x5f0)+1==remaining&&
      !tail.substate67_motion.active&&motion->original_call.motion_offset==issued.motion_offset&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
 }
 init->random=random;
 /* The turn, pursuit and sidestep tails all need the original release flag.
  * At squared distance 25 the armed selector must not draw from MT. */
 const uint32_t yaw=word(player->view.bytes+0x104);
 for(unsigned path=0;path<4;path++)for(unsigned side=0;side<2;side++){
  const int reset=path==3;
  const unsigned mode=reset?0:path;
  const uint32_t action=mode==0?0x10800:mode==1?0x10700:0x10900;
  const unsigned variant=mode==2?side^(saved[0x17c3]!=0):mode==1?side:0;
  memcpy(p,saved,bytes);*motion=saved_motion;enemy->timers=timers;
  weapon->resource.source=source;enemy->entry.published=published;
  memcpy(p+0x2f4,&(uint32_t){action|(variant<<24)},4);memset(p+0x16d8,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000001},4);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x618,&(float){25},4);
  memset(p+0x104,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);
  memset(p+0x1864,0,8);memset(p+0x16dc,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=5;
  memcpy(player->view.alias_f0,target,12);memcpy(p+0x1690,target,12);memcpy(p+0x16a0,target,12);
  memcpy(player->view.bytes+0x104,&(uint32_t){0x40490fdb},4);
  const size_t row=mode==0?(side?0xe4:0xdc):mode==1?0x45c:(side?0x46c:0x464);const uint8_t *r=enemy->entry.resource.bytes;
  gh_actor_motion_call turn={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&turn,motion,&motion->b,
    word(r+row),word(r+row+4),0,mode?10:5,p[0x17c3]?2:0,1)&&!gh_actor_motion_call_step_002a8578(&turn));
  if(reset){
   uint32_t pc=0;int ended=0;
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&(float){10},4);
   const int result=gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(result||!ended)fprintf(stderr,"turn step status%d pc%X t%g dt%g ended%d\n",
     result,pc,motion->sequence_time,motion->step_dt,ended);
   CHECK(!result&&ended&&motion->sequence_time==10&&p[0x436]==1);
   memset(p+0x2f4,0,4);
  }
  const gh_actor_motion_invocation issued=motion->original_call;
  for(int trial=reset?-1:0;trial<3;trial++){
   if(reset)p[0x436]=trial>=0;
   motion->original_call=issued;
   if(trial==0)motion->original_call.release_previous=0;
   if(trial==1)motion->original_call.candidate_offset++;
   gh_enemy202_move move={0};
   CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation)&&
     !gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,effects));
   move.stage=10;move.pending_ai_pc=mode==0?0x214298:mode==1?0x213ea8:0x2147d0;
   move.substate67_stage=mode==0?59:mode==1?209:109;
   const gh_game_mt before=init->random;
   gh_actor_motion_status rc=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if((trial==2&&rc)||(trial<2&&move.frontier!=(mode==1?0x2140e8:0x263560)))
    fprintf(stderr,"EM27 approach path%u side%u trial%d pc%X stage%u action%X\n",
     path,side,trial,move.frontier,move.substate67_stage,word(p+0x2f4));
   if(trial<2){CHECK(rc&&move.frontier==(mode==1?0x2140e8:0x263560));}
   else CHECK(!rc&&move.original_returned&&word(p+0x2f4)==(reset?0:(action|(variant<<24))));
   CHECK(!memcmp(&before,&init->random,sizeof(before))&&!move.substate67_motion.active);
  }
 }
 memcpy(player->view.bytes+0x104,&yaw,4);
 memcpy(p,saved,bytes);free(saved);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;
 enemy->entry.published=published;init->random=random;memcpy(player->view.alias_f0,player_position,12);
 puts("PASS registered EM27/OM363 chase 45C and approach 4B8, owner rejects, two samples and exact MT");return 0;
}
