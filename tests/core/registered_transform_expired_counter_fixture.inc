/* Actual retained PL00 Give7/4 and registered own220, before20AF18.
 * The expired original arm does not read a motion number or need geometry. */
static void transform_expired_counter_checks(gh_enemy_entry *e,gh_enemy_devil_finish *finish,
 const gh_title_player_view *player,const uint8_t *thresholds)
{
 gh_game_init_state *init=e->b.init,*initial=malloc(sizeof(*initial));TM_CHECK(initial);*initial=*init;
 uint8_t *a=e->object.view.bytes,original[GH_EM202_BYTES],saved_player[GH_TITLE_PLAYER_BYTES];
 memcpy(original,a,sizeof(original));memcpy(saved_player,player->bytes,sizeof(saved_player));
 const gh_object_view resource=e->resource;const gh_boot_work work=*e->b.work;
 uint8_t saved_save[GH_CORE_SAVE_BYTES];memcpy(saved_save,e->b.save.bytes,sizeof(saved_save));
 static const uint32_t states[]={0x1500,0x11500,0x16b00,0x400,0x10001,0x16900,0x02016900,0x01016900};
 for(unsigned rank=1;rank<=5;rank++)
 for(unsigned pose=0;pose<sizeof(states)/sizeof(states[0]);++pose)
 for(unsigned timer=0;timer<3;++timer)for(unsigned negative=0;negative<10;++negative){
  memcpy(a,original,sizeof(original));memcpy(player->bytes,saved_player,sizeof(saved_player));
  *init=*initial;e->resource=resource;*e->b.work=work;memcpy(e->b.save.bytes,saved_save,sizeof(saved_save));
  tf_put(a+0x548,0x0060014a);tf_put(a+0x2f4,states[pose]);
  tf_put(a+0x16d0,0x04202502);tf_put(a+0x16d4,0x08100000);
  tf_put(a+0x54c,0);tf_put(a+0x770,0);tf_put(a+0x1740,0);tf_put(a+0x1734,0);tf_put(a+0x17cc,0);
  const uint32_t remaining=timer==2?0xbebb64a0u:timer?0xbf6f46f0u:0;
  tf_put(a+0x173c,remaining);tf_put(a+0x760,0x3bebe000);tf_put(a+0x17ac,96);
  tf_put(a+0x17a4,13);tf_put(a+0x17a8,17);tf_put(a+0x5b4,0);tf_put(a+0x5b8,0);
  a[0x17b9]=3;a[0x17ba]=0;a[0x17bb]=1;a[0x17bc]=0;a[0x17bd]=1;a[0x17bf]=0;
  a[0x17c1]=1;memset(a+0x3ac,0,2);memset(a+0x17ca,0,2);
  tf_put(player->bytes+0x548,0x00020064);tf_put(player->bytes+0x2f4,0x10b00);
  tf_put(player->bytes+0x5fc,0);tf_put(player->bytes+0x15f4,0x520);
  memcpy(player->alias_f0,e->object.view.alias_f0,16);
  tf_put(init->heat,0x42f00000);tf_put(init->heat+4,0);tf_put(init->heat+8,0);init->heat[0x10]=0;
  gh_game_mt_seed_0030f2b0(&init->random,19);gh_game_mt expected=init->random;
  if(negative==1){tf_put(a+0x173c,0x3f800000);if(rank<3&&(pose==5||pose==7))continue;}
  if(negative==2)tf_put(a+0x760,0x3fc90fdb);
  if(negative==3)tf_put(a+0x16d4,word(a+0x16d4)|0x2000u);
  if(negative==4)init->heat[0x10]=1;
  if(negative==5)memcpy(a+0x3ac,&(uint16_t){0x100},2);
  if(negative==6)e->resource.source.generation++;
  if(negative==7)tf_put(a+0x770,0x3f800000);
  if(negative==8)tf_put(a+0x1734,0x3f800000);
  if(negative==9)tf_put(a+0x173c,0x7fc00000);
  uint8_t before[GH_EM202_BYTES],heat[sizeof(init->heat)],manager[sizeof(init->enemies)];
  memcpy(before,a,sizeof(before));memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  const gh_actor_motion_status result=gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,player,rank,&pc);
  if(negative){
   TM_CHECK(result&&!call.phase&&!memcmp(a,before,sizeof(before))&&
    !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(heat,init->heat,sizeof(heat))&&
    !memcmp(manager,init->enemies,sizeof(manager)));
   continue;
  }
  TM_CHECK(!result&&!pc&&call.reacted&&call.phase==5&&word(a+0x2f4)==0x6f00&&
   death_half(a+0x54a)==96&&word(a+0x17ac)==96&&word(a+0x17b4)==4&&
   word(a+0x17a4)==17&&word(a+0x17a8)==21&&word(a+0x173c)==remaining&&
   !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(manager,init->enemies,sizeof(manager)));
  uint8_t completed[GH_EM202_BYTES];memcpy(completed,a,sizeof(completed));memcpy(heat,init->heat,sizeof(heat));
  for(unsigned retry=0;retry<2;++retry)TM_CHECK(!gh_enemy_devil_hit_0020a178(&call,e,&finish->hitareas,NULL,player,rank,&pc)&&
   !memcmp(completed,a,sizeof(completed))&&!memcmp(heat,init->heat,sizeof(heat))&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  uint32_t draw;for(unsigned i=0;i<3;++i)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  TM_CHECK(!gh_enemy_devil_take_post_00208be0(&call,e,&finish->hitareas,player,thresholds,&pc)&&
   call.phase==10&&word(a+0x2f4)==0x6f00&&death_half(a+0x54a)==96&&
   !memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(manager,init->enemies,sizeof(manager)));
 }
 memcpy(a,original,sizeof(original));memcpy(player->bytes,saved_player,sizeof(saved_player));
 e->resource=resource;*e->b.work=work;*init=*initial;memcpy(e->b.save.bytes,saved_save,sizeof(saved_save));free(initial);
 puts("PASS own220 expired behavior2000 Give7: eight poses, five ranks, zero/negative timer, restore HP/6F, no TakeMT or wall, full post+3MT, retry and nine prepublication refusals");
}
