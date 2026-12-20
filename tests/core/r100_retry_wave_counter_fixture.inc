/* R100 Retry. The real skill 29 ledger remains live while 20D398
 * selects 7000 during the 2E8 recoil. Carry it into 23E784 and 23ECAC. */
static int check_retry_wave_counter(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,const gh_object_opacity_environment *opacity,const gh_scene_nearcheck *navigation,
 const gh_effect_create_bindings *effects)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion before=*m;const gh_game_mt random=init->random;
 uint8_t triangle_body[0x64];memcpy(triangle_body,enemy->hitareas.units[0].bytes,sizeof(triangle_body));
 uint8_t *e=entry->object.view.bytes,*p=player->view.bytes;
 uint8_t *parts=malloc(model->part_count*0x220),*raw=malloc(entry->object.view.size),*pl=malloc(player->view.size);
 CHECK(parts&&raw&&pl&&entry->request.entry_number==20&&entry->b.work->room==0x100);
 for(unsigned j=0;j<model->part_count;++j)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 memcpy(raw,e,entry->object.view.size);memcpy(pl,p,player->view.size);
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));init->heat[0x10]=0;
 uint8_t *score=entry->b.save.bytes+0x1c;const uint16_t points=death_half(score);
 memcpy(score,&(uint16_t){1000},2);
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memcpy(p+0x5e8,&(uint32_t){29},4);
 memcpy(p+0x15f4,&(uint32_t){0x520},4);memset(p+0x5fc,0,4);
 memcpy(e+0x2f4,&(uint32_t){0x101},4);e[0x17c3]=0;
 memcpy(e+0x548,&(uint32_t){(62u<<16)|74},4);memset(e+0x54c,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x17cc,0,4);memset(e+0x1740,0,4);memset(e+0x1734,0,4);memset(e+0x16e8,0,8);
 memcpy(e+0x760,&(float){1},4);memcpy(e+0x5a8,&(float){1},4);
 memcpy(e+0x17ac,&(uint32_t){74},4);memcpy(e+0x17b4,&(uint32_t){12},4);
 memset(e+0x17b9,1,5);memset(e+0x17ca,0,2);memset(e+0x17bf,0,1);
 e[0x17c1]=0;memset(e+0x770,0,4);
 const uint8_t *r=entry->resource.bytes;
 uint8_t *recoil=malloc(entry->object.view.size);CHECK(recoil);
 memcpy(recoil,e,entry->object.view.size);
 for(unsigned profile=0;profile<4;profile++){
  const int grab=profile==1,lethal=profile>=2,landed=profile==3;
  const unsigned side=lethal?2:0,fall_row=lethal?0x5e8:0x5e0;
  const unsigned saved_hp=landed?0:lethal?12:44;
  const unsigned row=landed?0x380:grab?0x50c:0x1ac;
  /* Keep the real published player Give12 and interrupt an MD0 swing or grab.
   * The mirrored 1AC has not entered SEQ100 yet when a lethal hit interrupts it.
   * At this point 2090C4 has already ticked both Take timers. */
  gh_actor_motion_call swing={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&swing,m,&m->b,word(r+row),word(r+row+4),0,landed?5:10,side,1)&&
    !gh_actor_motion_call_step_002a8578(&swing));
  memcpy(e+0x2f4,&(uint32_t){0x701},4);
  memcpy(e+0x54a,&(uint16_t){lethal?0:20},2);memcpy(e+0x17ac,&saved_hp,4);
  memcpy(e+0x17b4,&(uint32_t){lethal?12:24},4);
  if(lethal){
   e[0x17c3]=1;e[0x17b8]=1;
   memcpy(e+0x16d0,&(uint32_t){landed?0x04200002:0x04200802},4);memset(e+0x16ec,0,4);
  }
  e[0x17b0]=14;e[0x17ca]=9;memcpy(e+0x3ac,&(uint16_t){landed?0x208:lethal?0:grab?0x900:0x902},2);
  m->sequence_time=landed?16:lethal?6:grab?24:28;memcpy(e+0x41c,&m->sequence_time,4);memcpy(e+0x430,&(float){m->sequence_time+1},4);
  if(landed){
   /* 20A524 publishes zero before 20B630. Even a successful roll cannot
    * restore the two remaining HP from the earlier lethal kick. */
   uint8_t after[GH_EM202_BYTES];memcpy(after,e,sizeof(after));
   gh_game_init_state *checkpoint=malloc(sizeof(*checkpoint));CHECK(checkpoint);*checkpoint=*init;
   for(unsigned trial=0;trial<4;++trial){
    memcpy(e,after,sizeof(after));*init=*checkpoint;
    memcpy(e+0x2f4,&(uint32_t){0x10102},4);e[0x17ca]=0;e[0x17b0]=0;
    memcpy(e+0x17ac,&(uint32_t){trial==0?13:trial==3?0:2},4);
    if(trial==1)m->original_call.candidate_offset++;
    gh_game_mt mt=init->random;uint32_t roll,pc=0;
    if(trial>=2){
     for(unsigned seed=0;;++seed){
      CHECK(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);mt=init->random;
      CHECK(!gh_game_mt_next_0030f348(&mt,&roll));
      if(((roll&7u)==0)==(trial==2))break;
     }
    }
    gh_enemy202_hit_call retake={0};
    int rc=gh_enemy202_hit_0020a178(&retake,enemy,&player->view,2,&pc);
    if(trial<2){
     CHECK(rc&&pc==0x20a178&&!retake.phase&&!death_half(e+0x54a)&&
       word(e+0x17ac)==(trial?2u:13u)&&!memcmp(&mt,&init->random,sizeof(mt)));
     m->original_call.candidate_offset=m->sequence_offset;
    }else{
     CHECK(!rc&&!pc&&retake.phase==5&&retake.reacted&&
       word(e+0x2f4)==0x701&&!death_half(e+0x54a)&&!word(e+0x17ac)&&word(e+0x17b4)==12&&
       !memcmp(&mt,&init->random,sizeof(mt)));
    }
   }
   *init=*checkpoint;free(checkpoint);memcpy(e,after,sizeof(after));
  }
  CHECK(gh_enemy_em00_unarmed_knockdown(enemy,&player->view)&&!gh_enemy_em00_unarmed_knockdown(enemy,&entry->object.view));
  for(unsigned bad=0;bad<6;bad++){
   if(!bad)enemy->hitareas.units[0].bytes[0x4c]=11;
   if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)e[0x17ca]=10;
   if(bad==3)enemy->timers.room_weapon_handle=1;
   if(bad==4)e[0x17ac]++;
   if(bad==5){if(lethal)e[0x16ec]=100;else e[0x3ad]&=~1u;}
   gh_enemy202_move no={.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(gh_enemy202_move_00208be0(&no,enemy,&player->view,elf,elf_size)&&no.frontier==0x24c0f0&&
     !no.substate67_motion.active&&!memcmp(&random,&init->random,sizeof(random)));
   enemy->hitareas.units[0].bytes[0x4c]=12;
   m->original_call.candidate_offset=m->sequence_offset;
   e[0x17ca]=9;enemy->timers.room_weapon_handle=0;e[0x17ac]=saved_hp;
   if(lethal)e[0x16ec]=0;else e[0x3ad]=9;
  }
  gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size);
  if(!status||fall.state1_phase!=8)fprintf(stderr,"MD0 interrupted fall pc%X phase%u state%X\n",fall.frontier,fall.state1_phase,word(e+0x2f4));
  CHECK(status&&fall.state1_phase==8&&fall.frontier==0x2a8608&&m->motion.offset==word(r+fall_row)&&
    m->sequence_offset==word(r+fall_row+4)&&m->original_call.flags==side&&!memcmp(&random,&init->random,sizeof(random)));
  if(grab){
   /* Resume 20A178 after 28FB88 has retained the second Give12.
    * The new hit can preserve 0701 or undo its damage and select 0901. */
   const gh_actor_motion issued=*m;
   uint8_t standing[GH_EM202_BYTES];memcpy(standing,e,sizeof(standing));
   gh_game_init_state *checkpoint=malloc(sizeof(*checkpoint));CHECK(checkpoint);*checkpoint=*init;
   /* A Heat kick retains power 12 after taking up to 24 HP.
    * Continue the issued 5E0 without requiring the expired hit area. */
   static const unsigned heat_hp[]={13,21,24,25,21,21,21};
   for(unsigned trial=0;trial<sizeof(heat_hp)/sizeof(heat_hp[0]);++trial){
    *init=*checkpoint;*m=issued;memcpy(e,standing,sizeof(standing));
    init->heat[0x10]=trial!=4;
    memcpy(e+0x2f4,&(uint32_t){0x10701},4);memcpy(e+0x16d0,&(uint32_t){0x04201002},4);
    memcpy(e+0x17ac,&heat_hp[trial],4);memcpy(e+0x17b4,&(uint32_t){12},4);
    memset(e+0x54a,0,2);memcpy(e+0x3ac,&(uint16_t){4},2);
    e[0x17b8]=1;m->sequence_time=0;memset(e+0x41c,0,4);memcpy(e+0x430,&(float){1},4);
    if(trial==5)m->original_call.candidate_offset++;
    if(trial==6)e[0x17bc]=0;
    gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
    CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&
      next.frontier==(trial<3?0x26ef60:0x24c0f0)&&m->sequence_time==(trial<3?1:0)&&
      !memcmp(&checkpoint->random,&init->random,sizeof(random)));
   }
   /* Last two rolls come from the actual Retry contacts. The same
    * selector can rescue 12 -> 0 or leave 2 -> 0 in the existing fall. */
   static const struct {unsigned before,skip,roll;} retake[]={
     {50,0,0},{50,0,0},{12,86168,0x276c7fb0},{2,88863,0x243211ae}
   };
   for(unsigned i=0;i<sizeof(retake)/sizeof(retake[0]);i++){
    *init=*checkpoint;*m=issued;memcpy(e,standing,sizeof(standing));
    const unsigned saved=retake[i].before,hp=saved>12?saved-12:0;
    gh_game_mt mt;uint32_t roll,pc=0;
    for(unsigned seed=0;;seed++){
     CHECK(seed<100);
     gh_game_mt_seed_0030f2b0(&init->random,retake[i].skip?0xd8a9523du:seed);
     for(unsigned j=0;j<retake[i].skip;j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&roll));
     mt=init->random;CHECK(!gh_game_mt_next_0030f348(&mt,&roll));
     if(retake[i].skip){CHECK(roll==retake[i].roll);break;}
     if((roll%6u==0)==i)break;
    }
    const int recover=roll%6u==0;
    memcpy(e+0x2f4,&(uint32_t){0x10701},4);
    memcpy(e+0x16d0,&(uint32_t){0x04201002},4);
    memcpy(e+0x17ac,&(uint32_t){saved},4);memcpy(e+0x17b4,&(uint32_t){12},4);
    memcpy(e+0x54a,&(uint16_t){hp},2);memcpy(e+0x3ac,&(uint16_t){4},2);
    e[0x17b8]=1;m->sequence_time=2;memcpy(e+0x41c,&m->sequence_time,4);
    memcpy(e+0x430,&(float){3},4);
    gh_enemy202_hit_call hit={.phase=3,.effect=0x12};
    for(unsigned bad=0;bad<4;bad++){
     const gh_game_mt old=init->random;
     if(!bad)m->original_call.candidate_offset+=4;
     if(bad==1)e[0x17ac]=hp?51:13;
     if(bad==2)e[0x17c3]=1;
     if(bad==3)memcpy(e+0x41c,&(float){3},4);
     gh_enemy202_hit_call denied=hit;
     CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player->view,1,&pc)&&denied.phase==3&&
       !memcmp(&old,&init->random,sizeof(old))&&death_half(e+0x54a)==hp);
     m->original_call.candidate_offset=m->sequence_offset;e[0x17ac]=saved;e[0x17c3]=0;
     memcpy(e+0x41c,&m->sequence_time,4);
    }
    gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
    if(result)fprintf(stderr,"MD0 in-flight Give12 failed %08X phase%u\n",pc,hit.phase);
    CHECK(!result&&hit.phase==5&&hit.reacted==!recover&&word(e+0x2f4)==(recover?0x901u:0x10701u)&&
     death_half(e+0x54a)==(recover?saved:hp)&&!memcmp(&mt,&init->random,sizeof(mt)));
    if(!hp){
     memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
     memcpy(e+0x5f0,&(uint32_t){1},4);
     if(!recover){
      for(unsigned bad=0;bad<4;bad++){
       if(!bad)m->original_call.candidate_offset++;
       if(bad==1)e[0x17ac]=13;
       if(bad==2)e[0x17c3]=1;
       if(bad==3)enemy->timers.room_weapon_handle=7;
       gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0};
       CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&
         denied.frontier==0x24c0f0&&m->sequence_time==2&&!memcmp(&mt,&init->random,sizeof(mt)));
       m->original_call.candidate_offset=m->sequence_offset;e[0x17ac]=saved;
       e[0x17c3]=0;enemy->timers.room_weapon_handle=0;
      }
     }else CHECK(!gh_game_mt_next_0030f348(&mt,&roll));
     gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
     const int rc=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
     const unsigned row=recover?0x5d0:0x5e0;
     CHECK(rc&&move.frontier==(recover?0x2cba48:0x26ef60)&&move.state1_phase==(recover?9:14)&&
      m->motion.offset==word(r+row)&&m->sequence_offset==word(r+row+4)&&
      m->original_call.complete&&m->original_call.release_previous&&
      m->original_call.blend_frames==(recover?3:5)&&m->original_call.flags==(recover?2*(roll&1u):0)&&
      (recover||m->sequence_time==3)&&!memcmp(&mt,&init->random,sizeof(mt)));
    }
   }
   puts("PASS MD0 falling Give12: exact lethal counter and overkill continuation, archived RNG cursors");
   *init=*checkpoint;free(checkpoint);*m=issued;memcpy(e,standing,sizeof(standing));
  }
  if(lethal){
   /* 254264 enters the manager check after 5E8. The second strike
    * can have retained zero HP. A camera suspension cannot spend it twice. */
   const gh_actor_motion issued=*m;
   uint8_t held[GH_EM202_BYTES];memcpy(held,e,sizeof(held));
   const uint8_t prior=init->enemies[0x53e];
   for(unsigned trial=0;trial<4;trial++){
    memcpy(e,held,sizeof(held));*m=issued;
    memcpy(e+0x2f4,&(uint32_t){0x10701},4);memcpy(e+0x3ac,&(uint16_t){0x218},2);
    memcpy(e+0x16d0,&(uint32_t){trial==1?0x24201302:0x24201102},4);
    memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
    memcpy(e+0x1644,&(uint32_t){0x04000000},4);
    init->enemies[0x53e]=4;
    if(trial==2)m->original_call.candidate_offset++;
    if(trial==3)enemy->timers.room_weapon_handle=1;
    CHECK(fall.wait_resource.owner);
    gh_enemy202_move land={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,
      .state1_phase=13,.wait_resource=fall.wait_resource};
    for(unsigned retry=0;retry<2;retry++){
     const int rc=gh_enemy202_move_00208be0(&land,enemy,&player->view,elf,elf_size);
     CHECK(rc&&!land.pending_transform_resource&&!memcmp(&random,&init->random,sizeof(random)));
     if(trial<2&&(land.frontier!=0x26ef60||land.state1_phase!=14||word(e+0x2f4)!=0x102||init->enemies[0x53e]!=3))
      fprintf(stderr,"MD0 landing profile%u trial%u retry%u pc%X phase%u state%X wait%u owner%d\n",
        profile,trial,retry,land.frontier,land.state1_phase,word(e+0x2f4),init->enemies[0x53e],!!land.wait_resource.owner);
     if(trial<2)CHECK(land.frontier==0x26ef60&&land.state1_phase==14&&land.substate67_stage==8&&
        word(e+0x2f4)==0x102&&init->enemies[0x53e]==3);
     else CHECK(init->enemies[0x53e]==4&&word(e+0x2f4)==0x10701);
    }
    enemy->timers.room_weapon_handle=0;
   }
   init->enemies[0x53e]=prior;memcpy(e,held,sizeof(held));*m=issued;
  }
  m->original_call.candidate_offset++;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size)&&fall.frontier==0x253de8&&
    fall.state1_phase==8&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(enemy->hitareas.units[0].bytes,triangle_body,sizeof(triangle_body));
  memcpy(e,recoil,entry->object.view.size);*m=before;
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 }
 /* 257948 -> 20B528. The outgoing get-up owns the last SEQ208
  * sample, including the frame whose next cursor has already left it. */
 gh_game_init_state *rise_init=malloc(sizeof(*rise_init));CHECK(rise_init);*rise_init=*init;
 memcpy(score,&(uint16_t){0},2);
 for(unsigned trial=0;trial<8;trial++){
  const unsigned mirror=trial&1,flip=(trial>>1)&1,rank=1+(trial>>2);
  gh_actor_motion_call rise={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&rise,m,&m->b,word(r+0x368),word(r+0x36c),0,10,2*mirror,1)&&
    !gh_actor_motion_call_step_002a8578(&rise)&&rise.complete);
  const unsigned hp=mirror?38:24;
  memcpy(e+0x2f4,&(uint32_t){0x10d01},4);
  memcpy(e+0x54a,&(uint16_t){hp},2);memcpy(e+0x17ac,&(uint32_t){hp+12},4);
  memcpy(e+0x3ac,&(uint16_t){0x208},2);e[0x17c3]=mirror;e[0x17b8]=1;
  m->sequence_time=mirror?25:rank==2?2:3;memcpy(e+0x41c,&m->sequence_time,4);
  memcpy(e+0x430,&(float){m->sequence_time+1},4);
  gh_game_mt mt;uint32_t roll,pc=0;
  for(unsigned seed=0;;seed++){
   CHECK(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);mt=init->random;
   CHECK(!gh_game_mt_next_0030f348(&mt,&roll));
   if(((roll&7u)==0)==flip)break;
  }
  gh_enemy202_hit_call hit={0};
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc);
  if(rc||hit.reacted==flip)fprintf(stderr,"MD0 rise Take %u pc%X phase%u hp%u action%X\n",trial,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4));
  CHECK(!rc&&hit.phase==5&&hit.reacted==!flip&&word(e+0x2f4)==(flip?0x1401u:0x701u)&&
    death_half(e+0x54a)==(flip?hp:hp-12)&&word(e+0x17ac)==hp&&word(e+0x17b4)==12&&
    !memcmp(&mt,&init->random,sizeof(mt)));
  e[0x17b0]=14;e[0x17ca]=9;
  for(unsigned bad=0;bad<6;bad++){
   if(!bad)m->original_call.candidate_offset++;
   if(bad==1)e[0x41c]^=1;
   if(bad==2)e[0x17c3]^=1;
   if(bad==3)e[0x17ac]++;
   if(bad==4)enemy->timers.room_weapon_handle=7;
   if(bad==5){if(flip)e[0x1866]=1;else e[0x17ca]=10;}
   gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&
     denied.frontier==0x24c0f0&&!denied.substate67_motion.active&&!memcmp(&mt,&init->random,sizeof(mt)));
   m->original_call.candidate_offset=m->sequence_offset;memcpy(e+0x41c,&m->sequence_time,4);
   e[0x17c3]=mirror;e[0x17ac]=hp;enemy->timers.room_weapon_handle=0;e[0x1866]=0;e[0x17ca]=9;
  }
  if(flip)CHECK(!gh_game_mt_next_0030f348(&mt,&roll));
  gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
  rc=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size);
  const unsigned row=flip?0x618:mirror?0x5e8:0x5e0;
  if(next.frontier!=(flip?0x26ef60:0x2a8608))fprintf(stderr,"MD0 rise Move %u pc%X phase%u state%X mirror%u\n",
     trial,next.frontier,next.state1_phase,word(e+0x2f4),e[0x17c3]);
  CHECK(rc&&next.frontier==(flip?0x26ef60:0x2a8608)&&m->motion.offset==word(r+row)&&
    m->sequence_offset==word(r+row+4)&&m->original_call.complete&&m->original_call.release_previous&&
    m->original_call.blend_frames==(flip?3:5)&&m->original_call.flags==2*(flip?(roll&1u):mirror)&&
    !memcmp(&mt,&init->random,sizeof(mt)));
  *init=*rise_init;*m=before;memcpy(e,recoil,entry->object.view.size);
  memcpy(enemy->hitareas.units[0].bytes,triangle_body,sizeof(triangle_body));
  for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 }
 free(rise_init);memcpy(score,&(uint16_t){1000},2);
 puts("PASS MD0 rising Give12: 368 -> 618 or 5E0/5E8, ranks 1/2, both sides, HP, Take timers and draw parity");
 free(recoil);
 gh_actor_motion_call bind={0};uint32_t pc=0,draw;int ended=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x2e8),word(r+0x2ec),0,2,0,1)&&
   !gh_actor_motion_call_step_002a8578(&bind));
 e[0x2f6]=1;memcpy(e+0x430,&(float){2},4);
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
   !ended&&m->sequence_time==2&&word(e+0x430)==0x40400000&&!death_half(e+0x3ac));
 gh_game_mt expected;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);
 for(unsigned i=0;i<80*624+563;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 init->random=expected;
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
 CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_navigation(&move,navigation));
 const gh_actor_motion_status hit=gh_enemy202_hit_0020a178(&move.damage,enemy,&player->view,2,&pc);
 if(hit||word(e+0x2f4)!=0x7000)fprintf(stderr,"retry hit pc%X state%X phase%u hp%u\n",pc,word(e+0x2f4),move.damage.phase,death_half(e+0x54a));
 CHECK(!hit&&move.damage.effect==0x12&&!move.damage.reacted&&move.damage.phase==5&&
   word(e+0x2f4)==0x7000&&word(e+0x17ac)==62&&death_half(e+0x54a)==62&&
   !gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned i=0;i<6;i++){
  gh_enemy202_move attempt=move;
  if(i==0)m->original_call.release_previous=0;
  if(i==1)m->original_call.candidate_offset++;
  if(i==2)attempt.damage.reacted=1;
  if(i==3)e[0x17ac]++;
  if(i==4)e[0x640]++;
  if(i==5)enemy->timers.room_weapon_handle=7;
  CHECK(gh_enemy202_move_00208be0(&attempt,enemy,&player->view,elf,elf_size)&&attempt.frontier==0x23e6b0&&
    !attempt.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.release_previous=1;m->original_call.candidate_offset=m->sequence_offset;
  e[0x17ac]=62;e[0x640]=20;enemy->timers.room_weapon_handle=0;
 }
 /* R102 can interrupt 2E0, 19C, a 6B step or a lateral step.
  * Reuse the published Take and require its cleared counter fields. */
 const gh_enemy_request opening=entry->request;
 const gh_actor_motion saved_clip=*m;
 uint8_t *after=malloc(entry->object.view.size);CHECK(after);
 memcpy(after,e,entry->object.view.size);
 static const uint16_t step_rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
 for(unsigned pose=0;pose<6+sizeof(step_rows)/sizeof(*step_rows);++pose){
  const int retreat=pose==2,final=pose==3,step=pose>=6;
  const int east=retreat||final||step,side=pose==4||pose==5;
  *m=saved_clip;memcpy(e,after,entry->object.view.size);
  init->random=expected;entry->b.work->room=0x102;
  entry->request.entry_number=e[0x640]=east?3:16;
  entry->request.appearance=e[0x1650]=east?1:0;
  entry->request.flags=east?0:0x10000000u;memset(e+0x1644,0,4);
  memcpy(e+0x16d0,&(uint32_t){final||step?0x04008000:0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  if(retreat)memcpy(e+0x2f4,&(uint32_t){0x0a00},4);
  const unsigned offset=step?step_rows[pose-6]:side?(pose==4?0xd4:0xcc):final?0x3d4:pose==1?0x19c:0x2e0;
  gh_actor_motion_call source={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&source,m,&m->b,word(r+offset),word(r+offset+4),
        0,pose==1||final||side||step?10:2,0,1)&&!gh_actor_motion_call_step_002a8578(&source));
  memcpy(e+0x430,&(float){side?40:final?50:step||pose==1?12:2},4);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!!ended==final&&
        death_half(e+0x3ac)==(pose==1?0x800:0));
  CHECK(gh_actor_motion_registered_md0_wave_counter(&m->b));
  /* The interrupted 19C SEQ carries a 58:2B effect record. Release
   * its existing binding through the normal game effect owner. */
  m->b.effect=release_stamp19_effect;m->b.context=(void *)effects;
  for(unsigned bad=0;bad<6;++bad){
   gh_enemy202_move test=move;
   if(retreat)test.pending_ai_pc=0x214de0;
   if(bad==0)e[0x1650]^=1;
   if(bad==1)e[0x1644]=1;
   if(bad==2)m->original_call.candidate_offset+=4;
   if(bad==3)enemy->timers.room_weapon_handle=1;
   if(bad==4)entry->request.flags^=0x10000000u;
   if(bad==5)e[0x1647]=0x10;
   CHECK(gh_enemy202_move_00208be0(&test,enemy,&player->view,elf,elf_size)&&
      test.frontier==(retreat?0x214de0:0x23e6b0)&&
      !test.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
   e[0x1650]=east?1:0;e[0x1644]=e[0x1647]=0;entry->request.flags=east?0:0x10000000u;
   m->original_call.candidate_offset=m->sequence_offset;enemy->timers.room_weapon_handle=0;
  }
  gh_enemy202_move test=move;gh_game_mt ahead=expected;
  if(retreat)test.pending_ai_pc=0x214de0;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&test,enemy,&player->view,elf,elf_size);
  if(retreat){
   if(status)fprintf(stderr,"east retreat pc%X stage%u state%X\n",test.frontier,test.substate67_stage,word(e+0x2f4));
   CHECK(!status&&test.original_returned&&word(e+0x2f4)==0x10a00&&m->sequence_time==5&&
      m->motion.offset==word(r+0xec)&&m->sequence_offset==word(r+0xf0)&&
      !memcmp(&ahead,&init->random,sizeof(ahead)));
   continue;
  }
  if(status)fprintf(stderr,"R102 counter pose%u pc%X stage%u state%X\n",pose,test.frontier,test.substate67_stage,word(e+0x2f4));
  CHECK(!status&&test.original_returned&&word(e+0x2f4)==0x17000&&m->sequence_time==2&&
        m->motion.offset==word(r+0x3ac)&&m->sequence_offset==word(r+0x3b0)&&
        !gh_game_mt_next_0030f348(&ahead,&draw)&&!memcmp(&ahead,&init->random,sizeof(ahead)));
 }
 memcpy(e,after,entry->object.view.size);free(after);*m=saved_clip;entry->request=opening;
 entry->b.work->room=0x100;init->random=expected;
 const gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 if(result)fprintf(stderr,"retry counter pc%X stage%u state%X clock%g\n",move.frontier,move.substate67_stage,word(e+0x2f4),m->sequence_time);
 CHECK(!result&&move.original_returned&&word(e+0x2f4)==0x17000&&word(e+0x5f0)==9&&
   m->original_call.complete&&m->original_call.release_previous&&m->sequence_time==2&&
   m->motion.offset==word(r+0x3ac)&&m->sequence_offset==word(r+0x3b0)&&
   !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
 memcpy(score,&points,2);init->random=random;memcpy(init->heat,heat,sizeof(heat));
 memcpy(e,raw,entry->object.view.size);memcpy(p,pl,player->view.size);*m=before;
 for(unsigned j=0;j<model->part_count;++j)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 free(parts);free(raw);free(pl);
 puts("PASS R100 Retry registered stamp20 Give12 to 20D398 and 23E784, 2E8 -> 3AC, owner and draw parity");
 return 0;
}
