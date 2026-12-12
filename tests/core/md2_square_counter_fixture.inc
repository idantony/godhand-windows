/* Use the caller's genuine PL00 Give07 contact, including its ledger.
 * Pose/counter inputs reproduce the two ordinary R100 rank-one routes. */
static int check_md2_square_counter(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned power)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 uint8_t *a=entry->object.view.bytes,*p=player->view.bytes;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *saved=malloc(entry->object.view.size),*pl=malloc(player->view.size);
 CHECK(saved&&pl&&power<=6&&word(body->bytes+0x4c)==power);
 memcpy(saved,a,entry->object.view.size);memcpy(pl,p,player->view.size);
 const gh_actor_motion_bindings original=enemy->motion.motion.b;
 const gh_game_mt random=init->random;
 const uint16_t room=entry->b.work->room;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 for(unsigned test=0;test<6;++test){
  memcpy(a,saved,entry->object.view.size);memcpy(p,pl,player->view.size);
  enemy->motion.motion.b=original;
  const int brace=test==1||test==2;
  entry->b.work->room=test==5?0x104:0x100;
  init->heat[0x10]=0;
  memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memset(p+0x5fc,0,4);
  memcpy(p+0x5e8,&(uint32_t){power==6?13:power==4?4:0},4);
  memcpy(a+0x2f4,&(uint32_t){brace?0x00014b00u:0x00011500u},4);
  memcpy(a+0x548,&(uint32_t){(39u-power)<<16|74u},4);
  memcpy(a+0x16d0,&(uint32_t){brace?0x04a00002u:0x04200002u},4);
  memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
  memset(a+0x3ac,0,2);memset(a+0x17b9,0,10);
  a[0x17bb]=a[0x17bd]=1;a[0x17bf]=10;a[0x1700]=(uint8_t)(test==2);
  memcpy(a+0x17ac,&(uint32_t){39},4);memcpy(a+0x17b4,&power,4);
  memcpy(a+0x760,&(uint32_t){986046976},4);memset(a+0x17cc,0,4);
  memset(a+0x173c,0,4);memset(a+0x1740,0,4);memset(a+0x1734,0,4);
  em0a_recover_cue cue={.model=original.model,.actor=&entry->object.view,.blocked=1};
  enemy->motion.motion.b.sound=em0a_recover_sound;enemy->motion.motion.b.sound_context=&cue;
  if(test==3)enemy->motion.motion.b.resource=NULL;
  if(test==4)++entry->resource.source.generation;
  /* Choose the first seed whose second 20D140 draw selects the counter. */
  gh_game_mt expected;uint32_t draw;
  for(unsigned seed=0;;++seed){
   CHECK(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   if(!(draw&3u))break;
  }
  const gh_game_mt before=init->random;
  gh_enemy202_hit_call hit={.phase=3,.effect=7};uint32_t pc=0;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
  if(test==4)--entry->resource.source.generation;
  if(test==3||test==4){
   CHECK(status&&!cue.calls&&word(a+0x2f4)==0x11500&&death_half(a+0x54a)==39-power);
  }else if(brace){
   CHECK(!status&&hit.reacted&&hit.phase==5&&word(a+0x2f4)==0x14b00&&!cue.calls&&
    death_half(a+0x54a)==39-power&&word(a+0x16fc)==(test==2?0x3e860a92u:0xbe860a92u)&&
    a[0x1700]==test&&!memcmp(&before,&init->random,sizeof(before)));
  }else{
   if(pc!=0x2cba48)fprintf(stderr,"MD2 20D348 power%u test%u status%u pc%X stage%u MT%u calls%u\n",
       power,test,status,pc,hit.phase,init->random.index,cue.calls);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(status&&pc==0x2cba48&&cue.calls==1&&hit.phase==42&&death_half(a+0x54a)==39&&
      word(a+0x2f4)==0x01006900&&a[0x17bf]==11&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&pc==0x2cba48&&cue.calls==2&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   cue.blocked=0;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&cue.calls==3&&!hit.reacted&&
      hit.phase==5&&a[0x17bf]==draw%3&&death_half(a+0x54a)==39&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&cue.calls==3&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 enemy->motion.motion.b=original;entry->b.work->room=room;init->random=random;
 memcpy(init->heat,heat,sizeof(heat));memcpy(p,pl,player->view.size);memcpy(a,saved,entry->object.view.size);
 free(pl);free(saved);
 printf("PASS registered MD2 Give07 power%u, 20D348 four draws, cue retry, brace parity, source rejection\n",power);
 return 0;
}
