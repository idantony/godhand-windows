#ifndef GH_REGISTERED_HEAT_SQUARE_FIXTURE
#define GH_REGISTERED_HEAT_SQUARE_FIXTURE
/* Real exchanged factory owned by the surrounding Give12 fixture. */
static int check_registered_em27_heat_square(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const uint8_t *base,size_t bytes,unsigned ordinary)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;
 gh_game_init_state *init=enemy->entry.b.init;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const unsigned powers[]={3,4,6};uint32_t pc=0;
 if(ordinary){
  const uint8_t *node,*center;gh_collision_pair_shape shape;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float position[3],matrix[16]={0};memcpy(position,center,12);position[1]-=.75f;
  for(unsigned i=0;i<4;i++)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,position,12);memcpy(player->view.alias_f0,position,12);memset(p+0x100,0,12);
  memcpy(p+0x3ac,&(uint16_t){2},2);memcpy(p+0x1610,&(float){1},4);
 }

 for(unsigned trial=0;trial<(ordinary?6u:12u);trial++){
  const unsigned skill=trial%3,scaled=(trial/3)%2,mode=ordinary?word(base+0x16c4):(trial/6?2:0);
  const unsigned power=powers[skill],program=skill==2?10:100;
  const uint16_t previous=skill==0?322:skill==1?298:74;
  const unsigned damage=scaled?(power*3+1)/2:power*2;
  memcpy(e,base,bytes);memcpy(e+0x54a,&previous,2);e[0x622]=(uint8_t)scaled;
  memcpy(e+0x2f4,&(uint32_t){0x10700},4);memcpy(e+0x16c4,&(uint32_t){mode},4);
  memcpy(e+0x16d0,&(uint32_t){0x04200102},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memset(e+0x54c,0,4);memset(e+0x3ac,0,2);memset(e+0x17ca,0,2);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memset(e+0x5b4,0,8);memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
  if(!ordinary)e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;
  e[0x17bb]=1;e[0x17bf]=e[0x17c1]=0;
  init->heat[0x10]=1;memset(init->heat+4,0,4);memset(init->enemies+0x514,0,4);
  memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memcpy(p+0x5e8,&(uint32_t){skill==2?5:4},4);
  memset(p+0x5fc,0,4);memcpy(p+0x15f4,&(uint32_t){0x510},4);
  for(unsigned i=0;i<2;i++){
   memcpy(p+0x1660+4*i,&(uint32_t){1},4);memcpy(p+0x1668+4*i,&power,4);
   memcpy(p+0x1670+4*i,&(uint32_t){7},4);memset(p+0x1678+4*i,0,4);
   memcpy(p+0x1680+2*i,&(uint16_t){program},2);
  }
  CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
   !gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==power&&death_half(body->bytes+0x44)==program);
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  fprintf(stderr,"EM27 Heat combo power%u status%u pc%08X phase%u HP%u reaction%08X\n",power,status,pc,call.phase,death_half(e+0x54a),word(e+0x2f4));
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(e+0x54a)==previous-damage&&
   word(e+0x17ac)==previous&&word(e+0x17b4)==power&&word(e+0x2f4)==1);
  const gh_game_mt after_take=init->random;
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!memcmp(&after_take,&init->random,sizeof(after_take)));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==(ordinary?10u:8u)&&
   word(e+0x5b8)==0x42b40000u&&!memcmp(&after_take,&init->random,sizeof(after_take)));
  const gh_object_view resource=enemy->entry.resource;const gh_actor_motion_bindings motion=enemy->motion.motion.b;
  uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
  for(unsigned bad=0;bad<(ordinary?12u:10u);bad++){
   if(bad==0)enemy->entry.published=0;
   if(bad==1)enemy->entry.resource.source.generation++;
   if(bad==2)enemy->motion.motion.b.resource=NULL;
   if(bad==3){if(ordinary)memcpy(e+0x17b4,&(uint32_t){power+1},4);else e[0x17bd]=1;}
   if(bad==4)body->bytes[0x60]=1;
   if(bad==5)body->bytes[0x44]++;
   if(bad==6)e[0x54a]++;
   if(bad==7)memcpy(p+0x15f4,&(uint32_t){0},4);
   if(bad==8){if(ordinary)memcpy(e+0x17ac,&(uint32_t){previous+1},4);else memcpy(e+0x16c4,&(uint32_t){8},4);}
   if(bad==10)memcpy(e+0x3ac,&(uint16_t){0x100},2);
   if(bad==11)enemy->timers.room_weapon_handle=1;
   gh_title_player_view clone=player->view;call.phase=9;
   const gh_actor_motion_status denied=gh_enemy202_impact_00271810(&call,enemy,bad==9?&clone:&player->view,&pc);
   if(!denied||call.phase!=9||memcmp(&after_take,&init->random,sizeof(after_take)))fprintf(stderr,"Heat post negative ordinary%u bad%u status%u pc%08X phase%u MT%u/%u\n",ordinary,bad,denied,pc,call.phase,after_take.index,init->random.index);
   CHECK(denied&&call.phase==9&&!memcmp(&after_take,&init->random,sizeof(after_take)));
   enemy->entry.published=1;enemy->entry.resource=resource;enemy->motion.motion.b=motion;
   if(ordinary){memset(e+0x3ac,0,2);enemy->timers.room_weapon_handle=0;}
   memcpy(body->bytes,published,sizeof(published));e[0x17bd]=ordinary?base[0x17bd]:2;
   memcpy(e+0x17b4,&power,4);memcpy(e+0x17ac,&(uint32_t){previous},4);
   memcpy(e+0x54a,&(uint16_t){previous-damage},2);memcpy(p+0x15f4,&(uint32_t){0x510},4);
   memcpy(e+0x16c4,&(uint32_t){mode},4);
  }
  /* effect1/2 are not published Give7 cursors; a fresh phase9 must
   * authenticate the same ordinary effect0. Completed10 stays idempotent. */
  for(unsigned effect=1;effect<=2;effect++){
   call.phase=9;call.effect=(uint8_t)effect;
   CHECK(gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==9&&
    !memcmp(&after_take,&init->random,sizeof(after_take)));
  }
  call.effect=0;call.phase=8;
  CHECK(gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==8&&
   !memcmp(&after_take,&init->random,sizeof(after_take)));
  gh_game_mt expected=after_take;uint32_t draw;
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  call.phase=9;CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&
   call.phase==10&&call.impact.bank==0&&call.impact.index==0x40&&!call.impact.heat_after_critical&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 puts(ordinary?"PASS registered default EM03 Heat Square real collision ->Take/stun/CORE40+121: 6 power/multiplier cases, exact3MT, reentry and72 source/ledger/SEQ/borrow refusals":
      "PASS real exchanged EM27 active Heat combo7/3/100,7/4/100,7/6/10 collision ->Take/stun/CORE40+121: exact3 impact MT, completed retry,mode0/2 and both original622 multipliers,120 source/ledger plus36 cursor/phase refusals");return 0;
}

#endif
