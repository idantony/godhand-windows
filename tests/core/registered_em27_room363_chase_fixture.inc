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
 for(unsigned trial=0;trial<7;trial++){
  memcpy(p,saved,bytes);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;enemy->entry.published=published;
  memcpy(p+0x2f4,&(uint32_t){0x700},4);memcpy(p+0x16d8,&(uint32_t){100},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x618,&(float){4},4);
  memset(p+0x6ec,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);memset(p+0x17cc,0,4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=2;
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
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x213ea8&&p[0x2f6]==1&&
    move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+0x45c)&&
    move.substate67_motion.candidate_offset==word(enemy->entry.resource.bytes+0x460)&&
    move.substate67_motion.blend_frames==10&&!memcmp(&before,&init->random,sizeof(before)));
  const gh_actor_motion_invocation issued=motion->original_call;
  motion->original_call.release_previous=0;gh_enemy202_move retry={0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.frontier==0x2140e8&&
    !memcmp(&before,&init->random,sizeof(before)));
  motion->original_call=issued;retry=(gh_enemy202_move){0};
  CHECK(!gh_enemy202_move_bind_opacity(&retry,opacity)&&!gh_enemy202_move_bind_navigation(&retry,navigation)&&
    !gh_enemy202_move_bind_player_aux_698(&retry,NULL)&&!gh_enemy202_move_bind_impact(&retry,effects));
  retry.stage=10;
  CHECK(!gh_enemy202_move_00208be0(&retry,enemy,&player->view,elf,elf_size)&&retry.original_returned&&
    !retry.substate67_motion.active&&motion->original_call.motion_offset==issued.motion_offset&&
    !memcmp(&before,&init->random,sizeof(before)));
 }
 memcpy(p,saved,bytes);free(saved);*motion=saved_motion;enemy->timers=timers;weapon->resource.source=source;
 enemy->entry.published=published;init->random=random;memcpy(player->view.alias_f0,player_position,12);
 puts("PASS registered EM27/OM363 chase45C C1, two-frame continuity, six owner rejects, receipt repair and zero MT");return 0;
}
