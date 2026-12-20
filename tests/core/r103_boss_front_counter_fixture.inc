/* Exercise the two arena timer families through the suspended 274238
 * cue and the first 23AFD8 call. Neither caller takes a CD00 draw. */
typedef struct { gh_enemy_entry *entry;unsigned calls; } arena_front_probe;
static gh_actor_motion_status arena_front_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 arena_front_probe *probe=context;
 if(cue->sequence_owner){*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model&&
       !cue->bank&&cue->program==0x7c);
 if(!probe->calls++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status arena_pressure_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 arena_front_probe *probe=context;
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model);
 const unsigned local=probe->calls/2;
 CHECK(local<=1&&cue->bank==(int)local&&cue->program==(local?(int)word(cue->actor->bytes+0x424)+0x14:0xf7));
 if(!(probe->calls++&1)){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* A rank-three Give12 during a wide kick or landed fall crosses 200 once.
 * Pause each cue separately, then replay the unmodified receive call. */
static int check_md2_pressure(gh_enemy_actor *enemy,gh_title_player_view *player,int grounded)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes;
 const gh_object_view r=entry->resource;
 const unsigned row=grounded?0xabc:0x8f0;
 const uint16_t hp=grounded?11:27,after=grounded?0:15;
 memcpy(p+0x2f4,&(uint32_t){grounded?0x701:0x4500},4);
 if(grounded){
  memcpy(p+0x16d0,&(uint32_t){0x04201002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  p[0x17b8]=1;
 }
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,grounded?5:10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 uint32_t pc=0;int ended;
 for(unsigned i=0;i<(grounded?52:14);++i)
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(word(p+0x3ac)==(grounded?0x218:0x800)&&m->sequence_time==(grounded?51:13));
 arena_front_probe probe={.entry=entry};
 m->b.sound=arena_pressure_sound;m->b.sound_context=&probe;
 memcpy(player->bytes+0x5e8,&(uint32_t){29},4);
 memcpy(packet+0x44,&(uint32_t){0x12000a},4);memcpy(packet+0x4c,&(uint32_t){12},4);
 memcpy(p+0x54a,&hp,2);memset(p+0x54c,0,4);
 memcpy(p+0x16e8,&(uint32_t){185},4);memset(p+0x16ec,0,4);
 gh_enemy202_hit_call hit={0};
 for(unsigned i=0;i<2;i++){
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
  if(status!=GH_ACTOR_MOTION_CALLEE)fprintf(stderr,"MD2 pressure pc%x phase%u calls%u status%u\n",pc,hit.phase,probe.calls,status);
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe.calls==2*i+1&&
   word(p+0x16e8)==205&&!word(p+0x16ec)&&(word(p+0x548)>>16)==after&&word(p+0x17ac)==hp);
  const gh_enemy202_hit_call pending=hit;
  for(unsigned trial=0;trial<4;++trial){
   if(!trial)hit.pressure_sound.program++;
   if(trial==1)m->original_call.release_previous=0;
   if(trial==2)p[0x17ac]=grounded?13:26;
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,player,trial==3?2:3,&pc)&&probe.calls==2*i+1&&
    word(p+0x16e8)==205&&!word(p+0x16ec)&&(word(p+0x548)>>16)==after);
   hit=pending;m->original_call.release_previous=1;p[0x17ac]=(uint8_t)hp;
  }
 }
 gh_game_mt expected=entry->b.init->random;
 uint32_t draw;
 if(grounded)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)&&hit.phase==5);
 CHECK(hit.reacted||(grounded&&word(p+0x2f4)==0x1401u));
 if(!grounded)expected=entry->b.init->random;
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)&&probe.calls==4&&
  !word(p+0x16e8)&&word(p+0x16ec)==300&&(word(p+0x548)>>16)==(hit.reacted?after:hp)&&
  !memcmp(&entry->b.init->random,&expected,sizeof(expected)));
 return 0;
}

/* Exercise 26ECD0 on the registered MD2 actor with real EMS and player state. */
typedef struct {
 gh_enemy_entry *entry;unsigned core,local,guard;int pressure,is_guard;
} md2_ordinary_pressure_probe;
static gh_actor_motion_status md2_ordinary_pressure_sound(void *context,
 const gh_motion_sound_request *cue,uint32_t *handle,uint32_t *pc)
{
 md2_ordinary_pressure_probe *q=context;
 CHECK(cue->model==&q->entry->initialize.model.model);
 if(cue->sequence_owner){
  CHECK(cue->actor==&cue->model->root&&cue->sequence_owner==cue->model->motion_owner);
  *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
 }
 CHECK(cue->actor==&q->entry->object.view);
 unsigned *count;
 if(!cue->bank&&cue->program==0xf7){CHECK(q->pressure&&!q->local&&!q->guard);count=&q->core;}
 else if(cue->bank==1&&(uint16_t)cue->program==(uint16_t)(word(cue->actor->bytes+0x424)+0x14u)){
  CHECK(q->pressure&&q->core==2&&!q->guard);count=&q->local;
 }else{CHECK(q->is_guard&&!cue->bank&&cue->program==0x7c&&(!q->pressure||q->local==2));count=&q->guard;}
 ++*count;CHECK(*count<=2);
 if(*count==1){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

static int check_md2_ordinary_pressure(gh_enemy_actor *enemy,gh_title_player_view *player,gh_disc *disc)
{
 gh_enemy_entry *e=&enemy->entry;gh_game_init_state *init=e->b.init;
 gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=m->b.model;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *p=e->object.view.bytes;
 const size_t size=e->object.view.size,part_bytes=0x220u*model->part_count;
 uint8_t *saved=malloc(size),*snapshot=malloc(size),*immutable=malloc(size),*parts=malloc(part_bytes),*old_player=malloc(player->size);
 CHECK(saved&&snapshot&&immutable&&parts&&old_player);
 memcpy(saved,p,size);memcpy(old_player,player->bytes,player->size);
 for(unsigned i=0;i<model->part_count;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion motion=*m;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;uint8_t heat[sizeof(init->heat)],packet[0x70];
 CHECK(body->size<=sizeof(packet));memcpy(packet,body->bytes,body->size);memcpy(heat,init->heat,sizeof(heat));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old_source=*source;
 const uint32_t score=word(e->b.save.bytes+0x1c);
 CHECK(disc);
 r103_md2_voice_rig rig={0};CHECK(!r103_md2_voice_open(&rig,disc,model));
 gh_enemy_se_banks *saved_banks=e->b.banks;e->b.banks=rig.banks;
 static const unsigned starts[]={180,181,200,185};
 /* Keep the established 9D0/9D8/B74/ADC cases; add coherent active
  * stun on both front mirrors and each own unamplified 8CC/8E4 pair.
  * Surviving attacks sample 6/9; final HP11 attacks sample zero. */
 for(unsigned pose=0;pose<23;pose++)for(unsigned threshold=0;threshold<4;threshold++){
  memcpy(p,saved,size);*m=motion;e->resource=resource;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(body->bytes,packet,body->size);*source=player;
  memcpy(e->b.save.bytes+0x1c,&(uint32_t){2000},4);
  memcpy(player->bytes+0x2f4,&(uint32_t){0x10b00},4);memcpy(player->bytes+0x5e8,&(uint32_t){13},4);
  memset(player->bytes+0x5fc,0,4);memset(player->bytes+0x104,0,4);
  memcpy(player->alias_f0,(float[]){0,0,2},12);memset(e->object.view.alias_f0,0,12);memset(p+0x104,0,4);
  const unsigned stunned=pose>=11&&pose<15,attack=pose>=15;
  const unsigned counter_front=pose==7,front=pose<4||counter_front||pose==8||stunned,guard=pose==4||pose==5;
  const unsigned adc=!front&&!guard&&!attack,lethal=pose==10||(stunned&&pose<13)||(attack&&((pose-15)&1u));
  const unsigned hp=pose==8?23:lethal?11:40,after=hp>12?hp-12:0;
  const unsigned refunded=guard||counter_front,mirror=counter_front?0:attack?((pose-15)/2)&1u:front?(pose&1):0;
  const size_t row=attack?(pose>=19?0x8e4:0x8cc):front?(pose<2||counter_front||pose==8?0x9d0:0x9d8):guard?0xb74:0xadc;
  const unsigned sample=attack?(lethal?0:row==0x8e4?9:6):pose==6?110:adc?33:2;
  const unsigned blend=attack?10:front?2:3;
  const unsigned crosses=threshold==1||threshold==2,timer=threshold==3;
  md2_ordinary_pressure_probe cue={.entry=e,.pressure=crosses,.is_guard=refunded};
  m->b.sound=md2_ordinary_pressure_sound;m->b.sound_context=&cue;
  p[0x17c3]=(uint8_t)mirror;memcpy(p+0x2f4,&(uint32_t){attack?0x1500u:front?0x10101u:guard?(pose==4?0x16900u:0x1016900u):0x10f01u},4);
  if(attack){memcpy(p+0x5f4,&(uint32_t){row==0x8e4},4);memcpy(p+0x618,&(float){2},4);memset(p+0x760,0,4);}
  memcpy(p+0x16d0,&(uint32_t){attack||front?0x04200002u:guard?0x04202402u:0x04200082u},4);
  memcpy(p+0x16d4,&(uint32_t){attack?0x08000400u:0x08000000u},4);memcpy(p+0x17cc,&(float){adc?25.0f:0.0f},4);
  gh_actor_motion_call bind={0};uint32_t pc=0;int ended=0;
  m->b.effect=r103_md2_release;m->b.context=e->b.effects;
  p[0x2f6]=0;
  if(front){
   memcpy(p+0x54a,&(uint16_t){(uint16_t)hp},2);
   memcpy(p+0x17ac,&(uint32_t){hp+12},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   if(mirror){
    CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+row),word(resource.bytes+row+4),0,3,2));
    CHECK(!gh_actor_motion_parameters_supported(&m->b,word(resource.bytes+row),word(resource.bytes+(row==0x9d0?0x9dc:0x9d4)),0,2,2));
   }
  }
  const gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
    word(resource.bytes+row),word(resource.bytes+row+4),0,blend,2u*mirror,1);
  if(opened)fprintf(stderr,"MD2 open pose%u row%zx mirror%u status%u pc%x state%x flags%08x power%u\n",
     pose,row,mirror,opened,bind.frontier,word(p+0x2f4),word(p+0x16d0),word(p+0x17b4));
  CHECK(!opened);
  const gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(&bind);
  if(bound)fprintf(stderr,"MD2 bind pose%u row%zx status%u pc%x stage%u\n",pose,row,bound,bind.frontier,bind.stage);
  CHECK(!bound&&bind.complete);p[0x2f6]=1;
  for(unsigned frame=0;frame<=sample;frame++)
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
  CHECK((word(p+0x3ac)&0xffffu)==(attack?(row==0x8e4||sample>=6?0x8800u:0x800u):0u)&&
    m->sequence_time==(float)sample&&m->original_call.complete&&m->original_call.release_previous);
  if(pose==6)CHECK(word(p+0x430)==0x3f800000u&&p[0x436]==1);
  memcpy(p+0x16d0,&(uint32_t){attack||(front&&!stunned)?0x04200002u:guard?0x04202402u:0x04200082u},4);
  memcpy(p+0x16d4,&(uint32_t){attack?0x08000400u:0x08000000u},4);memcpy(p+0x16c4,&(uint32_t){2},4);
  memcpy(p+0x54a,&(uint16_t){(uint16_t)hp},2);memset(p+0x54c,0,4);memset(p+0x770,0,4);
  memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  memcpy(p+0x17cc,&(float){adc?25.0f:stunned?148.0f:0.0f},4);
  memcpy(p+0x173c,&(float){guard?18.5f:-.5f},4);memset(p+0x760,0,4);memcpy(p+0x5a8,&(float){1},4);
  p[0x17bb]=p[0x17bd]=1;p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bf]=counter_front?3:0;
  memcpy(body->bytes+0x44,&(uint32_t){0x12000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
  memcpy(p+0x16e8,&starts[threshold],4);memcpy(p+0x16ec,&timer,4);
  gh_game_mt expected;uint32_t draw,seed=7;
  if(counter_front)for(seed=1;seed<1024;seed++){
   uint32_t first,second;gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&second));
   if(!(first&3u)&&!(second&3u))break;
  }
  CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
  gh_enemy202_hit_call hit={0};
  if((pose==0||stunned||attack)&&threshold==1){
   memcpy(p+0x54c,&(float){1},4);memcpy(snapshot,p,size);gh_enemy202_hit_call ignored={0};
   CHECK(!gh_enemy202_hit_0020a178(&ignored,enemy,player,3,&pc)&&!ignored.phase&&
     !memcmp(snapshot,p,size)&&!memcmp(&expected,&init->random,sizeof(expected))&&!cue.core&&!cue.local);
   memset(p+0x54c,0,4);
   const gh_actor_motion active=*m;uint8_t take[0x70],prior_heat[sizeof(init->heat)];
   memcpy(snapshot,p,size);memcpy(take,body->bytes,body->size);memcpy(prior_heat,init->heat,sizeof(prior_heat));
   gh_title_player_view fake=*player;
   for(unsigned bad=0;bad<(pose?13u:10u);bad++){
    if(!bad)e->resource.source.generation++;
    if(bad==1)m->original_call.release_previous=0;
    if(bad==2)m->original_call.candidate_offset++;
    if(bad==3)*source=&fake;
    if(bad==4)body->bytes[0x4c]=11;
    if(bad==5)body->bytes[0x44]=11;
    if(bad==6)p[0x41c]^=1;
    if(bad==7)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
    if(bad==8)memcpy(e->object.view.alias_f0,&(uint32_t){0x7fc00000},4);
    if(bad==10)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+row+8);
    if(bad==11)m->flags=m->original_call.flags=2u*(mirror^1u);
    if(bad==12)memcpy(p+0x17cc,&(float){stunned?0.0f:1.0f},4);
    gh_enemy202_hit_call rejected={0};
    if(bad==9)rejected.phase=2;
    memcpy(immutable,p,size);
    CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,player,3,&pc)&&
      rejected.phase==(bad==9?2:0)&&!memcmp(immutable,p,size)&&
      !memcmp(prior_heat,init->heat,sizeof(prior_heat))&&!memcmp(&expected,&init->random,sizeof(expected))&&
      !cue.core&&!cue.local&&!cue.guard);
    memcpy(p,snapshot,size);memset(e->object.view.alias_f0,0,12);*m=active;e->resource=resource;
    memcpy(body->bytes,take,body->size);*source=player;
   }
  }
  /* At 181 or 200, suspend each pressure cue before reaction, MT or HP refund. */
  if(crosses)for(unsigned pass=0;pass<2;pass++){
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&
     hit.phase==40+pass&&word(p+0x16e8)==starts[threshold]+20&&!word(p+0x16ec)&&
     (word(p+0x548)>>16)==after&&word(p+0x17ac)==hp&&word(p+0x17b4)==12&&word(p+0x54c)==0x40400000&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(threshold==1){
    /* Real user-resource CORE F7/local14 descriptors, muted PCM, and the
     * actual variant callback. Keep this independent of gameplay MT so
     * the transaction assertions below isolate D140/refund ordering. */
    linked_voice_environment env={0};linked_voice_random voice_random={.selection=pose&1u};uint32_t voice=0;
    const gh_motion_sound_request *request=&hit.pressure_sound;gh_se_voice_info info;
    for(unsigned bad=0;bad<5;bad++){
     const gh_actor_motion active_voice=*m;const gh_object_view active_resource=e->resource;
     const uint32_t prior_power=word(p+0x17b4),prior_pressure=word(p+0x16e8);
     if(bad==0)m->original_call.release_previous=0;
     if(bad==1)e->resource.source.generation++;
     if(bad==2)memcpy(p+0x17b4,&(uint32_t){11},4);
     if(bad==3)memcpy(p+0x16e8,&(uint32_t){200},4);
     CHECK(gh_se_voice_request_attached(rig.voices,&rig,request,model,-1,
       pass?(bad==4?7:8):0,pass?0x14:0xf7,0,0,linked_voice_probe,&env,
       linked_voice_draw,&voice_random,&voice)&&!voice&&!voice_random.calls);
     CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig));
     *m=active_voice;e->resource=active_resource;
     memcpy(p+0x17b4,&prior_power,4);memcpy(p+0x16e8,&prior_pressure,4);
     if(!pass&&bad==3)break; /* Wrong resolved bank is a local-only refusal. */
    }
    CHECK(!gh_se_voice_request_attached(rig.voices,&rig,request,model,-1,pass?8:0,
      pass?0x14:0xf7,0,0,linked_voice_probe,&env,linked_voice_draw,&voice_random,&voice)&&
      voice&&!gh_se_voice_query(rig.voices,voice,&info)&&info.pending&&
      info.bank==(pass?8:0)&&info.program>=(pass?0x14:0xf7)&&info.program<=(pass?0x15:0xf7)&&
      info.frames&&voice_random.calls==(pass?1u:0u));
    const uint32_t state=word(p+0x2f4),pressure=word(p+0x16e8);
    memset(p+0x2f4,0,4);memset(p+0x16e8,0,4); /* Accepted PCM outlives producer phase. */
    e->resource.source.generation++;
    CHECK(gh_se_voice_update(rig.voices));e->resource=resource;
    CHECK(!gh_se_voice_update(rig.voices)&&!gh_se_voice_query(rig.voices,voice,&info)&&
      !info.pending&&info.native_voice&&voice_random.calls==(pass?1u:0u));
    CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!model->sound_borrowers);
    memcpy(p+0x2f4,&state,4);memcpy(p+0x16e8,&pressure,4);
   }
   const gh_enemy202_hit_call pending=hit;const gh_actor_motion active=*m;
   uint8_t pending_heat[sizeof(init->heat)];memcpy(pending_heat,init->heat,sizeof(pending_heat));
   const uint32_t pending_score=word(e->b.save.bytes+0x1c);memcpy(snapshot,p,size);
   for(unsigned bad=0;bad<7;bad++){
    if(!bad)m->original_call.release_previous=0;
    if(bad==1)e->resource.source.generation++;
    if(bad==2)hit.pressure_sound.program++;
    if(bad==3)p[0x17ac]=(uint8_t)(lethal?13:hp+1);
    if(bad==4)p[0x17b4]++;
    if(bad==5)hit.effect=0;
    if(bad==6)m->sequence_offset++;
    const unsigned calls=cue.core+cue.local+cue.guard;memcpy(immutable,p,size);
    const gh_actor_motion_status refused=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
    if(!refused||cue.core+cue.local+cue.guard!=calls||memcmp(&expected,&init->random,sizeof(expected)))
     fprintf(stderr,"MD2 case pose%u threshold%u pass%u mutation%u calls%u status%u pc%x\n",
       pose,threshold,pass,bad,calls,refused,pc);
    CHECK(refused&&cue.core+cue.local+cue.guard==calls&&!memcmp(&expected,&init->random,sizeof(expected))&&
      !memcmp(immutable,p,size)&&!memcmp(pending_heat,init->heat,sizeof(pending_heat))&&word(e->b.save.bytes+0x1c)==pending_score);
    memcpy(p,snapshot,size);*m=active;e->resource=resource;hit=pending;
   }
  }
  /* This deterministic transaction probe does not draw voice MT.
   * Local voice variation is tested separately above. Front D140 draws
   * once at count zero. A positive guard timer and reset draw once each.
   * ADC's positive17CC vetoes counter draws and refund entirely. */
  if((((front&&!stunned)||attack)&&!lethal)||guard)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(counter_front)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
  if(refunded){
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&hit.phase==(guard?56:42)&&cue.guard==1&&
     (word(p+0x548)>>16)==hp&&!hit.reacted&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   status=gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc);
   CHECK(p[0x17bf]==draw%3&&cue.guard==2);
  }
  CHECK(!status&&hit.phase==5&&(word(p+0x548)>>16)==(refunded?hp:after)&&
    word(p+0x17ac)==hp&&word(p+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected))&&
    (crosses?(cue.core==2&&cue.local==2&&!word(p+0x16e8)&&word(p+0x16ec)==300):
               (!cue.core&&!cue.local&&word(p+0x16e8)==starts[threshold]+(timer?0:20)&&word(p+0x16ec)==timer)));
  if(!refunded)CHECK(hit.reacted&&word(p+0x2f4)==(adc||stunned||lethal?0x701u:0x101u));
  memcpy(snapshot,p,size);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)&&
    !memcmp(snapshot,p,size)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(!r103_md2_voice_close(&rig));e->b.banks=saved_banks;
 memcpy(p,saved,size);*m=motion;e->resource=resource;memcpy(player->bytes,old_player,player->size);
 *source=old_source;memcpy(body->bytes,packet,body->size);memcpy(init->heat,heat,sizeof(heat));init->random=random;
 memcpy(e->b.save.bytes+0x1c,&score,4);
 for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 free(old_player);free(parts);free(immutable);free(snapshot);free(saved);
 puts("PASS R103 MD2 ordinary pressure front/stunned/8CC+8E4 mirrors/guard/ADC/clamped11:180/181/200, two paused cues, retained12, exact MT/refund and retry refusals");return 0;
}

#include "r103_md2_guard_retake_fixture.inc"
#include "r103_md2_heat_wave_fixture.inc"

static int check_arena_front_counter_case(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned stamp,size_t row,const gh_effect_create_bindings *effects,unsigned mirror)
{
 const int md2=stamp>=4,attack=row==0x8cc||row==0x8e4;
 const unsigned rank=md2?2:1,hp=attack?91:md2?122:mirror?217:612,guard=md2?0xb74:0x1b80;
 const unsigned state=attack?0x11500:md2?0x1500:0x10001,power=attack?3:4;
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
 CHECK(saved&&bound&&parts&&gh_enemy_entry_model_has_registered_resource(live.model)&&
  r.file_extent>=0x1250&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){attack?0:4},4);memcpy(player.view.alias_f0,(float[]){0,0,2},12);
 arena_front_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=arena_front_sound;m->b.sound_context=&probe;
 memcpy(p+0x2f4,&(uint32_t){attack?0x1500:1},4);
 if(attack){
  memcpy(p+0x5f4,&(uint32_t){row==0x8e4},4);memcpy(p+0x618,&(float){2},4);
  memset(p+0x760,0,4);memcpy(score,&(uint16_t){1000},2);
 }
 gh_actor_motion_call bind={0};
 p[0x17c3]=mirror;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,attack?10:2,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended;
 for(unsigned i=0;i<(attack?9:mirror?13:16);i++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(word(p+0x3ac)==(attack?0x8800u:0u)&&word(p+0x430)==(attack?0x41100000u:mirror?0x41500000u:0x41800000u));
 if(row==0x1238)CHECK(m->motion.offset==4558336&&m->sequence_offset==4562176);
 if(row==0x8cc)CHECK(m->motion.offset==0x33e680&&m->sequence_offset==0x340140);
 if(row==0x9b0)CHECK(m->motion.offset==0x35f7c0&&m->sequence_offset==0x360580);
 if(md2&&!attack)memcpy(p+0x2f4,&state,4);
 memcpy(p+0x548,&(uint16_t){md2?148:621},2);memcpy(p+0x54a,&(uint16_t){hp},2);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){attack?0x08000400:md2?0x08000000:0x08001000},4);
 p[0x17bd]=p[0x17bb]=1;p[0x17bc]=0;p[0x17ba]=md2?0:2;p[0x17b9]=!md2;
 memcpy(p+0x760,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);
 memcpy(body->bytes+0x46,&(uint16_t){7},2);memcpy(body->bytes+0x4c,&power,4);
 memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x44,&(uint16_t){100},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 memcpy(score,&(uint16_t){md2?1000:0},2);p[0x17bf]=md2?7:3;p[0x17c1]=!md2;
 if(row==0x8e4)CHECK(!check_arena_md2_heat_wave(enemy,&player.view,init,&opacity,elf,elf_size));
 memcpy(bound,p,actor->view.size);const gh_actor_motion active=*m;
 uint32_t threshold,face,timer,reset;unsigned seed;gh_game_mt expected;
 for(seed=1;seed<1024;seed++){
  gh_game_mt_seed_0030f2b0(&expected,seed);
  CHECK(!gh_game_mt_next_0030f348(&expected,&threshold)&&!gh_game_mt_next_0030f348(&expected,&face));
  if((threshold&3u)==(md2?2u:0u)&&!(face&3u))break;
 }
 CHECK(seed<1024&&!gh_game_mt_next_0030f348(&expected,&timer));
 for(unsigned trial=0;trial<(attack?22:17);trial++){
  memcpy(p,bound,actor->view.size);*m=active;init->heat[0x10]=0;
  memcpy(p+0x54a,&(uint16_t){hp-power},2);memcpy(p+0x17ac,&(uint32_t){hp},4);
  memcpy(p+0x17b4,&power,4);
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  switch(trial){
   case 0:entry->resource.source.generation++;break;
   case 1:m->original_call.release_previous=0;break;
   case 2:m->blend_frames=m->original_call.blend_frames=3;break;
   case 3:m->b.borrowed_resource_snapshot_known=1;break;
   case 4:m->original_call.candidate_offset=m->sequence_offset=word(r.bytes+(row==0x1238?0x1244:0x123c));break;
   case 5:m->original_call.motion_offset=m->motion.offset=word(r.bytes+0x1248);break;
   case 6:m->sequence_pending=1;break;
   case 7:p[0x17ac]++;break;
   case 8:p[0x17b4]++;break;
   case 9:body->bytes[0x44]=11;break;
   case 10:body->bytes[0x60]=1;break;
   case 11:p[0x17bf]=0;break;
   case 12:memcpy(p+0x760,&(float){2},4);break;
   case 13:
    for(unsigned i=1;i<1024;i++){
     gh_game_mt_seed_0030f2b0(&init->random,i);gh_game_mt test=init->random;
     CHECK(!gh_game_mt_next_0030f348(&test,&threshold)&&!gh_game_mt_next_0030f348(&test,&face));
     if(!(threshold&3u)&&(face&3u))break;
    }
    CHECK(!(threshold&3u)&&(face&3u));break;
   case 14:p[0x17c3]^=1;break;
   case 15:p[0x17c3]=2;m->original_call.flags=m->flags=2;break;
   case 16:m->original_call.flags=m->flags=2*(mirror^1);if(md2)p[0x17c3]=1;break;
   case 17:m->sequence_time++;break;
   case 18:
    m->sequence_time=row==0x8cc?17:10;memcpy(p+0x41c,&m->sequence_time,4);break;
   case 19:p[0x5f4]^=1;break;
   case 20:m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+row+8);break;
   case 21:m->step_stage=1;break;
  }
  gh_game_mt before=init->random;
  gh_enemy202_hit_call denied={.phase=3,.effect=7};
  gh_actor_motion_status result=gh_enemy202_hit_0020a178(&denied,enemy,&player.view,rank,&pc);
  if(trial<11||trial>=14){
   CHECK(result&&pc&&!probe.calls&&!enemy->d140_invocation&&word(p+0x2f4)==state);
  }else{
   CHECK(!result&&!pc&&denied.phase==5&&denied.reacted&&word(p+0x2f4)==1&&!probe.calls&&
         p[0x17bf]==(trial==11?1:md2?8:4)&&!enemy->d140_invocation);
   CHECK(!gh_game_mt_next_0030f348(&before,&threshold));
   if(trial!=11)CHECK(!gh_game_mt_next_0030f348(&before,&face));
  }
  CHECK(!memcmp(&before,&init->random,sizeof(before))&&(word(p+0x548)>>16)==hp-power);
  entry->resource=r;body->bytes[0x44]=100;body->bytes[0x60]=3;
 }
 memcpy(p,bound,actor->view.size);*m=active;
 gh_game_mt_seed_0030f2b0(&init->random,seed);init->heat[0x10]=0;
 gh_enemy202_hit_call call={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe.calls==1&&enemy->d140_invocation&&
    word(p+0x2f4)==0x01006900&&word(p+0x17ac)==hp&&word(p+0x17b4)==power&&(word(p+0x548)>>16)==hp&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 const uint32_t unit=gh_frame_unit_bits_0030f518_word(timer);
 float delta;memcpy(&delta,&unit,4);
 volatile float duration=(md2?30.0f:10.0f)+4.0f*delta;
 CHECK(word(p+0x173c)==word((const uint8_t *)&duration)&&p[0x17bf]==(md2?8:4));
 for(unsigned bad=0;bad<8;bad++){
  const gh_enemy202_hit_call paused=call;
  gh_enemy202_hit_call copy=call;
  if(!bad)entry->resource.source.generation++;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)call.counter.sound.program++;
  if(bad==3)body->bytes[0x4c]++;
  if(bad==4)p[0x54a]++;
  if(bad==5)init->random.index++;
  if(bad==7)m->original_call.flags=m->flags=2*(mirror^1);
  CHECK(gh_enemy202_hit_0020a178(bad==6?&copy:&call,enemy,&player.view,rank,&pc)&&
        pc==0x20d140&&probe.calls==1&&enemy->d140_invocation);
  entry->resource=r;m->original_call=active.original_call;m->flags=active.flags;call=paused;
  if(bad==3)body->bytes[0x4c]--;
  if(bad==4)p[0x54a]--;
  if(bad==5)init->random.index--;
  CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&!pc&&call.phase==5&&
       probe.calls==2&&p[0x17bf]==reset%3&&!enemy->d140_invocation&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&probe.calls==2&&
       !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu));
 /* Resume at the selector after navigation. The new variant is produced by D140. */
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
 CHECK(status==(md2?GH_ACTOR_MOTION_OK:GH_ACTOR_MOTION_UNSUPPORTED)&&(md2?move.original_returned:move.frontier==0x2714e8)&&
       m->motion.offset==word(r.bytes+guard));
 CHECK(move.pending_ai_pc==0x23afd8&&word(p+0x2f4)==0x01016900u&&m->sequence_offset==word(r.bytes+guard+4)&&
       m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&m->flags==2*mirror&&
       !gh_game_mt_next_0030f348(&expected,&face)&&!gh_game_mt_next_0030f348(&expected,&face)&&
       !memcmp(&expected,&init->random,sizeof(expected)));
 if(md2&&row==0x9b8)CHECK(!check_md2_triangle_guard(enemy,&player,&probe,&opacity));
 if(md2&&row==0x9b0)CHECK(!check_md2_guard_retake(enemy,&player,&probe,&opacity,effects));
 if(row==0x8e4){
  *m=active;memcpy(p,bound,actor->view.size);memcpy(init->heat,heat,sizeof(heat));
  CHECK(!check_md2_pressure(enemy,&player.view,0));
  *m=active;memcpy(p,bound,actor->view.size);memcpy(init->heat,heat,sizeof(heat));
  CHECK(!check_md2_pressure(enemy,&player.view,1));
  *m=active;memcpy(p,bound,actor->view.size);memcpy(init->heat,heat,sizeof(heat));
  CHECK(!check_md2_ordinary_pressure(enemy,&player.view,disc));
 }
 init->active_camera=old_camera;init->camera=identity;
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 memcpy(score,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(bound);free(saved);
 printf("PASS R103 stamp%u front row%zX mirror%u rank%u D140, %X C1, 3 declines, %u entry and 8 retry refusals\n",stamp,row,mirror,rank,guard,attack?19:14);
 return 0;
}

static int check_arena_front_counter(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned stamp,size_t row,const gh_effect_create_bindings *effects)
{
 CHECK(!check_arena_front_counter_case(owner,init,disc,elf,elf_size,stamp,row,effects,0));
 if(stamp<2)CHECK(!check_arena_front_counter_case(owner,init,disc,elf,elf_size,stamp,row,effects,1));
 return 0;
}
