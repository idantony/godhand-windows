/* Reuse the live MD2 attack sampled at frame nine by the counter test.
 * The follow-up 24DD3C clip is issued separately for the expiry case. */
static int check_arena_md2_heat_wave(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_game_init_state *init)
{
 gh_actor_motion *m=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_actor_motion original=*m;
 const gh_game_mt before=init->random;
 const gh_object_view r=enemy->entry.resource;
 uint8_t *p=enemy->entry.object.view.bytes,*raw=player->bytes;
 const size_t size=enemy->entry.object.view.size;
 uint8_t *saved=malloc(size),pl[GH_TITLE_PLAYER_BYTES],packet[0x64],heat[sizeof(init->heat)];
 CHECK(saved&&player->size==sizeof(pl)&&body->size>=sizeof(packet));
 memcpy(saved,p,size);memcpy(pl,raw,sizeof(pl));memcpy(packet,body->bytes,sizeof(packet));
 memcpy(heat,init->heat,sizeof(heat));
 for(unsigned expiry=0;expiry<=1;++expiry){
  *m=original;memcpy(p,saved,size);
  if(expiry){
   memcpy(p+0x2f4,&(uint32_t){0x101},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   gh_actor_motion_call bind={0};const size_t row=0x9d0;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
    word(r.bytes+row+4),0,2,2u*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;
   int ended=0;uint32_t pc=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  }
  const gh_actor_motion issued=*m;
  uint8_t *baseline=malloc(size);CHECK(baseline);memcpy(baseline,p,size);
  for(unsigned trial=0;trial<9;trial++){
   memcpy(p,baseline,size);*m=issued;
   memcpy(raw,pl,sizeof(pl));memcpy(body->bytes,packet,sizeof(packet));
   memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=(uint8_t)!expiry;
   memcpy(raw+0x2f4,&(uint32_t){expiry?0x10900:0x10800},4);
   memcpy(raw+0x15f4,&(uint32_t){16},4);raw[0x1684]=1;
   for(unsigned side=0;side<2;side++){
    memcpy(raw+0x1660+4*side,&(uint32_t){0x17},4);memcpy(raw+0x1668+4*side,&(uint32_t){5},4);
    memcpy(raw+0x1670+4*side,&(uint32_t){0x2a},4);memset(raw+0x1678+4*side,0,4);
    memcpy(raw+0x1680+2*side,&(uint16_t){10},2);
   }
   memcpy(body->bytes+0x44,&(uint32_t){0x002a000a},4);
   memcpy(body->bytes+0x4c,&(uint32_t){5},4);
   memcpy(p+0x16e8,&(uint32_t){100},4);memset(p+0x16ec,0,4);
   memcpy(p+0x54a,&(uint16_t){28},2);memset(p+0x54c,0,4);
   memcpy(p+0x17ac,&(uint32_t){52},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   if(trial==1)raw[0x1674]=0;
   if(trial==2)body->bytes[0x60]=1;
   if(trial==3)body->bytes[0x44]=11;
   if(trial==4)m->original_call.release_previous=0;
   if(trial==5)m->sequence_offset+=4;
   if(trial==6)p[0x17bc]=1;
   if(trial==7)raw[0x1684]=0;
   if(trial==8)memcpy(p+0x16e8,&(uint32_t){196},4);
   gh_enemy202_hit_call hit={0};uint32_t pc=0;
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
   if((!trial&&status)||(trial&&!status))
    fprintf(stderr,"MD2 wave expiry%u trial%u state%x pc%X phase%u status%u\n",expiry,trial,word(p+0x2f4),pc,hit.phase,status);
   if(trial)CHECK(status&&!hit.phase&&(word(p+0x548)>>16)==28);
   else{
    CHECK(!status&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==0x101);
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc));
    CHECK(word(p+0x17ac)==28&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==23&&word(p+0x16e8)==105);
   }
   CHECK(!memcmp(&before,&init->random,sizeof(before)));
  }
  free(baseline);
 }
 /* A kick in active Heat retains Give12 and debits 24 HP. Check
  * 271DA8 with both interrupted melee rows and a clamped 9D0 retake. */
 const unsigned rows[]={0x8f0,0x8d8,0x9d0};
 const unsigned frames[]={2,18,44};
 for(unsigned trial=0;trial<3;trial++){
  const int lethal=trial==2;
  *m=original;memcpy(p,saved,size);memcpy(raw,pl,sizeof(pl));
  memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
  init->heat[0x10]=1;
  memcpy(raw+0x15f4,&(uint32_t){16},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
  memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
  memcpy(p+0x2f4,&(uint32_t){lethal?0x101:0x1500},4);
  memcpy(p+0x16d4,&(uint32_t){lethal?0x08000000:0x08000400},4);
  p[0x17c3]=0;
  gh_actor_motion_call bind={0};const unsigned row=rows[trial];
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
   word(r.bytes+row+4),0,lethal?2:10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;
  int ended=0;uint32_t pc=0;
  for(unsigned i=0;i<=frames[trial];i++)
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(m->sequence_time==(float)frames[trial]&&word(p+0x3ac)==(trial==1?0xc000u:0u));
  memcpy(p+0x2f4,&(uint32_t){lethal?0x701:0x101},4);
  memcpy(p+0x54a,&(uint16_t){lethal?0:124},2);
  memcpy(p+0x17ac,&(uint32_t){lethal?23:148},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  gh_enemy202_hit_call hit={.phase=9,.effect=0x12,.reacted=1};
  m->original_call.candidate_offset++;
  CHECK(!gh_enemy_md2_heat_reaction(enemy,player));m->original_call.candidate_offset--;
  memcpy(p+0x17ac,&(uint32_t){lethal?25:147},4);
  CHECK(!gh_enemy_md2_heat_reaction(enemy,player));
  memcpy(p+0x17ac,&(uint32_t){lethal?23:148},4);
  CHECK(gh_enemy_md2_heat_reaction(enemy,player));
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
    !hit.impact.bank&&hit.impact.index==0x40&&!hit.impact.heat_after_critical);
  init->random=before;
 }
 *m=original;memcpy(p,saved,size);free(saved);memcpy(raw,pl,sizeof(pl));
 memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 return 0;
}
