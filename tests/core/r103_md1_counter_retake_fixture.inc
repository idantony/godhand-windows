/* wave2-turn136's published Take boundary: the real EMS/MD1 owner is
 * retained; sound is a retryable observation boundary, not playback proof. */
typedef struct {gh_game_init_state *init;const gh_actor_model *model;
 gh_game_mt before_sound;unsigned calls;int blocked;} r103_md1_retake_sound;
static gh_actor_motion_status r103_md1_retake_cue(void *opaque,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 r103_md1_retake_sound *s=opaque;++s->calls;
 CHECK(r->model==s->model&&r->actor&&r->actor->bytes==s->model->root.bytes&&!r->bank&&r->program==0x7c&&
  !memcmp(&s->before_sound,&s->init->random,sizeof(s->before_sound)));
 *handle=0;*pc=s->blocked?0x2cba48:0;
 return s->blocked?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static int check_r103_md1_counter_retake(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b)
{
 gh_game_init_state *init=b->entry.init;gh_game_title_player *actor=NULL;
 gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,7,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==0x203&&
  entry->initialize.model.occurrence==1&&gh_enemy_entry_model_is_registered(live.model));
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,p,actor->view.size);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 gh_actor_motion_bindings old_motion=enemy->motion.motion.b;const gh_game_mt old_random=init->random;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));const gh_enemy_request request=entry->request;
 const uint8_t published=entry->published;gh_actor_model *identity=live.model->native_identity;
 const unsigned occurrence=entry->initialize.model.occurrence;
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);
 const float origin[3]={0,0,0},front[3]={0,0,1};memcpy(player.view.alias_f0,front,12);
 for(unsigned trial=0;trial<22;++trial){
  const uint32_t timer=trial==21?1091933368u:trial?1095079096u:0u;
  memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));entry->request=request;
  entry->published=published;live.model->native_identity=identity;entry->initialize.model.occurrence=occurrence;
  enemy->motion.motion.b=old_motion;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(p+0x548,&(uint32_t){0x0032004a},4);memset(p+0x54c,0,4);
  memcpy(p+0x2f4,&(uint32_t){0x00016900},4);memset(p+0x3ac,0,2);
  memcpy(p+0x16d0,&(uint32_t){0x04202402},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(p+0x173c,&timer,4);
  p[0x17b9]=0;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
  memset(p+0x104,0,4);memset(p+0x760,0,4);memcpy(actor->view.alias_f0,origin,12);
  memset(p+0x770,0,4);memset(p+0x1740,0,4);memset(p+0x1734,0,4);
  memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
  memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  init->hitarea_native->last_hit_actors[body->index]=&player.view;
  memcpy(raw+0x5e8,&(uint32_t){29},4);
  if(trial==3)memcpy(raw+0x5e8,&(uint32_t){28},4);
  if(trial==4)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(trial==5)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(trial==6)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(trial==7)entry->request.entry_number=0;
  if(trial==8)entry->request.dependency_kind=0x214;
  if(trial==9)memcpy(p+0x16d0,&(uint32_t){0x04200402},4);
  if(trial==10)p[0x17bc]=0;
  if(trial==11)p[0x2f7]=2;
  if(trial==21)p[0x2f7]=1; /* Second contact observed three ticks later. */
  if(trial==12)memcpy(p+0x173c,&(uint32_t){0x7fc00000},4);
  if(trial==14)entry->published=0;
  if(trial==15)live.model->native_identity=NULL;
  if(trial==16)enemy->motion.motion.b.resource++;
  if(trial==17)entry->initialize.model.occurrence=0;
  if(trial==18)memcpy(body->bytes+0x46,&(uint16_t){0x13},2);
  if(trial==19)memcpy(body->bytes+0x40,&(uint32_t){1},4);
  gh_title_player_view clone=player.view;
  const gh_title_player_view *source=trial==13?&clone:&player.view;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt initial=init->random;
  gh_game_mt expected=initial;uint32_t draw;
  if(trial)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  r103_md1_retake_sound sound={init,live.model,expected,0,trial==2};
  enemy->motion.motion.b.sound=r103_md1_retake_cue;enemy->motion.motion.b.sound_context=&sound;
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,source,trial==20?2:1,&pc);
  if(trial==9){CHECK(!status&&!sound.calls&&word(p+0x2f4)==0x0101&&(word(p+0x548)>>16)==38);continue;}
  if(trial>=3&&trial!=21){CHECK(status&&!sound.calls&&word(p+0x2f4)!=0x01006900u);continue;}
  if(!trial){CHECK(!status&&call.phase==5&&word(p+0x2f4)==0x6f00&&
    (word(p+0x548)>>16)==50&&!sound.calls&&!memcmp(&initial,&init->random,sizeof(initial)));continue;}
  CHECK((word(p+0x548)>>16)==50&&word(p+0x2f4)==0x01006900u&&word(p+0x173c)==timer);
  if(trial==2){
   CHECK(status&&pc==0x2cba48&&sound.calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc)&&sound.calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
   sound.blocked=0;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc));
  }else CHECK(!status&&sound.calls==1);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected))&&call.phase==5);
  const unsigned calls=sound.calls;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc)&&
   sound.calls==calls&&(word(p+0x548)>>16)==50&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_actor_motion_bindings counter=enemy->motion.motion.b;
  CHECK(gh_actor_motion_registered_arena_counter(&counter));
  p[0x17c3]=1;
  for(unsigned phase=0;phase<4;phase+=2){
   p[0x2f6]=(uint8_t)phase;
   const size_t row=phase?0x3a4:0x7c4;
   const unsigned blend=phase?10:3;
   CHECK(gh_actor_motion_parameters_supported(&counter,word(counter.resource+row),
      word(counter.resource+row+4),0,blend,2));
   CHECK(!gh_actor_motion_parameters_supported(&counter,word(counter.resource+row),
      word(counter.resource+row+4)+1,0,blend,2));
  }
  p[0x2f7]=2;CHECK(!gh_actor_motion_registered_arena_counter(&counter));p[0x2f7]=1;
  counter.resource_bytes--;CHECK(!gh_actor_motion_registered_arena_counter(&counter));
 }
 memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));entry->request=request;
 entry->published=published;live.model->native_identity=identity;entry->initialize.model.occurrence=occurrence;
 enemy->motion.motion.b=old_motion;init->random=old_random;memcpy(init->heat,heat,sizeof(heat));
 init->hitarea_native->last_hit_actors[body->index]=old_source;free(saved);
 puts("PASS registered R103 MD1 Give12 forward counter retake: timer0 noMT/6F, positive timer CAC8 draw + reset draw, HP50 restore/6900v1, blocked CORE7C retry seventeen strict refusals and original noncounter fallback");return 0;
}
