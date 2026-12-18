static gh_actor_motion_status twin_body_sound(void *ctx,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 twin_air_audio *audio=ctx;
 unsigned i=audio->issued;
 CHECK(i<5&&cue->model==&audio->entry->initialize.model.model&&cue->bank==(i==1)&&
       cue->program==(i==0?10:i==1?0:0xaa)&&!!cue->sequence_owner==(i>=2));
 uint32_t *key=&audio->handles[i];
 const gh_voice_status st=gh_se_voice_request_attached_sequence(audio->voices,audio,key,cue->model,-1,
   cue->bank,cue->program,0,0,linked_voice_probe,&audio->env,linked_voice_draw,&audio->random,key,i>=2?cue:NULL);
 if(st)fprintf(stderr,"air contact cue%u status%u pc%X\n",i,st,gh_se_voice_frontier(audio->voices));
 gh_se_voice_info info;
 CHECK(!st&&*key&&!gh_se_voice_query(audio->voices,*key,&info)&&info.pending&&!info.native_voice);
 *handle=*key;*pc=0;audio->issued++;return GH_ACTOR_MOTION_OK;
}

/* Keep the real 255C98 or 2501C0 Give and its EMS sender through
 * the EM15 impact retries and the 258D80 reaction. */
enum { TWIN_RECOVERING=2, TWIN_FINISHING=3, TWIN_COUNTER=4, TWIN_HEAVY=5, TWIN_PINCER=6 };

static int check_twin_air_contact(gh_enemy_ems *owner,gh_enemy_actor *sender,gh_title_player_view *player,
 const uint8_t *elf,size_t elf_size,gh_se_voice_engine *voices,const gh_effect_create_bindings *effects,int partner,unsigned rank,int recoil)
{
 const int long_recoil=recoil==1,repeat=recoil==2;
 const int paired=partner==TWIN_PINCER,heavy=partner==TWIN_HEAVY||paired;
 const unsigned power=heavy?10:1;
 const int recovery=partner==TWIN_RECOVERING||partner==TWIN_FINISHING;
 const int ended_6c=partner==TWIN_FINISHING,counter=partner==TWIN_COUNTER;
 gh_game_init_state *init=sender->entry.b.init;
 gh_game_title_player *other=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc;
 CHECK(!gh_enemy_manager_get_00290868(init,1,&other)&&other&&!gh_enemy_ems_handle_for_actor(owner,other,&handle)&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;
 gh_hitarea_object *body=&enemy->hitareas.units[0],*give=&sender->hitareas.units[5];
 gh_title_player_view *source=&sender->entry.object.view,*actual=NULL,copy=*source;
 gh_actor_motion *air=&sender->motion.motion,*m=&enemy->motion.motion;
 CHECK(sender->hitareas.created[5]&&!gh_hitarea_object_actor(give,&actual)&&actual==source&&
       (heavy?word(source->bytes+0x2f4)==0x10301u:
        gh_actor_motion_bound_boss_air(air)&&word(source->bytes+0x2f4)==(repeat?0x20901u:0x10901u))&&
       word(give->bytes+0x40)==UINT32_MAX&&word(give->bytes+0x44)==0x002e0000&&word(give->bytes+0x4c)==power);
 const unsigned hp=paired?485:heavy?621:counter?459:recovery?603:partner?585:repeat?217:long_recoil?218:537;
 const unsigned row=paired?0x1aa0:heavy?0x10a8:counter?0x3b4:recovery?0x1a98:partner?0x1c0:repeat?0x5f8:long_recoil?0x1248:0x1250;
 const gh_object_view r=enemy->entry.resource;const gh_game_mt initial=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 const size_t n=other->view.size;
 uint8_t *p=other->view.bytes,*saved=malloc(n),*before=malloc(n),*parts=malloc(model.part_count*0x220);
 uint8_t packet[0x64],*score=enemy->entry.b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 gh_title_player_view **last=&init->hitarea_native->last_hit_actors[body->index],*previous=*last;
 CHECK(saved&&before&&parts&&body->size>=sizeof(packet));
 memcpy(saved,p,n);memcpy(packet,body->bytes,sizeof(packet));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(score,&(uint16_t){rank==5?4000:rank==3?3000:partner?1000:0},2);
 const unsigned points=heavy?0:counter?180:repeat?0:rank==5?200:195;
 memcpy(p+0x16e8,&points,4);memset(p+0x16ec,0,4);
 memcpy(p+0x2f4,&(uint32_t){heavy?0:counter?0x7000:recovery?0x6c00:partner?0x6500:0x101},4);
 memcpy(p+0x548,&(uint16_t){621},2);memcpy(p+0x54a,&(uint16_t){hp},2);
 memcpy(p+0x16d0,&(uint32_t){(recovery||counter||heavy)?0x04200402:0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){counter?0x08041000:0x08001000},4);
 memset(p+0x54c,0,4);memset(p+0x5b4,0,4);memset(p+0x17cc,0,4);
 memset(p+0x1740,0,4);memset(p+0x1734,0,4);memset(p+0x17a4,0,8);
 if(long_recoil){
  memcpy(p+0x16d0,&(uint32_t){0x04200082},4);memcpy(p+0x17cc,&(float){148},4);
  memcpy(p+0x17ac,&(uint32_t){230},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  memcpy(p+0x17ca,&(uint16_t){7},2);
 }
 if(repeat){
  memcpy(p+0x2f4,&(uint32_t){0x1101},4);memcpy(p+0x16ec,&(uint32_t){285},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200882},4);memcpy(p+0x17cc,&(float){133},4);
  memcpy(p+0x17ac,&(uint32_t){218},4);memcpy(p+0x17b4,&(uint32_t){1},4);
  memset(p+0x17ca,0,2);
 }
 if(paired){
  memcpy(p+0x2f4,&(uint32_t){0x63b00},4);memcpy(p+0x16ec,&(uint32_t){18},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200802},4);memcpy(p+0x16d4,&(uint32_t){0x08001004},4);
 }
 p[0x17bc]=0;p[0x17c3]=(uint8_t)(counter||paired);p[0x17bd]=1;
 m->b.effect=r103_md2_release;m->b.context=enemy->entry.b.effects;
 gh_actor_motion_call bind={0};
 /* 23E784 selects the ten-tick cooldown and 3B4 together. The
  * earlier cooldown has expired by the observed contact. */
 if(counter)memcpy(p+0x54c,&(float){10},4);
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),word(r.bytes+row+4),
       counter?0x40000000u:0,counter?2:paired?3:partner?10:repeat?3:2,counter?2:0,!paired)&&
       !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 if(counter)memset(p+0x54c,0,4);
 p[0x2f6]=paired?7:1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 const float sample_at=paired?12.9800215f:heavy?13:counter?9:ended_6c?72:recovery?66:partner?10:repeat?14:2;
 memcpy(p+0x430,&sample_at,4);int ended;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended==ended_6c&&
       !memcmp(p+0x41c,&sample_at,4)&&
       !memcmp(p+0x430,&(float){ended?sample_at:paired?13.0f:sample_at+1},4)&&(word(p+0x3ac)&0xffff)==(counter?0x80:0));
 if(ended_6c)memset(p+0x2f4,0,4);
 memcpy(body->bytes+0x40,give->bytes+0x40,8);memcpy(body->bytes+0x4c,give->bytes+0x4c,4);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*last=source;
 if(counter){
  /* A real 23E7F0 invocation starts at 2. The normal standing
   * attack, a stale mirror or cleared counter flags must fail. */
  uint8_t *fields[]={p+0x17c3,p+0x16d1,p+0x16d6,
      (uint8_t *)&m->start_frame_bits,(uint8_t *)&m->original_call.start_frame_bits};
  for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);i++){
   *fields[i]^=1;
   memcpy(before,p,n);gh_enemy202_hit_call call={0};
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,rank,&pc)&&pc==0x20a178&&
         !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
   *fields[i]^=1;
  }
 }
 if(recovery){
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)p[0x16d1]^=4;
   if(bad==1)p[0x436]^=1;
   if(bad==2)m->original_call.candidate_offset++;
   memcpy(before,p,n);gh_enemy202_hit_call call={0};
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,rank,&pc)&&pc==0x20a178&&
         !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
   if(!bad)p[0x16d1]^=4;
   if(bad==1)p[0x436]^=1;
   if(bad==2)m->original_call.candidate_offset--;
  }
 }
 if(recoil){
  for(unsigned bad=0;bad<3;bad++){
   const uint32_t value[]={0,0xbf800000,0x7f800000};
   memcpy(p+0x17cc,&value[bad],4);
   memcpy(before,p,n);gh_enemy202_hit_call call={0};
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,rank,&pc)&&pc==0x20a178&&
         !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
  }
  memcpy(p+0x17cc,&(float){repeat?133:148},4);
 }
 if(repeat){
  for(unsigned bad=0;bad<5;++bad){
   const float sample=air->sequence_time;
   if(!bad)air->sequence_time=16;
   if(bad==1)memset(p+0x16ec,0,4);
   if(bad==2)p[0x16e8]=1;
   if(bad==3)p[0x17ac]^=1;
   if(bad==4)p[0x17b4]^=1;
   memcpy(before,p,n);gh_enemy202_hit_call call={0};
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,rank,&pc)&&pc==0x20a178&&
         !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
   air->sequence_time=sample;
   if(bad==1)memcpy(p+0x16ec,&(uint32_t){285},4);
   if(bad==2)p[0x16e8]=0;
   if(bad==3)p[0x17ac]^=1;
   if(bad==4)p[0x17b4]^=1;
  }
 }
 if(paired){
  /* 22C80C leaves the mirror byte set but binds without flags.
   * An expired timer or a stale pressure count cannot use this path. */
  const uint32_t invalid[][2]={{0,0},{0,301},{1,18}};
  for(unsigned i=0;i<sizeof(invalid)/sizeof(*invalid);i++){
   memcpy(p+0x16e8,invalid[i],8);
   memcpy(before,p,n);gh_enemy202_hit_call call={0};
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,rank,&pc)&&pc==0x20a178&&
         !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
  }
  memset(p+0x16e8,0,4);memcpy(p+0x16ec,&(uint32_t){18},4);
 }
 for(unsigned bad=0;bad<19;bad++){
  uint8_t *fields[]={body->bytes+0x40,body->bytes+0x44,body->bytes+0x4c,body->bytes+0x60,
    p+0x2f5,p+0x640,p+0x17bc,p+0x41c,p+0x3ac,source->bytes+0x2f6,source->bytes+0x640,player->bytes+0x5fc};
  uint8_t *flip=bad<12?fields[bad]:NULL;
  if(flip)*flip^=1;
  if(bad==12)*last=&copy;
  if(bad==13)sender->entry.resource.source.generation++;
  if(bad==14)enemy->entry.resource.source.generation++;
  if(bad==15)air->original_call.candidate_offset++;
  if(bad==16)m->original_call.release_previous^=1;
  if(bad==17)m->sequence_pending=1;
  memcpy(before,p,n);gh_enemy202_hit_call call={0};
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,player,bad==18?(rank>=3?1:3):rank,&pc)&&pc==0x20a178&&
        !call.phase&&!memcmp(before,p,n)&&!memcmp(&initial,&init->random,sizeof(initial)));
  if(flip)*flip^=1;
  if(bad==12)*last=source;
  if(bad==13)sender->entry.resource.source.generation--;
  if(bad==14)enemy->entry.resource.source.generation--;
  if(bad==15)air->original_call.candidate_offset--;
  if(bad==16)m->original_call.release_previous^=1;
  if(bad==17)m->sequence_pending=0;
 }
 gh_game_mt expected=initial;uint32_t random;
 CHECK(!gh_game_mt_next_0030f348(&expected,&random));const unsigned stun=recoil?0u:15u<<(random&1);
 for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&random));
 gh_enemy202_move move={.stage=2};
 arena_front_probe pressure={.entry=&enemy->entry};
 if(rank==5&&!repeat&&!paired){
  m->b.sound=arena_pressure_sound;m->b.sound_context=&pressure;
  for(unsigned cue=0;cue<2;cue++){
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x2cba48&&
         (!long_recoil||word(p+0x17cc)==0x43140000)&&
         pressure.calls==2*cue+1&&word(p+0x16e8)==205&&!word(p+0x16ec)&&word(p+0x17ac)==hp&&
         (word(p+0x548)>>16)==hp-1&&!memcmp(&initial,&init->random,sizeof(initial)));
   gh_enemy202_hit_call retry=move.damage;
   p[0x17ac]^=1;
   CHECK(gh_enemy202_hit_0020a178(&retry,enemy,player,rank,&pc)&&pc==0x20a178&&
         pressure.calls==2*cue+1&&!memcmp(&initial,&init->random,sizeof(initial)));
   p[0x17ac]^=1;
  }
 }
 for(unsigned i=0;i<2;i++){
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(move.frontier!=0x306838)fprintf(stderr,"twin air body %X pc%X phase%u\n",row,move.frontier,move.damage.phase);
  CHECK(word(p+0x16e8)==(rank==5?0u:rank==3?points+(heavy?20u:5u):points)&&word(p+0x16ec)==(paired?18u:repeat?285u:rank==5?300u:0u)&&
        pressure.calls==(rank==5&&!repeat&&!paired?4u:0u));
  CHECK(status&&move.frontier==0x306838&&move.damage.phase==10&&move.damage.reacted&&move.damage.effect==0x2e&&
        move.damage.impact.bank==0x58&&move.damage.impact.index==0x10&&word(p+0x2f4)==0x1101&&
        word(p+0x17ac)==hp&&word(p+0x17b4)==power&&(word(p+0x548)>>16)==hp-power&&word(p+0x54c)==0x41700000&&
        word(p+0x17a4)==power&&word(p+0x17a8)==power&&word(p+0x5b4)==stun&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 ++air->original_call.motion_offset;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x20a178&&
       !memcmp(&expected,&init->random,sizeof(expected)));
 --air->original_call.motion_offset;
 m->b.sound=NULL;
 CHECK(!gh_enemy202_move_bind_impact(&move,effects));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x2cba48&&
       move.damage.phase==11&&move.impact_create.complete);
 twin_air_audio audio={.voices=voices,.entry=&enemy->entry};uint32_t voice;
 CHECK(!twin_body_sound(&audio,&move.hit_sound,&voice,&pc));
 /* Resume independently at the selector after the host's impact and timers. */
 move=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
 expected=init->random;
 CHECK(!gh_game_mt_next_0030f348(&expected,&random));
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x2cba48&&
       move.pending_ai_pc==0x258d80&&move.reaction_resource_offset==((random&1)?0x5f8:0x600)&&
       m->original_call.complete&&m->motion.offset==word(r.bytes+move.reaction_resource_offset)&&
       !memcmp(&expected,&init->random,sizeof(expected)));
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)++enemy->entry.resource.source.generation;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)p[0x17b4]++;
  if(bad==3)m->original_call.candidate_offset++;
  if(bad==4)m->b.borrowed_resource_handle=1;
  uint32_t key=0;
  CHECK(gh_se_voice_request_attached_sequence(voices,&audio,&key,live.model,-1,1,0,0,0,
     linked_voice_probe,&audio.env,linked_voice_draw,&audio.random,&key,NULL)==GH_VOICE_UNSUPPORTED);
  if(!bad)--enemy->entry.resource.source.generation;
  if(bad==1)m->original_call.release_previous=1;
  if(bad==2)p[0x17b4]--;
  if(bad==3)m->original_call.candidate_offset--;
  if(bad==4)m->b.borrowed_resource_handle=0;
 }
 m->b.sound=twin_body_sound;m->b.sound_context=&audio;
 const unsigned reaction_row=move.reaction_resource_offset;
 /* The isolated selector has no opacity service. Check both its
  * initial pose and the following 1101p1 at that boundary. */
 for(unsigned tick=0;tick<2;tick++){
  if(tick)move=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
  const gh_actor_motion_status st=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(move.frontier!=0x26ef60)fprintf(stderr,"air contact Move tick%u pc%X\n",tick,move.frontier);
  CHECK(st&&move.frontier==0x26ef60&&word(p+0x2f4)==0x11101&&audio.issued==2&&
        !memcmp(&expected,&init->random,sizeof(expected))&&!gh_se_voice_update(voices));
 }
 for(unsigned i=2;i<35;i++){
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(!gh_se_voice_update(voices));
 }
 CHECK(audio.issued==5&&!gh_se_voice_abort_attached_owner(voices,&audio)&&!live.model->sound_borrowers);
 *last=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(p,saved,n);memcpy(score,&old_score,4);
 *m=old;*live.model=model;init->random=initial;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(parts);free(before);free(saved);
 printf("PASS R103 EM14 body Give2E power%u -> EM15 %X rank%u, 19 refusals, impact retry, 258D80 row%X, five cues and five audio refusals\n",power,row,rank,reaction_row);
 return 0;
}
