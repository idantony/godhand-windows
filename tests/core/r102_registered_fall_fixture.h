/* Real factory/ledger recipient from r102_amplified_fixture.h. No game replay. */
static int check_r102_registered_fall_entry(gh_enemy_actor *enemy,
 gh_game_title_player *player,const uint8_t *elf,size_t elf_size,const gh_bundle *room_bundle)
{
 uint8_t *p=enemy->entry.object.view.bytes;
 gh_actor_motion *motion=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_game_mt random=enemy->entry.b.init->random;
 CHECK(word(p+0x2f4)==0x701&&word(p+0x17b4)==24&&
   gh_enemy_em0a_triangle_take(enemy,p));
 const uint32_t initial_hp=death_half(p+0x54a);
 for(unsigned bad=0;bad<4;++bad){
  const gh_actor_motion_bindings saved=motion->b;
  if(bad==0)p[0x17c3]=1;
  if(bad==1)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(bad==2)motion->b.resource_bytes--;
  if(bad==3)memcpy(p+0x17b4,&(uint32_t){23},4);
  gh_enemy202_move move={.stage=8};
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
    move.frontier==0x24c0f0&&!move.state1_phase);
  motion->b=saved;p[0x17c3]=0;
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);
  memcpy(p+0x17b4,&(uint32_t){24},4);
  CHECK(death_half(p+0x54a)==initial_hp&&
    !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 }
 gh_enemy202_move move={.stage=8};
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 fprintf(stderr,"R102_FALL_ENTRY status%u pc%08X phase%u row%zX bound%u complete%u\n",
   status,move.frontier,move.state1_phase,(size_t)move.reaction_resource_offset,motion->bound,motion->complete);
 /* Deliberately no effect storage: verify the complete original bind before
  * stopping at its real next service, rather than inventing effect success. */
 CHECK(status&&move.frontier==0x2a8608&&move.state1_phase==8&&
   move.pending_ai_pc==0x253de8&&move.reaction_resource_offset==0xabc&&
   motion->bound&&motion->complete&&motion->sequence_valid&&
   motion->motion.bytes==enemy->entry.resource.bytes&&
   motion->motion.offset==word(enemy->entry.resource.bytes+0xabc)&&
   motion->sequence_offset==word(enemy->entry.resource.bytes+0xac0)&&
   death_half(p+0x54a)==initial_hp&&
   !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
   move.frontier==0x2a8608&&move.state1_phase==8&&
   death_half(p+0x54a)==initial_hp&&
   !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
 /* Explicit suffix component inputs on the real bound ABC/AC0 motion, not
  * a gameplay replay. Preserve the caller's actor, owner, motion and stream. */
 gh_boot_work *work=enemy->entry.b.work;
 const gh_boot_work saved_work=*work;
 const gh_actor_motion saved_motion=*motion;
 const size_t actor_bytes=enemy->entry.object.view.size,player_bytes=player->view.size;
 uint8_t *saved_actor=malloc(actor_bytes),*saved_player=malloc(player_bytes);
 uint8_t *saved_body=malloc(body->size);
 CHECK(saved_actor&&saved_player&&saved_body);
 memcpy(saved_actor,p,actor_bytes);memcpy(saved_player,player->view.bytes,player_bytes);
 memcpy(saved_body,body->bytes,body->size);
 uint8_t saved_heat[sizeof(enemy->entry.b.init->heat)];
 memcpy(saved_heat,enemy->entry.b.init->heat,sizeof(saved_heat));
 CHECK(saved_work.room!=0x700&&saved_work.room!=0x200&&saved_work.room!=0x204);

 /* Both the ended clip and SEQ10 reach this selector. A wait suppresses
  * transformation once, even with the transform bit and a camera retry. */
 uint8_t *wait=&enemy->entry.b.init->enemies[0x53e];const uint8_t saved_wait=*wait;
 for(unsigned test=0;test<5;++test){
  memcpy(p,saved_actor,actor_bytes);*motion=saved_motion;
  p[0x2f6]=1;memset(p+0x54a,0,2);memcpy(p+0x17b4,&(uint32_t){12},4);
  memcpy(p+0x16d0,&(uint32_t){test==1?0x04200302:0x04200102},4);
  memcpy(p+0x16d4,&(uint32_t){test==2?0x08100000:0x08000000},4);
  if(test==3)memcpy(p+0x1644,&(uint32_t){0x800000},4);
  *wait=test==4?0:6;
  gh_enemy202_move landing={.stage=8,.dispatch_pc=0x24c0f0,
    .pending_ai_pc=0x253de8,.state1_phase=13};
  for(unsigned retry=0;retry<3;++retry){
   CHECK(gh_enemy202_move_00208be0(&landing,enemy,&player->view,elf,elf_size)&&
     landing.frontier==0x26ef60&&landing.state1_phase==14&&
     word(p+0x2f4)==(test==2?0x202u:test==3?0x302u:0x102u)&&
     *wait==(test==4?0:test<2?5:6)&&!landing.pending_transform_resource&&
     !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
  }
 }
 *wait=saved_wait;

 /* 274E98 precedes 274150 and its 1734 early return. In 0200/0204 only
  * nonpositive 1734 needs the unavailable AT query. Neither retry chooses
  * an action, advances MT, changes HP, or consumes the retained power12. */
 const struct {int16_t room;float timer;uint32_t frontier;} at_cases[]={
  {0x700,0,0x2c2638},{0x700,1,0x2c2638},
  {0x200,0,0x2c2490},{0x204,0,0x2c2490},
  {0x200,-1,0x2c2490},{0x204,-1,0x2c2490}
 };
 for(unsigned test=0;test<sizeof(at_cases)/sizeof(at_cases[0]);++test){
  memcpy(p,saved_actor,actor_bytes);memcpy(player->view.bytes,saved_player,player_bytes);
  memcpy(body->bytes,saved_body,body->size);*motion=saved_motion;*work=saved_work;
  enemy->entry.b.init->random=random;work->room=at_cases[test].room;
  p[0x2f6]=1;memset(body->bytes+0x4c,0,4);
  memcpy(p+0x17b4,&(uint32_t){12},4);memcpy(p+0x1734,&at_cases[test].timer,4);
  gh_enemy202_move tail={.stage=8,.dispatch_pc=0x24c0f0,
    .pending_ai_pc=0x253de8,.state1_phase=15};
  uint8_t *expected=malloc(actor_bytes);CHECK(expected);memcpy(expected,p,actor_bytes);
  for(unsigned retry=0;retry<2;++retry)
   CHECK(gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size)&&
     tail.frontier==at_cases[test].frontier&&tail.state1_phase==15&&
     !memcmp(expected,p,actor_bytes)&&!memcmp(motion,&saved_motion,sizeof(*motion))&&
     !memcmp(player->view.bytes,saved_player,player_bytes)&&
     !memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
  free(expected);
 }

 /* Drive the same pending landing with a controlled live cylinder.
  * Jump beats a positive override. Hazard sets that override before the
  * normal draw. Neither path may re-enter the query on opacity retry. */
 for (unsigned jump = 0; jump < 2; jump++) {
   memcpy(p, saved_actor, actor_bytes);
   memcpy(player->view.bytes, saved_player, player_bytes);
   memcpy(body->bytes, saved_body, body->size);
   *motion = saved_motion;
   *work = saved_work;
   enemy->entry.b.init->random = random;
   work->room = jump ? 0x700 : 0x204;
   p[0x2f6] = 1;
   p[0x17c1] = 1;
   memset(body->bytes + 0x4c, 0, 4);
   memcpy(p + 0x17b4, &(uint32_t){12}, 4);
   memcpy(p + 0x1734, &(float){jump ? 1 : 0}, 4);
   memset(p + 0x17cc, 0, 4);
   memset(p + 0x618, 0, 4);
   gh_enemy202_move tail = {
       .stage = 8, .dispatch_pc = 0x24c0f0, .pending_ai_pc = 0x253de8, .state1_phase = 15};
   gh_scene_at_manager at = {0};
   CHECK(!gh_scene_at_initialize_units_002c0f90(&at, room_bundle, enemy->entry.b.room_heap, work->room, 1));
   CHECK(!gh_enemy202_move_bind_scene_jump(&tail, &at, room_bundle));
   gh_at_native_unit first;
   CHECK(!gh_scene_at_first_unit_002c30c0(&at, &first) && first.bytes && first.size == 0x9c);
   uint8_t *u = first.bytes;
   float origin[3];
   memcpy(origin, enemy->entry.object.view.alias_f0, 12);
   const float shape[] = {origin[1] - 1, 2, 1, origin[0], origin[2]};
   memset(u + 4, 0, 0x30);
   u[5] = 2;
   memcpy(u + 8, shape, sizeof(shape));
   u[0x34] = 1;
   u[0x35] = jump ? 12 : 11;
   memset(u + 0x48, 0, 4);
   memcpy(u + 0x5c, (float[]){5, 6, 7}, 12);
   tail.scene_jump_room.bytes = NULL;
   CHECK(gh_enemy202_move_00208be0(&tail, enemy, &player->view, elf, elf_size) &&
         tail.frontier == (jump ? 0x2c2638u : 0x2c2490u) && tail.state1_phase == 15 &&
         !memcmp(&random, &enemy->entry.b.init->random, sizeof(random)));
   tail.scene_jump_room = *room_bundle;
   float center[3];
   CHECK(!gh_scene_at_center_002c0e78(first, center));
   for (unsigned retry = 0; retry < 2; retry++) {
     CHECK(gh_enemy202_move_00208be0(&tail, enemy, &player->view, elf, elf_size) &&
           tail.frontier == 0x26ef60 && tail.state1_phase == 14);
     CHECK(word(p + 0x2f4) == (jump ? 0x8800u : 0x1401u) && word(p + 0x17b4) == 12);
     CHECK(!memcmp(&random, &enemy->entry.b.init->random, sizeof(random)));
     if (jump)
       CHECK(!memcmp(p + 0x580, center, 12) && word(p + 0x598) == 0x3f800000u &&
             word(p + 0x1734) == 0x3f800000u);
     else
       CHECK(!memcmp(p + 0x6c0, u + 0x5c, 12) && word(p + 0x1734) == 0x43960000u &&
             word(p + 0x54c) == 0x40a00000u);
     memcpy(u + 0x48, &(uint32_t){1}, 4);
   }
   CHECK(!gh_scene_at_units_release(&at));
 }

 /* The original chooser samples once only when 17C1, 17CC<=0 and distance
  * strictly below 6.25 all hold. Obtain both low-two-bit outcomes from MT. */
 uint32_t seeds[2]={0};int found[2]={0};
 for(uint32_t seed=0;seed<1024&&(!found[0]||!found[1]);++seed){
  gh_game_mt candidate;uint32_t draw;
  gh_game_mt_seed_0030f2b0(&candidate,seed);
  CHECK(!gh_game_mt_next_0030f348(&candidate,&draw));
  const unsigned flip=(draw&3u)!=0;
  if(!found[flip]){seeds[flip]=seed;found[flip]=1;}
 }
 CHECK(found[0]&&found[1]);
 const struct {int16_t room;uint8_t close;float distance,timer,override;
   int sample,flip;} choices[]={
  {saved_work.room,0,4,0,0,0,0},
  {saved_work.room,1,6.25f,0,0,0,0},
  {saved_work.room,1,4,1,0,0,0},
  {saved_work.room,1,4,0,1,0,1},
  {saved_work.room,1,4,0,0,1,0},
  {saved_work.room,1,4,0,0,1,1},
  {0x200,1,4,0,1,0,1},{0x204,1,4,0,1,0,1}
 };
 for(unsigned test=0;test<sizeof(choices)/sizeof(choices[0]);++test){
  memcpy(p,saved_actor,actor_bytes);memcpy(player->view.bytes,saved_player,player_bytes);
  memcpy(body->bytes,saved_body,body->size);*motion=saved_motion;*work=saved_work;
  enemy->entry.b.init->random=random;work->room=choices[test].room;
  p[0x2f6]=1;p[0x17c1]=choices[test].close;memset(body->bytes+0x4c,0,4);
  memcpy(p+0x17b4,&(uint32_t){12},4);memset(p+0x54c,0,4);
  memcpy(p+0x618,&choices[test].distance,4);memcpy(p+0x17cc,&choices[test].timer,4);
  memcpy(p+0x1734,&choices[test].override,4);
  gh_game_mt expected_random=random;
  if(choices[test].sample){
   uint32_t draw;gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,seeds[choices[test].flip]);
   expected_random=enemy->entry.b.init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected_random,&draw)&&
     ((draw&3u)!=0)==choices[test].flip);
  }
  gh_enemy202_move tail={.stage=8,.dispatch_pc=0x24c0f0,
    .pending_ai_pc=0x253de8,.state1_phase=15};
  status=gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"MD2_FALL_TAIL case%u room%04X status%u pc%08X phase%u post%u\n",
    test,(unsigned)(uint16_t)work->room,status,tail.frontier,tail.state1_phase,tail.substate67_stage);
  /* No opacity/camera environment is supplied: require its genuine next
   * boundary after the original choice, never an invented tail success. */
  CHECK(status&&tail.frontier==0x26ef60&&tail.state1_phase==14&&
    word(p+0x2f4)==(choices[test].flip?0x1401u:0x0d01u)&&
    word(p+0x54c)==(choices[test].flip?0x40a00000u:0)&&
    word(p+0x17b4)==12&&death_half(p+0x54a)==initial_hp&&
    !memcmp(&expected_random,&enemy->entry.b.init->random,sizeof(expected_random)));
  uint8_t *expected=malloc(actor_bytes);CHECK(expected);memcpy(expected,p,actor_bytes);
  for(unsigned retry=0;retry<2;++retry)
   CHECK(gh_enemy202_move_00208be0(&tail,enemy,&player->view,elf,elf_size)&&
     tail.frontier==0x26ef60&&tail.state1_phase==14&&
     !memcmp(p,expected,actor_bytes)&&
     !memcmp(&expected_random,&enemy->entry.b.init->random,sizeof(expected_random)));
  free(expected);
 }
 memcpy(p,saved_actor,actor_bytes);memcpy(player->view.bytes,saved_player,player_bytes);
 memcpy(body->bytes,saved_body,body->size);*motion=saved_motion;*work=saved_work;
 enemy->entry.b.init->random=random;memcpy(enemy->entry.b.init->heat,saved_heat,sizeof(saved_heat));
 free(saved_actor);free(saved_player);free(saved_body);
 puts("PASS real registered MD2 amplified0701: ABC bind, AT/timer boundaries, original suffix choices and camera retries preserve HP/MT");
 return 0;
}
