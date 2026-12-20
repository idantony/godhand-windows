/* Component inputs at the 24F958 -> 271EB0 -> 2508D8 boundaries.
 * Use the live EMS owner's actual MD rows, without advancing its clock. */
static void r103_recoil_clip(gh_actor_motion *m,size_t row)
{
 m->motion.bytes=m->b.resource;
 m->motion.size=m->b.resource_bytes;
 m->motion.offset=word(m->b.resource+row);
 m->sequence_offset=word(m->b.resource+row+4);
 m->sequence_valid=m->complete=m->bound=1;
}

static int check_r103_wall_root(gh_enemy_entry *entry,gh_actor_motion *motion,unsigned index)
{
 gh_actor_model *model=motion->b.model;
 gh_effect_create_call probe={0};
 gh_title_player_view copy=entry->object.view;
 gh_effect_create_request request={.actor=&copy,.bank=0x58,.index=index,.mode=-1,.selector=-1};
 CHECK(gh_effect_create_transform_part0_00306900(&probe,&request,model)==GH_EFFECT_UNSUPPORTED&&!probe.active);
 request.actor=&entry->object.view;
 request.index=3-index;
 CHECK(gh_effect_create_transform_part0_00306900(&probe,&request,model)==GH_EFFECT_UNSUPPORTED&&!probe.active);
 request.index=index;
 ++entry->resource.source.generation;
 CHECK(gh_effect_create_transform_part0_00306900(&probe,&request,model)==GH_EFFECT_UNSUPPORTED&&!probe.active);
 --entry->resource.source.generation;
 motion->sequence_offset^=1;
 CHECK(gh_effect_create_transform_part0_00306900(&probe,&request,model)==GH_EFFECT_UNSUPPORTED&&!probe.active);
 motion->sequence_offset^=1;
 CHECK(!gh_effect_create_transform_part0_00306900(&probe,&request,model)&&
       probe.active&&probe.configuration_death_part_zero==3);
 return 0;
}

static int check_r103_shockwave_clips(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp)
{
 gh_game_title_player *actor=NULL;
 gh_enemy_ems_live live={0};
 uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
       !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_entry *entry=&live.enemy202->entry;
 gh_actor_motion *m=&live.enemy202->motion.motion;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==(stamp<4?0x200:0x203)&&
       entry->request.entry_number==stamp&&m->b.model==&entry->initialize.model.model&&
       m->b.model->motion_owner==m&&m->b.resource_bytes>=0x5b0&&actor->view.size>=0x17c4);
 gh_actor_motion original=*m;
 uint8_t *p=actor->view.bytes;
 uint8_t *saved=malloc(actor->view.size);
 CHECK(saved);memcpy(saved,p,actor->view.size);
 memset(p+0x54a,0,2);
 memcpy(p+0x17b4,&(uint32_t){80},4);
 p[0x17c3]=1;
 memcpy(p+0x2f4,&(uint32_t){0x00010301},4);
 r103_recoil_clip(m,0x548);
 CHECK(gh_actor_motion_bound_arena_recoil(m));
 CHECK(!gh_actor_motion_bound_arena_wall(m)&&!gh_actor_motion_bound_arena_death(m));
 for(unsigned face=0;face<=1;face++){
  const size_t row=face?0x59c:0x578;
  r103_recoil_clip(m,0x548);
  memcpy(p+0x2f4,&(uint32_t){0x00020401u|(face<<24)},4);
  CHECK(!gh_actor_motion_bound_arena_recoil(m)&&gh_actor_motion_bound_arena_wall(m));
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),
      word(m->b.resource+row+4),0,3,2));
  p[0x2f6]=3;
  CHECK(!gh_actor_motion_bound_arena_wall(m));
  r103_recoil_clip(m,row);
  CHECK(gh_actor_motion_bound_arena_wall(m)&&!check_r103_wall_root(entry,m,face?2:1));
  m->sequence_offset^=1;CHECK(!gh_actor_motion_bound_arena_wall(m));m->sequence_offset^=1;
  p[0x2f6]=4;
  CHECK(gh_actor_motion_bound_arena_wall(m));
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row+12),
      word(m->b.resource+row+16),0,3,2));
  p[0x2f6]=5;
  r103_recoil_clip(m,row+12);
  CHECK(gh_actor_motion_bound_arena_wall(m)&&!check_r103_wall_root(entry,m,2));
  p[0x2f7]=2;CHECK(!gh_actor_motion_bound_arena_wall(m));
  memcpy(p+0x2f4,&(uint32_t){0x102},4);
  CHECK(gh_actor_motion_bound_arena_death(m));
  r103_recoil_clip(m,face?0x568:0x560);
  CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x54a]=1;CHECK(!gh_actor_motion_bound_arena_death(m));p[0x54a]=0;
  p[0x17b4]=79;CHECK(!gh_actor_motion_bound_arena_death(m));p[0x17b4]=80;
  m->b.resource_bytes--;CHECK(!gh_actor_motion_bound_arena_death(m));m->b.resource_bytes++;
  gh_actor_motion copy=*m;CHECK(!gh_actor_motion_bound_arena_death(&copy));
  const size_t death=face?0x380:0x370;
  memcpy(p+0x3ac,&(uint16_t){(uint16_t)(face<<9)},2);
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+death),
       word(m->b.resource+death+4),0,5,2));
  r103_recoil_clip(m,death);
  p[0x2f6]=1;CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x2f5]=2;p[0x2f6]=4;CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x2f6]=5;CHECK(!gh_actor_motion_bound_arena_death(m));
 }
 *m=original;
 memcpy(p,saved,actor->view.size);free(saved);
 return 0;
}

/* Start with the retained 262750 Give on the real EMS receiver's body.
 * Exercise Move from HIT_CHECK through the EST and CORE sound request. */
static int check_arena_recoil_contact(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,unsigned sibling,const gh_effect_create_bindings *effects,int swing)
{
 const int chase=swing==2,late=swing==3;
 gh_game_title_player *a[2]={0};gh_enemy_ems_live live[2]={0};
 for(unsigned i=0;i<2;i++){
  uint32_t handle;
  CHECK(!gh_enemy_manager_get_00290868(init,chase?(i?3:2):swing?(i?6+sibling:7-sibling):2+4*i+sibling,&a[i])&&a[i]&&
   !gh_enemy_ems_handle_for_actor(owner,a[i],&handle)&&!gh_enemy_ems_live_at(owner,handle,&live[i])&&live[i].enemy202);
 }
 gh_enemy_actor *enemy=live[1].enemy202;
 gh_actor_motion *m=&live[0].enemy202->motion.motion;
 const gh_actor_motion old_motion=*m;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 CHECK(body->bytes&&body->size>=0x64);
 uint8_t *p=a[1]->view.bytes,*s=a[0]->view.bytes;
 uint8_t *target=malloc(a[1]->view.size),*sender=malloc(a[0]->view.size),*before=malloc(a[1]->view.size);
 CHECK(target&&sender&&before);
 memcpy(target,p,a[1]->view.size);memcpy(sender,s,a[0]->view.size);
 gh_title_player_view *old=init->hitarea_native->last_hit_actors[body->index],copy=a[0]->view;
 uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 const gh_game_mt initial=init->random;
 const uint8_t heat=init->heat[0x10];const uint32_t manager=word(init->enemies+0x514);
 uint8_t *save=enemy->entry.b.save.bytes;const uint32_t saved_score=word(save+0x1c);
 const int retries=init->continue_count;
 init->continue_count=0;init->heat[0x10]=0;memset(init->enemies+0x514,0,4);memcpy(save+0x1c,&(uint32_t){(chase||late)?0x01000be8u:0x01000000u},4);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00012300},4);
 memset(s+0x54a,0,2);memcpy(s+0x17b4,&(uint32_t){80},4);
 memcpy(s+0x2f4,&(uint32_t){chase||late||sibling?0x00010301:0x00020301},4);memcpy(s+0x16d0,&(uint32_t){0x04201002},4);
 r103_recoil_clip(m,chase||late||sibling?0x548:0x558);CHECK(gh_actor_motion_bound_arena_recoil(m));
 memcpy(p+0x548,&(uint32_t){0x004a004a},4);memset(p+0x54c,0,4);
 memcpy(p+0x2f4,&(uint32_t){0x00010000},4);memset(p+0x3ac,0,2);
 memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17cc,0,4);
 memset(p+0x5b4,0,4);p[0x17bc]=1;
 init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
 memcpy(body->bytes+0x40,&(uint32_t){UINT32_MAX},4);
 memcpy(body->bytes+0x44,&(uint32_t){0x002e0000},4);
 memcpy(body->bytes+0x4c,&(uint32_t){10},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
 uint32_t pc=0;
 gh_actor_motion *swing_clip=&enemy->motion.motion;
 const gh_actor_motion previous=*swing_clip;
 const gh_actor_model model=*live[1].model;
 if(chase){
  CHECK(enemy->entry.request.object_kind==0x204&&enemy->entry.request.dependency_kind==0x200&&
    live[0].enemy202->entry.request.object_kind==0x204&&live[0].enemy202->entry.request.dependency_kind==0x200&&
    a[0]->view.original_vtable214==0x4479c8&&a[1]->view.original_vtable214==0x4479c8&&
    word(s+0x214)==0x4479c8&&word(p+0x214)==0x4479c8);
  /* The source is a zero-HP MD0 with stamp 2, recipient MD0
   * stamp 3 retains 213F68 B8 at fractional sample 4.599998. Use its
   * own complete C1 and original Step; retain the fixture's typed ledger. */
  const uint8_t *r=swing_clip->b.resource;gh_actor_motion_call bind={0};int ended=0;
  memset(p+0x16e8,0,8);memset(p+0x17ca,0,2);p[0x17bd]=1;p[0x17c3]=0;
  memcpy(p+0x2f4,&(uint32_t){0x01010700},4);
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,swing_clip,&swing_clip->b,
    word(r+0xb8),word(r+0xbc),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  memcpy(p+0x430,&(uint32_t){0x4093332f},4);memcpy(p+0x444,&(float){.1f},4);
  memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x440,&(float){1},4);memcpy(p+0x5a8,&(float){.1f},4);
  CHECK(!gh_actor_motion_step_00157c18(swing_clip,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&word(p+0x41c)==0x4093332fu&&!(word(p+0x3ac)&0xffffu));
 }else if(swing){
  /* Both MD1s may carry a published body Give. The target still
   * owns 21A538's 69C/6A0 when the airborne partner reaches it. */
  const uint8_t *r=swing_clip->b.resource;
  gh_actor_motion_call bind={0};
  memset(p+0x16e8,0,8);memset(p+0x17ca,0,2);
  p[0x17bd]=1;p[0x17c3]=0;
  memcpy(p+0x2f4,&(uint32_t){0x1500},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,swing_clip,&swing_clip->b,
   word(r+0x69c),word(r+0x6a0),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;
  if(late){
   /* Stamp 7 hits stamp 6 at the completed 41.719841 sample,
    * own 137-frame 69C/6A0, unit attack rate and 0.1 motion step. */
   memcpy(p+0x430,&(uint32_t){0x4226e11e},4);memcpy(p+0x444,&(float){.1f},4);
   memcpy(p+0x440,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x5a8,&(float){.1f},4);
   int ended=0;CHECK(!gh_actor_motion_step_00157c18(swing_clip,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&word(p+0x41c)==0x4226e11eu&&(word(p+0x3ac)&0xffffu)==0x880&&swing_clip->motion.frames==137);
  }else{
   memcpy(p+0x430,&(float){21.48f},4);
   CHECK(!gh_actor_motion_sequence_002c7fd0(swing_clip,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffffu)==0x80);
  }
 }
 for(unsigned bad=0;bad<(swing?21u:18u);bad++){
  static const unsigned offsets[]={0x40,0x44,0x4c,0x60};
  uint8_t *flip=bad<4?body->bytes+offsets[bad]:
    bad==4?s+0x54a:bad==5?s+0x17b4:bad==6?s+0x2f5:bad==7?s+0x2f7:bad==8?p+0x2f5:
    bad==9?p+0x3ac:bad==10?p+0x17bc:bad==11?raw+0x5fc:NULL;
  if(flip)*flip^=1;
  if(bad==12)init->hitarea_native->last_hit_actors[body->index]=&copy;
  if(bad==13||bad==14)++live[bad-13].enemy202->entry.resource.source.generation;
  if(bad==15)++m->sequence_offset;
  if(bad==16)++live[1].enemy202->entry.initialize.model.occurrence;
  if(bad==18)swing_clip->sequence_time+=1;
  if(bad==19)swing_clip->original_call.release_previous=0;
  if(bad==20)swing_clip->sequence_pending=1;
  memcpy(before,p,a[1]->view.size);
  gh_enemy202_hit_call call={0};
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player.view,bad==17?2:swing?3:1,&pc)&&
    pc==0x20a178&&!call.phase&&!memcmp(before,p,a[1]->view.size)&&!memcmp(&initial,&init->random,sizeof(initial)));
  if(flip)*flip^=1;
  if(bad==12)init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
  if(bad==13||bad==14)--live[bad-13].enemy202->entry.resource.source.generation;
  if(bad==15)--m->sequence_offset;
  if(bad==16)--live[1].enemy202->entry.initialize.model.occurrence;
  if(bad==18)memcpy(&swing_clip->sequence_time,p+0x41c,4);
  if(bad==19)swing_clip->original_call.release_previous=1;
  if(bad==20)swing_clip->sequence_pending=0;
 }
 if(late){
  /* Bit 0x100 selects a separate critical branch. Ignoring bit
   * 0x800 must not admit 0x980 or duplicate the first damage. */
  for(unsigned bad=0;bad<2;bad++){
   if(!bad)p[0x3ad]^=1;else memcpy(p+0x16e8,&(uint32_t){181},4);
   memcpy(before,p,a[1]->view.size);gh_enemy202_hit_call denied={0};
   CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player.view,3,&pc)&&pc==0x20a178&&!denied.phase&&
     !memcmp(before,p,a[1]->view.size)&&!memcmp(&initial,&init->random,sizeof(initial)));
   if(!bad)p[0x3ad]^=1;else memset(p+0x16e8,0,4);
  }
 }
 gh_game_mt expected=initial;uint32_t draw;
 if(swing){
  gh_enemy202_hit_call call={0};
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned retry=0;retry<2;retry++){
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,3,&pc)&&call.phase==5&&
    call.reacted&&call.effect==0x2e&&word(p+0x2f4)==0x1101&&word(p+0x17ac)==74&&
    word(p+0x17b4)==10&&(word(p+0x548)>>16)==64&&word(p+0x16e8)==20&&
    word(p+0x54c)==0x41700000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(chase||late){
   CHECK(gh_enemy_registered_body_collateral_take(enemy));
   ++live[0].enemy202->entry.resource.source.generation;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player.view,3,&pc)&&pc==0x20a178&&
     (word(p+0x548)>>16)==64&&word(p+0x17a4)==word(before+0x17a4)+10u&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   --live[0].enemy202->entry.resource.source.generation;
  }
  *swing_clip=previous;*live[1].model=model;
 }else{
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned stun=15u<<(draw&1u);
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=2};
  for(unsigned retry=0;retry<2;retry++){
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
   if(move.frontier!=0x306838)fprintf(stderr,"arena body %d pc%08X phase%u state%08X\n",status,move.frontier,move.damage.phase,word(p+0x2f4));
   CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&move.damage.reacted&&move.damage.effect==0x2e&&
    word(p+0x2f4)==0x1101&&word(p+0x17ac)==74&&word(p+0x17b4)==10&&(word(p+0x548)>>16)==64&&
    word(p+0x54c)==0x41700000u&&word(p+0x5b4)==stun&&word(p+0x5b8)==0x42b40000u&&
    (uint16_t)word(save+0x1c)==24&&move.damage.impact.bank==0x58&&move.damage.impact.index==0x10&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
  ++live[0].enemy202->entry.resource.source.generation;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x20a178&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  --live[0].enemy202->entry.resource.source.generation;
  /* Supply the real 58:10 EST after the blocked retry. Its particles use
   * separate RNG draws. No further draws may occur on the CORE10 retry. */
  const gh_actor_motion_bindings binding=enemy->motion.motion.b;
  enemy->motion.motion.b.sound=NULL;
  CHECK(!gh_enemy202_move_bind_impact(&move,effects));
  gh_game_mt after_effect={0};
  for(unsigned retry=0;retry<2;retry++){
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
   if(move.frontier!=0x2cba48)fprintf(stderr,"arena EST %d pc%08X phase%u\n",status,move.frontier,move.damage.phase);
   CHECK(status&&move.frontier==0x2cba48&&move.damage.phase==11&&move.impact_create.complete&&
    move.hit_sound.model==live[1].model&&move.hit_sound.actor==&a[1]->view&&!move.hit_sound.bank&&move.hit_sound.program==10&&
    (uint16_t)word(save+0x1c)==24&&(word(p+0x548)>>16)==64&&word(p+0x5b4)==stun);
   if(!retry)after_effect=init->random;else CHECK(!memcmp(&after_effect,&init->random,sizeof(after_effect)));
  }
  enemy->motion.motion.b=binding;
  printf("PASS arena MD0 stamp%u recoil -> MD1 stamp%u Give2E10, HP74->64 1101, score24, stun%u, five pre-EST draws, EST58:10 and CORE10 retry, 18 rejects and stale retry\n",2+sibling,6+sibling,stun);
 }
 memcpy(p,target,a[1]->view.size);memcpy(s,sender,a[0]->view.size);free(target);free(sender);free(before);
 *m=old_motion;memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=old;
 memcpy(save+0x1c,&saved_score,4);memcpy(init->enemies+0x514,&manager,4);
 init->random=initial;init->continue_count=retries;init->heat[0x10]=heat;
 if(chase)puts("PASS arena zero-HP MD0 stamp2 body Give2E10 into stamp3 ownB8 fractional sample:74->64/1101, oneMT,21 immutable refusals and stale completed retry");
 else if(late)puts("PASS arena zero-HP MD1 stamp7 body2E10 into stamp6 own69C sample41.719841/880:74->64/1101,oneMT,23 refusals,complete and stale retries");
 else if(swing)puts("PASS arena MD1 body recoil into MD1 swing, HP74 to 64, one draw, retry and 21 refusals");
 return 0;
}
