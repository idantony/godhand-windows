/* Reuse the live room pickup and the collision-generated Give12.
 * Pose and sample time are explicit component inputs. */
static int check_room363_swing_counter(gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_om_object *weapon,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion,old=*m;const gh_object_view r=entry->resource;
 uint8_t *a=entry->object.view.bytes,*backup=malloc(entry->object.view.size),save[GH_CORE_SAVE_BYTES]={0};
 CHECK(backup);memcpy(backup,a,entry->object.view.size);
 const gh_core_save_view saved=entry->b.save;entry->b.save=(gh_core_save_view){save,sizeof(save)};
 memcpy(save+0x1c,&(uint16_t){1000},2);const gh_game_mt rng=init->random;
 const uint8_t ambient=init->enemies[0x518];init->enemies[0x518]=1;
 const float *old_rate=enemy->b.canonical_rate;float rate=1;enemy->b.canonical_rate=&rate;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 gh_game_pl_camera camera={0};gh_game_camera *active=init->active_camera;
 const gh_game_camera camera_state=init->camera;
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 const int exchanged=word(a+0x564)==0x227;
 if(exchanged)init->enemies[0x518]=0; /* Match this actor's unlit 16D0. */
 static const struct {unsigned row,time,flags,exchange_rank;} samples[]={
  {0x474,21,0x800,0},{0x4a4,11,0x800,0},{0x2e0,46,0x10,0},{0x2e8,49,0x10,0},
  {0x474,60,0,0},{0x4a4,53,0x10,0},{0x4c0,8,0,2},{0x4c0,8,0,2},
  {0x4e0,49,0,3},{0x3e4,83,0,2},{0x474,60,0,3},{0x4a4,22,0,3},{0x4c0,8,0,3},
  {0x2e8,2,0,3},{0x2e0,1,0,3},{0x4a4,3,0x800,3},{0x474,21,0x800,3},{0x454,8,0,3}};
 /* The TXE actor retains the opening 4C0 row during 20D398. Check
  * each 23EE04 exit on its own real PL00 collision ledger. */
 for(unsigned i=exchanged?6:0;i<(exchanged?sizeof(samples)/sizeof(*samples):6);i++)for(unsigned refund=exchanged;refund<((i==2||i==3)?4u:2u);refund++){
  const unsigned row=samples[i].row,swing=row==0x474||row==0x4a4;
  const unsigned strike=swing?0x14700:(row==0x2e0||row==0x2e8)?0x10101:
     row==0x4e0?0x71600:row==0x3e4?0x16c00:row==0x454?0x10500:0x31600;
  const unsigned rank=exchanged?samples[i].exchange_rank:refund==1||refund==2?2:1;
  memcpy(save+0x1c,&(uint16_t){rank==3?2000:1000},2);
  memcpy(a,backup,entry->object.view.size);*m=old;memset(init->heat,0,sizeof(init->heat));
  memcpy(a+0x2f4,&(uint32_t){swing?0x4700:0x101},4);a[0x17c3]=0;
  memcpy(a+0x16d0,&(uint32_t){0x04200102},4);memcpy(a+0x16d4,&(uint32_t){samples[i].flags==0x800?0x08000400:0x08000000},4);
  memcpy(a+0x16c4,&(uint32_t){8},4);a[0x17b9]=a[0x17ba]=a[0x17bb]=a[0x17bc]=a[0x17bd]=1;
  if(exchanged){
    memcpy(a+0x2f4,&strike,4);
    memcpy(a+0x16d0,&(uint32_t){row==0x3e4||row==0x454?0x04200402:0x04200002},4);
    memcpy(a+0x16d4,&(uint32_t){row==0x4c0||samples[i].flags==0x800?0x08000400:0x08000000},4);
    a[0x17b9]=a[0x17ba]=a[0x17bc]=a[0x17bd]=2;
    memset(a+0x16e8,0,8);
  }
  a[0x17bf]=a[0x17c1]=0;memset(a+0x17ca,0,2);memset(a+0x54c,0,4);memset(a+0x770,0,4);
  memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x17cc,0,4);memset(a+0x5b4,0,8);
  memcpy(a+0x760,&(float){.25f},4);memcpy(a+0x5a8,&rate,4);memcpy(a+0x54a,&(uint16_t){62},2);
  memcpy(a+0x17ac,&(uint32_t){74},4);memcpy(a+0x17b4,&(uint32_t){12},4);
  gh_actor_motion_call start={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,m,&m->b,word(r.bytes+row),word(r.bytes+row+4),
    0,row==0x3e4||row==0x454?10:row==0x4c0?5:swing?3:2,0,1)&&!gh_actor_motion_call_step_002a8578(&start));
  memcpy(a+0x2f4,&(uint32_t){exchanged?strike:swing?0x14700:0x10101},4);
  memcpy(a+0x430,&(float){samples[i].time},4);memcpy(a+0x444,&rate,4);memcpy(a+0x3a8,&rate,4);
  uint32_t pc=0,draw=0;int ended=0;
  m->sequence_held_weapon=&weapon->view;
  int status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  m->sequence_held_weapon=NULL;
  if(status)fprintf(stderr,"room363 sample %X status%d pc%X\n",row,status,pc);
  CHECK(!status&&!ended&&m->sequence_time==samples[i].time&&death_half(a+0x3ac)==samples[i].flags);
  gh_game_mt expected;
  for(unsigned seed=1;;seed++){
   CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   /* Selector two skips the first CAC8 draw and goes straight to D398. */
   if(!exchanged)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(!refund||refund==3)break;
   if(refund==2){
    if(!(draw&3))continue;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if((draw&31)==3)break;
    continue;
   }
   if(draw&3)continue;
   gh_game_mt peek=expected;CHECK(!gh_game_mt_next_0030f348(&peek,&draw));
   if(!!(draw&3)==(i&1))break;
  }
  const gh_game_mt initial=init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  for(unsigned bad=0;bad<6;bad++){
   const gh_actor_motion original=*m;
   if(!bad)m->original_call.candidate_offset++;
   if(bad==1)m->original_call.release_previous=0;
   if(bad==2)m->sequence_time++;
   if(bad==3)weapon->resource.source.generation++;
   if(bad==4)a[0x3ac]^=1;
   if(bad==5)enemy->timers.room_weapon_handle++;
   CHECK(gh_enemy202_hit_0020a178(&move.damage,enemy,&player->view,rank,&pc)&&!move.damage.phase&&
    pc==0x20a178&&death_half(a+0x54a)==62&&!memcmp(&initial,&init->random,sizeof(initial)));
   *m=original;
   if(bad==3)weapon->resource.source.generation--;
   if(bad==4)a[0x3ac]^=1;
   if(bad==5)enemy->timers.room_weapon_handle--;
  }
  status=gh_enemy202_hit_0020a178(&move.damage,enemy,&player->view,rank,&pc);
  fprintf(stderr,"ROOM363 swing %X rank%u pc%X state%X HP%u MT%u/%u\n",row,rank,pc,word(a+0x2f4),death_half(a+0x54a),init->random.index,expected.index);
  if(refund>=2){
   const int delayed=refund==3;
   CHECK(!status&&move.damage.phase==5&&move.damage.reacted==delayed&&word(a+0x17ac)==62&&
    word(a+0x17b4)==12&&death_half(a+0x54a)==(delayed?50:62)&&word(a+0x2f4)==(delayed?0x101:0xa00)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   /* The other caller is the successful rear-ray selection of
    * 24E524. Supply its handoff as a separate component input. */
   if(delayed)memcpy(a+0x2f4,&(uint32_t){0x01000a00},4);
   gh_enemy202_move denied=move;weapon->resource.source.generation++;
   CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&denied.frontier==0x214de0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   weapon->resource.source.generation--;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"ROOM363 evade %X variant%d pc%X state%X clock%g\n",row,delayed,move.frontier,word(a+0x2f4),m->sequence_time);
   CHECK(!status&&move.original_returned&&m->original_call.complete&&m->motion.offset==word(r.bytes+0xec)&&
    m->sequence_offset==word(r.bytes+0xf0)&&m->sequence_time==(delayed?0:5)&&m->original_call.flags==0x40&&
    word(a+0x2f4)==(delayed?0x1010a00:0x10a00)&&gh_enemy_room363_attached(enemy)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   continue;
  }
  CHECK(!status&&move.damage.phase==5&&move.damage.reacted==!refund&&word(a+0x17ac)==62&&
    word(a+0x17b4)==12&&death_half(a+0x54a)==(refund?62:50)&&word(a+0x2f4)==(refund?0x7000:0x101)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  if(!refund)continue;
  if(rank==3||row==0x3e4){
   CHECK(word(a+0x16e8)==20);
   gh_enemy202_move stale=move;m->original_call.candidate_offset++;
   CHECK(gh_enemy202_move_00208be0(&stale,enemy,&player->view,elf,elf_size)&&
      stale.frontier==0x23e6b0&&!memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
  }
  /* At Move, timer processing has cleared the temporary swing bit. */
  memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
  gh_enemy202_move denied=move;weapon->resource.source.generation++;
  CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&denied.frontier==0x23e6b0&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  weapon->resource.source.generation--;
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(status)fprintf(stderr,"ROOM363 counter %X pc%X stage%u state%X\n",row,move.frontier,move.substate67_stage,word(a+0x2f4));
  CHECK(!status&&move.original_returned&&m->original_call.complete&&m->motion.offset==word(r.bytes+0x3ac)&&
    m->sequence_offset==word(r.bytes+0x3b0)&&m->sequence_time==2&&word(a+0x2f4)==0x17000&&
    (exchanged?gh_enemy_timers_room_weapon(&enemy->timers)==weapon:gh_enemy_room363_attached(enemy))&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* The first SEQ10 starts at frame ten. 23EE44 still draws once
   * for ranks two and three, then returns directly via 16 or the armed 47. */
  memcpy(a+0x430,&(float){10},4);
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_game_mt_next_0030f348(&expected,&draw));
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"ROOM363 counter exit %X pc%X stage%u state%X draw%X\n",row,move.frontier,move.substate67_stage,word(a+0x2f4),draw);
  CHECK(!status&&move.original_returned&&word(a+0x2f4)==((draw&3)?0x4700:0x1600)&&
    word(a+0x2f4)==((i&1)?0x4700:0x1600)&&death_half(a+0x17ca)==30&&
    (exchanged?gh_enemy_timers_room_weapon(&enemy->timers)==weapon:gh_enemy_room363_attached(enemy))&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* Interrupt 21FD50 or 233738 on the registered room weapon and PL00
  * collision. Follow the actual Take, stun, impact and 253E6C draw. */
 if(exchanged)for(unsigned i=0;i<6;i++){
  const unsigned rank=i?3:2;
  *m=old;memcpy(a,backup,entry->object.view.size);
  memset(init->heat,0,sizeof(init->heat));memset(a+0x54c,0,4);
  memcpy(save+0x1c,&(uint16_t){rank==3?2000:1000},2);
  memcpy(a+0x54a,&(uint16_t){286},2);memcpy(a+0x2f4,&(uint32_t){0x51600},4);
  memcpy(a+0x16d0,&(uint32_t){0x04200002},4);memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(a+0x16c4,&(uint32_t){8},4);memset(a+0x16e8,0,8);
  a[0x17b8]=a[0x17b9]=a[0x17ba]=a[0x17bc]=a[0x17bd]=2;a[0x17bb]=1;
  a[0x17bf]=a[0x17c1]=a[0x17c3]=0;memset(a+0x17ca,0,2);memset(a+0x770,0,4);
  memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x17cc,0,4);memset(a+0x5b4,0,8);
  memcpy(a+0x760,&(float){.25f},4);memcpy(a+0x5a8,&rate,4);
  const float sample=!i?20:i==1?18:i==2?26:i==3?16:i==4?32:1;
  if(i==5){
   memcpy(a+0x16d0,&(uint32_t){0x04200802},4);
   memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
  }
  if(i==3||i==4){
   const unsigned row=i==3?0x4a4:0x474;
   gh_actor_motion_call swing={0};
   memcpy(a+0x2f4,&(uint32_t){0x14700},4);
   memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
   memcpy(a+0x16d0,&(uint32_t){0x04200802},4);
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&swing,m,&m->b,word(r.bytes+row),word(r.bytes+row+4),
     0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&swing));
  }
  if(i==2)memcpy(a+0x16d0,&(uint32_t){0x04300002},4);
  memcpy(a+0x430,&sample,4);memcpy(a+0x444,&rate,4);memcpy(a+0x3a8,&rate,4);
  uint32_t pc=0,draw;int ended=0;
  em27_armed_sound sound={0};
  if(i==5){m->b.sound=em27_armed_record_sound;m->b.sound_context=&sound;}
  m->sequence_held_weapon=&weapon->view;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==sample&&death_half(a+0x3ac)==(i==2?0x901:0x900));
  m->sequence_held_weapon=NULL;
  if(i==5)CHECK(sound.calls==2&&sound.swing113==1);
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;
  gh_enemy202_hit_call hit={0};
  weapon->resource.source.generation++;
  CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc)&&pc==0x20a178&&
     !hit.phase&&death_half(a+0x54a)==286&&!memcmp(&expected,&init->random,sizeof(expected)));
  weapon->resource.source.generation--;
  int status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc);
  fprintf(stderr,"TXE amplified rank%u status%d pc%08X phase%u hp%u state%X mt%u/%u\n",
    rank,status,pc,hit.phase,death_half(a+0x54a),word(a+0x2f4),init->random.index,expected.index);
  CHECK(!status&&hit.phase==5&&hit.reacted&&death_half(a+0x54a)==262&&word(a+0x17ac)==286&&
    word(a+0x17b4)==24&&word(a+0x16e8)==20&&word(a+0x2f4)==0x701&&
    !memcmp(&expected,&init->random,sizeof(expected))&&gh_enemy_em27_critical_post(m->b.model));
  m->original_call.candidate_offset++;
  CHECK(!gh_enemy_em27_critical_post(m->b.model));
  m->original_call.candidate_offset--;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(a+0x5b4)==(45u<<(draw&1u))&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  hit.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10&&
    hit.impact.bank==0x58&&hit.impact.index==0x12&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* 2090C4 clears the active attack bit before Move. */
  memcpy(a+0x16d0,&(uint32_t){0x04200002},4);
  gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
  enemy->timers.room_weapon_handle++;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size)&&fall.frontier==0x24c0f0&&
    !fall.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
  enemy->timers.room_weapon_handle--;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&3));
  for(unsigned retry=0;retry<2;retry++){
   status=gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"TXE fall status%d pc%08X phase%u mt%u/%u\n",status,fall.frontier,
     fall.state1_phase,init->random.index,expected.index);
   CHECK(status&&fall.frontier==0x2a8608&&fall.state1_phase==8&&
    m->original_call.complete&&m->motion.offset==word(r.bytes+0x5e0)&&m->sequence_offset==word(r.bytes+0x5e4)&&
    gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(i==5){
   /* Use the issued 5E0 as a component input after the effect wait.
    * A second real Give12 at sample two takes 20DA18's refund. */
   memcpy(a+0x2f4,&(uint32_t){0x10701},4);memcpy(a+0x16d0,&(uint32_t){0x04201802},4);
   memcpy(a+0x16d4,&(uint32_t){0x08000000},4);memset(a+0x54c,0,4);
   memcpy(a+0x430,&(float){2},4);memcpy(a+0x444,&rate,4);memcpy(a+0x3a8,&rate,4);
   m->sequence_held_weapon=&weapon->view;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==2&&death_half(a+0x3ac)==4);
   m->sequence_held_weapon=NULL;
   for(unsigned seed=1;;seed++){
    CHECK(seed<1000);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(!(draw&3))break;
   }
   gh_enemy202_hit_call retake={0};
   status=gh_enemy202_hit_0020a178(&retake,enemy,&player->view,rank,&pc);
   fprintf(stderr,"TXE airborne status%u pc%X phase%u HP%u state%X MT%u/%u\n",
    status,pc,retake.phase,death_half(a+0x54a),word(a+0x2f4),init->random.index,expected.index);
   CHECK(!status&&retake.phase==5&&!retake.reacted&&word(a+0x2f4)==0x901&&
     word(a+0x17ac)==262&&death_half(a+0x54a)==262&&word(a+0x17b4)==12&&
     !memcmp(&init->random,&expected,sizeof(expected)));
   memcpy(a+0x16d0,&(uint32_t){0x04200802},4);
   CHECK(gh_enemy_em27_fall_recovery_post(enemy,&player->view));
   gh_enemy202_move air={.stage=8,.dispatch_pc=0x24c0f0};
   weapon->resource.source.generation++;
   CHECK(gh_enemy202_move_00208be0(&air,enemy,&player->view,elf,elf_size)&&air.frontier==0x24c0f0&&
     !air.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
   weapon->resource.source.generation--;
   m->b.sound=NULL;
   for(unsigned retry=0;retry<2;retry++){
    status=gh_enemy202_move_00208be0(&air,enemy,&player->view,elf,elf_size);
    fprintf(stderr,"TXE lift status%u pc%X phase%u MT%u/%u\n",status,air.frontier,
       air.state1_phase,init->random.index,expected.index);
    CHECK(status&&air.frontier==0x2cba48&&air.pending_ai_pc==0x2557f8&&
     !a[0x17c3]&&m->motion.offset==word(r.bytes+0x5d0)&&m->sequence_offset==word(r.bytes+0x5d4)&&
     m->original_call.complete&&gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
 }
 /* The same registered MD0 is interrupted on 4C0, in recoil, on
  * the way down and during the SEQ208 rise. Timers may advance
  * before Move, but cannot authorize a different weapon or sample. */
 if(exchanged)for(unsigned i=0;i<4;i++){
  static const struct {unsigned row,frame,blend,seq,state,behavior;} cases[]={
    {0x2e8,2,2,0,0x10101,0x04200882},{0x7a4,0,10,0x208,0x10d01,0x04200882},
    {0x5e0,2,5,4,0x10701,0x04201882},{0x4c0,8,5,0,0x31600,0x04200802}};
  const unsigned row=cases[i].row;
  *m=old;memcpy(a,backup,entry->object.view.size);memset(init->heat,0,sizeof(init->heat));
  memcpy(save+0x1c,&(uint16_t){2000},2);
  memcpy(a+0x54a,&(uint16_t){142},2);memset(a+0x54c,0,4);
  memcpy(a+0x16d0,&cases[i].behavior,4);memcpy(a+0x16d4,&(uint32_t){i==3?0x08000400:0x08000000},4);
  memcpy(a+0x16c4,&(uint32_t){8},4);memcpy(a+0x16e8,&(uint32_t){20},4);
  memcpy(a+0x16ec,&(uint32_t){150},4);
  a[0x17b8]=a[0x17b9]=a[0x17ba]=a[0x17bc]=a[0x17bd]=2;a[0x17bb]=1;
  a[0x17bf]=a[0x17c1]=a[0x17c3]=0;memset(a+0x17ca,0,2);memset(a+0x770,0,4);
  memset(a+0x1734,0,4);memset(a+0x1740,0,4);memset(a+0x5b4,0,8);
  memcpy(a+0x17cc,&(float){i==3?0:135},4);
  memcpy(a+0x760,&(float){.25f},4);memcpy(a+0x5a8,&rate,4);
  memcpy(a+0x17ac,&(uint32_t){154},4);memcpy(a+0x17b4,&(uint32_t){12},4);
  gh_actor_motion_call start={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,m,&m->b,word(r.bytes+row),word(r.bytes+row+4),
    0,cases[i].blend,0,1)&&!gh_actor_motion_call_step_002a8578(&start));
  memcpy(a+0x2f4,&cases[i].state,4);memcpy(a+0x430,&(float){cases[i].frame},4);
  memcpy(a+0x444,&rate,4);memcpy(a+0x3a8,&rate,4);
  uint32_t pc=0;int ended=0;
  m->sequence_held_weapon=&weapon->view;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==cases[i].frame&&death_half(a+0x3ac)==cases[i].seq);
  m->sequence_held_weapon=NULL;
  gh_game_mt_seed_0030f2b0(&init->random,7);gh_game_mt expected=init->random;
  gh_enemy202_hit_call hit={0};
  for(unsigned bad=0;bad<(i==3?2u:3u);bad++){
   if(!bad)weapon->resource.source.generation++;
   if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)memset(a+0x16ec,0,4);
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x20a178&&
      !hit.phase&&death_half(a+0x54a)==142&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!bad)weapon->resource.source.generation--;
   if(bad==1)m->original_call.candidate_offset--;
   if(bad==2)memcpy(a+0x16ec,&(uint32_t){150},4);
  }
  int status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
  fprintf(stderr,"TXE stun %X status%d pc%X phase%u HP%u state%X MT%u/%u\n",row,
    status,pc,hit.phase,death_half(a+0x54a),word(a+0x2f4),init->random.index,expected.index);
  CHECK(!status&&hit.phase==5&&word(a+0x17ac)==142&&death_half(a+0x54a)==130&&word(a+0x17b4)==12&&
    word(a+0x2f4)==(i==3?0x101u:i==2?0x10701u:0x701u));
  uint32_t draw;
  const unsigned draws=i==1?2:i==3?3:0;
  for(unsigned n=0;n<draws;n++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  if(i==3)memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
  if(i!=2){
    CHECK(gh_enemy_em27_room363_kick_post(enemy,a,&player->view));
    weapon->resource.source.generation++;
    CHECK(!gh_enemy_em27_room363_kick_post(enemy,a,&player->view));
    weapon->resource.source.generation--;
  }
 }
 *m=old;memcpy(a,backup,entry->object.view.size);free(backup);entry->b.save=saved;enemy->b.canonical_rate=old_rate;
 init->enemies[0x518]=ambient;init->random=rng;memcpy(init->heat,heat,sizeof(heat));init->active_camera=active;init->camera=camera_state;
 puts("PASS room363 swing and front retake, second swing and 3E4 recovery, rank-two and rank-three refunds, armed 3AC without a draw and both exits");return 0;
}
