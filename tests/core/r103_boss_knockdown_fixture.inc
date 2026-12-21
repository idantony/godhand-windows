/* Both twins keep their mirror through an interrupted front hit or stun. */
typedef struct {
 gh_enemy_actor *enemy;
 gh_se_voice_engine *voices;
 linked_voice_environment env;
 linked_voice_random random;
 uint32_t handles[3];
 unsigned count;
} em14_fall_audio;

static gh_actor_motion_status em14_fall_cue(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 em14_fall_audio *a=opaque;
 const unsigned i=a->count;
 CHECK(i<3&&cue->model==&a->enemy->entry.initialize.model.model&&
  cue->bank==(int)(i!=1)&&cue->program==(i==2?8:i?0xb4:0)&&!cue->part&&!cue->other_actor);
 CHECK(i==1?(cue->sequence_owner==cue->model->motion_owner&&!cue->sequence_record_index&&
  cue->sequence_record[0]==13&&cue->actor==&cue->model->root):
  (!cue->sequence_owner&&cue->actor==&a->enemy->entry.object.view));
 uint32_t *key=a->handles+i;
 const gh_voice_status status=gh_se_voice_request_attached_sequence(a->voices,a->enemy,key,
  cue->model,-1,cue->bank,cue->program,0,0,linked_voice_probe,&a->env,linked_voice_draw,&a->random,key,i==1?cue:NULL);
 if(status)fprintf(stderr,"EM14 fall cue%u status%u pc%X\n",i,status,gh_se_voice_frontier(a->voices));
 gh_se_voice_info info;
 CHECK(!status&&*key&&!gh_se_voice_query(a->voices,*key,&info)&&info.pending&&!info.native_voice&&
  info.sample_slot==(i==2?7u+a->random.selection:i?108u:0u)&&info.rate==(i==1?16000u:11025u));
 *handle=*key;*pc=0;++a->count;return GH_ACTOR_MOTION_OK;
}

/* run55/cross and solo55/heat reuse the published Give12 after 25EDF4
 * has bound the death motion. The third roll would recover a live actor. */
static int check_twin_death_take(gh_enemy_actor *enemy,gh_title_player_view *player,size_t death)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const unsigned mirror=p[0x17c3],prior=word(p+0x17ac);
 static const struct {float sample;unsigned blocks,index,first,draw;} cases[]={
  {18,60,240,3581697888u,2070714575u},{46,60,383,3581697888u,2762678218u},
  {21,47,376,1548374283u,1581213368u},
  /* run57/left at 8191, first contact with the issued 388. */
  {15,68,82,2278940076u,3913483870u},
  {16,60,240,3581697888u,2070714575u},
  /* At sample 16 of the death animation the stun has 95 ticks left.
   * Both rolls leave the actor dead once saved HP is also zero. */
  {16,60,240,3581697888u,2070714575u},
  {16,47,376,1548374283u,1581213368u}
 };
 CHECK(prior<=12&&word(p+0x17b4)==12&&m->original_call.release_previous&&
  m->motion.offset==(death==0x380?0x232e00u:0x234980u)&&m->sequence_offset==(death==0x380?0x234940u:0x2367c0u));
 const size_t n=entry->object.view.size;
 uint8_t *base=malloc(n),*pre=malloc(n);CHECK(base&&pre);memcpy(base,p,n);
 const gh_actor_motion issued=*m;
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  const int stun=i>=5;
  const unsigned rank=stun?1u:cases[i].sample==16?3u:2u;
  memcpy(p,base,n);*m=issued;
  memcpy(p+0x430,&cases[i].sample,4);memset(p+0x54c,0,4);
  memcpy(p+0x16d0,&(uint32_t){stun?0x04200082:0x04200002},4);
  memcpy(p+0x17cc,&(uint32_t){stun?0x42be0000u:prior?0xbd92e780:0xbeb91480},4);
  if(stun)memset(p+0x17ac,0,4);
  int ended;uint32_t pc=0;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    m->sequence_time==cases[i].sample&&(word(p+0x3ac)&0xffffu)==0x208&&!p[0x436]);
  gh_game_mt expected;uint32_t draw;
  gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);
  for(unsigned j=0;j<cases[i].blocks*624+cases[i].index;++j)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(expected.index==cases[i].index&&expected.words[0]==cases[i].first);
  init->random=expected;
  uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
  if(!i||stun){
   const gh_actor_motion sampled=*m;
   const gh_object_view resource=entry->resource;
   for(unsigned bad=0;bad<18;bad++){
    gh_enemy202_hit_call reject={0};
    if(!bad)++entry->resource.source.generation;
    if(bad==1)m->original_call.release_previous=0;
    if(bad==2)m->original_call.flags^=2;
    if(bad==3)m->blend_frames=m->original_call.blend_frames=10;
    if(bad==4)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(death==0x380?0x38c:0x384));
    if(bad==5)m->b.borrowed_resource_handle=1;
    if(bad==6)++m->sequence_time;
    if(bad==7)++m->motion.frames;
    if(bad==8)m->original_call.start_frame_bits=1;
    uint8_t *key[]={p+0x17c3,p+0x17ac,p+0x17b4,p+0x3ac,p+0x436,p+0x430,p+0x17ba,p+0x640};
    if(bad==10)p[0x17ac]=13;
    else if(bad>=9&&bad<17)*key[bad-9]^=1;
    memcpy(pre,p,n);
    const gh_actor_motion_status result=gh_enemy202_hit_0020a178(&reject,enemy,player,bad==17?6:rank,&pc);
    if(!result||reject.phase)fprintf(stderr,"corpse test%u phase%u pc%X\n",bad,reject.phase,pc);
    CHECK(result&&!reject.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat))&&
      !memcmp(&init->random,&expected,sizeof(expected)));
    if(bad==10)p[0x17ac]=(uint8_t)(stun?0:prior);
    else if(bad>=9&&bad<17)*key[bad-9]^=1;
    entry->resource=resource;*m=sampled;
   }
  }
  gh_enemy202_hit_call hit={0};
  init->random.index=626;
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
  if(pc!=0x31cfe0)fprintf(stderr,"corpse %zx stage%u pc%X\n",death,hit.phase,pc);
  CHECK(status&&pc==0x31cfe0&&hit.phase==3&&!word(p+0x17ac)&&word(p+0x17b4)==12);
  init->random=expected;
  /* 20A524 has already replaced the old ledger on the phase-three retry. */
  p[0x17ac]=1;
  CHECK(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.phase==3&&!memcmp(&init->random,&expected,sizeof(expected)));
  p[0x17ac]=0;
  m->original_call.release_previous=0;
  CHECK(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.phase==3&&!memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call.release_previous=1;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==cases[i].draw);
  if(rank>=3)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.phase==5&&hit.reacted&&
    word(p+0x2f4)==0x701&&!(word(p+0x548)>>16)&&!word(p+0x17ac)&&word(p+0x17b4)==12&&
    !memcmp(heat,init->heat,sizeof(heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(pre,p,n);
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(pre,p,n)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  printf("PASS corpse EM%02X %zX mirror%u prior%u sample%u draw%u -> 0701\n",
    word(p+0x564)-0x200,death,mirror,stun?0:prior,(unsigned)cases[i].sample,draw);
 }
 free(pre);free(base);return 0;
}

static int em14_knockdown(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_disc *disc,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const gh_object_view resource=entry->resource;
 const unsigned mirror=p[0x17c3],row=mirror?0x5e8:0x5e0;
 const int lethal=!(word(p+0x548)>>16);
 const int lethal_turn=lethal&&m->blend_frames==5&&
  (m->motion.offset==word(resource.bytes+0x10cc)||m->motion.offset==word(resource.bytes+0x10d4));
 const uint32_t prior=word(p+0x17ac);
 /* The early 0101 recoil already received the second punch. Keep its
  * lethal HP until 0102p1 instead of adding an airborne contact. */
 const int first_death=lethal&&m->blend_frames==2&&m->sequence_time==2;
 const int fast_grab=lethal&&m->motion.offset==word(resource.bytes+0x1b4c)&&
   m->sequence_offset==word(resource.bytes+0x1b54);
 const int expired=(first_death||fast_grab)&&(word(p+0x16d0)&0x800u);
 gh_effect_create_bindings release=*effects;
 if(expired){
  CHECK(!word(p+0x16ec)&&word(p+0x17ac)==(fast_grab?11:1));
  release.storage.actor_match=gh_effect_create_actor_match;
  release.storage.context=release.storage.effects;
  effects=&release;
 }
 const gh_game_mt saved=init->random;
 if (lethal && !(word(p + 0x640) & 0xffffu) && m->motion.offset == word(resource.bytes + 0x1b24) &&
     m->sequence_offset == word(resource.bytes + 0x1b28) && (word(p + 0x3ac) & 0xffffu) == 0x800) {
   CHECK(prior == 12 && m->sequence_time == 5 && word(p + 0x430) == 0x40c00000u);
   /* A matching row alone cannot authenticate a stale sample/cursor,
   * changed flags/rate, or a different issued C1. */
   uint8_t *bad[] = {p + 0x41c, p + 0x430, p + 0x3ac, (uint8_t *)&m->step_dt,
                     (uint8_t *)&m->original_call.candidate_offset};
   for (unsigned k = 0; k < sizeof(bad) / sizeof(*bad); k++) {
     *bad[k] ^= 1;
     gh_enemy202_move reject = {.stage = 8, .player_aux_698_known = 1};
     CHECK(gh_enemy202_move_00208be0(&reject, enemy, player, elf, elf_size) ==
               GH_ACTOR_MOTION_UNSUPPORTED &&
           reject.frontier == 0x24c0f0 && !reject.state1_phase &&
           !memcmp(&init->random, &saved, sizeof(saved)));
     *bad[k] ^= 1;
   }
 }
 const uint32_t score=word(entry->b.save.bytes+0x1c);
 memset(entry->b.save.bytes+0x1c,0,2);
 /* 12A578 predicts three deltas ahead. The stationary fixture keeps
  * squared range 4. The moving fixture crosses the 274FE8 cutoff. */
 const int amplified=word(p+0x17b4)==24,far=amplified&&mirror;
 if (lethal && m->blend_frames == 5 &&
     (m->motion.offset == word(resource.bytes + 0x10cc) ||
      m->motion.offset == word(resource.bytes + 0x10d4))) {
   CHECK(prior == 12 && word(p + 0x16d0) == 0x04200000u && word(p + 0x16d4) == 0x08001001u);
   uint8_t *bad[] = {p + 0x41c,
                     p + 0x430,
                     p + 0x3ac,
                     p + 0x16d4,
                     p + 0x16d0,
                     (uint8_t *)&m->step_dt,
                     (uint8_t *)&m->original_call.candidate_offset};
   for (unsigned k = 0; k < sizeof(bad) / sizeof(*bad); k++) {
     *bad[k] ^= 1;
     gh_enemy202_move reject = {.stage = 8, .player_aux_698_known = 1};
     CHECK(gh_enemy202_move_00208be0(&reject, enemy, player, elf, elf_size) ==
               GH_ACTOR_MOTION_UNSUPPORTED &&
           reject.frontier == 0x24c0f0 && !reject.state1_phase &&
           !memcmp(&init->random, &saved, sizeof(saved)));
     *bad[k] ^= 1;
   }
 }
 memcpy(player->alias_f0,(float[]){0,0,2},12);
 memcpy(player->bytes+0x630,(float[]){0,0,far?0:2},12);
 memset(entry->object.view.alias_f0,0,12);memset(p+0x104,0,4);
 /* A 0800 turn interrupted at 7502 leaves its low bit set on the
  * next Give12, during the 1248 recoil at completed sample two. */
 const unsigned turned=!lethal&&!amplified&&m->blend_frames==2&&
   m->motion.offset==word(resource.bytes+0x1248)&&m->sequence_time==2&&mirror;
 memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x16d4,&(uint32_t){0x08001000u|turned|
  (lethal&&m->blend_frames==5&&
   (m->motion.offset==word(resource.bytes+0x10cc)||m->motion.offset==word(resource.bytes+0x10d4)))},4);
 if(turned){
  gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
  p[0x16d4]^=2;
  CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
   reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&init->random,&saved,sizeof(saved)));
  p[0x16d4]^=2;
 }
 /* The previous pressure timer can still be running when a stunned
  * front recoil takes another kick. Neither the marker nor a stale
  * pressure count alone authorizes the interrupted motion. */
 if(!lethal&&!amplified&&m->blend_frames==2&&word(p+0x16ec)==300&&!mirror){
  p[0x16d1]|=8;
  for(unsigned bad=0;bad<3;bad++){
   gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
   memcpy(p+0x16e8,&(uint32_t){bad==2},4);
   memcpy(p+0x16ec,&(uint32_t){bad==0?0:bad==1?301:148},4);
   CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&init->random,&saved,sizeof(saved)));
  }
  memset(p+0x16e8,0,4);
 }
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 if(!lethal&&m->blend_frames==3&&(m->motion.offset==word(resource.bytes+0x5f8)||
     m->motion.offset==word(resource.bytes+0x600))){
  CHECK(prior==216&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==204&&m->sequence_time==34);
  for(unsigned bad=0;bad<6;++bad){
   gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
   uint8_t *fields[]={p+0x41c,p+0x436,p+0x16e8,p+0x16d4,p+0x3ac,&m->original_call.release_previous};
   *fields[bad]^=1;
   CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&init->random,&saved,sizeof(saved)));
   *fields[bad]^=1;
  }
 }
 if(fast_grab){
  const gh_actor_motion issued=*m;
  CHECK(expired&&prior==11&&word(p+0x41c)==0x41b3fffeu&&word(p+0x430)==0x41bffffeu);
  for(unsigned bad=0;bad<7;bad++){
   gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
   if(!bad)p[0x430]^=1;
   if(bad==1)p[0x436]=1;
   if(bad==2)m->step_dt=1;
   if(bad==3)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b50);
   if(bad==4)p[0x16ec]=1;
   if(bad==5)p[0x17ca]=0;
   if(bad==6)m->motion.frames++;
   CHECK(gh_enemy202_move_00208be0(&probe,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     probe.frontier==0x24c0f0&&!probe.state1_phase&&!probe.substate67_motion.active&&
     !memcmp(&saved,&init->random,sizeof(saved)));
   *m=issued;
   if(!bad)p[0x430]^=1;
   p[0x436]=0;p[0x16ec]=0;p[0x17ca]=9;
  }
 }else if(lethal&&m->motion.offset==word(resource.bytes+0x1b4c)){
  CHECK(prior==9&&m->sequence_time==15&&word(p+0x430)==0x41800000u);
  for(unsigned bad=0;bad<3;++bad){
   gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
   /* A stale cursor, a completed clip, or a clear sample forged at
    * the first active frame (26) cannot prove the grab windup. */
   const float sample=bad==2?26:15,next=sample+(bad!=0);
   p[0x436]=(uint8_t)(bad==1);m->sequence_time=sample;
   memcpy(p+0x41c,&sample,4);memcpy(p+0x430,&next,4);
   CHECK(gh_enemy202_move_00208be0(&probe,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     probe.frontier==0x24c0f0&&!probe.state1_phase&&!probe.substate67_motion.active&&
     !memcmp(&saved,&init->random,sizeof(saved)));
  }
  p[0x436]=0;m->sequence_time=15;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){16},4);
 }
 for(unsigned bad=0;bad<(lethal?13u:12u);bad++){
  gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
  if(!bad)++entry->resource.source.generation;
  if(bad==1)p[0x17ac]^=0x40;
  if(bad==2)++p[0x17b4];
  if(bad==3)++body->bytes[0x44];
  if(bad==4)++p[0x640];
  if(bad==5)++p[0x564];
  if(bad==6)m->original_call.release_previous=0;
  if(bad==7)m->b.borrowed_resource_handle=1;
  if(bad==8)++p[0x3ac];
  if(bad==9)p[0x17c3]^=1;
  if(bad==10)m->original_call.flags^=2;
  if(bad==11)++m->sequence_offset;
  if(bad==12)p[0x17ac]=0;
  CHECK(gh_enemy202_move_00208be0(&probe,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    probe.frontier==0x24c0f0&&!probe.state1_phase&&!probe.substate67_motion.active&&
    !memcmp(&init->random,&saved,sizeof(saved)));
  if(!bad)entry->resource=resource;
  if(bad==1)p[0x17ac]^=0x40;
  if(bad==2)--p[0x17b4];
  if(bad==3)--body->bytes[0x44];
  if(bad==4)--p[0x640];
  if(bad==5)--p[0x564];
  if(bad==6)m->original_call.release_previous=1;
  if(bad==7)m->b.borrowed_resource_handle=0;
  if(bad==8)--p[0x3ac];
  if(bad==9)p[0x17c3]^=1;
  if(bad==10)m->original_call.flags^=2;
  if(bad==11)--m->sequence_offset;
  if(bad==12)memcpy(p+0x17ac,&prior,4);
 }
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
 gh_se_mix mix;em14_fall_audio audio={.enemy=enemy};
 CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
   !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));
 size_t bytes;void *data=load(disc,"se/em14.ses",&bytes);gh_audio_token token;
 CHECK(data&&!gh_audio_commit_se_with_external_index(registry,1,data,bytes,disc,&token)&&
   gh_audio_token_complete(registry,token));free(data);
 CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(registry,output,&mix,&audio.voices)&&!gh_se_voice_bind_pitch_reference(audio.voices,disc));
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 gh_cloth_templates tables={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 uint8_t springs[0x1b80];
 CHECK(enemy->tail.springs_ready&&enemy->tail.spring_records.pointer&&
  !gh_cloth_templates_from_elf(&tables,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&tables,1,0xffff)&&
  !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
  !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 memcpy(springs,enemy->tail.spring_records.pointer,sizeof(springs));
 const gh_cloth_step_bindings cloth={.templates=&tables,.globals=&globals,.random=&init->random,
  .actors=enemy->b.actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 m->b.sound=NULL;m->b.sound_context=&audio;
 unsigned tick=0;
 for(;tick<48;tick++){
  if(turned&&tick==1)CHECK(p[0x16d4]&1);
  if(lethal&&!first_death&&tick==3){
   /* The second packet reaches the airborne 5E0/5E8 three ticks later.
    * The 20DA18 early return must leave the same fall and draw no MT. */
   const gh_game_mt before=init->random;
   gh_enemy202_hit_call hit={0};uint32_t pc=0;
   CHECK((word(p+0x3ac)&0xffff)==4&&word(p+0x17ac)==prior&&word(p+0x17b4)==12);
   /* This fixture normally enters just after the actor tick. Verify
    * 20A2F4's cooldown refusal, then supply the expired three-tick timer. */
   CHECK(word(p+0x54c)==0x40400000u&&!gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&!hit.phase);
   memset(p+0x54c,0,4);
   memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)&~0x1000u},4);
   const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&
     word(p+0x2f4)==0x10701&&!word(p+0x17ac)&&word(p+0x17b4)==12&&!(word(p+0x548)>>16)&&
     !memcmp(&before,&init->random,sizeof(before))&&m->motion.offset==word(resource.bytes+row));
   gh_enemy202_move wrong={.stage=8,.player_aux_698_known=1};
   ++p[0x17b4];
   CHECK(gh_enemy202_move_00208be0(&wrong,enemy,player,elf,elf_size)&&wrong.frontier==0x24c0f0&&
    !wrong.state1_phase&&!memcmp(&before,&init->random,sizeof(before)));
   --p[0x17b4];
  }
  gh_enemy202_move move={.stage=!tick&&amplified?3:8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
  if(!tick){
   gh_actor_motion_status result=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
   if(move.frontier!=0x2a8608)fprintf(stderr,"EM14 fall entry result%u pc%X phase%u flags%X/%X hit%u\n",
     result,move.frontier,move.state1_phase,word(p+0x16d0),word(p+0x16d4),gh_enemy_em14_triangle_contact(enemy,player));
   CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2a8608&&move.state1_phase==8&&
    move.pending_ai_pc==0x253de8&&move.reaction_resource_offset==row&&move.substate67_motion.complete&&
    m->motion.offset==word(resource.bytes+row)&&m->sequence_offset==word(resource.bytes+row+4)&&
    m->original_call.flags==2*mirror&&m->flags==2*mirror&&m->original_call.blend_frames==5&&
    !audio.count&&!memcmp(&saved,&init->random,sizeof(saved)));
   ++entry->resource.source.generation;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x253de8&&!audio.count);
   entry->resource=resource;
  }
  CHECK(!gh_enemy202_move_bind_impact(&move,effects));
  if(!tick){
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     move.frontier==0x2cba48&&move.state1_phase==9&&move.death_effect_create.complete&&
     move.death_effect_create.request.bank==0x58&&move.death_effect_create.request.index==(mirror?0x30:0x2f)&&
     move.death_effect_create.count==6&&!audio.count);
   const gh_game_mt after_effect=init->random;
   p[0x17c3]^=1;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     move.frontier==0x253de8&&!audio.count&&!memcmp(&after_effect,&init->random,sizeof(after_effect)));
   p[0x17c3]^=1;
   m->b.sound=em14_fall_cue;m->original_call.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     move.frontier==0x253de8&&!audio.count&&!memcmp(&after_effect,&init->random,sizeof(after_effect)));
   m->original_call.release_previous=1;
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)fprintf(stderr,"EM14 fall tick%u result%u pc%X phase%u stage%u/%u state%X cues%u\n",
    tick,status,move.frontier,move.state1_phase,move.stage,move.substate67_stage,word(p+0x2f4),audio.count);
  CHECK(!status&&move.original_returned&&move.spring_frame.finish.complete&&p[0x17c3]==mirror);
  if(!tick&&expired)CHECK(!(word(p+0x16d0)&0x800u));
  if(!tick&&amplified)CHECK(word(p+0x618)==(far?0x42800000u:0x40800000u));
  if(!tick)CHECK(move.death_effect_create.complete&&move.death_effect_create.count==6&&audio.count==1);
  if(tick==13)CHECK(audio.count==2&&move.death_effect_cursor==1&&move.death_effect_create.complete);
  CHECK(!gh_se_voice_update(audio.voices));
  if(word(p+0x2f4)!=0x10701u)break;
 }
 if(lethal){
  CHECK(tick==34&&word(p+0x2f4)==0x102&&audio.count==2&&
    (word(p+0x3ac)&0x10)&&!(word(p+0x548)>>16));
  /* Select both authenticated death rows through 25EDF4 itself. */
  uint32_t draw;
  if(first_death||mirror){
   gh_game_mt_seed_0030f2b0(&init->random,0xd8a9523du);
   for(unsigned j=0;j<(first_death?68*624:60*624+240);j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&draw));
  }
  gh_game_mt next=init->random;
  for(unsigned bad=0;bad<5;bad++){
   gh_enemy202_move reject={.stage=8,.player_aux_698_known=1};
   uint8_t *key[]={p+0x17c3,p+0x3ac,p+0x41c,p+0x436,&m->original_call.release_previous};
   *key[bad]^=1;
   CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)&&reject.frontier==0x25ed00&&
     audio.count==2&&!memcmp(&init->random,&next,sizeof(next)));
   *key[bad]^=1;
  }
  CHECK(!gh_game_mt_next_0030f348(&next,&draw));
  const size_t death=draw&1?0x380:0x388;
  if(first_death)CHECK(draw==2231829718u&&death==0x388);
  gh_enemy202_move finish={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&finish,&opacity)&&!gh_enemy204_move_bind_springs(&finish,&cloth,&pivot)&&
    !gh_enemy202_move_bind_impact(&finish,effects));
  m->b.sound=NULL;
  const gh_actor_motion_status finish_step=gh_enemy202_move_00208be0(&finish,enemy,player,elf,elf_size);
  if(finish.frontier!=0x2cba48||finish.death_phase!=4||finish.reaction_resource_offset!=death||
     memcmp(&init->random,&next,sizeof(next)))
   fprintf(stderr,"sampled death status%u pc%X phase%u offset%X want%zX rng%u/%u actor%X/%X sample%g timer%X hp%u\n",
    finish_step,finish.frontier,finish.death_phase,(unsigned)finish.reaction_resource_offset,death,init->random.index,
    next.index,word(p+0x16d0),word(p+0x16d4),m->sequence_time,word(p+0x17cc),word(p+0x17ac));
  CHECK(finish_step&&finish.frontier==0x2cba48&&
    finish.death_phase==4&&finish.reaction_resource_offset==death&&audio.count==2&&
    !memcmp(&init->random,&next,sizeof(next))&&m->original_call.release_previous&&
    m->original_call.flags==2*mirror&&m->motion.offset==word(resource.bytes+death)&&
    m->sequence_offset==word(resource.bytes+death+4));
  m->b.sound=em14_fall_cue;audio.random.selection=mirror;
  CHECK(!gh_enemy202_move_00208be0(&finish,enemy,player,elf,elf_size)&&finish.original_returned&&
    finish.spring_frame.finish.complete&&word(p+0x2f4)==0x10102&&audio.count==3&&!gh_se_voice_update(audio.voices));
  CHECK(word(p + 0x17ac) == (first_death ? prior : 0));
  /* The older corpse-contact matrix assumes status bit0 clear. The
   * interrupted turn legitimately retains it; this case already tests
   * its own original Take, full fall and death binding above. */
  if (!lethal_turn) {
    CHECK(!check_twin_death_take(enemy, player, death));
    const gh_game_mt after_take = init->random;
    for (unsigned bad = 0; bad < 5; bad++) {
      gh_enemy202_move reject = {.stage = 8, .player_aux_698_known = 1};
      uint8_t *key[] = {p + 0x17c3, p + 0x3ac, p + 0x41c, p + 0x436, &m->original_call.release_previous};
      *key[bad] ^= 1;
      CHECK(gh_enemy202_move_00208be0(&reject, enemy, player, elf, elf_size) &&
            reject.frontier == 0x24c0f0 && !reject.state1_phase &&
            !memcmp(&init->random, &after_take, sizeof(after_take)));
      *key[bad] ^= 1;
    }
    CHECK(!gh_se_voice_abort_attached_owner(audio.voices, enemy));
    audio.count = 0;
    audio.random.selection = 0;
    memset(audio.handles, 0, sizeof(audio.handles));
    gh_enemy202_move restart = {.stage = 8, .player_aux_698_known = 1};
    CHECK(!gh_enemy202_move_bind_opacity(&restart, &opacity) &&
          !gh_enemy204_move_bind_springs(&restart, &cloth, &pivot));
    CHECK(gh_enemy202_move_00208be0(&restart, enemy, player, elf, elf_size) &&
          restart.frontier == 0x2a8608 && restart.state1_phase == 8 &&
          restart.reaction_resource_offset == row && m->original_call.release_previous &&
          m->motion.offset == word(resource.bytes + row) &&
          m->sequence_offset == word(resource.bytes + row + 4) && m->flags == 2 * mirror &&
          !memcmp(&init->random, &after_take, sizeof(after_take)));
    CHECK(!gh_enemy202_move_bind_impact(&restart, effects));
    gh_actor_motion_status result = gh_enemy202_move_00208be0(&restart, enemy, player, elf, elf_size);
    if (result)
      fprintf(stderr, "corpse restart %X phase%u\n", restart.frontier, restart.state1_phase);
    CHECK(!result && restart.original_returned && word(p + 0x2f4) == 0x10701 && audio.count == 1 &&
          restart.spring_frame.finish.complete && !gh_se_voice_update(audio.voices));
  }
 }else{
  CHECK(tick==47&&word(p+0x2f4)==(far||word(p+0x17cc)?0xd01u:0x1401u)&&audio.count==2);
  CHECK(!check_twin_recovery(enemy,player,audio.voices,elf,elf_size,effects,&opacity,&cloth,&pivot,far));
 }
 CHECK(!gh_se_voice_abort_attached_owner(audio.voices,enemy)&&!m->b.model->sound_borrowers);
 gh_se_voice_destroy(audio.voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
 init->active_camera=active;init->camera=identity;init->random=saved;
 memcpy(entry->b.save.bytes+0x1c,&score,4);
 printf("PASS registered EM%02X HP%u -> %u, 0701 fall, %X, local voice, frame13 B4/58:02, Move to %04X\n",
   word(p+0x564)-0x200,word(p+0x17ac),word(p+0x548)>>16,row,word(p+0x2f4));
 return 0;
}
