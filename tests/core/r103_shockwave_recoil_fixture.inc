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

typedef struct { gh_enemy_entry *entry;unsigned calls,accepted,steps; } r103_counter_recoil_probe;
static gh_actor_motion_status r103_counter_recoil_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 r103_counter_recoil_probe *q=context;
 CHECK(cue->model==&q->entry->initialize.model.model);
 if(cue->sequence_owner){
  static const unsigned frame[2][3]={{12,20,34},{15,21,27}};
  const gh_actor_motion *m=cue->sequence_owner;
  const unsigned alt=m->motion.offset==word(q->entry->resource.bytes+0x600);
  CHECK(m==cue->model->motion_owner&&cue->actor==&cue->model->root&&
   q->steps<3&&cue->sequence_record_index==q->steps&&!cue->bank&&cue->program==0xaa&&
   cue->sequence_record[0]==frame[alt][q->steps]);
  ++q->steps;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
 }
 CHECK(cue->actor==&q->entry->object.view);
 CHECK(cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
 if(!q->calls++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 ++q->accepted;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Isolated original Take caller: actual registered #8/#9, real 528 C1 and
 * 262750 producer. Copy its published packet to the recipient's canonical
 * body ledger, as check_arena_recoil_contact does; no registry/type bypass. */
typedef struct {gh_enemy_entry *entry;unsigned allow,core,local,core_done,local_done;} r103_body_pressure_probe;
static gh_actor_motion_status r103_body_pressure_cue(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 r103_body_pressure_probe *q=opaque;CHECK(cue->actor==&q->entry->object.view&&
  cue->model==&q->entry->initialize.model.model&&!cue->sequence_owner);
 CHECK((!cue->bank&&cue->program==0xf7)||(cue->bank==1&&cue->program==(int)word(cue->actor->bytes+0x424)+0x14));
 const unsigned local=cue->bank==1;if(local)q->local++;else q->core++;
 *handle=0;*pc=0x2cba48;if(q->allow<=local)return GH_ACTOR_MOTION_CALLEE;
 if(local)q->local_done++;else q->core_done++;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static int check_r103_counter_body(gh_disc *disc,gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const uint8_t *elf,size_t elf_size,const void *core,size_t core_size,const gh_bundle *room)
{
 gh_game_init_state *init=b->entry.init;gh_enemy_ems_live live[2]={0};gh_game_title_player *a[2]={0};
 for(unsigned i=0;i<2;i++){
  uint32_t h=0;CHECK(!gh_enemy_manager_get_00290868(init,8+i,&a[i])&&a[i]&&
   !gh_enemy_ems_handle_for_actor(owner,a[i],&h)&&!gh_enemy_ems_live_at(owner,h,&live[i])&&
   live[i].enemy202&&gh_enemy_entry_model_is_r103_balcony(live[i].model));
 }
 gh_enemy_actor *send=live[0].enemy202,*enemy=live[1].enemy202;
 gh_actor_motion *sm=&send->motion.motion,*rm=&enemy->motion.motion;
 const gh_actor_motion old_s=*sm,old_r=*rm;const gh_actor_model old_model[2]={*live[0].model,*live[1].model};
 uint8_t *s=a[0]->view.bytes,*p=a[1]->view.bytes,*saved_s=malloc(a[0]->view.size),*saved_r=malloc(a[1]->view.size),*before=malloc(a[1]->view.size);
 CHECK(saved_s&&saved_r&&before);memcpy(saved_s,s,a[0]->view.size);memcpy(saved_r,p,a[1]->view.size);
 gh_hitarea_object *body=&enemy->hitareas.units[0],*give=&send->hitareas.units[5];
 CHECK(enemy->hitareas.created[0]&&send->hitareas.created[5]&&body->size>=0x64&&give->size>=0x60);
 uint8_t old_body[0x64],old_give[0x60];memcpy(old_body,body->bytes,0x64);memcpy(old_give,give->bytes,0x60);
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index],clone=a[0]->view;
 gh_game_mt original=init->random;const uint32_t manager=word(init->enemies+0x514);const uint8_t heat=init->heat[0x10];
 init->heat[0x10]=0;memcpy(init->enemies+0x514,&(uint32_t){2},4);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};uint32_t pc=0;
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 memcpy(raw+0x2f4,&(uint32_t){0x13900},4);memcpy(raw+0x548,&(uint32_t){(21u<<16)|100u},4);
 const gh_game_camera old_camera=init->camera;gh_game_camera *old_active=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);
 memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 const float step=1;const float *old_rate=send->b.canonical_rate;send->b.canonical_rate=&step;
 const float *receiver_rate=enemy->b.canonical_rate;enemy->b.canonical_rate=&step;
 gh_game_effects *old_effects=enemy->entry.b.effects,*old_binding=enemy->b.entry.effects;
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
 enemy->entry.b.effects=enemy->b.entry.effects=effects;
 gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
   .work=enemy->entry.b.work,.random=&init->random,.model=live[1].model,.atan_coeff=enemy->b.atan_coeff};
 /* Retained nonlethal counter after its direct HIT50. */
 memcpy(s+0x2f4,&(uint32_t){0x01011d01},4);memcpy(s+0x548,&(uint32_t){(286u<<16)|322u},4);
 memcpy(s+0x16d0,&(uint32_t){0x04200002},4);memcpy(s+0x16d4,&(uint32_t){0x08000000},4);
 memset(s+0x1704,0,4);memset(s+0x1770,0,4);memset(s+0x16f8,0,4);memset(s+0x5b4,0,4);
 memset(s+0x6ec,0,4);memset(s+0x568,0,2);memset(s+0x5f4,0,4);s[0x17c3]=0;
 const uint8_t *sr=send->entry.resource.bytes;gh_actor_motion_call sc={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&sc,sm,&sm->b,word(sr+0x528),word(sr+0x52c),0,0,0,1)&&
  !gh_actor_motion_call_step_002a8578(&sc)&&sc.complete);
 memcpy(s+0x430,&(float){33},4);memcpy(s+0x41c,&(float){32},4);memcpy(s+0x444,&step,4);
 memcpy(s+0x440,&step,4);memcpy(s+0x3a8,&step,4);memcpy(s+0x5a8,&step,4);
 int ended=0;CHECK(!gh_actor_motion_step_00157c18(sm,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&(word(s+0x3ac)&0xffff)==1);
 /* Resume at the original Give operation after the already verified motion,
  * translation and counter prefix. The producer itself writes the packet. */
 gh_enemy202_move producer={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x25bcc0,.substate67_stage=240,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&producer,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&producer,send,&player,elf,elf_size)&&producer.original_returned&&
  word(give->bytes+0x40)==UINT32_MAX&&word(give->bytes+0x44)==0x002e0000u&&word(give->bytes+0x4c)==10);
 CHECK(!memcmp(&original,&init->random,sizeof(original)));
 const uint32_t samples[]={0x42900001u,0x4294cccdu,0x4294cccdu};const unsigned hp[]={298,202,202};
 for(unsigned sample=0;sample<3;sample++){
  /* The component has no floor mesh. Start each independent receiver
   * at its registered pose, without a previous case's accumulated fall. */
  memcpy(p,saved_r,a[1]->view.size);*rm=old_r;*live[1].model=old_model[1];
  memcpy(p+0x2f4,&(uint32_t){0x11600},4);memcpy(p+0x548,&(uint32_t){(hp[sample]<<16)|322u},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memset(p+0x16e8,0,8);memset(p+0x54c,0,4);memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
  memset(p+0x17cc,0,4);memset(p+0x17ca,0,2);memset(p+0x5b4,0,4);p[0x17bc]=2;p[0x17bd]=2;p[0x17c3]=0;
  const uint8_t *rr=enemy->entry.resource.bytes;gh_actor_motion_call rc={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&rc,rm,&rm->b,word(rr+0x138),word(rr+0x140),0,10,0,1)&&
   !gh_actor_motion_call_step_002a8578(&rc)&&rc.complete);
  float t;memcpy(&t,&samples[sample],4);const float previous=t-1.2f;
  memcpy(p+0x430,&t,4);memcpy(p+0x41c,&previous,4);memcpy(p+0x444,&(float){1.2f},4);
  memcpy(p+0x440,&step,4);memcpy(p+0x3a8,&step,4);memcpy(p+0x5a8,&(float){1.2f},4);
  CHECK(!gh_actor_motion_step_00157c18(rm,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   word(p+0x41c)==samples[sample]&&!(word(p+0x3ac)&0xffff));
  memcpy(body->bytes+0x40,give->bytes+0x40,8);memcpy(body->bytes+0x4c,give->bytes+0x4c,4);
  memcpy(body->bytes+0x60,&(uint32_t){3},4);init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
  const gh_game_mt mt=init->random;const gh_actor_motion_invocation issued_s=sm->original_call,issued_r=rm->original_call;
  const gh_object_view resources[2]={send->entry.resource,enemy->entry.resource};
  for(unsigned bad=0;bad<19;bad++){
   uint8_t *flip=bad==0?body->bytes+0x40:bad==1?body->bytes+0x44:bad==2?body->bytes+0x4c:bad==3?body->bytes+0x60:
    bad==4?s+0x2f7:bad==5?s+0x564:bad==6?p+0x3ac:bad==7?p+0x17bc:bad==8?raw+0x5fc:bad==9?p+0x2f5:NULL;
   if(flip)*flip^=1;if(bad==10)init->hitarea_native->last_hit_actors[body->index]=&clone;
   if(bad==11)send->entry.resource.source.generation++;if(bad==12)enemy->entry.resource.source.generation++;
   if(bad==13)sm->original_call.release_previous=0;if(bad==14)rm->original_call.complete=0;
   if(bad==15)sm->original_call.candidate_offset++;if(bad==16)rm->sequence_time+=1;
   if(bad==18)memcpy(p+0x16e8,&(uint32_t){201},4);
   memcpy(before,p,a[1]->view.size);gh_enemy202_hit_call denied={0};
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player,bad==17?3:5,&pc)&&
    pc==0x20a178&&!denied.phase&&!memcmp(before,p,a[1]->view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
   if(flip)*flip^=1;init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
   send->entry.resource=resources[0];enemy->entry.resource=resources[1];sm->original_call=issued_s;rm->original_call=issued_r;
   if(bad==16)memcpy(&rm->sequence_time,p+0x41c,4);if(bad==18)memset(p+0x16e8,0,4);
  }
  gh_enemy202_hit_call hit={0};
  if(sample==2){
   /* Native own138/140 at74.4, HP202 and pressure200/hold0.
    * The original two sound calls suspend before the 1101 reaction. */
   const gh_actor_motion_bindings binding=rm->b;
   const uint32_t score=word(enemy->entry.b.save.bytes+0x1c);
   memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){4140},2);
   memcpy(p+0x16e8,&(uint32_t){200},4);memset(p+0x16ec,0,4);
   r103_body_pressure_probe probe={.entry=&enemy->entry};rm->b.sound=r103_body_pressure_cue;rm->b.sound_context=&probe;
   for(unsigned cue=0;cue<2;cue++){
    probe.allow=cue;
    for(unsigned retry=0;retry<3;retry++)CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)==GH_ACTOR_MOTION_CALLEE&&
     pc==0x2cba48&&hit.phase==40+cue&&!hit.reacted&&hit.effect==0x2e&&word(p+0x2f4)==0x11600&&
     (word(p+0x548)>>16)==192&&word(p+0x17ac)==202&&word(p+0x17b4)==10&&
     word(p+0x54c)==0x41700000u&&word(p+0x16e8)==220&&!word(p+0x16ec)&&!memcmp(&mt,&init->random,sizeof(mt)));
    CHECK(probe.core_done==cue&&!probe.local_done&&!gh_enemy_registered_body_collateral_take(enemy)&&
    gh_enemy_r103_counter_body_pressure_voice(live[1].model));
    CHECK(!check_r103_em27_pressure_pcm(disc,enemy,&hit.pressure_sound,word(p+0x640)&1u));
    const gh_enemy202_hit_call pending=hit;const gh_actor_motion_invocation call=rm->original_call;
    const unsigned core=probe.core,local=probe.local;
    for(unsigned bad=0;bad<9;bad++){
     if(bad==0)hit.pressure_sound.program++;if(bad==1)send->entry.resource.source.generation++;
     if(bad==2)rm->original_call.release_previous=0;if(bad==3)memcpy(p+0x16e8,&(uint32_t){221},4);
     if(bad==4)memcpy(p+0x16ec,&(uint32_t){1},4);if(bad==5)p[0x17ac]^=1;
     if(bad==6)init->hitarea_native->last_hit_actors[body->index]=&clone;
     if(bad==7)hit.reacted=1;
     memcpy(before,p,a[1]->view.size);
     for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,bad==8?3:5,&pc)&&
      !memcmp(before,p,a[1]->view.size)&&probe.core==core&&probe.local==local&&!memcmp(&mt,&init->random,sizeof(mt)));
     hit=pending;send->entry.resource=resources[0];rm->original_call=call;
     if(bad==3)memcpy(p+0x16e8,&(uint32_t){220},4);if(bad==4)memset(p+0x16ec,0,4);
     if(bad==5)p[0x17ac]^=1;init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
    }
   }
   probe.allow=2;
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&hit.reacted&&
    probe.core_done==1&&probe.local_done==1&&probe.core==4&&probe.local==4&&
    !gh_enemy_r103_counter_body_pressure_voice(live[1].model)&&
    !word(p+0x16e8)&&word(p+0x16ec)==300&&!memcmp(&mt,&init->random,sizeof(mt)));
   memcpy(enemy->entry.b.save.bytes+0x1c,&score,4);rm->b=binding;
  }
  for(unsigned retry=0;retry<2;retry++)CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&hit.reacted&&
   hit.effect==0x2e&&word(p+0x2f4)==0x1101&&word(p+0x17ac)==hp[sample]&&(word(p+0x548)>>16)==hp[sample]-10&&
   word(p+0x17b4)==10&&word(p+0x54c)==0x41700000u&&word(p+0x16e8)==(sample==2?0u:20u)&&!memcmp(&mt,&init->random,sizeof(mt)));
  CHECK(gh_enemy_registered_body_collateral_take(enemy));
  send->entry.resource.source.generation++;
  CHECK(!gh_enemy_registered_body_collateral_take(enemy)&&gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x20a178&&
   (word(p+0x548)>>16)==hp[sample]-10&&!memcmp(&mt,&init->random,sizeof(mt)));
  send->entry.resource=resources[0];gh_game_mt expected=mt;uint32_t draw=0;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
   word(p+0x5b4)==(12u<<(draw&1))&&word(p+0x5b8)==0x42b40000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned retry=0;retry<2;retry++)CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
   !hit.impact.bank&&hit.impact.index==0xc&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Continue the living 1101 selected by the real counter body above.
   * Original258DF8 draws once, binds own5F8/600, then Bank1 can pause.
   * Keep the grounded zero-HP cases below independent and unchanged. */
  /* The interrupted combo sampled at 1.2. 157568 reads the receiver's
   * current unit rate from +5A8 for the replacement 37-frame clip. */
  memcpy(p+0x5a8,&step,4);
  const gh_actor_motion_bindings sound_binding=rm->b;
  const gh_game_mt entry_mt=init->random;
  const uint32_t pressure=word(p+0x16e8),stun=word(p+0x5b4),cool=word(p+0x54c);
  const gh_actor_motion_invocation received=rm->original_call;
  for(unsigned bad=0;bad<12;bad++){
   uint8_t *flip=bad==0?body->bytes+0x4c:bad==1?p+0x17ac:bad==2?p+0x2f7:bad==3?p+0x17c3:
    bad==4?p+0x17bc:bad==5?p+0x54c:NULL;
   if(flip)*flip^=1;
   if(bad==6)rm->original_call.candidate_offset++;
   if(bad==7)rm->original_call.release_previous=0;
   if(bad==8)send->entry.resource.source.generation++;
   if(bad==9)enemy->entry.resource.source.generation++;
   if(bad==10)init->hitarea_native->last_hit_actors[body->index]=&clone;
   if(bad==11)rm->sequence_time+=1;
   memcpy(before,p,a[1]->view.size);gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(!gh_enemy202_move_bind_opacity(&denied,&opacity));
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elf_size)&&
    denied.frontier==0x24c0f0&&!denied.state1_phase&&!memcmp(before,p,a[1]->view.size)&&
    !memcmp(&entry_mt,&init->random,sizeof(entry_mt)));
   if(flip)*flip^=1;rm->original_call=received;send->entry.resource=resources[0];enemy->entry.resource=resources[1];
   init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
   if(bad==11)memcpy(&rm->sequence_time,p+0x41c,4);
  }
  gh_game_mt after_bind=entry_mt;CHECK(!gh_game_mt_next_0030f348(&after_bind,&draw));
  const size_t recoil_row=(draw&1)?0x5f8:0x600;
  gh_enemy202_move recoil={.stage=8,.dispatch_pc=0x24c0f0};
  CHECK(!gh_enemy202_move_bind_opacity(&recoil,&opacity));rm->b.sound=NULL;
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&recoil,enemy,&player,elf,elf_size)&&
   recoil.frontier==0x2cba48&&recoil.pending_ai_pc==0x258d80&&recoil.state1_phase==8&&
   recoil.substate67_motion.complete&&recoil.reaction_resource_offset==recoil_row&&
   rm->motion.offset==word(enemy->entry.resource.bytes+recoil_row)&&
   rm->sequence_offset==word(enemy->entry.resource.bytes+recoil_row+4)&&
   rm->original_call.complete&&rm->original_call.blend_frames==3&&!rm->original_call.flags&&
   !rm->original_call.start_frame_bits&&rm->original_call.release_previous&&
   word(p+0x2f4)==0x1101&&(word(p+0x548)>>16)==hp[sample]-10&&
   word(p+0x17ac)==hp[sample]&&word(p+0x16e8)==pressure&&word(p+0x5b4)==stun&&word(p+0x54c)==cool&&
   !memcmp(&after_bind,&init->random,sizeof(after_bind)));
  r103_counter_recoil_probe voice={.entry=&enemy->entry};
  rm->b.sound=r103_counter_recoil_sound;rm->b.sound_context=&voice;
  for(unsigned bad=0;bad<4;bad++){
   const gh_actor_motion_invocation call=rm->original_call;
   const gh_object_source_witness wait=recoil.wait_resource;
   if(!bad)rm->original_call.candidate_offset++;
   if(bad==1)rm->original_call.release_previous=0;
   if(bad==2)enemy->entry.resource.source.generation++;
   if(bad==3)recoil.wait_resource.generation++;
   memcpy(before,p,a[1]->view.size);
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&recoil,enemy,&player,elf,elf_size)&&
    recoil.frontier==0x24c0f0&&recoil.state1_phase==8&&!voice.calls&&!memcmp(before,p,a[1]->view.size)&&
    !memcmp(&after_bind,&init->random,sizeof(after_bind)));
   rm->original_call=call;enemy->entry.resource=resources[1];recoil.wait_resource=wait;
  }
  CHECK(gh_enemy202_move_00208be0(&recoil,enemy,&player,elf,elf_size)&&recoil.frontier==0x2cba48&&
   recoil.state1_phase==8&&voice.calls==1&&!voice.accepted&&!memcmp(&after_bind,&init->random,sizeof(after_bind)));
  CHECK(!gh_enemy202_move_bind_impact(&recoil,&fx));
  /* Only the pressure crossing issues 268788 and two new 58:07 seeds. */
  if(sample==2)for(unsigned n=0;n<2;n++)CHECK(!gh_game_mt_next_0030f348(&after_bind,&draw));
  CHECK(!gh_enemy202_move_00208be0(&recoil,enemy,&player,elf,elf_size)&&recoil.original_returned&&
   !!(word(p+0x16d0)&0x800u)==(sample==2)&&(sample!=2||(recoil.timer_effect_create.complete&&recoil.timer_effect_create.count==3))&&
   word(p+0x2f4)==0x11101&&word(p+0x5f0)==9&&voice.calls==2&&voice.accepted==1&&
   (word(p+0x548)>>16)==hp[sample]-10&&word(p+0x17ac)==hp[sample]&&word(p+0x17b4)==10&&
   word(p+0x16e8)==pressure&&word(p+0x5b4)==stun&&word(p+0x54c)==cool&&
   !memcmp(&after_bind,&init->random,sizeof(after_bind)));
  /* The sender may have moved on once25909C has replaced the interrupted
   * attack. The subsequent tick authenticates the receiver's own C1. */
  init->hitarea_native->last_hit_actors[body->index]=NULL;
  gh_enemy202_move next={.stage=8,.dispatch_pc=0x24c0f0};
  CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
  CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player,elf,elf_size)&&next.original_returned&&
   word(p+0x2f4)==0x11101&&word(p+0x5f0)==8&&voice.calls==2&&voice.accepted==1&&
   (word(p+0x548)>>16)==hp[sample]-10&&word(p+0x16e8)==pressure&&
   !memcmp(&after_bind,&init->random,sizeof(after_bind)));
  /* Continue the same C1, with no surviving Give source, through its
   * terminal36. The final157C18 is isolated at the genuine2705D8 caller. */
  for(unsigned tick=0;word(p+0x430)!=0x42100000u;tick++){
   CHECK(tick<40);next=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0};
   CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity)&&!gh_enemy202_move_bind_impact(&next,&fx));
   CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player,elf,elf_size)&&next.original_returned&&
    word(p+0x2f4)==0x11101&&voice.calls==2&&voice.accepted==1&&!memcmp(&after_bind,&init->random,sizeof(after_bind)));
  }
  CHECK(voice.steps==3&&rm->sequence_time==35&&!p[0x436]&&rm->motion.frames==37);
  CHECK(!gh_actor_motion_step_00157c18(rm,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended&&
   rm->sequence_time==36&&word(p+0x41c)==0x42100000u&&word(p+0x430)==0x42100000u&&p[0x436]==1);
  /* The active timer reaches hold263 with bit800 set.
   * The other route has pressure60 and no hold. */
  /* This isolated rig has no arena terrain. Supply the grounded
   * 209D00 result from the real call, just like the timer inputs. */
  CHECK((word(p+0x16d0)&~0x04000000u)==(sample==2?0x00200802u:0x00200002u));
  memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x04000000u},4);
  if(sample==2)memcpy(p+0x16ec,&(uint32_t){263},4);
  if(sample==0)memcpy(p+0x16e8,&(uint32_t){60},4);
  const uint32_t end_pressure=word(p+0x16e8),end_hold=word(p+0x16ec);
  const gh_actor_motion terminal_motion=*rm;
  uint8_t *terminal_bytes=malloc(a[1]->view.size);CHECK(terminal_bytes);memcpy(terminal_bytes,p,a[1]->view.size);
  for(unsigned bad=0;bad<15;bad++){
   gh_enemy202_move denied={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x258d80,.state1_phase=12,
    .wait_resource=resources[1].source,.reaction_resource_offset=recoil_row};
   if(bad==0)rm->original_call.release_previous=0;if(bad==1)rm->original_call.candidate_offset++;
   if(bad==2)enemy->entry.resource.source.generation++;if(bad==3)denied.wait_resource.generation++;
   if(bad==4)p[0x17ac]^=1;if(bad==5)p[0x17b4]^=1;if(bad==6)p[0x41c]^=1;
   if(bad==7)p[0x436]=0;if(bad==8)p[0x1864]=1;if(bad==9)p[0x3ac]=1;
   if(bad==10)rm->step_stage=1;if(bad==11)p[0x2f6]=2;
   if(bad==12)rm->b.borrowed_resource_snapshot_known=1;if(bad==13)p[0x17c3]=1;
   if(bad==14)p[0x16d3]^=4;
   memcpy(before,p,a[1]->view.size);
   const uint32_t refused=bad<4||bad==12||bad==13?0x24c0f0u:0x2705d8u;
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player,elf,elf_size)&&
    denied.frontier==refused&&!memcmp(before,p,a[1]->view.size)&&!memcmp(&after_bind,&init->random,sizeof(after_bind)));
   *rm=terminal_motion;enemy->entry.resource=resources[1];memcpy(p,terminal_bytes,a[1]->view.size);
  }
  const uint32_t work_flags=word((const uint8_t *)b->entry.work+0x5e4);
  memset((uint8_t *)b->entry.work+0x5e4,0,4);
  for(unsigned back=0;back<2;back++){
   *rm=terminal_motion;memcpy(p,terminal_bytes,a[1]->view.size);
   float target[3];memcpy(target,a[1]->view.alias_f0,12);if(back)target[0]+=1.0f;target[2]+=back?-10.0f:10.0f;
   memcpy(p+0x16a0,target,12);memset(p+0x104,0,4);memset(p+0x16c0,0,4);memset(p+0x1734,0,4);
   gh_enemy202_move finish={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x258d80,.state1_phase=12,
    .wait_resource=resources[1].source,.reaction_resource_offset=recoil_row};
   CHECK(gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elf_size)&&finish.frontier==0x2db6b0&&
    finish.state1_phase==15&&finish.substate67_stage==37&&word(p+0x2f4)==(back?0x800u:0u)&&
    (word(p+0x548)>>16)==hp[sample]-10&&word(p+0x17ac)==hp[sample]&&word(p+0x17b4)==10&&
    word(p+0x16e8)==end_pressure&&word(p+0x16ec)==end_hold&&rm->sequence_time==36&&p[0x436]==1&&
    !memcmp(&after_bind,&init->random,sizeof(after_bind)));
   memcpy(before,p,a[1]->view.size);
   CHECK(gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elf_size)&&finish.frontier==0x2db6b0&&
    !memcmp(before,p,a[1]->view.size)&&!memcmp(&after_bind,&init->random,sizeof(after_bind)));
   CHECK(!gh_enemy202_move_bind_opacity(&finish,&opacity));
   CHECK(!gh_enemy202_move_00208be0(&finish,enemy,&player,elf,elf_size)&&finish.original_returned&&
    word(p+0x2f4)==(back?0x800u:0u)&&word(p+0x16e8)==end_pressure&&word(p+0x16ec)==end_hold&&
    (word(p+0x548)>>16)==hp[sample]-10&&word(p+0x17ac)==hp[sample]&&word(p+0x17b4)==10&&
    voice.calls==2&&voice.accepted==1&&!memcmp(&after_bind,&init->random,sizeof(after_bind)));
  }
  memcpy((uint8_t *)b->entry.work+0x5e4,&work_flags,4);free(terminal_bytes);
  init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;rm->b=sound_binding;
 }
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);
 enemy->entry.b.effects=old_effects;enemy->b.entry.effects=old_binding;enemy->b.canonical_rate=receiver_rate;
 /* Start a separate grounded contact independent of the terminal
  * camera and motion checks. Use the packet issued by the same sender. */
 memcpy(p,saved_r,a[1]->view.size);*rm=old_r;*live[1].model=old_model[1];
 memcpy(body->bytes+0x40,give->bytes+0x40,8);memcpy(body->bytes+0x4c,give->bytes+0x4c,4);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);init->hitarea_native->last_hit_actors[body->index]=&a[0]->view;
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memset(p+0x16e8,0,8);memset(p+0x17cc,0,4);p[0x17c3]=0;
 memcpy(p+0x440,&step,4);memcpy(p+0x5a8,&step,4);
 /* 25EDF4 can retain this Take on a grounded, zero-HP target.
  * 20A3D8 must return before another debit, pressure update or stun. */
 for(unsigned row=0x380;row<=0x388;row+=8){
  const uint8_t *rr=enemy->entry.resource.bytes;
  memcpy(p+0x2f4,&(uint32_t){0x102},4);memcpy(p+0x548,&(uint32_t){322},4);
  memcpy(p+0x3ac,&(uint16_t){0x208},2);memset(p+0x54c,0,4);memset(p+0x17ca,0,2);
  memset(p+0x17ac,0,4);memcpy(p+0x17b4,&(uint32_t){12},4);
  gh_actor_motion_call landed={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&landed,rm,&rm->b,word(rr+row),word(rr+row+4),0,5,0,1)&&
    !gh_actor_motion_call_step_002a8578(&landed)&&landed.complete);
  p[0x2f6]=1;memcpy(p+0x430,&(float){48},4);memcpy(p+0x444,&step,4);memcpy(p+0x3a8,&step,4);
  CHECK(!gh_actor_motion_step_00157c18(rm,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    rm->sequence_time==48&&(word(p+0x3ac)&0xffffu)==0x208);
  const gh_game_mt mt=init->random;
  gh_enemy202_hit_call hit={0};
  for(unsigned bad=0;bad<4;bad++){
   if(!bad)rm->original_call.release_previous=0;if(bad==1)sm->original_call.candidate_offset++;
   if(bad==2)p[0x3ac]^=1;if(bad==3)send->entry.resource.source.generation++;
   memcpy(before,p,a[1]->view.size);
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x20a178&&!hit.phase&&
    !memcmp(before,p,a[1]->view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
   if(!bad)rm->original_call.release_previous=1;if(bad==1)sm->original_call.candidate_offset--;
   if(bad==2)p[0x3ac]^=1;if(bad==3)send->entry.resource.source.generation--;
  }
  const uint32_t pressure=word(p+0x16e8);
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&!hit.reacted&&
    hit.effect==0x2e&&word(p+0x2f4)==0x10102&&!(word(p+0x548)>>16)&&!word(p+0x17ac)&&
    word(p+0x17b4)==12&&word(p+0x16e8)==pressure&&!memcmp(&mt,&init->random,sizeof(mt)));
 }
 memcpy(s,saved_s,a[0]->view.size);memcpy(p,saved_r,a[1]->view.size);free(saved_s);free(saved_r);free(before);
 *sm=old_s;*rm=old_r;*live[0].model=old_model[0];*live[1].model=old_model[1];send->b.canonical_rate=old_rate;
 memcpy(body->bytes,old_body,0x64);memcpy(give->bytes,old_give,0x60);init->hitarea_native->last_hit_actors[body->index]=old_source;
 memcpy(init->enemies+0x514,&manager,4);init->heat[0x10]=heat;init->random=original;init->camera=old_camera;init->active_camera=old_active;
 puts("PASS R103 registered528 body2E10 into138/140 tail samples72/74.4: rank5, HP298/202 minus10,1101,zero counter MT,stun12/24,CORE0:C,retries and19 immutable rejects");
 return 0;
}
