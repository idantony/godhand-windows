/* Explicit phase0 continuation on the actual EMS stamp1/EM02 allocation. */
static void verify_em02_default_6c(gh_enemy_ems_live *live,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elfbytes)
{
 gh_enemy_actor *enemy=live->enemy202;uint8_t *p=live->actor->view.bytes;
 C(enemy->entry.request.dependency_kind==0x202&&enemy->entry.request.object_kind==0x201);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES];
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(player.view.alias_f0,live->actor->view.alias_f0,16);
 put(p+0x2f4,0x00006c00);put(p+0x6ec,0);p[0x17c3]=0;
 gh_game_mt before=b->entry.init->random,expected=before;uint32_t draw;
 C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23c620};
 /* Existing host source publication and phase/variant/unarmed contracts. */
 enemy->entry.published=0;
 C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes)!=GH_ACTOR_MOTION_OK&&
   !memcmp(&before,&b->entry.init->random,sizeof(before)));
 enemy->entry.published=1;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23c620};p[0x2f6]=2;
 C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x23c620);
 p[0x2f6]=0;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23c620};p[0x2f7]=0;put(p+0x6ec,1);
 C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x23c620);
 put(p+0x6ec,0);move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23c620};
 const size_t extent=enemy->entry.resource.file_extent;enemy->entry.resource.file_extent=0x3f3;
 C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes)==GH_ACTOR_MOTION_BOUNDS&&
   move.frontier==0x23c6a4&&move.substate67_stage==101&&!move.substate67_motion.active&&
   !memcmp(&before,&b->entry.init->random,sizeof(before)));
 enemy->entry.resource.file_extent=extent;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes);
 fprintf(stderr,"EM02_6C status%d pc%08X stage%u row%X release%u phase%u\n",status,
   move.frontier,move.substate67_stage,move.reaction_resource_offset,move.substate67_motion.release_previous,p[0x2f6]);
 /* This isolated motion fixture deliberately supplies no camera/opacity
  * binding. Original motion has completed before the existing tail requests it. */
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&p[0x2f6]==1&&
   move.reaction_resource_offset==0x3c4+8*(draw%6u)&&
   move.substate67_motion.release_previous&&move.substate67_motion.complete&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 for(unsigned retry=0;retry<3;retry++){
  C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elfbytes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x26ef60&&move.substate67_motion.complete&&p[0x2f6]==1&&
    !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 }
 /* 23C760 reads +2F7 after the draw. The same override applies to
  * the live EM02 here and EM00 in the opening fight. */
 move = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x23c620};
 put(p + 0x2f4, 0x01006c00);
 C(!gh_game_mt_next_0030f348(&expected, &draw));
 C(gh_enemy202_move_00208be0(&move, enemy, &player.view, elf, elfbytes) == GH_ACTOR_MOTION_UNSUPPORTED &&
   move.frontier == 0x26ef60 && p[0x2f6] == 1 && move.reaction_resource_offset == 0x3e4 &&
   move.substate67_motion.complete && move.substate67_motion.release_previous &&
   !memcmp(&expected, &b->entry.init->random, sizeof(expected)));
 puts(
     "PASS actual registered EM02 default6C: owner/phase/weapon negatives, resource retry, one draw before detail override");
}
