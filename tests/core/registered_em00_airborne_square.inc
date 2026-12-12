typedef struct {
 gh_enemy_actor *enemy;
 const gh_motion_sound_request *pending;
 unsigned issued,paused;
} air_recovery_audio;

static gh_actor_motion_status air_recovery_cue(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 air_recovery_audio *audio=context;
 const gh_enemy_entry *entry=&audio->enemy->entry;
 const uint8_t *e=entry->object.view.bytes;
 const unsigned i=audio->issued;
 const int bank=i==0||i==3;
 const int program=bank?(int16_t)(word(e+0x424)+(i==0?4u:0x14u)):i==1?0xf6:0xf7;
 CHECK(i<4&&request->model==&entry->initialize.model.model&&request->actor==&entry->object.view&&
        request->bank==bank&&request->program==program&&!request->part);
 if(!audio->pending){
  audio->pending=request;audio->paused++;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 CHECK(audio->pending==request);
 audio->pending=NULL;*handle=++audio->issued;*pc=0;
 return GH_ACTOR_MOTION_OK;
}

/* Use the already published AT0B Take, then park each audio call once.
 * The test backend consumes no MT. Mirror and yaw are the two Move draws. */
static int check_air_recovery_entry(gh_enemy_actor *enemy,gh_game_title_player *player,
 const void *elf,size_t elf_size,const gh_effect_create_bindings *effects)
{
 uint8_t *e=enemy->entry.object.view.bytes;
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *motion=&enemy->motion.motion;
 const gh_actor_motion_bindings bindings=motion->b;
 air_recovery_audio audio={.enemy=enemy};
 motion->b.sound=air_recovery_cue;motion->b.sound_context=&audio;
 memcpy(e+0x2f4,&(uint32_t){0x17500},4);memcpy(e+0x3ac,&(uint16_t){0x34},2);
 memcpy(e+0x548,&(uint32_t){0x004a004a},4);memset(e+0x54c,0,4);memset(e+0x770,0,4);
 memset(e+0x17ca,0,2);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
 /* Carry the fixture's actual ambient membership into the pose tail. */
 memcpy(e+0x16d0,&(uint32_t){0x24231000u|(init->enemies[0x518]?0x100u:0u)},4);memset(e+0x16d4,0,4);
 memcpy(e+0x16e8,&(uint32_t){7},4);memset(e+0x16ec,0,4);
 e[0x17b8]=2;e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
 memset(init->enemies+0x514,0,4);init->heat[0x10]=0;memset(init->heat+4,0,4);
 gh_game_mt expected;uint32_t draw=0,pc=0;
 for(unsigned seed=1;seed<=32;seed++){
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  expected=init->random;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(!(draw&3u))break;
 }
 CHECK(!(draw&3u));
 gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&hit.phase==5&&
       word(e+0x2f4)==0x901&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 memcpy(camera.fields+0x200,enemy->entry.object.view.alias_f0,12);
 memcpy(camera.fields+0x210,player->view.alias_f0,12);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects));
 for(unsigned i=0;i<4;i++){
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(move.frontier!=0x2cba48)fprintf(stderr,"air cue%u status%d pc%08X stage%u statephase%u row%X\n",
    i,status,move.frontier,move.stage,move.state1_phase,move.reaction_resource_offset);
  CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&
        move.pending_ai_pc==0x2557f8&&move.reaction_resource_offset==0x5d0&&move.substate67_motion.complete&&
        audio.paused==i+1&&audio.issued==i&&audio.pending==&move.reaction_sound&&
        e[0x17c3]==(draw&1u)&&word(e+0x5c4)==0x3e6f9db2&&word(e+0x16e8)==(i>=2?1006u:7u)&&
        !memcmp(&init->random,&expected,sizeof(expected)));
 }
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 /* Fail the ambient release before the two pressure draws. Retrying the
  * same Move with the original ambient membership must not replay cues. */
 const uint8_t ambient=init->enemies[0x518];
 const uint32_t flags=word(e+0x16d0);
 init->enemies[0x518]=0;memcpy(e+0x16d0,&(uint32_t){flags|0x100u},4);
 const gh_effect_release_bindings retained_storage=move.impact_bindings.storage;
 move.impact_bindings.storage.effects=NULL;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306200&&
       audio.issued==4&&!audio.pending&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(word(e+0x16d0)&0x100u);
 move.impact_bindings.storage=retained_storage;
 status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
 /* 268788 creates two random-seeded 58:07 and three fixed-seed 58:0F emitters. */
 for(unsigned i=0;i<2;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 if(status)fprintf(stderr,"air sample status%d pc%08X stage%u statephase%u state%08X\n",
    status,move.frontier,move.stage,move.state1_phase,word(e+0x2f4));
 CHECK(!status&&move.original_returned&&move.timer_effect_create.complete&&(word(e+0x16d0)&0x800u));
 CHECK(!(word(e+0x16d0)&0x100u));init->enemies[0x518]=ambient;
 CHECK(audio.issued==4&&!audio.pending&&word(e+0x16ec)==150&&!word(e+0x16dc)&&!word(e+0x16e8)&&
       word(e+0x2f4)==0x00010901&&word(e+0x5f0)==10&&!memcmp(e+0x5d0,player->view.alias_f0,12)&&
       !memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(gh_actor_motion_bound_em00_air_recovery(motion));
 motion->sequence_offset++;CHECK(!gh_actor_motion_bound_em00_air_recovery(motion));motion->sequence_offset--;
 motion->original_call.release_previous=0;CHECK(!gh_actor_motion_bound_em00_air_recovery(motion));
 motion->original_call.release_previous=1;
 motion->b=bindings;
 puts("PASS published AT0B airborne recovery: complete first Move, four retryable audio requests, pressure once, mirror + yaw + timer MT and original C1");
 return 0;
}

/* The caller supplies the real AT0B factory owner and its published Give07.
 * Unlike the standing reaction, 20B960 dispatches before CAC8/D140. */
static int check_registered_airborne_square(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *e=enemy->entry.object.view.bytes;
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;
 unsigned seen[3]={0};
 uint32_t pc=0;
 for(unsigned selector=0;selector<3;selector++)for(unsigned seed=1;seed<=32;seed++){
  static const uint16_t sequence[]={0x34,0x04,0x20};
  memcpy(e+0x2f4,&(uint32_t){0x17500},4);
  memcpy(e+0x3ac,&sequence[seed%3],2);
  memcpy(e+0x548,&(uint32_t){0x004a004a},4);
  memset(e+0x54c,0,4);memset(e+0x770,0,4);memset(e+0x17ca,0,2);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x24231100},4);memset(e+0x16d4,0,4);
  e[0x17b8]=(uint8_t)selector;
  e[0x17b9]=e[0x17ba]=e[0x17bb]=e[0x17bc]=e[0x17bd]=1;
  memset(init->enemies+0x514,0,4);
  init->heat[0x10]=0;memset(init->heat+4,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  gh_game_mt expected=init->random;uint32_t draw=0;
  if(selector)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const int recover=selector&&(selector==1?draw%6u==0:(draw&3u)==0);
  seen[selector]|=1u<<recover;
  gh_enemy202_hit_call call={0};
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc);
  if(status)fprintf(stderr,"AT0B jump Square selector%u seed%u stage%u status%d pc%08X\n",
                    selector,seed,call.phase,status,pc);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted==!recover&&
        word(e+0x2f4)==(recover?0x901u:0x01000801u)&&death_half(e+0x54a)==(recover?74:71)&&
        word(e+0x17ac)==74&&word(e+0x17b4)==3&&!memcmp(&init->random,&expected,sizeof(expected)));
  if(recover)CHECK(word(e+0x54c)==0x40000000u&&word(e+0x17c4)==UINT32_MAX&&
                    !death_half(e+0x17c8)&&!e[0x1867]);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
        !memcmp(&init->random,&expected,sizeof(expected)));
 }
 CHECK(seen[0]==1&&seen[1]==3&&seen[2]==3);
 /* A resource substitution must not be admitted into the recovery roll. */
 memcpy(e+0x2f4,&(uint32_t){0x17500},4);memset(e+0x54c,0,4);
 memcpy(e+0x3ac,&(uint16_t){0x34},2);memcpy(e+0x54a,&(uint16_t){74},2);
 enemy->motion.motion.b.resource=NULL;
 const gh_game_mt before=init->random;
 gh_enemy202_hit_call bad={0};
 CHECK(gh_enemy202_hit_0020a178(&bad,enemy,&player->view,1,&pc)&&bad.phase<5&&
       !memcmp(&init->random,&before,sizeof(before)));
 enemy->motion.motion.b=motion;
 return 0;
}
