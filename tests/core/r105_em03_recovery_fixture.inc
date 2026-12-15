/* The arriving R105 enemy uses the common 23B9EC selector. Exercise
 * its real EMS placement and check the caller again on the next tick. */
static void check_r105_em03_recovery(gh_enemy_actor_bindings *b,gh_room_state *room,
 const uint8_t *elf,size_t elfBytes)
{
 unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=6)++physical;
 C(physical<room->active[8]);
 room->active[8]=(uint8_t)(physical+1);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room->active,.spawn_cursor=physical};
 gh_enemy_ems_bindings eb={.actor=*b};
 gh_enemy_ems *owner=NULL;
 uint32_t pc=0,handle=0;
 int detail=0;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,room,&eb,&pc,&detail)&&owner&&prefix.stage==9);
 gh_game_title_player *actor=NULL;
 C(!gh_enemy_manager_get_00290868(b->entry.init,6,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle);
 gh_enemy_ems_live live;
 C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model&&live.physical_row==physical);
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *a=actor->view.bytes;
 C(gh_enemy_entry_model_has_registered_resource(live.model)&&word(a+0x564)==0x203&&
   enemy->entry.initialize.model.occurrence==1&&enemy->entry.request.appearance==1);
 gh_title_player_view player;
 uint8_t *pl=calloc(1,GH_TITLE_PLAYER_BYTES);
 C(pl&&!gh_title_player_construct_00107e40(pl,GH_TITLE_PLAYER_BYTES,&player));
 const float from[4]={1000,0,1000,1},to[4]={1000,0,1007,1};
 memcpy(actor->view.alias_f0,from,16);memcpy(player.alias_f0,to,16);
 put(pl+0x548,0x00640064);put(pl+0x2fc,0x01000000);
 put(a+0x2f4,0x6b00);put(a+0x16d0,0x04008000);put(a+0x16d4,0x08000000);
 put(a+0x618,0x42440000);put(a+0x5a8,0x3f800000);put(a+0x104,0);
 turn_release_probe release={0};
 stamp9_6b_sound_probe sound={0};
 m->b.effect=turn_release;m->b.context=&release;
 m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&sound;
 const gh_game_mt before=b->entry.init->random;
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)m->b.borrowed_resource_handle=1;
  if(bad==1)a[0x2f6]=1;
  if(bad==2)a[0x2f7]=1;
  if(bad==3)enemy->timers.room_weapon_handle=1;
  if(bad==4)put(a+0x6ec,1);
  gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23b968};
  C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elfBytes)&&
    reject.frontier==0x23b968&&!reject.substate67_motion.active&&
    !memcmp(&before,&b->entry.init->random,sizeof(before)));
  m->b.borrowed_resource_handle=0;a[0x2f6]=a[0x2f7]=0;
  enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
 }
 static const unsigned rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
 for(unsigned i=0;i<5;i++){
  gh_game_mt expected;
  uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%5==i)break;
  }
  put(a+0x2f4,0x6b00);a[0x1864]=1;
  for(unsigned frame=0;frame<2;frame++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};
   int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit EM03 row%X frame%u result%d pc%X stage%u state%X\n",
     rows[i],frame,result,move.frontier,move.substate67_stage,word(a+0x2f4));
   C(result&&move.frontier==0x26ef60&&!a[0x1864]&&word(a+0x2f4)==0x16b00&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected))&&
     m->motion.offset==word(m->b.resource+rows[i])&&m->sequence_offset==word(m->b.resource+rows[i]+4)&&
     m->original_call.release_previous&&m->original_call.blend_frames==10&&
     (frame?!move.substate67_motion.active:move.substate67_motion.complete));
  }
 }
 puts("PASS R105 EM03 6B actual EMS, all five original rows, repeat, release and invalid owners");
 /* 21A538 uses the same MD1 selector on approach and return. */
 uint8_t old_heat[2];
 memcpy(old_heat,b->entry.save.bytes+0x1c,2);memset(b->entry.save.bytes+0x1c,0,2);
 put(a+0x16c4,0);put(a+0x760,0);
 static const unsigned attack[]={0x6a4,0x6a4,0x6b0,0x69c,0x69c,0x69c};
 for(unsigned i=0;i<6;i++){
  gh_actor_motion_call approach={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&approach,m,&m->b,word(m->b.resource+0x660),
     word(m->b.resource+0x664),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&approach)&&approach.complete);
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=0;;seed++){
   C(seed<256);
   gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);
   expected=b->entry.init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(draw%3==i%3)break;
  }
  put(a+0x2f4,0x1500);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000000);
  memcpy(a+0x618,&(float){i<3?2.6f:2.89f},4);
  if(!i)for(unsigned bad=0;bad<5;bad++){
   if(!bad)m->b.borrowed_resource_handle=1;
   if(bad==1)a[0x2f6]=1;
   if(bad==2)a[0x2f7]=1;
   if(bad==3)enemy->timers.room_weapon_handle=1;
   if(bad==4)put(a+0x6ec,1);
   const gh_game_mt start=b->entry.init->random;
   gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
   C(gh_enemy202_move_00208be0(&invalid,enemy,&player,elf,elfBytes)&&invalid.frontier==0x21a538&&
     !invalid.substate67_motion.active&&!memcmp(&start,&b->entry.init->random,sizeof(start)));
   m->b.borrowed_resource_handle=0;a[0x2f6]=a[0x2f7]=0;
   enemy->timers.room_weapon_handle=0;put(a+0x6ec,0);
  }
  for(unsigned step=0;step<2;step++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538};
   if(i==2&&!step){
    release.pause=1;a[0x570]=65;a[0x571]=1;put(a+0x574,2);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)&&move.frontier==0x306200&&
      !move.substate67_motion.complete&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
    release.pause=0;
   }
   const int result=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
   if(move.frontier!=0x26ef60)fprintf(stderr,"R105 hit EM03 row%X step%u result%d pc%X stage%u state%X\n",
     attack[i],step,result,move.frontier,move.substate67_stage,word(a+0x2f4));
   C(result&&move.frontier==0x26ef60&&word(a+0x2f4)==0x11500&&
     m->motion.offset==word(m->b.resource+attack[i])&&m->sequence_offset==word(m->b.resource+attack[i]+4)&&
     m->original_call.release_previous&&m->original_call.blend_frames==10&&
     (step?!move.substate67_motion.active:move.substate67_motion.complete)&&
     !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
 }
 memcpy(b->entry.save.bytes+0x1c,old_heat,2);
 puts("PASS registered MD1 mode 0 near and far attacks, release retry and repeat");
 free(pl);
 C(!gh_enemy_ems_release_native(&owner,&pc));
}
