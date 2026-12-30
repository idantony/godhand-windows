/* Check the 204 factory independently from the 202 wave counter and
 * hold the same fallback item across a suspended factory call. */
static int check_r103_pair_drop(gh_enemy_actor *enemy)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes,*saved=malloc(entry->object.view.size);
 CHECK(saved);memcpy(saved,p,entry->object.view.size);
 const gh_object_view r=entry->resource;
 const unsigned md=entry->initialize.model.occurrence;
 const uint16_t selected=md==2?0x3c8:md?0x3c1:0x3e2;
 if(md!=2){
  CHECK(md<=1&&(md?gh_actor_motion_registered_arena_deflect(&m->b):
     gh_actor_motion_registered_arena_md0_counter(&m->b))&&!gh_actor_motion_registered_md0_wave_counter(&m->b));
  memcpy(p+0x2f4,&(uint32_t){0x7000},4);
  /* The 3B4 cooldown variant belongs to MD0. MD1 deflection has
   * its own contact fixture and 3AC invocation. */
  for(unsigned i=0;i<(md?1u:2u);++i){
   const unsigned row=i?0x3b4:0x3ac;
   const uint32_t cooldown=i?0x41200000:0x40a00000;
   memcpy(p+0x54c,&cooldown,4);
   CHECK(gh_actor_motion_parameters_supported(&m->b,word(r.bytes+row),word(r.bytes+row+4),0x40000000,2,p[0x17c3]?2:0));
   CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r.bytes+row),word(r.bytes+row+4)+1,0x40000000,2,p[0x17c3]?2:0));
  }
 }
 memcpy(p+0x2f4,&(uint32_t){0x202},4);
 memset(p+0x54a,0,2);memcpy(p+0x560,&(uint32_t){65535},4);
 memcpy(p+0x16d4,&(uint32_t){0x08000002},4);
 gh_enemy202_move move={.enemy=enemy,.runtime={.entry=entry,.motion=m},.stage=8,.death_phase=1,.dispatch_pc=0x25e600,
   .pending_ai_pc=0x25f1f0,.death_fade_phase=13,.death_drop_registered=1,.death_item=selected};
 move.death_drop.selected_kind=selected;
 /* This fixture starts at the consumer. A bare phase and kind cannot
  * substitute for the captured source. The producer is exercised in
  * check_registered_parent_drop_retry with an actual interrupted factory. */
 CHECK(!gh_enemy202_move_has_selected_fallback_drop(&move, enemy, selected));
 move.runtime.timers = &enemy->timers;
 move.death_drop_entry = entry;
 move.death_drop_motion = m;
 move.death_drop_bytes = p;
 move.death_drop_handle = entry->handle;
 move.death_drop_generation = r.source.generation;
 move.death_drop_original = word(p + 0x560);
 move.death_drop_call = m->original_call;
 move.death_drop_state = word(p + 0x2f4);
 move.death_drop_sample = word(p + 0x430);
 move.death_drop_vital = word(p + 0x17ac);
 move.death_drop_power = word(p + 0x17b4);
 CHECK(gh_enemy202_move_has_selected_fallback_drop(&move,enemy,selected));
 CHECK(!gh_enemy202_move_has_selected_fallback_drop(&move,enemy,0x3e1));
 for(unsigned i=0;i<5;++i){
  if(!i)entry->resource.source.generation++;
  if(i==1)entry->published=0;
  if(i==2)move.death_drop.selected_kind=0x3e1;
  if(i==3)p[0x54a]=1;
  if(i==4)entry->initialize.model.occurrence=md^1;
  CHECK(!gh_enemy202_move_has_selected_fallback_drop(&move,enemy,selected));
  entry->resource=r;entry->published=1;move.death_drop.selected_kind=selected;
  p[0x54a]=0;entry->initialize.model.occurrence=md;
  CHECK(gh_enemy202_move_has_selected_fallback_drop(&move,enemy,selected));
 }
 memcpy(p,saved,entry->object.view.size);free(saved);return 0;
}

static gh_actor_motion_status pause_md1_capture(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 (void)actor;(void)kind;(void)mode;
 ++*(unsigned *)context;*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;
}

/* Resume 21FC4C on the real 204 actors after sampling MD0 or MD1.
 * At high Heat Gene's activation forces 6C00 before the chooser. */
static int check_r103_melee_followup(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
 const gh_actor_model model=*live.model;const gh_object_view r=entry->resource;
 const gh_game_mt random=init->random;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t *parts=malloc(model.part_count*0x220u),*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 CHECK(saved&&parts&&r.file_extent>=0x1c8&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x15f4,&(uint32_t){0x1000},4);
 memcpy(score,&(uint16_t){3000},2);
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 const unsigned row=stamp==2?0x19c:stamp==3?0x18c:stamp==4?0x8cc:stamp==5?0x8f0:0x6dc;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 const gh_actor_motion active=*m;
 for(unsigned trial=0;trial<6;trial++){
  *m=active;
  memcpy(p+0x2f4,&(uint32_t){0x11500},4);memcpy(p+0x3ac,&(uint16_t){0x10},2);
  memset(p+0x5f4,0,4);memset(p+0x5fc,0,4);
  if(!trial)m->original_call.release_previous=0;
  if(trial==1)m->original_call.candidate_offset=m->sequence_offset=word(r.bytes+0x1c4);
  if(trial==2)m->b.borrowed_resource_handle=1;
  if(trial==3)m->original_call.blend_frames=m->blend_frames=3;
  if(trial==4)m->original_call.motion_offset=m->motion.offset=word(r.bytes+0x1c0);
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x21a538,.substate67_stage=166,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes);
  if(trial<5){
   CHECK(status&&word(p+0x2f4)==0x11500&&move.frontier==(trial==2?0x21a538u:0x21f8f8u));
  }
  else{
   if(status)fprintf(stderr,"Arena melee follow pc%08x status%u state%x\n",move.frontier,status,word(p+0x2f4));
   CHECK(!status&&move.original_returned&&word(p+0x2f4)==0x6c00);
  }
  CHECK(!memcmp(&init->random,&random,sizeof(random)));
 }
 if(stamp==5){
  /* The same 8F0 clip in 45 checks the timer instead of activation. */
  *m=active;memcpy(p+0x2f4,&(uint32_t){0x14500},4);
  memcpy(p+0x3ac,&(uint16_t){0x10},2);memcpy(p+0x17cc,&(float){12.0f},4);
  memcpy(p+0x5fc,&(uint32_t){1},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
  /* A running timer already owns its stun emitters. A clear latch
   * would ask the separate 268508 effect fixture to construct them. */
  memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)|0x80u},4);
  p[0x1864]=0;
  gh_enemy202_move wide={.stage=10,.pending_ai_pc=0x232500,.substate67_stage=166,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&wide,&opacity));
  gh_actor_motion_status result=gh_enemy202_move_00208be0(&wide,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes);
  if(result)fprintf(stderr,"MD2 wide call pc%08x status%u state%x stage%u\n",wide.frontier,result,word(p+0x2f4),wide.substate67_stage);
  CHECK(!result);
  CHECK(wide.original_returned&&word(p+0x2f4)==0x14500&&!(word(p+0x16d4)&0x400u)&&
    !memcmp(&init->random,&random,sizeof(random)));
 }
 if(stamp>=6){
  memcpy(p+0x2f4,&(uint32_t){0x7000},4);
  p[0x17c3]=0;
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(r.bytes+0x3ac),word(r.bytes+0x3b0),0x40000000,2,0));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r.bytes+0x3ac),word(r.bytes+0x3b0)+4,0x40000000,2,0));
  /* Arena EM03 can counter a second hit while 23D134 still owns
   * the interrupted 6C motion. Both calls must release the old SEQ. */
  {
   unsigned attempts=0;
   *m=active;
   memcpy(p+0x2f4,&(uint32_t){0x6c00},4);
   memcpy(p+0x570,&(uint16_t){7},2);memcpy(p+0x574,&(uint32_t){2},4);
   m->b.effect=pause_md1_capture;m->b.context=&attempts;
   gh_enemy202_move recovery={.stage=10,.pending_ai_pc=0x23c620};
   CHECK(gh_enemy202_move_00208be0(&recovery,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
     recovery.frontier==0x306200&&attempts==1&&recovery.substate67_motion.release_previous);
   init->random=random;
  }
  /* A second hit can also interrupt either rank of 235670 or 223470. */
  for(unsigned kind=0;kind<5;kind++){
   const int capture=kind>=3;
   unsigned attempts=0;
   *m=active;
   memcpy(p+0x570,&(uint16_t){65535},2);
   memcpy(p+0x2f4,&(uint32_t){capture?0x1800:kind?0x4b00:0x6c00},4);
   const size_t interrupted=capture?0x6e8:kind?0x7cc:0x3d4;
   gh_actor_motion_call before={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&before,m,&m->b,word(r.bytes+interrupted),
     word(r.bytes+interrupted+((kind==2||kind==4)?8:4)),0,capture?3:10,0,1)&&
     !gh_actor_motion_call_step_002a8578(&before)&&before.complete);
   memcpy(p+0x2f4,&(uint32_t){0x7000},4);
   memcpy(p+0x548,&(uint32_t){0x004a004a},4);
   memcpy(p+0x17ac,&(uint32_t){74},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   memset(p+0x3ac,0,2);m->sequence_time=kind?11:23;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
   if(capture){
    uint32_t pc=0;int ended=0;
    memcpy(p+0x430,&(float){11},4);memcpy(p+0x440,&(float){1},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
      !ended&&m->sequence_time==11&&(word(p+0x3ac)&0xffffu)==0x800);
    p[0x3ad]^=8;
    gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x23e6b0};
    CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
      denied.frontier==0x23e6b0&&!attempts&&!memcmp(&init->random,&random,sizeof(random)));
    p[0x3ad]^=8;
   }else if(kind){
    memcpy(p+0x2f4,&(uint32_t){0x14b00},4);
    for(unsigned stale=0;stale<2;stale++){
     gh_enemy202_move tail={.stage=10,.pending_ai_pc=0x234d30,.substate67_stage=180};
     m->original_call.release_previous=!stale;
     CHECK(gh_enemy202_move_00208be0(&tail,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
       tail.frontier==(stale?0x26f1d8u:0x26ef60u)&&!memcmp(&init->random,&random,sizeof(random)));
    }
    memcpy(p+0x2f4,&(uint32_t){0x7000},4);
   }
   memcpy(p+0x570,&(uint16_t){7},2);memcpy(p+0x574,&(uint32_t){2},4);
   m->b.effect=pause_md1_capture;m->b.context=&attempts;
   for(unsigned trial=0;trial<4;trial++){
    gh_enemy202_move counter={.stage=10,.pending_ai_pc=0x23e6b0};
    m->original_call.release_previous=trial!=0;
    m->original_call.candidate_offset=m->sequence_offset+(trial==1);
    memcpy(p+0x17ac,&(uint32_t){trial==2?73:74},4);
    CHECK(gh_enemy202_move_00208be0(&counter,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
      counter.frontier==(trial==3?0x306200u:0x23e6b0u)&&attempts==(trial==3?1u:0u)&&
      !memcmp(&init->random,&random,sizeof(random)));
   }
   memcpy(p+0x570,&(uint16_t){65535},2);
  }
  static const unsigned predecessors[]={0x6dc,0x648,0x78c,0x7c4};
  for(unsigned i=0;i<sizeof(predecessors)/sizeof(*predecessors);i++){
   unsigned previous=predecessors[i],attempts=0;
   *m=active;
   memcpy(p+0x16c4,&(uint32_t){2},4);
   const int guard=previous==0x7c4;
   memcpy(p+0x2f4,&(uint32_t){guard?0x01006900:0x1800},4);
   gh_actor_motion_call before={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&before,m,&m->b,word(r.bytes+previous),
    word(r.bytes+previous+4),0,guard?3:i==2?2:10,0,1)&&!gh_actor_motion_call_step_002a8578(&before)&&before.complete);
   if(guard){
    /* 23B39C decrements +600 even when 7C4 is between loop boundaries. */
    uint32_t pc=0;int ended=0;
    memcpy(p+0x430,&(float){6},4);memcpy(p+0x440,&(float){1},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
      !ended&&m->sequence_time==6&&!(word(p+0x3ac)&0xffffu));
    memcpy(p+0x2f4,&(uint32_t){0x1800},4);memcpy(p+0x173c,&(float){-.1f},4);
    for(unsigned j=0;j<4;j++){
     gh_enemy202_move refuse={.stage=10,.pending_ai_pc=0x223470};
     memcpy(p+0x600,&(float){j==0?1:0},4);
     memcpy(p+0x173c,&(float){j==1?1:-.1f},4);
     memcpy(p+0x41c,&(float){j==2?7:6},4);
     m->original_call.candidate_offset=m->sequence_offset+(j==3);
     CHECK(gh_enemy202_move_00208be0(&refuse,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
       refuse.frontier==0x223470&&!attempts&&!memcmp(&init->random,&random,sizeof(random)));
    }
    m->original_call.candidate_offset=m->sequence_offset;
   }
   memcpy(p+0x570,&(uint16_t){7},2);memcpy(p+0x574,&(uint32_t){2},4);
   m->b.effect=pause_md1_capture;m->b.context=&attempts;
   m->original_call.release_previous=0;
   gh_enemy202_move bad={.stage=10,.pending_ai_pc=0x223470};
   CHECK(gh_enemy202_move_00208be0(&bad,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
     bad.frontier==0x223470&&!attempts);
   m->original_call.release_previous=1;
   gh_enemy202_move grab={.stage=10,.pending_ai_pc=0x223470};
   for(unsigned retry=1;retry<=2;retry++){
    gh_actor_motion_status result=gh_enemy202_move_00208be0(&grab,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes);
    if(grab.frontier!=0x306200)fprintf(stderr,"MD1 capture %x pc%x code%u calls%u\n",previous,grab.frontier,result,attempts);
    CHECK(result&&grab.frontier==0x306200&&attempts==retry&&grab.substate67_motion.active&&
      !p[0x2f6]&&!memcmp(&init->random,&random,sizeof(random)));
   }
   memcpy(p+0x570,&(uint16_t){65535},2);
  }
 }else if(stamp<=3){
 /* An MD0 ally can choose 65 after the attack. Stop at the real
  * voice call and ensure a stale C1 cannot consume the pending cue. */
 memcpy(p+0x2f4,&(uint32_t){0x6500},4);
 p[0x17c3]=0;m->b.sound=NULL;
 gh_enemy202_move partner={.stage=10,.pending_ai_pc=0x2311a8};
 CHECK(gh_enemy202_move_00208be0(&partner,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
  partner.frontier==0x2cba48&&m->motion.offset==word(r.bytes+0x1c0)&&
  m->sequence_offset==word(r.bytes+0x1c4)&&m->original_call.release_previous&&!p[0x2f6]);
 m->original_call.release_previous=0;
 CHECK(gh_enemy202_move_00208be0(&partner,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
  partner.frontier==0x2311a8&&!p[0x2f6]&&!memcmp(&init->random,&random,sizeof(random)));
 }
 if(stamp<=3||stamp>=6){
  *m=active;
  memcpy(p+0x2f4,&(uint32_t){0x1401},4);
  memcpy(p+0x548,&(uint32_t){0x000e004a},4);
  memcpy(p+0x17ac,&(uint32_t){26},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  p[0x17c3]=1;
  for(unsigned face=0;face<2;face++){
   const unsigned flip=face?0x618:0x620;
   memcpy(p+0x3ac,&(uint16_t){(uint16_t)(0xc|(face<<9))},2);
   CHECK(gh_actor_motion_arena_landing_flip(&m->b)&&
    gh_actor_motion_parameters_supported(&m->b,word(r.bytes+flip),word(r.bytes+flip+4),0,3,2));
   p[0x17ac]++;CHECK(!gh_actor_motion_arena_landing_flip(&m->b));p[0x17ac]--;
   entry->resource.source.generation++;CHECK(!gh_actor_motion_arena_landing_flip(&m->b));entry->resource=r;
  }
 }
 init->camera=identity;init->active_camera=old_camera;memcpy(score,&old_score,4);
 memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(parts);free(saved);return 0;
}

/* The arena EM00 guard can restore the saved HP after a lethal Give12. */
static int check_r103_md0_guard_retake(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_object_view r=entry->resource;const gh_game_mt random=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);
 uint8_t *parts=malloc(model.part_count*0x220u),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t packet[0x64],heat[sizeof(init->heat)],*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&bound&&parts&&gh_enemy_ems_r103_em00_take_model(owner,&actor->view)==live.model&&
  r.file_extent>=0x3ac&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);
 arena_front_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=arena_front_sound;m->b.sound_context=&probe;
 memcpy(p+0x2f4,&(uint32_t){0x6900},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x39c),
  word(r.bytes+0x3a0),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 CHECK(m->motion.offset==0x238300&&m->sequence_offset==0x239340);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended;
 for(unsigned i=0;i<27;i++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(word(p+0x3ac)==0xc0&&word(p+0x430)==1104674816&&m->sequence_time==26);
 memcpy(p+0x548,&(uint32_t){0x0002004a},4);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04202402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 p[0x17b9]=p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
 memcpy(p+0x760,&(uint32_t){1026756608},4);memcpy(p+0x104,&(uint32_t){3222190866u},4);
 memcpy(actor->view.alias_f0,(uint32_t[]){1101486545,1023546272,3266915923u},12);
 memcpy(player.view.alias_f0,(uint32_t[]){1100972353,1023546272,3267006854u},12);
 memcpy(p+0x173c,&(uint32_t){1098563180},4);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
 init->heat[0x10]=0;memcpy(bound,p,actor->view.size);const gh_actor_motion active=*m;
 /* The same player ledger can interrupt a registered actor during a
  * positive manager count. Test the impact after the 50 -> 38 debit. */
 const uint32_t manager=word(init->enemies+0x514);
 memcpy(init->enemies+0x514,&(uint32_t){1},4);
 for(unsigned fault=0;fault<8;fault++){
  memcpy(p,bound,actor->view.size);*m=active;entry->resource=r;
  memcpy(p+0x2f4,&(uint32_t){0x101},4);memcpy(p+0x54a,&(uint16_t){38},2);
  memcpy(p+0x17ac,&(uint32_t){50},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x3ac,&(uint16_t){0x10},2);
  if(!fault)entry->resource.source.generation++;
  if(fault==1)m->original_call.candidate_offset++;
  if(fault==2)p[0x17ac]++;
  if(fault==3)p[0x17b4]--;
  if(fault==4)body->bytes[0x44]++;
  if(fault==5)*source=NULL;
  if(fault==6)p[0x2f6]++;
  gh_enemy202_hit_call impact={.phase=9,.effect=0x12};
  const gh_actor_motion_status rc=gh_enemy202_impact_00271810(&impact,enemy,&player.view,&pc);
  body->bytes[0x44]=10;*source=&player.view;
  if(fault<7){
   CHECK(rc&&pc==0x271810&&impact.phase==9&&!memcmp(&random,&init->random,sizeof(random)));
   continue;
  }
  gh_game_mt after=random;uint32_t draw;
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&after,&draw));
  CHECK(!rc&&!pc&&impact.phase==10&&!impact.impact.bank&&impact.impact.index==0xc&&
     (word(p+0x548)>>16)==38&&!memcmp(&after,&init->random,sizeof(after)));
  CHECK(!gh_enemy202_impact_00271810(&impact,enemy,&player.view,&pc)&&
     !memcmp(&after,&init->random,sizeof(after)));
 }
 init->random=random;memcpy(init->enemies+0x514,&manager,4);
 for(unsigned trial=0;trial<17;trial++){
  memcpy(p,bound,actor->view.size);*m=active;entry->resource=r;
  gh_enemy202_hit_call pending={.phase=3,.effect=0x12};
  memset(p+0x54a,0,2);memcpy(p+0x17ac,&(uint32_t){2},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  if(!trial)entry->resource.source.generation++;
  if(trial==1)m->original_call.release_previous=0;
  if(trial==2)m->original_call.motion_offset=m->motion.offset=word(r.bytes+0x3a4);
  if(trial==3)m->original_call.candidate_offset=m->sequence_offset=word(r.bytes+0x3a8);
  if(trial==4)m->b.borrowed_resource_handle=1;
  if(trial==5)m->blend_frames=m->original_call.blend_frames=2;
  if(trial==6)p[0x17b9]=0;
  if(trial==7)p[0x17ac]=0;
  if(trial==8)p[0x54a]=1;
  if(trial==9)p[0x17b4]=11;
  if(trial==10)p[0x2f7]=2;
  if(trial==11)p[0x3ac]^=0x40;
  if(trial==12)m->sequence_time=1;
  if(trial==13)pending.effect=0;
  if(trial==14)body->bytes[0x44]=100;
  if(trial==16)memset(p+0x173c,0,4);
  gh_actor_motion_status denied=gh_enemy202_hit_0020a178(&pending,enemy,&player.view,trial==15?2:1,&pc);
  if(trial==14)body->bytes[0x44]=10;
  if(trial==16)CHECK(!denied&&pending.reacted&&pending.phase==5&&word(p+0x2f4)==0x6f00&&(word(p+0x548)>>16)==2);
  else CHECK(denied&&word(p+0x2f4)!=0x01006900);
  CHECK(!probe.calls&&!memcmp(&random,&init->random,sizeof(random)));
 }
 memcpy(p,bound,actor->view.size);*m=active;entry->resource=r;
 gh_enemy202_hit_call hit={0};gh_game_mt expected=init->random;uint32_t draw;
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc);
 CHECK(status&&pc==0x2cba48&&probe.calls==1&&!memcmp(&init->random,&expected,sizeof(expected))&&
  word(p+0x17ac)==2&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==2&&word(p+0x2f4)==0x01006900&&word(p+0x173c)==1098563180);
 for(unsigned trial=0;trial<8;trial++){
  const gh_enemy202_hit_call paused=hit;
  if(!trial)entry->resource.source.generation++;
  if(trial==1)m->original_call.release_previous=0;
  if(trial==2)hit.counter.sound.program++;
  if(trial==3)hit.counter.resource.source.generation++;
  if(trial==4)hit.counter.owner=NULL;
  if(trial==5)p[0x54a]--;
  if(trial==6)body->bytes[0x4c]++;
  CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player.view,trial==7?2:1,&pc)&&pc==0x274238&&
    probe.calls==1&&!memcmp(&init->random,&expected,sizeof(expected)));
  if(trial==5)p[0x54a]++;
  if(trial==6)body->bytes[0x4c]--;
  hit=paused;entry->resource=r;*m=active;
 }
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc)&&hit.phase==5&&probe.calls==2&&
  word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&p[0x17bf]==draw%3&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc)&&probe.calls==2&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(gh_actor_motion_registered_arena_counter(&m->b));
 p[0x17c3]=1;
 for(unsigned phase=0;phase<=2;phase+=2){
  p[0x2f6]=(uint8_t)phase;
  const size_t row=phase?0x3a4:0x39c;
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(r.bytes+row),word(r.bytes+row+4),0,phase?10:3,2));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r.bytes+row),word(r.bytes+row+4)+1,0,phase?10:3,2));
 }
 p[0x17c3]=p[0x2f6]=0;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 status=gh_enemy202_move_00208be0(&move,enemy,&player.view,entry->b.boot_elf,entry->b.boot_elf_bytes);
 if(status)fprintf(stderr,"MD0 guard Move pc%08x status%u\n",move.frontier,status);
 CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x23afd8&&word(p+0x2f4)==0x01016900u&&
  m->motion.offset==0x238300&&m->sequence_offset==0x239340&&m->blend_frames==3&&!m->flags&&
  m->original_call.complete&&m->original_call.release_previous&&
  !gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&
  !memcmp(&expected,&init->random,sizeof(expected)));
 init->camera=identity;init->active_camera=old_camera;
 *source=previous;entry->resource=r;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 memcpy(score,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(bound);free(saved);
 puts("PASS R103 MD0 39C guard Take, restore 2HP after lethal hit, expiry, CAC8 and reset draws, delayed CORE7C, 24 refusals");return 0;
}
