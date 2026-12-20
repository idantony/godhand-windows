#ifndef GH_REGISTERED_HEAT_EXHAUSTION_FIXTURE
#define GH_REGISTERED_HEAT_EXHAUSTION_FIXTURE
/* Same real factory and production collision as the neighboring combo matrix. */
static int check_registered_heat_exhaustion(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const uint8_t *base,size_t bytes,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation,const gh_effect_create_bindings *fx,unsigned ordinary)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_game_init_state *init=enemy->entry.b.init;
 gh_hitarea_object *body=&enemy->hitareas.units[0];const gh_object_view resource=enemy->entry.resource;
 const uint32_t states[]={0x10001,0x11500,0x14b00,0x10001,0x11500,0x14b00,0x10001};uint32_t pc=0;
 for(unsigned trial=0;trial<(ordinary?7u:6u);trial++){
  const uint16_t hp=trial==5?6:(ordinary&&trial==6?60:206);memcpy(e,base,bytes);
  memcpy(e+0x54a,&hp,2);memcpy(e+0x2f4,&states[ordinary?trial:trial%3],4);memcpy(e+0x16c4,&(uint32_t){ordinary?0:(trial/3?0:2)},4);
  memset(e+0x3ac,0,2);memset(e+0x54c,0,4);memset(e+0x17ca,0,2);memset(e+0x770,0,4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x5b4,0,8);
  memcpy(e+0x16d0,&(uint32_t){0x04200002u|(init->enemies[0x518]?0x100u:0u)},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
  e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;e[0x17bb]=1;e[0x17bf]=0;
  if(ordinary&&trial==6){
   memcpy(e+0x16d0,&(uint32_t){0x04200102},4);
   e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  }
  init->heat[0x10]=0;memset(init->heat+4,0,4);memset(init->enemies+0x514,0,4);
  memcpy(p+0x3ac,&(uint16_t){1},2);memcpy(p+0x1610,&(float){1},4);
  memset(p+0x698,0,4);memcpy(p+0x5e8,&(uint32_t){13},4);memcpy(p+0x2f4,&(uint32_t){0x00010900},4);memcpy(p+0x15f4,&(uint32_t){0x10},4);p[0x1684]=1;memset(p+0x5fc,0,4);
  for(unsigned i=0;i<2;i++){
   memcpy(p+0x1660+4*i,&(uint32_t){0x17},4);memcpy(p+0x1668+4*i,&(uint32_t){5},4);
   memcpy(p+0x1670+4*i,&(uint32_t){0x2a},4);memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&(uint16_t){10},2);
  }
  const uint8_t *node,*center;gh_collision_pair_shape shape;
  CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
  float xyz[3],matrix[16]={0};memcpy(xyz,center,12);
  for(unsigned i=0;i<4;i++)matrix[i*5]=1;
  memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
  if(opacity){float origin[3];memcpy(origin,xyz,12);origin[2]-=.5f;
   memcpy(enemy->entry.object.view.alias_f0,origin,12);memset(e+0x104,0,4);}
  CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
  const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==0x2a&&word(body->bytes+0x4c)==5&&death_half(body->bytes+0x44)==10&&word(body->bytes+0x60)==3);
  uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));const gh_game_mt initial=init->random;
  for(unsigned bad=0;bad<8;bad++){
   if(bad==0)enemy->entry.published=0;if(bad==1)enemy->entry.resource.source.generation++;
   if(bad==2)body->bytes[0x44]++;if(bad==3)body->bytes[0x60]=1;
   if(bad==4)p[0x1684]=0;if(bad==5)memcpy(e+0x54a,&(uint16_t){5},2);
   if(bad==6){if(ordinary)enemy->motion.motion.b.borrowed_resource_handle=1;else memcpy(e+0x16c4,&(uint32_t){8},4);}
   gh_title_player_view clone=player->view;uint8_t before[GH_EM202_BYTES];memcpy(before,e,bytes);
   gh_enemy202_hit_call denied={0};CHECK(gh_enemy202_hit_0020a178(&denied,enemy,bad==7?&clone:&player->view,1,&pc)&&
    !memcmp(before,e,bytes)&&!memcmp(&initial,&init->random,sizeof(initial))&&!word(init->heat+4));
   enemy->entry.published=1;enemy->entry.resource=resource;if(ordinary)enemy->motion.motion.b.borrowed_resource_handle=0;memcpy(body->bytes,published,sizeof(published));p[0x1684]=1;
   memcpy(e+0x54a,&hp,2);memcpy(e+0x16c4,&(uint32_t){ordinary?0:(trial/3?0:2)},4);
  }
  gh_game_mt take_expected=initial;uint32_t take_draw;
  if(ordinary&&trial==6)CHECK(!gh_game_mt_next_0030f348(&take_expected,&take_draw));
  gh_enemy202_hit_call call={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  fprintf(stderr,"EM27 exhaustion trial%u status%u pc%08X phase%u hp%u state%08X MT%u/%u\n",trial,status,pc,call.phase,death_half(e+0x54a),word(e+0x2f4),initial.index,init->random.index);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&call.effect==0x2a&&word(e+0x2f4)==0x101&&
   death_half(e+0x54a)==hp-5&&word(e+0x17b4)==5&&word(e+0x17ac)==hp&&!word(init->heat+4)&&
   !memcmp(&take_expected,&init->random,sizeof(take_expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&!memcmp(&take_expected,&init->random,sizeof(take_expected)));
  gh_game_mt expected=take_expected;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=(ordinary?15u:12u)<<(draw&1u);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));call.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&call.impact.bank==0x58&&
   call.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(gh_enemy_heat_exhaustion_post(enemy,e,&player->view));
  if(opacity&&(trial==0||trial==5)){
   unsigned ticks=0;
   for(;ticks<200;ticks++){
    gh_enemy202_move move={.dispatch_pc=0x24c0f0,.opacity=opacity,.navigation=navigation,.impact_bindings=*fx};
    CHECK(!gh_enemy202_move_bind_player_aux_698(&move,NULL));move.stage=8;
    gh_actor_motion_status step=gh_enemy202_move_00208be0(&move,enemy,&player->view,enemy->entry.b.boot_elf,enemy->entry.b.boot_elf_bytes);
    if(step)fprintf(stderr,"EM27 exhaustion Move trial%u tick%u pc%08X state%08X phase%u handler%u\n",trial,ticks,move.frontier,word(e+0x2f4),move.state1_phase,move.substate67_stage);
    CHECK(!step&&move.original_returned);
    if(death_half(e+0x2f4)!=0x101)break;
   }
   CHECK(ticks<200);
  }
 }
 puts(ordinary?"PASS real registered default203 exhaustion Give2A/5: seven collision cases including actual HP60/state0001 phase1/selectors1,56 source/resource/ledger/lethal refusals, exact original selector1 Take1MT and selector2 Take0MT/stun/impact MT":
 "PASS real exchanged EM27 exhaustion Give2A/5 published collision across mode0/2 and reaction/attack states, HP6 boundary, no Take MT/Heat gain, exact stun+XYZ4MT,48 source/ledger/lethal guards");return 0;
}

static int check_registered_em27_exhaustion(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_hitarea_object give[5],gh_hitarea_frame *ledger,const gh_hitarea_frame_bindings *lb,
 const uint8_t *base,size_t bytes,const gh_object_opacity_environment *opacity,
 const gh_scene_nearcheck *navigation,const gh_effect_create_bindings *fx)
{
 return check_registered_heat_exhaustion(enemy,player,give,ledger,lb,base,bytes,opacity,navigation,fx,0);
}

#endif
