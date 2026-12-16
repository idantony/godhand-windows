/* Published Take boundary observed during the third R103 wave. The two
 * actors, manager, MD2 resource and hit-area owner come from live EMS. */
static int check_r103_ground_charge(gh_enemy_ems *owner,gh_game_init_state *init)
{
 gh_game_title_player *a[2]={0};
 gh_enemy_ems_live live[2]={0};
 for(unsigned i=0;i<2;i++){
  uint32_t handle;
  CHECK(!gh_enemy_manager_get_00290868(init,4+i,&a[i])&&a[i]&&
    !gh_enemy_ems_handle_for_actor(owner,a[i],&handle)&&!gh_enemy_ems_live_at(owner,handle,&live[i])&&
    live[i].enemy202&&gh_effect_registered_em0a_charge_owner(live[i].model,&a[i]->view));
 }
 gh_enemy_actor *enemy=live[0].enemy202;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 CHECK(body->bytes&&body->size>=0x64&&a[0]->view.size>=0x1944);
 uint8_t *p=a[0]->view.bytes,*saved=malloc(a[0]->view.size);
 CHECK(saved);memcpy(saved,p,a[0]->view.size);
 uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 const gh_game_mt old_random=init->random;
 const uint8_t old_heat=init->heat[0x10];
 const uint32_t manager=word(init->enemies+0x514),source_state=word(a[1]->view.bytes+0x2f4);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x01010301},4);
 init->heat[0x10]=0;memset(init->enemies+0x514,0,4);
 memcpy(a[1]->view.bytes+0x2f4,&(uint32_t){0x00031a00},4);
 init->hitarea_native->last_hit_actors[body->index]=&a[1]->view;
 memcpy(body->bytes+0x40,&(uint32_t){UINT32_MAX},4);
 memcpy(body->bytes+0x44,&(uint32_t){0x002f0000},4);
 memcpy(body->bytes+0x4c,&(uint32_t){20},4);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);
 CHECK(gh_enemy_registered_charge_body_take(enemy));
 gh_title_player_view clone=a[1]->view;
 init->hitarea_native->last_hit_actors[body->index]=&clone;
 CHECK(!gh_enemy_registered_charge_body_take(enemy));
 init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
 CHECK(!gh_enemy_registered_charge_body_take(enemy));
 init->hitarea_native->last_hit_actors[body->index]=&a[1]->view;
 for(unsigned i=0;i<2;i++){
  gh_enemy_entry *e=&live[i].enemy202->entry;
  ++e->resource.source.generation;CHECK(!gh_enemy_registered_charge_body_take(enemy));--e->resource.source.generation;
 }
 const unsigned offsets[]={0x40,0x44,0x46,0x4c,0x60};
 for(unsigned i=0;i<5;i++){
  body->bytes[offsets[i]]^=1;CHECK(!gh_enemy_registered_charge_body_take(enemy));body->bytes[offsets[i]]^=1;
 }
 unsigned seen=0;
 for(unsigned seed=1;seed<=64&&seen!=7;seed++){
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  gh_game_mt expected=init->random;uint32_t draw;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const int blocked=!(draw&7)&&(seen&2);
  const int recovered=!(draw&7)&&!blocked;
  memcpy(p,saved,a[0]->view.size);
  memcpy(p+0x548,&(uint32_t){0x00940094},4);memset(p+0x54c,0,4);
  memcpy(p+0x2f4,&(uint32_t){0x00010d01},4);memcpy(p+0x3ac,&(uint16_t){8},2);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  memcpy(p+0x17cc,&(float){blocked?12.0f:0.0f},4);
  p[0x17bc]=0;p[0x17bd]=1;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc);
  if(status)fprintf(stderr,"MD2 charge seed%u phase%u status%d pc%X\n",seed,call.phase,status,pc);
  CHECK(!status&&call.phase==5&&call.effect==0x2f&&call.reacted==!recovered);
  CHECK(word(p+0x17ac)==148&&word(p+0x17b4)==20&&(word(p+0x548)>>16)==(recovered?148u:128u));
  CHECK(word(p+0x2f4)==(recovered?0x1401u:0x1101u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(!recovered)CHECK(!gh_actor_motion_registered_em0a_recoil(&enemy->motion.motion.b));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc)&&
      !memcmp(&expected,&init->random,sizeof(expected))&&(word(p+0x548)>>16)==(recovered?148u:128u));
  if(recovered){
   const gh_actor_motion_bindings *b=&enemy->motion.motion.b;
   p[0x17c3]=1;
   for(unsigned side=0;side<2;side++){
    const size_t row=side?0xb2c:0xb34;
    memcpy(p+0x3ac,&(uint16_t){(uint16_t)(side<<9)},2);
    CHECK(gh_actor_motion_parameters_supported(b,word(b->resource+row),word(b->resource+row+4),0,3,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(b->resource+row),word(b->resource+row+4)+1,0,3,2));
   }
   /* All three mode changes retain 276468's MD2 mirror. */
   const unsigned modes[]={0,0x00020000,0x600};
   const size_t rows[]={0x828,0x830,0x840};
   for(unsigned mode=0;mode<3;++mode){
    memcpy(p+0x2f4,&modes[mode],4);
    const size_t row=rows[mode];
    const uint32_t mot=word(b->resource+row),seq=word(b->resource+row+4);
    CHECK(gh_actor_motion_parameters_supported(b,mot,seq,0,10,2));
    CHECK(!gh_actor_motion_parameters_supported(b,mot,seq+1,0,10,2));
    CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,0,3,2));
    gh_actor_motion_bindings stale=*b;--stale.resource_bytes;
    CHECK(!gh_actor_motion_parameters_supported(&stale,mot,seq,0,10,2));
    p[0x17c3]=0;CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,0,10,2));p[0x17c3]=1;
    if(modes[mode]==0x600){
     CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,1,10,2));
     stale=*b;stale.borrowed_resource_handle=1;
     CHECK(!gh_actor_motion_parameters_supported(&stale,mot,seq,0,10,2));
     p[0x2f6]=1;CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,0,10,2));p[0x2f6]=0;
     p[0x2f7]=1;CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,0,10,2));p[0x2f7]=0;
    }
   }
  }
  seen|=blocked?4u:recovered?2u:1u;
 }
 CHECK(seen==7);
 /* The same charge against an approaching partner is a standing hit.
  * 20A7B8 gates pressure, 431CD0 selects the light MD2 reaction. */
 for(unsigned trial=0;trial<5;++trial){
  memcpy(p,saved,a[0]->view.size);
  memcpy(p+0x548,&(uint32_t){0x00940094},4);memset(p+0x54c,0,4);
  memcpy(p+0x2f4,&(uint32_t){0x00010600},4);memset(p+0x3ac,0,2);
  memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  memset(p+0x17b9,0,4);p[0x17bd]=1;
  memcpy(p+0x16e8,&(uint32_t){15},4);memcpy(p+0x16ec,&(uint32_t){trial==2},4);
  if(trial==3)p[0x17bc]=1;
  if(trial==4)p[0x2f7]=1;
  const unsigned rank=trial==1?2:3;
  const uint32_t pressure=trial?15u:35u;
  const gh_game_mt before=init->random;
  gh_enemy202_hit_call call={0};uint32_t pc=0;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
  if(trial>=3){
   CHECK(status&&pc==0x20a178&&!call.phase&&(word(p+0x548)>>16)==148);
  }else{
   CHECK(!status&&call.phase==5&&call.effect==0x2f&&call.reacted);
   CHECK(word(p+0x17ac)==148&&word(p+0x17b4)==20&&(word(p+0x548)>>16)==128);
   CHECK(word(p+0x2f4)==0x1101u);
   const gh_actor_motion_bindings *b=&enemy->motion.motion.b;
   for(unsigned side=0;side<2;side++){
    size_t row=side?0xaf4:0xafc;
    uint32_t mot=word(b->resource+row),seq=word(b->resource+row+4);
    p[0x17c3]=(uint8_t)side;
    CHECK(gh_actor_motion_parameters_supported(b,mot,seq,0,3,2*side));
    CHECK(!gh_actor_motion_parameters_supported(b,mot,seq+1,0,3,2*side));
    CHECK(!gh_actor_motion_parameters_supported(b,mot,seq,0,3,2*(1-side)));
    gh_actor_motion_bindings stale=*b;--stale.resource_bytes;
    CHECK(!gh_actor_motion_parameters_supported(&stale,mot,seq,0,3,2*side));
   }
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc));
  }
  CHECK(word(p+0x16e8)==pressure&&!memcmp(&before,&init->random,sizeof(before)));
 }
 memcpy(p,saved,a[0]->view.size);free(saved);
 memcpy(body->bytes,packet,sizeof(packet));
 memcpy(a[1]->view.bytes+0x2f4,&source_state,4);
 init->hitarea_native->last_hit_actors[body->index]=old_source;
 memcpy(init->enemies+0x514,&manager,4);init->heat[0x10]=old_heat;init->random=old_random;
 return 0;
}
