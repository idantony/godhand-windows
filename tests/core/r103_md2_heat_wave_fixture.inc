static gh_actor_motion_status arena_landed_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 arena_front_probe *probe=context;
 if(cue->sequence_owner){*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model&&
       cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
 if(!probe->calls++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle = 1;
 *pc = 0;
 return GH_ACTOR_MOTION_OK;
}

typedef struct {
  const gh_enemy_entry *entry;
  unsigned calls[2];
} arena_heat_pressure_probe;
static gh_actor_motion_status arena_heat_pressure_sound(void *context, const gh_motion_sound_request *cue,
                                                        uint32_t *handle, uint32_t *pc)
{
  arena_heat_pressure_probe *probe = context;
  if (cue->sequence_owner) {
    *handle = 0;
    *pc = 0;
    return GH_ACTOR_MOTION_OK;
  }
  CHECK(cue->actor == &probe->entry->object.view && cue->model == &probe->entry->initialize.model.model);
  const unsigned local = cue->bank == 1;
  CHECK((!local && !cue->bank && cue->program == 0xf7) ||
        (local && cue->program == (int16_t)(word(cue->actor->bytes + 0x424) + 0x14u)));
  CHECK(!local || probe->calls[0] == 2);
  if (!probe->calls[local]++) {
    *pc = 0x2cba48;
    return GH_ACTOR_MOTION_CALLEE;
  }
  *handle = 1;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

/* Reuse the live MD2 attack sampled at frame nine by the counter test.
 * The follow-up 24DD3C clip is issued separately for the expiry case. */
static int check_arena_md2_heat_wave(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_game_init_state *init,gh_object_opacity_environment *opacity,const uint8_t *elf,size_t elf_size)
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
 for(unsigned expiry=0;expiry<=7;++expiry){
  const int landed=expiry==3,lethal=expiry>=4,grab=lethal&&expiry!=7;
  const unsigned left=lethal?(expiry==4||expiry==7?4:expiry==5?1:5):landed?0:28;
  *m=original;memcpy(p,saved,size);
  if(grab){
   memcpy(p+0x2f4,&(uint32_t){0x4b00},4);
   memcpy(p+0x16d0,&(uint32_t){0x04a00002},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
   p[0x17c3]=0;
   gh_actor_motion_call bind={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0xc5c),
    word(r.bytes+0xc60),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;
   int ended=0;uint32_t pc=0;
   memcpy(p+0x430,&(float){expiry==6?10:8},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&!(word(p+0x3ac)&0xffffu));
  }
  if(expiry==1||expiry==7){
   memcpy(p+0x2f4,&(uint32_t){0x101},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   gh_actor_motion_call bind={0};const size_t row=0x9d0;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
    word(r.bytes+row+4),0,2,2u*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;
   int ended=0;uint32_t pc=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  }
  if(expiry==2){
   int ended=0;uint32_t pc=0;
   for(unsigned i=0;i<40;i++)
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   CHECK(m->sequence_time==48&&!word(p+0x3ac));
  }
  if(landed){
   memcpy(p+0x2f4,&(uint32_t){0x102},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   gh_actor_motion_call bind={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0xb44),
    word(r.bytes+0xb48),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;
   int ended=0;uint32_t pc=0;
   for(unsigned i=0;i<10;i++)
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   CHECK(m->sequence_time==9&&word(p+0x3ac)==0x208);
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
   memcpy(p+0x54a,&(uint16_t){left},2);memset(p+0x54c,0,4);
   memcpy(p+0x17ac,&(uint32_t){left+24},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   if(landed){memset(p+0x54a,0,2);memcpy(p+0x17ac,&(uint32_t){23},4);}
   if(trial==1)raw[0x1674]=0;
   if(trial==2)body->bytes[0x60]=1;
   if(trial==3)body->bytes[0x44]=11;
   if(trial==4)m->original_call.release_previous=0;
   if(trial==5)m->sequence_offset+=4;
   if(trial==6)p[0x17bc]=1;
   if(trial==7)raw[0x1684]=0;
   if(trial==8){
    if(landed)memcpy(p+0x17ac,&(uint32_t){25},4);
    else memcpy(p+0x16e8,&(uint32_t){196},4);
   }
   /* A live attack and standing recoil share pressure. Floor and
    * lethal hits still take their distinct reactions. */
   const int pressure_case = trial == 8 && !lethal && !landed;
   arena_heat_pressure_probe pressure = {.entry = &enemy->entry};
   if (pressure_case) {
     m->b.sound = arena_heat_pressure_sound;
     m->b.sound_context = &pressure;
   }
   const uint32_t total = word(p + 0x17a4), recent = word(p + 0x17a8);
   gh_enemy202_hit_call hit={0};uint32_t pc=0;
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
   if((!trial&&status)||(trial&&!status))
    fprintf(stderr,"MD2 wave expiry%u trial%u state%x pc%X phase%u status%u\n",expiry,trial,word(p+0x2f4),pc,hit.phase,status);
   if (pressure_case) {
     CHECK(status == GH_ACTOR_MOTION_CALLEE && pc == 0x2cba48 && pressure.calls[0] == 1 &&
           !pressure.calls[1] && hit.pressure_sound.model == m->b.model && !hit.pressure_sound.bank &&
           word(p + 0x17ac) == 28 && word(p + 0x17b4) == 5 && (word(p + 0x548) >> 16) == 23 &&
           word(p + 0x17a4) == total + 5 && word(p + 0x17a8) == recent + 5 && word(p + 0x16e8) == 201 &&
           !word(p + 0x16ec) && !memcmp(&before, &init->random, sizeof(before)));
     CHECK(gh_enemy202_hit_0020a178(&hit, enemy, player, 3, &pc) == GH_ACTOR_MOTION_CALLEE &&
           pc == 0x2cba48 && pressure.calls[0] == 2 && pressure.calls[1] == 1 &&
           hit.pressure_sound.bank == 1 && word(p + 0x17ac) == 28 && (word(p + 0x548) >> 16) == 23 &&
           word(p + 0x16e8) == 201 && !word(p + 0x16ec) && word(p + 0x17a4) == total + 5 &&
           word(p + 0x17a8) == recent + 5 && !memcmp(&before, &init->random, sizeof(before)));
     CHECK(!gh_enemy202_hit_0020a178(&hit, enemy, player, 3, &pc) && !pc && pressure.calls[0] == 2 &&
           pressure.calls[1] == 2 && hit.phase == 5 && hit.reacted && hit.effect == 0x2a &&
           word(p + 0x2f4) == 0x101 && word(p + 0x17ac) == 28 && (word(p + 0x548) >> 16) == 23 &&
           word(p + 0x17b4) == 5 && !word(p + 0x16e8) && word(p + 0x16ec) == 300 && !word(p + 0x16dc) &&
           word(p + 0x54c) == 0x40400000u && word(p + 0x17a4) == total + 5 &&
           word(p + 0x17a8) == recent + 5);
     CHECK(!gh_enemy202_hit_0020a178(&hit, enemy, player, 3, &pc) && pressure.calls[0] == 2 &&
           pressure.calls[1] == 2 && (word(p + 0x548) >> 16) == 23 && word(p + 0x17ac) == 28 &&
           !word(p + 0x16e8) && word(p + 0x16ec) == 300 && word(p + 0x17a4) == total + 5 &&
           word(p + 0x17a8) == recent + 5);
   } else if (trial)
     CHECK(status && !hit.phase && (word(p + 0x548) >> 16) == left);
   else if(lethal){
    CHECK(!status&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==0x301&&
      !(word(p+0x548)>>16)&&word(p+0x17ac)==left&&word(p+0x17b4)==5&&word(p+0x16e8)==105&&
      gh_enemy_md2_exhaustion_launch(enemy,player));
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)&&word(p+0x17ac)==left&&
      word(p+0x16e8)==105&&!memcmp(&before,&init->random,sizeof(before)));
    memcpy(p+0x16d0,&(uint32_t){0x04200002u},4);memcpy(p+0x16d4,&(uint32_t){0x08000000u},4);
    CHECK(gh_enemy_md2_exhaustion_launch(enemy,player)&&gh_actor_motion_registered_em0a_recoil(&m->b));
    for(unsigned wrong=0;wrong<3;++wrong){
     memcpy(p+0x17ac,&(uint32_t){wrong==0?0:wrong==1?6:left},4);
     if(wrong==2)p[0x54a]=1;
     CHECK(!gh_enemy_md2_exhaustion_launch(enemy,player)&&!gh_actor_motion_registered_em0a_recoil(&m->b));
     p[0x54a]=0;
    }
   }else if(landed){
    gh_game_mt expected=before;uint32_t draw;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!status&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==0x1301);
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc));
    CHECK(gh_enemy_md2_landed_wave(enemy,player)&&!word(p+0x17ac)&&word(p+0x17b4)==5&&
          !(word(p+0x548)>>16)&&word(p+0x16e8)==100&&!memcmp(&expected,&init->random,sizeof(expected)));
    const unsigned old_count=p[0x1866];
    arena_front_probe probe={.entry=&enemy->entry};
    m->b.sound=arena_landed_sound;m->b.sound_context=&probe;
    gh_enemy202_move move={.stage=8,.player_aux_698_known=1,.damage=hit};
    CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
    CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
          move.frontier==0x2cba48&&probe.calls==1&&move.pending_ai_pc==0x259548&&
          !gh_game_mt_next_0030f348(&expected,&draw)&&p[0x17c3]==(draw&1)&&
          !memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(p[0x1866]==(uint8_t)(old_count+1)&&m->motion.offset==word(r.bytes+0xb1c)&&
          m->sequence_offset==word(r.bytes+0xb20)&&m->blend_frames==3&&m->flags==2*p[0x17c3]);
    m->original_call.candidate_offset++;
    CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
          move.frontier==0x259548&&probe.calls==1);
    m->original_call.candidate_offset--;
    status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    if(status)fprintf(stderr,"landed wave status%u pc%x stage%u phase%u\n",status,move.frontier,move.stage,move.state1_phase);
    CHECK(!status&&move.original_returned&&probe.calls==2&&p[0x1866]==(uint8_t)(old_count+1)&&
          word(p+0x2f4)==0x11301u&&gh_actor_motion_bound_landed_wave(m)&&
          m->sequence_time==0&&word(p+0x3ac)==0x208&&!memcmp(&expected,&init->random,sizeof(expected)));
    init->random=before;
   }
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
