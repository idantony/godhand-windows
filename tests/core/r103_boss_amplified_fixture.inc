static gh_actor_motion_status twin_attack_sample_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *pc)
{
    gh_sequence_sound_proof proof;
    CHECK(request->model==context&&gh_actor_motion_sequence_sound_proof(request,&proof)&&
        !request->bank&&((request->program==0x85&&word(request->sequence_record)==0x0085000f&&
         !proof.record_index&&proof.resource_bytes>=0x198&&proof.sequence_offset==word(proof.resource+0x194))||
        (request->program==0x85&&word(request->sequence_record)==0x00850013&&
         proof.record_index==1&&proof.resource_bytes>=0x138&&proof.sequence_offset==word(proof.resource+0x134))||
        (request->program==0x84&&word(request->sequence_record)==0x0084002a&&
        proof.record_index==2&&proof.resource_bytes>=0x1b30&&proof.sequence_offset==word(proof.resource+0x1b2c))||
        (request->program==0xaa&&word(request->sequence_record)==0x00aa0012&&
         !proof.record_index&&proof.resource_bytes>=0x138&&proof.sequence_offset==word(proof.resource+0x134))||
        (request->program==0xaa&&word(request->sequence_record)==0x00aa0014)||
        (request->program==0xaa&&word(request->sequence_record)==0x00aa0022&&
         proof.record_index==2&&proof.resource_bytes>=0x600&&proof.sequence_offset==word(proof.resource+0x5fc))||
        (request->program==0x87&&word(request->sequence_record)==0x00870013&&proof.record_index==0&&
         proof.resource_bytes>=0x150&&proof.sequence_offset==word(proof.resource+0x14c))));
    *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Actual18C/194,150/158,12C/134 activation impacts. Use entered EMS
 * twins, native C1/Step and the real retained PL00 Take at the hit caller. */
static int check_twin_activation_short_impact(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const void *elf,size_t elf_size,unsigned stamp)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle=0,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_object_view resource=e->resource;const gh_game_mt random=init->random;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*before=malloc(actor->view.size);
 const size_t bytes=live.model->part_count*0x220u;uint8_t *parts=malloc(bytes);CHECK(saved&&before&&parts);
 memcpy(saved,p,actor->view.size);for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+0x220u*i,live.model->parts[i].bytes,0x220);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];CHECK(body->size>=sizeof(packet));memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *source=init->hitarea_native->last_hit_actors[body->index];
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 const uint32_t manager=word(init->enemies+0x514),suppress=word(init->enemies+0x538),score=word(e->b.save.bytes+0x1c),work590=word((uint8_t *)e->b.work+0x590);
 memset(init->enemies+0x514,0,4);memset(init->enemies+0x538,0,4);memset((uint8_t *)e->b.work+0x590,0,4);
 memcpy(e->b.save.bytes+0x1c,&(uint16_t){4509},2);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10800},4);
 raw[0x1684]=1;memcpy(raw+0x15f4,&(uint32_t){0x10},4);
 static const struct {unsigned row,sample,next,flags;} cases[]={
  {0x18c,0x41799997u,0x41866665u,0x900},{0x150,0x418ffffeu,0x419bfffeu,0x980},
  {0x12c,0x4195fffbu,0x419ffffbu,0x941}};
 for(unsigned side=0;side<2;side++)for(unsigned c=0;c<3;c++){
  *m=original;memcpy(p,saved,actor->view.size);init->random=random;
  memset(init->heat,0,sizeof(init->heat));memcpy(init->heat,&(float){100},4);init->heat[0x10]=1;
  memcpy(p+0x2f4,&(uint32_t){0x1500},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
  memcpy(p+0x548,&(uint32_t){(621u<<16)|621u},4);memset(p+0x54c,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
  memset(p+0x17cc,0,4);memset(p+0x770,0,4);memset(p+0x17ca,0,6);memset(p+0x16e8,0,8);memset(p+0x6ec,0,4);
  p[0x17c3]=(uint8_t)side;p[0x622]=1;p[0x17bc]=0;p[0x17bd]=1;p[0x17b9]=1;p[0x17ba]=2;p[0x17bb]=1;p[0x17c1]=1;
  m->b.effect=r103_md2_release;m->b.context=e->b.effects;
  m->b.sound=cases[c].row==0x150?twin_swing_150_sound:twin_attack_sample_sound;m->b.sound_context=live.model;
  gh_actor_motion_call call={0};const unsigned row=cases[c].row;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(resource.bytes+row),word(resource.bytes+row+8),0,10,2*side,1)&&
   !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  p[0x2f6]=1;memcpy(p+0x430,&cases[c].sample,4);memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x444,&(float){1},4);
  int ended=0;CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
   word(p+0x41c)==cases[c].sample&&word(p+0x430)==cases[c].next&&(word(p+0x3ac)&0xffffu)==cases[c].flags);
  memcpy(p+0x16d0,&(uint32_t){(cases[c].flags&1)?0x04300002u:0x04200002u},4);
  memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x44,&(uint32_t){0x002a000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){5},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(body->bytes+0x20,actor->view.alias_f0,12);
  init->hitarea_native->last_hit_actors[body->index]=&player;
  CHECK(!gh_enemy_r103_twin_activation_short_post(live.model));
  const gh_game_mt taken=init->random;gh_enemy202_hit_call hit={0};
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&
   word(p+0x2f4)==0x101&&word(p+0x17ac)==621&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==616&&
   word(p+0x430)==cases[c].next&&gh_enemy_r103_twin_activation_short_post(live.model));
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(&taken,&init->random,sizeof(taken)));
  hit.phase=9;const gh_actor_motion issued=*m;const gh_title_player_view clone=player;
  for(unsigned bad=0;bad<16;bad++){
   uint8_t *flip=bad==0?p+0x17ac:bad==1?p+0x17b4:bad==2?p+0x622:bad==3?p+0x17c3:
    bad==4?p+0x3ac:bad==5?p+0x41c:bad==6?p+0x16d5:bad==7?body->bytes+0x4c:bad==8?raw+0x1684:NULL;
   if(flip)*flip^=1;if(bad==9)m->original_call.release_previous=0;if(bad==10)e->resource.source.generation++;
   if(bad==11)m->original_call.candidate_offset++;if(bad==12)m->step_dt+=.1f;
   if(bad==13)init->hitarea_native->last_hit_actors[body->index]=(gh_title_player_view *)&clone;
   if(bad==14)init->heat[0x10]=0;if(bad==15)memcpy(init->enemies+0x514,&(uint32_t){1},4);
   memcpy(before,p,actor->view.size);
   for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&
    pc==(bad==15?0x271810u:0x271cf8u)&&hit.phase==9&&!memcmp(before,p,actor->view.size)&&!memcmp(&taken,&init->random,sizeof(taken)));
   if(flip)*flip^=1;*m=issued;e->resource=resource;init->heat[0x10]=1;memset(init->enemies+0x514,0,4);
   init->hitarea_native->last_hit_actors[body->index]=&player;
  }
  gh_game_mt expected=taken;uint32_t draw=0;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned retry=0;retry<2;retry++)CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
   hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical&&
   word(p+0x17ac)==621&&(word(p+0x548)>>16)==616&&word(p+0x17b4)==5&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
 }
 *m=original;e->resource=resource;init->random=random;memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));
 init->hitarea_native->last_hit_actors[body->index]=source;memcpy(init->heat,heat,sizeof(heat));
 memcpy(init->enemies+0x514,&manager,4);memcpy(init->enemies+0x538,&suppress,4);memcpy(e->b.save.bytes+0x1c,&score,4);
 memcpy((uint8_t *)e->b.work+0x590,&work590,4);for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+0x220u*i,0x220);
 free(parts);free(before);free(saved);
 puts("PASS registered twin MD3/4 fast18C/150/12C Heat activation621->616, owncriticalC1,16rejects twice,3MT+58:12,CORE01/121 PCM and retries");return 0;
}

static int check_twin_heat_impact(gh_enemy_actor *enemy,gh_title_player_view *player,
    gh_enemy202_hit_call hit,gh_disc *disc,const void *elf,size_t elf_size,float next,unsigned prior)
{
    gh_actor_motion *m=&enemy->motion.motion;
    gh_game_init_state *init=enemy->entry.b.init;
    uint8_t *p=enemy->entry.object.view.bytes;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    const gh_game_mt old=init->random;
    uint32_t pc=0,draw;
    CHECK(prior>36&&word(p+0x17ac)==prior&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==prior-36&&
        !memcmp(p+0x430,&next,4)&&hit.reacted&&hit.effect==0x12);
    hit.phase=9;
    uint8_t *bad[]={p+0x622,p+0x17ac,p+0x17b4,p+0x17c3,p+0x2f6,p+0x3ac,p+0x41c,
        body->bytes+0x44,body->bytes+0x4c,&m->original_call.release_previous};
    for(unsigned i=0;i<sizeof(bad)/sizeof(*bad);i++){
        *bad[i]^=1;
        CHECK(gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&pc==0x271810&&hit.phase==9&&
            !memcmp(&old,&init->random,sizeof(old)));
        *bad[i]^=1;
    }
    gh_game_mt expected=old;
    for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
        hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical&&
        !gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
    init->random=old;
    return 0;
}

/* Exact retained230CF8 samples: pre-Give Heat Triangle on EM15,
 * and the active EM14 thrust interrupted by the Heat activation pulse. */
static int registered_twin_heat_thrust(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects,unsigned stamp)
{
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
    !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 const gh_object_view resource=e->resource;gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
 uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));const gh_game_mt random=init->random;
 const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*pre=malloc(n);
 uint8_t *parts=malloc((size_t)live.model->part_count*0x220);CHECK(saved&&pre&&parts);memcpy(saved,p,n);
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x5e8,&(uint32_t){29},4);
 for(unsigned trial=0;trial<(stamp?2u:4u);++trial){
    const unsigned mirror=trial&1;
    memcpy(p,saved,n);*m=original;e->resource=resource;init->random=random;
    memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=1;
    m->b.effect=r103_md2_release;m->b.context=e->b.effects;
    memcpy(p+0x2f4,&(uint32_t){0x1700},4);p[0x17c3]=(uint8_t)mirror;p[0x622]=1;
    memcpy(p+0x548,&(uint32_t){(stamp?616u:621u)<<16|621u},4);memset(p+0x54c,0,4);
    memset(p+0x1734,0,4);memset(p+0x173c,0,8);memset(p+0x17cc,0,4);memset(p+0x17ca,0,2);
    memset(p+0x17a4,0,8);memcpy(p+0x17ac,&(uint32_t){stamp?621u:0},4);
    memcpy(p+0x17b4,&(uint32_t){stamp?5u:0},4);memset(p+0x16e8,0,8);
    memcpy(p+0x16d0,&(uint32_t){stamp?0x04200002:0x04300002},4);
    memcpy(p+0x16d4,&(uint32_t){stamp?0x08001400:0x08001000},4);
    memcpy(p+0x5fc,&(uint32_t){stamp?0u:1u},4);
    p[0x17b9]=p[0x17bb]=p[0x17bd]=1;p[0x17ba]=2;p[0x17bc]=0;
    memcpy(raw+0x2f4,&(uint32_t){stamp?0x10b00u:0x10800u},4);raw[0x1684]=(uint8_t)!stamp;
    memcpy(raw+0x15f4,&(uint32_t){stamp?0x510u:0x10u},4);
    init->hitarea_native->last_hit_actors[body->index]=&player;
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
    memcpy(body->bytes+0x46,&(uint16_t){stamp?0x12:0x2a},2);
    memcpy(body->bytes+0x4c,&(uint32_t){stamp?12u:5u},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
    gh_actor_motion_call attack={0};int ended;
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&attack,m,&m->b,word(resource.bytes+0x1b40),
       word(resource.bytes+0x1b48),0,3,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&attack)&&attack.complete);
    p[0x2f6]=1;memcpy(p+0x430,&(uint32_t){stamp?0x41b66666u:0x41c00000u},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
       word(p+0x41c)==(stamp?0x41b66666u:0x41c00000u)&&word(p+0x430)==(stamp?0x41c00000u:0x41c9999au)&&
       word(p+0x440)==0x3f999998u&&(word(p+0x3ac)&0xffffu)==(stamp?0x900u:0x901u)&&
       m->motion.offset==0x4f1a80&&m->sequence_offset==0x4f3a80&&m->motion.frames==61&&
       gh_twin_fast_thrust_sample(m,p));
    uint8_t entry_heat[sizeof(init->heat)];memcpy(entry_heat,init->heat,sizeof(entry_heat));
    uint8_t *bad[]={p+0x5fc,p+0x622,p+0x16d4,p+0x440,p+0x430,p+0x41c,p+0x3ac,
       p+0x17c3,&m->original_call.release_previous};
    for(unsigned k=0;k<sizeof(bad)/sizeof(*bad);++k){
       *bad[k]^=1;memcpy(pre,p,n);gh_enemy202_hit_call reject={0};
       CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,5,&pc)&&pc==0x20a4e8&&
          !reject.phase&&!memcmp(pre,p,n)&&!memcmp(entry_heat,init->heat,sizeof(entry_heat))&&
          !memcmp(&random,&init->random,sizeof(random)));
       *bad[k]^=1;
    }
    const gh_actor_motion genuine=*m;
    for(unsigned k=0;k<4;++k){
       if(k==0)m->step_dt=1;
       if(k==1)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b44);
       if(k==2)m->original_call.candidate_offset++;
       if(k==3)e->resource.source.generation++;
       memcpy(pre,p,n);gh_enemy202_hit_call reject={0};
       CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,5,&pc)&&pc==0x20a4e8&&!reject.phase&&
          !memcmp(pre,p,n)&&!memcmp(entry_heat,init->heat,sizeof(entry_heat))&&
          !memcmp(&random,&init->random,sizeof(random)));
       *m=genuine;e->resource=resource;
    }
    memcpy(pre,p,n);gh_enemy202_hit_call wrong_rank={0};
    CHECK(gh_enemy202_hit_0020a178(&wrong_rank,enemy,&player,4,&pc)&&pc==0x20a4e8&&!wrong_rank.phase&&
       !memcmp(pre,p,n)&&!memcmp(entry_heat,init->heat,sizeof(entry_heat))&&!memcmp(&random,&init->random,sizeof(random)));
    /* 20A608 stores the paid power. Both hits reach 20A7FC with
     * selector one and rank five. Power below ten adds five. */
    CHECK(!word(p+0x16e8)&&!word(p+0x16ec)&&p[0x17bd]==1);
    gh_enemy202_hit_call hit={0};
    const gh_actor_motion_bindings binding = m->b;
    arena_front_probe delivery = {.entry = e};
    const int crossed = trial >= 2;
    if (crossed) {
      const uint32_t points = trial == 2 ? 200 : 201, timer = trial == 2 ? 0 : 1;
      memcpy(p + 0x16e8, &points, 4);
      memcpy(p + 0x16ec, &timer, 4);
      m->b.sound = arena_pressure_sound;
      m->b.sound_context = &delivery;
      for (unsigned cue = 0; cue < 2; cue++) {
        const gh_actor_motion_status status = gh_enemy202_hit_0020a178(&hit, enemy, &player, 5, &pc);
        if (status != GH_ACTOR_MOTION_CALLEE || pc != 0x2cba48)
          fprintf(stderr, "activation cue%u status%d pc%X phase%u points%u power%u timer%u\n", cue, status,
                  pc, hit.phase, word(p + 0x16e8), word(p + 0x17b4), word(p + 0x16ec));
        CHECK(status == GH_ACTOR_MOTION_CALLEE && pc == 0x2cba48 && delivery.calls == 2 * cue + 1 &&
              word(p + 0x16e8) == (timer ? points : points + 5) && word(p + 0x16ec) == timer &&
              word(p + 0x17b4) == 5 && (word(p + 0x548) >> 16) == 616 &&
              !memcmp(&random, &init->random, sizeof(random)));
        p[0x17b4] ^= 1;
        CHECK(gh_enemy202_hit_0020a178(&hit, enemy, &player, 5, &pc) && delivery.calls == 2 * cue + 1 &&
              word(p + 0x16e8) == (timer ? points : points + 5) &&
              !memcmp(&random, &init->random, sizeof(random)));
        p[0x17b4] ^= 1;
      }
    }
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!pc&&hit.phase==5&&hit.reacted&&
       hit.effect==(stamp?0x12:0x2a)&&word(p+0x2f4)==(stamp?0x701u:0x101u)&&
       (word(p+0x548)>>16)==(stamp?580u:616u)&&word(p+0x17ac)==(stamp?616u:621u)&&
       word(p+0x17b4)==(stamp?24u:5u)&&(word(p+0x17ca)&0xffffu)==10&&
       word(p+0x16e8)==(crossed?0u:stamp?20u:5u)&&word(p+0x16ec)==(crossed?300u:0u)&&
       delivery.calls==(crossed?4u:0u)&&!memcmp(&random,&init->random,sizeof(random)));
    m->b=binding;
    if(stamp){
       const float next=24;
       CHECK(!check_twin_heat_impact(enemy,&player,hit,disc,elf,elf_size,next,616)&&
          !em14_knockdown(enemy,&player,disc,elf,elf_size,effects));
    }else{
       CHECK(gh_enemy_r103_twin_activation_critical(live.model));
       hit.phase=9;gh_game_mt expected=init->random;uint32_t draw;
       uint8_t *invalid[]={p+0x622,p+0x17ac,p+0x17b4,p+0x17c3,p+0x2f6,p+0x3ac,p+0x41c,
          &m->original_call.release_previous,body->bytes+0x4c,raw+0x1684};
       for(unsigned k=0;k<sizeof(invalid)/sizeof(*invalid);++k){
          *invalid[k]^=1;
          CHECK(gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&pc&&hit.phase==9&&
             !memcmp(&expected,&init->random,sizeof(expected)));
          *invalid[k]^=1;
       }
       for(unsigned k=0;k<3;++k)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
       CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!pc&&hit.phase==10&&
          hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical&&
          !gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
       CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
    }
 }
 memcpy(p,saved,n);*m=original;e->resource=resource;live.model->motion_owner=old_owner;
 memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=last;
 memcpy(init->heat,heat,sizeof(heat));init->random=random;
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
 free(parts);free(pre);free(saved);
 puts(stamp?"PASS EM15 Heat1B40 pre-Give sample22.799999/cursor24,616-36,critical PCM and fall,both mirrors":
    "PASS EM14 Heat1B40 active sample24/cursor25.200001,Give2A621-5,0101,3MTcritical CORE01/121,both mirrors");
 return 0;
}

static int registered_em14_amplified(gh_enemy_ems *owner,gh_game_init_state *init,
    gh_disc *disc,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects,unsigned stamp)
{
    CHECK(!check_twin_activation_short_impact(owner,init,disc,elf,elf_size,stamp));
    gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
    const gh_actor_motion *old_owner=live.model->motion_owner;
    const gh_object_view resource=entry->resource;
    gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*pre=malloc(n);
    uint8_t *parts=malloc((size_t)live.model->part_count*0x220);CHECK(saved&&bound&&pre&&parts);
    memcpy(saved,p,n);const gh_game_mt random=init->random;
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
    uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    memcpy(p+0x2f4,&(uint32_t){0x1600},4);p[0x17c3]=0;
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x1b24),
        word(resource.bytes+0x1b28),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;memcpy(p+0x430,&(float){15},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        word(p+0x430)==0x41800000u&&(word(p+0x3ac)&0xffffu)==0x900);
    gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
    memcpy(p+0x548,&(uint32_t){541u<<16|621},4);memset(p+0x54c,0,4);
    memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
    memcpy(p+0x760,&(uint32_t){0x3ccb0100},4);
    memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x770,0,4);memset(p+0x17ca,0,6);
    memset(p+0x17a4,0,8);p[0x17b9]=p[0x17bb]=p[0x17bd]=1;p[0x17ba]=2;p[0x17bc]=0;
    init->hitarea_native->last_hit_actors[body->index]=&player;
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(bound,p,n);const gh_actor_motion issued=*m;
    static const struct {uint16_t row;uint8_t mirror;} stun_cases[]={
        {0x5f0,0},{0x5f0,1},{0x1248,0},{0x1248,1},{0x1250,0},{0x1250,1},
        {0x5f8,0},{0x5f8,1},{0x600,0},{0x600,1}
    };
    /* Observe each 21A654 attack inside the authored amplification window.
     * The adjacent 144 cases include wake 5787 and flank09 6301. */
    typedef struct {unsigned row;float sample;unsigned flags,hp;} strike;
    static const strike attacks[] = {
        {0x12c, 16, 0x940, 448},
        {0x144, 20, 0x940, 438},
        {0x144, 22, 0x941, 335},
        {0x150, 18, 0x980, 448},
        {0x18c, 14, 0x900, 448},
        {0x19c, 18, 0x900, 448},
        {0x1ac, 27, 0x900, 448},
        /* dodge48/back 6158: EM14's mirrored 1600 retains 1B24 and
         * SEQ900 at sample 15, cursor 16, when Give12 takes 424 to 400. */
        {0x1b24, 15, 0x900, 424},
        {0x138, 46, 0x9c0, 462},
        {0x1b24, 28, 0x900, 459},
        {0x19c, 17, 0x902, 513},
        /* The ordinary jab can publish Give before the incoming kick. */
        {0x144, 22, 0x941, 287},
        /* heat50/late tick 6882: crossed strikes, player enters 0002p1. */
        {0x1ac, 28, 0x902, 196},
        {0x1ac, 28, 0x902, 302},
        /* finish52/back at 7004. Give12 hits the last four HP before
         * the 150 amplification interval. Keep both C1 mirrors. */
        {0x150, 11, 0x880, 4},
        /* cross52 at 7232 interrupts a 1250 front recoil after SEQ10. */
        {0x1250, 50, 0x10, 4},
        /* run57/left: second punch hits 0101 at 9 HP. Include the
         * minimum and exact-power lethal hits from the same early recoil. */
        {0x1250, 2, 0, 11},
        {0x1250, 2, 0, 9},
        {0x1250, 2, 0, 1},
        {0x1250, 2, 0, 12},
        {0x1248, 2, 0, 1},
        /* run57/right 7930 interrupts EM15's 23566C grab before SEQ1. */
        {0x1b4c, 15, 0, 9},
        /* The surviving twin at 7448 has entered the 1B40 attack window.
         * +41C at 24, +430 at 25. Cover both sides of the SEQ1 edge. */
        {0x1b40, 18, 0x900, 177},
        {0x1b40, 24, 0x901, 177},
        {0x1b40, 29, 0x901, 177},
        /* s68: Triangle interrupts the normal 1B24 windup at HP12. */
        {0x1b24, 5, 0x800, 12},
        /* s74: an authored fractional 214298 turn can be interrupted. */
        {0x10cc, 0x1.dffff4p+2f, 0, 12},
        {0x10d4, 0x1.dffff4p+2f, 0, 12},
    };
    /* The selected SEQ survives both a rank change and Heat expiring. */
    static const struct {strike hit;unsigned rank,heat,variant;} fast[]={
        {{0x1ac,28,0x902,196},5,1,0},{{0x1b40,28,0x901,196},5,1,1},
        {{0x1b40,28,0x901,196},2,1,0},{{0x1b40,27,0x901,559},5,0,1},
        /* Retained 1B48 after the rank falls during Heat. The 27.6
         * sample is the exact accumulated cursor at the double hit. */
        {{0x1b40,0x1.b9999cp+4f,0x901,68},3,1,1},
        {{0x1b40,28,0x901,196},4,1,1},
        {{0x1b40,27,0x901,68},3,0,1},{{0x1b40,28,0x901,68},4,0,1},
        {{0x1b40,26,0x901,427},5,0,1},
        {{0x1b40,24,0x901,85},3,0,0},
        /* The last 12C sample before SEQ1 already advances the cursor
         * beyond 18. Check the first active sample separately. */
        {{0x12c,0x1.17fff6p+4f,0x940,145},5,1,0},
        {{0x12c,18,0x941,145},5,1,0},
        /* The outgoing Give is still open at the retained fast sample. */
        {{0x12c,0x1.2bfff6p+4f,0x941,521},3,0,0},
        {{0x144,19,0x940,529},5,0,0},
        /* 800 has expired but 100 and Give1 remain until 23. */
        {{0x144,0x1.67fff6p+4f,0x141,509},5,0,0},
        /* SEQ800 has closed. The retained fast sample still has
         * SEQ100 even when the next cursor has crossed frame 22. */
        {{0x150,0x1.37fffcp+4f,0x180,400},5,0,0},
        {{0x150,20,0x180,580},5,0,0},
        {{0x150,0x1.4ffffcp+4f,0x180,580},5,0,0},
        /* EM14 and EM15 retain different 221718 pairs. On the last
         * EM15 contact the next cursor has already crossed frame 56. */
        /* Heat on the retained fast 1B24 between punches,
         * after the second Give. Capture both binary32 cursors exactly. */
        {{0x1b24,0x1.2dfffcp+5f,0x900,621},5,1,0},
        {{0x1b24,0x1.2ffffap+4f,0x901,63},5,0,0},
        {{0x1b24,20,0x900,463},5,0,0},
        {{0x1b24,16,0x900,618},5,0,0},{{0x1b24,42,0x900,558},5,0,0},
        {{0x1b40,22,0x900,510},5,0,0},
        /* The paired thrust is tracking, variant 1, before SEQ1. */
        {{0x1b40,0x1.466664p+4f,0x900,583},5,0,1},
        {{0x18c,0x1.0ccccap+4f,0x901,618},5,0,0},
        /* Reciprocal Give12 after the enemy has lowered the player's rank. */
        {{0x18c,0x1.0ccccap+4f,0x901,395},3,0,0},
        {{0x19c,21.5f,0x901,395},3,0,0},
        {{0x1ac,28,0x902,395},3,0,0},
        {{0x1ac,29,0x902,395},3,0,0},
        {{0x138,44,0x9c0,618},5,0,0},
        {{0x138,55,0x9c2,618},5,0,0},
        /* The hit arrives at rank two with the fast 140 sequence still active. */
        {{0x138,55.20001984f,0x9c2,307},2,0,0}
    };
    enum { ATTACK=14, HIGH=ATTACK+2*sizeof(attacks)/sizeof(*attacks),
           STUN=HIGH+2*sizeof(fast)/sizeof(*fast) };
    for(unsigned trial=stamp?ATTACK:0;trial<STUN+sizeof(stun_cases)/sizeof(stun_cases[0]);trial++){
        const int high=trial>=HIGH&&trial<STUN;
        const unsigned index=high?(trial-HIGH)/2:0;
        float next=0;
        int active_jab=0;
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        memcpy(body->bytes+0x4c,&(uint32_t){trial==1?11:12},4);
        if(trial==2)m->original_call.release_previous=0;
        if(trial==3)m->original_call.blend_frames=m->blend_frames=3;
        if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b84);
        if(trial==5)entry->resource.source.generation++;
        if(trial==6)p[0x2f7]=1;
        if(trial==7)m->b.borrowed_resource_handle=1;
        if(trial==8)p[0x17ba]=3;
        if(trial==9)p[0x16d5]^=0x20;
        if(trial==10)p[0x3ac]=4;
        if(trial==11)memcpy(p+0x54a,&(uint16_t){24},2);
        if(trial>=STUN){
            /* Interrupt either side of 2581FC with the same published
             * Give12. At tick 4926 the mirrored 1250 had reached sample 3. */
            const unsigned i=trial-STUN;
            const size_t row=stun_cases[i].row;
            const int collateral=row==0x5f8||row==0x600;
            if(collateral&&!stamp)continue;
            const int front=row==0x1248||row==0x1250;
            const float start=collateral?34:front?2:stamp?37:35;
            gh_actor_motion_call stun={0};
            memcpy(p+0x2f4,&(uint32_t){collateral?0x1101:front?0x0101:0x0f01},4);
            p[0x17c3]=stun_cases[i].mirror;
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&stun,m,&m->b,word(resource.bytes+row),
                word(resource.bytes+row+4),0,front?2:3,p[0x17c3]?2:0,1)&&
                !gh_actor_motion_call_step_002a8578(&stun)&&stun.complete);
            p[0x2f6]=1;memcpy(p+0x430,&start,4);
            const gh_actor_motion_bindings before_step=m->b;
            /* Frame 34 of 5F8 emits the third AA before the interruption. */
            if(row==0x5f8){m->b.sound=twin_attack_sample_sound;m->b.sound_context=m->b.model;}
            CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                word(p+0x430)==(front?0x40400000u:collateral?0x420c0000u:stamp?0x42180000u:0x42100000u)&&!(word(p+0x3ac)&0xffffu));
            m->b=before_step;
            memcpy(p+0x54a,&(uint16_t){collateral?216:front?472:stamp?429:412},2);memcpy(p+0x17cc,&(float){100},4);
            memcpy(p+0x16d0,&(uint32_t){collateral?0x04200882:0x04200082},4);
            if(collateral){memset(p+0x16e8,0,4);memcpy(p+0x16ec,&(uint32_t){250},4);}
            memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        }else if(trial>=ATTACK){
            const strike test=high?fast[index].hit:attacks[(trial-ATTACK)/2];
            const unsigned row=test.row;
            if((row==0x1b24&&stamp)||(row==0x138&&!stamp))continue;
            const float sample=test.sample;
            /* EM04 high-rank 1AC and 1B40 advance at different rates. */
            float rate=1;
            if (row == 0x10cc || row == 0x10d4) {
              const size_t seq = word(resource.bytes + row + 4);
              memcpy(&rate, resource.bytes + seq + 36, 4);
            }
            if(high){
                const size_t seq=word(resource.bytes+row+8);
                CHECK(seq<=resource.file_extent&&resource.file_extent-seq>=40&&word(resource.bytes+seq+8)==0x10020u);
                memcpy(&rate,resource.bytes+seq+36,4);
                CHECK(rate>1.0f&&rate<1.51f);
                if(row==0x1ac&&sample==29)rate=1;
            }
            next=sample+rate;
            if(high&&fast[index].heat&&row==0x1b24)next=0x1.37fffcp+5f;
            gh_actor_motion_call attack={0};
            memcpy(p+0x2f4,&(uint32_t){row==0x1b4c?0x4b00:row==0x1b40?0x01001700:(row==0x1250||row==0x1248)?0x0101:(row==0x1b24||row==0x138)?0x1600:0x1500},4);p[0x17c3]=(uint8_t)(trial&1);
            if(row==0x10cc||row==0x10d4)memcpy(p+0x2f4,&(uint32_t){0x800},4);
            m->b.sound=row==0x150?twin_swing_150_sound:twin_attack_sample_sound;
            m->b.sound_context=live.model;
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(
                      &attack, m, &m->b, word(resource.bytes + row),
                      word(resource.bytes + row + (high ? 8 : 4)), 0,
                      (row == 0x10cc || row == 0x10d4)   ? 5
                      : row == 0x1b40                    ? 3
                      : (row == 0x1250 || row == 0x1248) ? 2
                                                         : 10,
                      2 * p[0x17c3], 1) &&
                  !gh_actor_motion_call_step_002a8578(&attack) && attack.complete);
            p[0x2f6]=1;memcpy(p+0x430,&sample,4);
            CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                !memcmp(p+0x430,&next,4)&&m->sequence_time==sample&&(word(p+0x3ac)&0xffffu)==test.flags);
            memcpy(p+0x54a,&(uint16_t){(uint16_t)test.hp},2);
            if (row == 0x10cc || row == 0x10d4) {
              memcpy(p + 0x16d0, &(uint32_t){0x04200000}, 4);
              memcpy(p + 0x16d4, &(uint32_t){0x08001001}, 4);
            }
            if(!high&&((row==0x144&&test.hp==287)||(row==0x1ac&&test.hp==302))){
                active_jab=1;
                memcpy(p+0x16d0,&(uint32_t){0x04300002},4);
            }
            if(row==0x1b24&&!high&&sample==28){
                /* Activation interrupts the retained 1600 before the next
                 * punch. Only the cue is amplified, including on retry. */
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);p[0x622]=1;
                memcpy(raw+0x2f4,&(uint32_t){0x10800},4);raw[0x1684]=1;
                memcpy(raw+0x15f4,&(uint32_t){0x10},4);init->heat[0x10]=1;
                memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);
                memcpy(body->bytes+0x4c,&(uint32_t){5},4);
                gh_enemy202_hit_call pulse={0};
                CHECK(!gh_enemy202_hit_0020a178(&pulse,enemy,&player,3,&pc)&&!pc&&
                    pulse.phase==5&&pulse.reacted&&pulse.effect==0x2a&&word(p+0x2f4)==0x101&&
                    word(p+0x17ac)==459&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==454);
                gh_game_mt expected=init->random;
                pulse.phase=9;
                uint8_t *invalid[]={p+0x622,p+0x17ac,p+0x17b4,p+0x17c3,p+0x2f6,p+0x3ac,
                    p+0x41c,&m->original_call.release_previous,body->bytes+0x4c,raw+0x1684};
                for(unsigned i=0;i<sizeof(invalid)/sizeof(*invalid);++i){
                    *invalid[i]^=1;
                    CHECK(gh_enemy202_impact_00271810(&pulse,enemy,&player,&pc)&&pc&&pulse.phase==9&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                    *invalid[i]^=1;
                }
                uint32_t draw;
                for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                CHECK(!gh_enemy202_impact_00271810(&pulse,enemy,&player,&pc)&&!pc&&pulse.phase==10&&
                    pulse.impact.bank==0x58&&pulse.impact.index==0x12&&pulse.impact.heat_after_critical&&
                    !gh_enemy202_impact_00271810(&pulse,enemy,&player,&pc)&&
                    !memcmp(&expected,&init->random,sizeof(expected))&&(word(p+0x548)>>16)==454);
                init->random=random;
                memcpy(body->bytes+0x46,&(uint16_t){0x12},2);raw[0x1684]=0;
                memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
                continue;
            }
            if(row==0x1248){
                memcpy(p+0x16d0,&(uint32_t){0x04200802},4);
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                memcpy(p+0x17ca,&(uint16_t){9},2);
            }
            if(row==0x1b24&&high&&(test.flags&3)){
                CHECK(word(p+0x41c)==0x4197fffdu&&word(p+0x430)==0x41a1fffdu);
                memset(p+0x5fc,0,4);
                gh_enemy202_hit_call early={0};
                CHECK(gh_enemy202_hit_0020a178(&early,enemy,&player,5,&pc)&&pc==0x20a4e8&&
                    !early.phase&&(word(p+0x548)>>16)==test.hp);
                memcpy(p+0x16d0,&(uint32_t){0x04300002},4);
            }
            if(row==0x1b24&&high&&(test.sample==42||(test.flags&3))){
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                memset(p+0x5fc,0,4);
                gh_enemy202_hit_call missing_latch={0};
                CHECK(gh_enemy202_hit_0020a178(&missing_latch,enemy,&player,5,&pc)&&
                    pc==0x20a4e8&&!missing_latch.phase);
                memcpy(p+0x5fc,&(uint32_t){1},4);
            }
            if(row==0x138){
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                if(test.flags&2)memcpy(p+0x16d0,&(uint32_t){0x04300002},4);
            }
            if(row==0x1b4c){
                CHECK(m->motion.offset==0x4f3b40&&m->sequence_offset==0x4f5c00&&!ended);
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
            }
            if(high&&!fast[index].heat&&(test.flags&3)&&
                (row==0x12c||row==0x144||row==0x18c||row==0x19c||row==0x1ac)){
                if(row==0x12c||row==0x144)CHECK(word(p+0x41c)==(row==0x12c?0x4195fffbu:0x41b3fffbu)&&
                    word(p+0x430)==(row==0x12c?0x419ffffbu:0x41bdfffbu));
                if(row==0x18c)CHECK(word(p+0x41c)==0x41866665&&word(p+0x430)==0x418ffffe);
                const int final_give=row==0x1ac&&sample==29;
                CHECK(gh_twin_fast_span(m,row==0x1ac?29:m->motion.frames)==!final_give&&
                    (word(p+0x440)==0x3f800000u)==final_give);
                const gh_actor_motion issued=*m;
                for(unsigned i=0;i<4;i++){
                    gh_enemy202_hit_call bad={0};
                    if(i)memcpy(p+0x16d0,&(uint32_t){0x04300002},4);
                    if(i==1)m->step_dt=final_give?1.5f:1;
                    if(i==2)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(final_give?0x1a4:row+4));
                    if(i==3)m->original_call.candidate_offset++;
                    memcpy(pre,p,n);
                    const gh_actor_motion_status rejected=gh_enemy202_hit_0020a178(&bad,enemy,&player,fast[index].rank,&pc);
                    if(!rejected||pc!=0x20a4e8||bad.phase)
                        fprintf(stderr,"fast Give row%X rank%u fault%u status%d pc%08X phase%u\n",
                            row,fast[index].rank,i,rejected,pc,bad.phase);
                    CHECK(rejected&&pc==0x20a4e8&&!bad.phase&&!memcmp(pre,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
                    *m=issued;
                }
            }
            if(row==0x1b40){
                if(high&&test.hp==68&&fast[index].heat)CHECK(word(p+0x41c)==0x41dcccce&&word(p+0x430)==0x41e66668);
                if(high)p[0x2f7]=(uint8_t)fast[index].variant;
                if(high&&!fast[index].heat&&test.sample<23){
                    if(fast[index].variant)CHECK(word(p+0x41c)==0x41a33332&&word(p+0x430)==0x41accccc);
                    memcpy(p+0x5fc,&(uint32_t){1},4);
                    gh_enemy202_hit_call stale={0};
                    CHECK(gh_enemy202_hit_0020a178(&stale,enemy,&player,5,&pc)&&pc==0x20a4e8&&!stale.phase);
                    memset(p+0x5fc,0,4);
                }else{
                    memcpy(p+0x16d0,&(uint32_t){0x04300002},4);
                    if(high&&!fast[index].heat&&!fast[index].variant){
                        /* 230EC8 latched the active thrust even though the
                         * interrupted move still has variant zero. */
                        memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                        memset(p+0x5fc,0,4);
                        gh_enemy202_hit_call stale={0};memcpy(pre,p,n);
                        CHECK(gh_enemy202_hit_0020a178(&stale,enemy,&player,fast[index].rank,&pc)&&
                            pc==0x20a4e8&&!stale.phase&&!memcmp(pre,p,n)&&
                            !memcmp(&init->random,&random,sizeof(random)));
                        memcpy(p+0x5fc,&(uint32_t){1},4);
                    }
                    if(high&&test.sample==26){
                        p[0x16d1]|=8;
                        memset(p+0x16e8,0,4);memcpy(p+0x16ec,&(uint32_t){300},4);
                    }
                    memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                }
            }
        }else if(trial>=12){
            memcpy(p+0x54a,&(uint16_t){trial==12?544:462},2);
            if(trial==13)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
                word(p+0x430)==0x41880000u&&(word(p+0x3ac)&0xffffu)==0x900);
        }
        const unsigned prior=word(p+0x548)>>16;
        const int lethal=prior&&prior<=12;
        const int heated=high?fast[index].heat:!active_jab&&(word(p+0x3ac)&0xffffu)==0x902;
        const int heat_combo=heated&&high&&fast[index].hit.row==0x1b24;
        if(heated){
            init->heat[0x10]=1;p[0x622]=1;
            const int windup=high&&fast[index].hit.row==0x12c&&fast[index].hit.sample<18;
            if(windup)CHECK(word(p+0x41c)==0x418bfffbu&&word(p+0x430)==0x4195fffbu);
            memcpy(p+0x16d0,&(uint32_t){windup||heat_combo?0x04200002:0x04300002},4);
            if(heat_combo){
                CHECK(word(p+0x41c)==0x4216fffeu&&word(p+0x430)==0x421bfffeu&&
                    word(p+0x440)==0x3f9ffffbu&&m->sequence_offset==0x4ed8c0&&
                    m->motion.offset==0x4eb2c0&&m->motion.frames==78);
                memcpy(p+0x5fc,&(uint32_t){1},4);
                memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
                memset(p+0x16e8,0,8);
            }
            memcpy(raw+0x2f4,&(uint32_t){heat_combo?0x10b00:0x10002},4);
            memcpy(raw+0x15f4,&(uint32_t){0x510},4);
        }
        const int thrust=word(p+0x2f4)==0x01011700u;
        if(thrust&&!high){
            uint8_t *key[]={p+0x17c3,p+0x41c,p+0x436,p+0x2f7,&m->original_call.release_previous};
            for(unsigned k=0;k<sizeof(key)/sizeof(*key);++k){
                gh_enemy202_hit_call reject={0};
                *key[k]^=1;memcpy(pre,p,n);
                CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,2,&pc)&&pc==0x20a4e8&&
                    !reject.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat))&&
                    !memcmp(&init->random,&random,sizeof(random)));
                *key[k]^=1;
            }
        }
        const int normal_heat_jab=heated&&!high&&trial>=ATTACK&&trial<HIGH&&attacks[(trial-ATTACK)/2].row==0x19c;
        const int stunned_front=trial>=STUN&&m->blend_frames==2;
        const int last_recoil=lethal&&prior==11;
        if(last_recoil)memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        const unsigned rank=last_recoil?3:high?fast[index].rank:
            (normal_heat_jab||stunned_front||(word(p+0x2f4)==0x11600&&stamp))?3:(thrust||active_jab)?2:1;
        if(high&&fast[index].hit.row==0x150){
            const gh_actor_motion saved=*m;
            const uint32_t bits=word(p+0x41c);
            if(fast[index].hit.hp==400)CHECK(bits==0x419bfffeu&&word(p+0x430)==0x41a7fffeu);
            for(unsigned i=0;i<2;i++){
                /* A matching cursor cannot authenticate a stale mask. */
                m->sequence_time=i?22.0f:19.0f;
                memcpy(p+0x41c,&m->sequence_time,4);
                memcpy(pre,p,n);
                gh_enemy202_hit_call stale={0};
                CHECK(gh_enemy202_hit_0020a178(&stale,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                    !stale.phase&&!memcmp(pre,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
            }
            *m=saved;memcpy(p+0x41c,&bits,4);
        }
        if(heated&&high&&fast[index].hit.row==0x12c){
            gh_enemy202_hit_call reject={0};
            const gh_game_mt before=init->random;
            p[0x16d2]^=0x10;
            memcpy(pre,p,n);
            CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                !reject.phase&&!memcmp(pre,p,n)&&!memcmp(&before,&init->random,sizeof(before)));
            p[0x16d2]^=0x10;
        }
        if(high&&thrust){
            gh_enemy202_hit_call reject={0};
            const size_t bound_seq=m->original_call.candidate_offset;
            m->original_call.candidate_offset=word(resource.bytes+0x1b44);
            memcpy(pre,p,n);
            CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                !reject.phase&&!memcmp(pre,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
            m->original_call.candidate_offset=bound_seq;
            entry->resource.size=resource.file_extent-1;
            CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&
                !reject.phase&&!memcmp(pre,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
            entry->resource.size=resource.size;
        }
        if(high&&word(p+0x2f4)==0x11600){
            uint8_t combo_heat[sizeof(init->heat)];memcpy(combo_heat,init->heat,sizeof(combo_heat));
            CHECK(gh_twin_amplified_combo(m,p,stamp)&&!gh_twin_amplified_combo(m,p,stamp^1));
            if(rank==2&&stamp){
                const size_t issued_sequence=m->original_call.candidate_offset;
                CHECK(issued_sequence==word(resource.bytes+0x140));
                m->original_call.candidate_offset=word(resource.bytes+0x13c);
                gh_enemy202_hit_call stale={0};memcpy(pre,p,n);
                CHECK(gh_enemy202_hit_0020a178(&stale,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                    !stale.phase&&!memcmp(pre,p,n)&&!memcmp(combo_heat,init->heat,sizeof(combo_heat))&&
                    !memcmp(&init->random,&random,sizeof(random)));
                m->original_call.candidate_offset=issued_sequence;
            }
            uint8_t *key[]={p+0x17c3,p+0x41c,p+0x436,p+0x3ac,&m->original_call.release_previous};
            for(unsigned k=0;k<sizeof(key)/sizeof(*key);k++){
                gh_enemy202_hit_call reject={0};
                *key[k]^=1;memcpy(pre,p,n);
                CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                    !reject.phase&&!memcmp(pre,p,n)&&!memcmp(combo_heat,init->heat,sizeof(combo_heat))&&
                    !memcmp(&init->random,&random,sizeof(random)));
                *key[k]^=1;
            }
            if(heat_combo){
                CHECK(gh_twin_heat_combo_sample(m,p));
                const gh_actor_motion genuine=*m;
                const gh_object_view genuine_resource=entry->resource;
                uint8_t *bad[]={p+0x5fc,p+0x622,p+0x16d4,p+0x440,p+0x430,
                    p+0x16d0,body->bytes+0x44,body->bytes+0x4c};
                for(unsigned k=0;k<sizeof(bad)/sizeof(*bad);++k){
                    *bad[k]^=1;memcpy(pre,p,n);
                    gh_enemy202_hit_call reject={0};
                    CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                        !reject.phase&&!memcmp(pre,p,n)&&!memcmp(combo_heat,init->heat,sizeof(combo_heat))&&
                        !memcmp(&init->random,&random,sizeof(random)));
                    *bad[k]^=1;
                }
                for(unsigned k=0;k<4;++k){
                    if(k==0)m->step_dt=1;
                    if(k==1)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b28);
                    if(k==2)m->original_call.candidate_offset++;
                    if(k==3)entry->resource.source.generation++;
                    memcpy(pre,p,n);gh_enemy202_hit_call reject={0};
                    CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player,rank,&pc)&&pc==0x20a4e8&&
                        !reject.phase&&!memcmp(pre,p,n)&&!memcmp(combo_heat,init->heat,sizeof(combo_heat))&&
                        !memcmp(&init->random,&random,sizeof(random)));
                    *m=genuine;entry->resource=genuine_resource;
                }
            }
        }
        memcpy(pre,p,n);gh_enemy202_hit_call hit={0};
        const int crossed=last_recoil||stunned_front||(high&&!stamp&&fast[index].hit.row==0x1b24&&fast[index].hit.sample==20);
        arena_front_probe pressure={.entry=entry};
        const gh_actor_motion_bindings prior_bindings=m->b;
        if(crossed){
            m->b.sound=arena_pressure_sound;m->b.sound_context=&pressure;
            const unsigned points=stunned_front?200:185,power=(last_recoil||stunned_front)?12:24;
            memcpy(p+0x16e8,&points,4);memset(p+0x16ec,0,4);
            for(unsigned cue=0;cue<2;cue++){
                const gh_actor_motion_status next_cue=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
                if(next_cue!=GH_ACTOR_MOTION_CALLEE||pc!=0x2cba48||pressure.calls!=2*cue+1)
                    fprintf(stderr,"sampled pressure trial%u cue%u status%u pc%X phase%u calls%u hp%u power%u\n",
                        trial,cue,next_cue,pc,hit.phase,pressure.calls,word(p+0x548)>>16,word(p+0x17b4));
                CHECK(next_cue==GH_ACTOR_MOTION_CALLEE&&
                    pc==0x2cba48&&pressure.calls==2*cue+1&&(word(p+0x548)>>16)==(last_recoil?0:prior-power)&&
                    word(p+0x16e8)==points+20&&word(p+0x17ac)==prior&&word(p+0x17b4)==power);
                gh_enemy202_hit_call pending=hit;
                if(stunned_front){
                    memset(p+0x17cc,0,4);
                    CHECK(gh_enemy202_hit_0020a178(&pending,enemy,&player,rank,&pc)&&
                        pressure.calls==2*cue+1&&word(p+0x16e8)==220&&!memcmp(&init->random,&random,sizeof(random)));
                    memcpy(p+0x17cc,&(float){100},4);pending=hit;
                }
                p[0x17ac]^=last_recoil?16:1;
                CHECK(gh_enemy202_hit_0020a178(&pending,enemy,&player,rank,&pc)&&pc==0x26ecd0&&
                    pressure.calls==2*cue+1&&!memcmp(&init->random,&random,sizeof(random)));
                p[0x17ac]^=last_recoil?16:1;
            }
        }
        gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
        if(crossed){
            CHECK(!word(p+0x16e8)&&word(p+0x16ec)==300&&pressure.calls==4);
            m->b=prior_bindings;
        }
        if(thrust&&(result||pc||word(p+0x2f4)!=0x0701))
            fprintf(stderr,"twin thrust status%d pc%08X state%X phase%u hp%u prior%u power%u\n",
                result,pc,word(p+0x2f4),hit.phase,word(p+0x548)>>16,word(p+0x17ac),word(p+0x17b4));
        CHECK(!memcmp(&init->random,&random,sizeof(random)));
        if(lethal){
            if(result||pc||word(p+0x2f4)!=0x0701)fprintf(stderr,"twin lethal status%d pc%08X state%X phase%u hp%u prior%u power%u\n",
                result,pc,word(p+0x2f4),hit.phase,word(p+0x548)>>16,word(p+0x17ac),word(p+0x17b4));
            CHECK(!result&&!pc&&hit.reacted&&word(p+0x2f4)==0x0701&&!(word(p+0x548)>>16)&&
                word(p+0x17ac)==prior&&word(p+0x17b4)==12&&p[0x17c3]==pre[0x17c3]);
            CHECK(!em14_knockdown(enemy,&player,disc,elf,elf_size,effects));
            continue;
        }
        if(trial>=12){
            CHECK(!result&&!pc&&hit.reacted&&word(p+0x2f4)==0x0701&&
                (word(p+0x548)>>16)==(word(pre+0x548)>>16)-(heated?36u:trial>=STUN?12u:24u)&&
                p[0x17c3]==pre[0x17c3]);
            if(heat_combo)CHECK(prior==621&&(word(p+0x548)>>16)==585&&word(p+0x17ac)==621&&
                word(p+0x17b4)==24&&(word(p+0x17ca)&0xffffu)==10&&word(p+0x16e8)==20&&
                !word(p+0x16ec)&&word(p+0x5fc)==1&&word(raw+0x2f4)==0x10b00&&word(raw+0x15f4)==0x510);
            if(heated)CHECK(!check_twin_heat_impact(enemy,&player,hit,disc,elf,elf_size,next,prior));
            CHECK(!em14_knockdown(enemy,&player,disc,elf,elf_size,effects));
            if(heated){
                memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
                printf("PASS twin %X rank %u Heat Give12 HP%u to %u, 271810 retry, CORE01/121 and fall\n",
                    high?fast[index].hit.row:attacks[(trial-ATTACK)/2].row,rank,prior,prior-36);
            }
            continue;
        }
        if(trial){
            CHECK(result&&pc==0x20a4e8&&!hit.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat)));
            continue;
        }
        if(result||pc)fprintf(stderr,"EM14 amplified status%d pc%08x phase%u\n",result,pc,hit.phase);
        CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0701&&
            (word(p+0x548)>>16)==517&&word(p+0x17ac)==541&&word(p+0x17b4)==24&&
            word(p+0x17a4)==24&&word(p+0x17a8)==24&&word(p+0x54c)==0x40400000);
        CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
        memcpy(pre,p,n);uint8_t after[sizeof(heat)];memcpy(after,init->heat,sizeof(heat));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,1,&pc)&&!memcmp(pre,p,n)&&
            !memcmp(after,init->heat,sizeof(heat))&&!memcmp(&init->random,&random,sizeof(random)));
    }
    memcpy(p,saved,n);*m=old;entry->resource=resource;live.model->motion_owner=old_owner;
    memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=last;
    memcpy(init->heat,heat,sizeof(heat));
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
    free(parts);free(pre);free(bound);free(saved);
    if(!stamp)puts("PASS EM14 1B24 sample16 1600p1 amplified Give12 541-24 and both mirrors 424-24, 0701 without counter RNG, retry and 11 rejects");
    return 0;
}
