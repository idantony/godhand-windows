/* turn143 tick20821: published Give18 decimal (0x12), not Give0x18. */
static int check_r103_md1_ordinary_counter(gh_enemy_ems *owner,const gh_enemy_actor_bindings *bindings)
{
 gh_game_init_state *init=bindings->entry.init;gh_game_title_player *actor=NULL;uint32_t handle,pc=0;
 gh_enemy_ems_live live={0};CHECK(!gh_enemy_manager_get_00290868(init,7,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==0x203&&gh_enemy_entry_model_has_registered_resource(live.model));
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,p,actor->view.size);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 gh_actor_motion_bindings old_motion=enemy->motion.motion.b;const gh_game_mt old_random=init->random;
 gh_enemy_request request=entry->request;gh_object_view resource=entry->resource;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 const float origin[3]={0,0,0},front[3]={0,0,1};memcpy(player.view.alias_f0,front,12);
 for(unsigned trial=0;trial<13;++trial){
  memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));entry->request=request;entry->resource=resource;
  entry->published=1;enemy->motion.motion.b=old_motion;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(p+0x548,&(uint32_t){0x001a004a},4);memset(p+0x54c,0,4); /* saved26 minus12, restored26 by the selected original counter */
  memcpy(p+0x2f4,&(uint32_t){0x00010101},4);memcpy(p+0x3ac,&(uint16_t){0x10},2);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(p+0x173c,&(uint32_t){3206984832u},4);memcpy(p+0x760,&(uint32_t){1048778896u},4);
  memset(p+0x104,0,4);memcpy(actor->view.alias_f0,origin,12);memset(p+0x770,0,4);memset(p+0x1740,0,4);memset(p+0x1734,0,4);
  memset(p+0x17cc,0,4);p[0x17b9]=0;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;p[0x17bf]=100;
  memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
  memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  init->hitarea_native->last_hit_actors[body->index]=&player.view;
  memcpy(raw+0x5e8,&(uint32_t){trial==2?28u:29u},4);
  if(trial==3)entry->published=0;
  if(trial==4)++entry->resource.source.generation;
  if(trial==5)enemy->motion.motion.b.resource++;
  if(trial==6)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(trial==7)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(trial==8)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(trial==9)p[0x17bc]=0;
  if(trial==10)memcpy(body->bytes+0x46,&(uint16_t){0x18},2);
  gh_title_player_view clone=player.view;const gh_title_player_view *source=trial==11?&clone:&player.view;
  gh_game_mt_seed_0030f2b0(&init->random,trial==12?3:1);gh_game_mt initial=init->random,expected=initial;uint32_t draw;
  for(unsigned i=0;i<4;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  r103_md1_retake_sound sound={init,live.model,expected,0,trial==1};
  enemy->motion.motion.b.sound=r103_md1_retake_cue;enemy->motion.motion.b.sound_context=&sound;
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc);
  if(trial==12){
   expected=initial;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!sound.calls&&word(p+0x2f4)==0x00000101u&&(word(p+0x548)>>16)==14&&
    !memcmp(&expected,&init->random,sizeof(expected))&&!enemy->d140_invocation);continue;
  }
  if(trial>=3){CHECK(status&&!sound.calls);CHECK(!enemy->d140_invocation);continue;}
  CHECK((word(p+0x548)>>16)==26&&word(p+0x2f4)==0x01006900u);
  if(trial==1){
   CHECK(status&&pc==0x2cba48&&sound.calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   uint8_t *prefix=malloc(actor->view.size);CHECK(prefix);memcpy(prefix,p,actor->view.size);
   gh_enemy202_hit_call foreign=call;
   CHECK(gh_enemy202_hit_0020a178(&foreign,enemy,source,1,&pc)&&pc==0x20d140&&sound.calls==1);
   ++entry->resource.source.generation;
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc)&&pc==0x20d140&&sound.calls==1);
   entry->resource=resource;
   CHECK(!memcmp(prefix,p,actor->view.size)&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc)&&sound.calls==2&&!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(prefix,p,actor->view.size));
   sound.blocked=0;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc));free(prefix);
  }else CHECK(!status&&sound.calls==1);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected))&&call.phase==5&&!enemy->d140_invocation);
  CHECK(p[0x17bf]==draw%3&&!(word(p+0x17c8)&0xffffu)&&word(p+0x17c4)==UINT32_MAX);
  unsigned calls=sound.calls;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,source,1,&pc)&&calls==sound.calls&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));entry->request=request;entry->resource=resource;entry->published=1;
 enemy->motion.motion.b=old_motion;init->random=old_random;memcpy(init->heat,heat,sizeof(heat));init->hitarea_native->last_hit_actors[body->index]=old_source;free(saved);
 puts("PASS registered R103 MD1 ordinary Give18decimal/12power D140 shared native selector, HP restore,4 pre-sound MT+reset, exact paused retry and nine refusal boundaries");return 0;
}
