/* The caller supplies the real AT0B factory owner and its published Give07.
 * Unlike the standing reaction, 20B960 dispatches before CAC8/D140. */
static int check_registered_airborne_square(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *e=enemy->entry.object.view.bytes;
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;
 unsigned seen[3]={0};
 uint32_t pc=0;
 for(unsigned selector=0;selector<3;selector++)for(unsigned seed=1;seed<=32;seed++){
  static const uint16_t sequence[]={0x34,0x04,0x20};
  memcpy(e+0x2f4,&(uint32_t){0x17500},4);
  memcpy(e+0x3ac,&sequence[seed%3],2);
  memcpy(e+0x548,&(uint32_t){0x004a004a},4);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x17ca,0,2);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x24231100},4);memset(e+0x16d4,0,4);
  e[0x17b8]=(uint8_t)selector;
  e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  memset(init->enemies+0x514,0,4);
  init->heat[0x10]=0;memset(init->heat+4,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  gh_game_mt expected=init->random;uint32_t draw=0;
  if(selector)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const int recover=selector&&(selector==1?draw%6u==0:(draw&3u)==0);
  seen[selector]|=1u<<recover;
  gh_enemy202_hit_call call={0};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(status)fprintf(stderr,"AT0B jump Square selector%u seed%u stage%u status%d pc%08X\n",
                    selector,seed,call.phase,status,pc);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted==!recover&&
        word(e+0x2f4)==(recover?0x901u:0x01000801u)&&death_half(e+0x54a)==(recover?74:71)&&
        word(e+0x17ac)==74&&word(e+0x17b4)==3&&!memcmp(&init->random,&expected,sizeof(expected)));
  if(recover)CHECK(word(e+0x54c)==0x40000000u&&word(e+0x17c4)==UINT32_MAX&&
                    !death_half(e+0x17c8)&&!e[0x1867]);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
        !memcmp(&init->random,&expected,sizeof(expected)));
 }
 CHECK(seen[0]==1&&seen[1]==3&&seen[2]==3);
 /* A resource substitution must not be admitted into the recovery roll. */
 memcpy(e+0x2f4,&(uint32_t){0x17500},4);memset(e+0x54c,0,4);
 memcpy(e+0x3ac,&(uint16_t){0x34},2);memcpy(e+0x54a,&(uint16_t){74},2);
 enemy->motion.motion.b.resource=NULL;
 const gh_game_mt before=init->random;
 gh_enemy202_hit_call bad={0};
 CHECK(gh_enemy202_hit_0020a178(&bad,enemy,&player->view,1,&pc)&&bad.phase<5&&
       !memcmp(&init->random,&before,sizeof(before)));
 enemy->motion.motion.b=motion;
 return 0;
}
