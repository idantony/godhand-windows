#include "r101_attached_swing_fixture.inc"
#include "r101_attached_drop_fixture.inc"
#include "r101_attached_combo_take_fixture.inc"
#include "r101_attached_guard_fixture.inc"
#include "r101_attached_entry_take_fixture.inc"

/* 431664 routes Give12 to 20BBB0 before the living counter probes.
 * Exercise the complete lethal HP range against each real 24DA80 sample. */
static int check_attached_front_finish(gh_enemy_actor *enemy,gh_game_title_player *player,unsigned prior,
 md1_combo_fall_snapshot *drop)
{
 gh_game_init_state *init=enemy->entry.b.init;uint8_t *e=enemy->entry.object.view.bytes;
 uint8_t saved[0x1944],heat[sizeof(init->heat)];
 memcpy(saved,e,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 const gh_game_mt original=init->random;
 gh_game_mt input;gh_game_mt_seed_0030f2b0(&input,0xd8a9523du);
 uint32_t draw,pc=0;
 for(unsigned j=0;j<9*624+542;j++)CHECK(!gh_game_mt_next_0030f348(&input,&draw));
 CHECK(input.words[0]==387749914&&input.index==542);
 for(unsigned rank=1;rank<=2;rank++)for(unsigned hp=0;hp<=12;hp++){
  memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));memset(init->heat+4,0,4);
  memcpy(e+0x54a,&hp,2);memcpy(e+0x17ac,&(uint32_t){hp+prior},4);
  init->random=input;gh_game_mt expected=input;
  gh_enemy202_hit_call call={0};
  int result=gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc);
  if(!hp){
   CHECK(result&&pc==0x20a178&&!call.phase&&!word(init->heat+4)&&
      !memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  if(result)fprintf(stderr,"row lethal frame%.0f hp%u rank%u pc%X phase%u\n",
    enemy->motion.motion.sequence_time,hp,rank,pc,call.phase);
  CHECK(!result&&!pc&&call.phase==5&&call.reacted&&call.effect==0x12&&word(e+0x2f4)==0x701&&
    !death_half(e+0x54a)&&word(e+0x17ac)==hp&&word(e+0x17b4)==12&&word(init->heat+4)==0x40000000&&
    word(e+0x17a4)==word(saved+0x17a4)+12&&word(e+0x17a8)==word(saved+0x17a8)+12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&!pc&&
    word(init->heat+4)==0x40000000&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* The clamped HP alone cannot authenticate a later stale 0701. */
  for(unsigned bad=0;bad<4;bad++){
   if(bad<2)memcpy(e+0x17ac,&(uint32_t){bad?13:0},4);
   if(bad==2)e[0x17b4]--;
   if(bad==3)e[0x3ad]^=1;
   CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x17ac,&hp,4);e[0x17b4]=12;if(bad==3)e[0x3ad]^=1;
  }
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==3962874642u&&
    !gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==15);
  call.phase=9;for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
    call.impact.bank==0x58&&call.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy_attached_combo_knockdown(enemy,&player->view));
  e[0x17b0]=14;memcpy(e+0x17ca,&(uint16_t){9},2);
  CHECK(gh_enemy_attached_combo_knockdown(enemy, &player->view) &&
        !gh_enemy_attached_combo_knockdown(enemy, &enemy->entry.object.view));
  /* This is the real clamped 24DA80 Take, after impact and timer
   * decrement. Rejection must leave the paid hit and its owner intact. */
  {
    gh_enemy_weapon_init *equipped = gh_enemy_timers_held_weapon_runtime(&enemy->timers);
    CHECK(equipped && equipped->parent == &enemy->entry.object.view);
    const gh_title_player_view *parent = equipped->parent;
    const gh_actor_motion motion_before = enemy->motion.motion;
    const gh_enemy_timers timers_before = enemy->timers;
    uint8_t valid[sizeof(saved)], mutated[sizeof(saved)];
    memcpy(valid, e, sizeof(valid));
    for (unsigned bad = 0; bad < 6; bad++) {
      const gh_title_player_view *claim = &player->view;
      if (bad == 0)
        memcpy(e + 0x17ac, &(uint32_t){0}, 4);
      if (bad == 1)
        memcpy(e + 0x17ac, &(uint32_t){13}, 4);
      if (bad == 2)
        memcpy(e + 0x17b4, &(uint32_t){11}, 4);
      if (bad == 3)
        claim = &enemy->entry.object.view;
      if (bad == 4)
        equipped->parent = &player->view;
      if (bad == 5)
        memcpy(e + 0x17ca, &(uint16_t){10}, 2);
      memcpy(mutated, e, sizeof(mutated));
      CHECK(!gh_enemy_attached_combo_knockdown(enemy, claim) && !memcmp(mutated, e, sizeof(mutated)) &&
            !memcmp(&expected, &init->random, sizeof(expected)) &&
            !memcmp(&motion_before, &enemy->motion.motion, sizeof(motion_before)) &&
            !memcmp(&timers_before, &enemy->timers, sizeof(timers_before)));
      equipped->parent = parent;
      memcpy(e, valid, sizeof(valid));
      CHECK(gh_enemy_attached_combo_knockdown(enemy, &player->view));
    }
  }
  if(rank==1&&hp==2&&enemy->motion.motion.sequence_time==50&&
     enemy->motion.motion.motion.offset==word(enemy->entry.resource.bytes+0x78c)){
   drop->motion=enemy->motion.motion;drop->call=call;drop->mt=expected;
   memcpy(drop->actor,e,sizeof(drop->actor));
  }
 }
 memcpy(e,saved,sizeof(saved));memcpy(init->heat,heat,sizeof(heat));init->random=original;
 return 0;
}

/* 23C308 and 23D0F4 both override the draw for OM361. A later hit
 * can interrupt either 24DA80 front row on either side of SEQ10. */
static int check_r101_attached_recoveries(gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_enemy_weapon_init *held,md1_combo_fall_snapshot *drop)
{
 gh_actor_motion *m=&enemy->motion.motion;gh_game_init_state *init=enemy->entry.b.init;
 const uint8_t *r=enemy->entry.resource.bytes;uint8_t *e=enemy->entry.object.view.bytes;
 gh_actor_motion_call bind={0};uint32_t pc=0,draw=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x3e4),word(r+0x3e8),0,10,0,1)&&
       !gh_actor_motion_call_step_002a8578(&bind)&&m->motion.frames==91);
 gh_game_mt observed;gh_game_mt_seed_0030f2b0(&observed,0xd8a9523du);
 for(unsigned i=0;i<8*624+247;i++)CHECK(!gh_game_mt_next_0030f348(&observed,&draw));
 CHECK(observed.index==247&&observed.words[0]==688584119);
 const gh_actor_motion bound=*m;uint8_t saved[0x1944];memcpy(saved,e,sizeof(saved));
 /* The observed block supplies both outcomes of rank two's D398 probe.
  * At index 247 its second draw ends in 2, at index 253 it ends in 0. */
 const int combo=word(player->view.bytes+0x5e8)==37;
 const unsigned damage=combo?10:12;
 const struct {unsigned row,frame,flags;} recoil[]={
    {0x784,2,0},{0x78c,2,0},{0x78c,50,16},{0x784,38,0},{0x784,39,16},
    {0x78c,29,0},{0x78c,30,16},{0x784,55,16},{0x78c,90,16}};
 for(unsigned i=combo?8:0;i<8+sizeof(recoil)/sizeof(*recoil);i++){
  const int hurt=i>=8;
  const unsigned rank=combo?2:i<4||hurt?1:2,state=hurt?0x10101:(i&1)?0x16b00:0x16c00;
  const unsigned hp=!hurt?74:combo?(i>=11&&i<=14?62:64):i<10?62:44,row=hurt?recoil[i-8].row:0x3e4;
  const unsigned flags=hurt?recoil[i-8].flags:0;
  float sample=hurt?(float)recoil[i-8].frame:(float[]){89,0,45,90,0,89,90,45}[i];
  const int counter=i>=6&&!hurt;
  gh_game_mt input=observed;
  if(counter)for(unsigned j=0;j<6;j++)CHECK(!gh_game_mt_next_0030f348(&input,&draw));
  *m=bound;memcpy(e,saved,sizeof(saved));memcpy(e+0x2f4,&state,4);
  if(hurt){
   /* 24DA80 opens either row after a non-lethal 6B/6C interruption. */
   bind=(gh_actor_motion_call){0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),word(r+row+4),0,2,0,1)&&
         !gh_actor_motion_call_step_002a8578(&bind));
   /* The retained hit precedes 20A524. Its power need not be the
    * incoming power: exercise both skill transitions at the boundaries. */
   const unsigned prior=i>=11&&i<=14?(combo?12u:10u):damage;
   gh_game_mt_seed_0030f2b0(&input,0xd8a9523du);
   const unsigned draws=combo?3*624+518:i<10?8*624+278:12*624+38;
   for(unsigned j=0;j<draws;j++)CHECK(!gh_game_mt_next_0030f348(&input,&draw));
   memcpy(e+0x54a,&hp,2);memcpy(e+0x16d0,&(uint32_t){combo?0x04200202:0x04200002},4);
   memcpy(e+0x17ac,&(uint32_t){hp+prior},4);memcpy(e+0x17b4,&prior,4);
   memcpy(e+0x17ca,&(uint16_t){sample==2?7:0},2);e[0x17bf]=1;
  }
  memcpy(e+0x430,&sample,4);
  scenery_sound_check cue={.actor=&enemy->entry.object.view};
  m->b.sound=scenery_sound;m->b.sound_context=&cue;memset(e+0x474,0,4);
  const int sequence=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(sequence||death_half(e+0x3ac)!=flags)
   fprintf(stderr,"row%X frame%.0f flags%X expected%X pc%X status%d\\n",row,sample,death_half(e+0x3ac),flags,pc,sequence);
  CHECK(!sequence&&death_half(e+0x3ac)==flags&&m->sequence_time==sample&&
        cue.sequence_count==(row==0x784&&sample==38));
  if(sample+1<m->motion.frames)sample++;
  memcpy(e+0x430,&sample,4);
  if(hurt&&!combo)CHECK(!check_attached_front_finish(enemy,player,word(e+0x17b4),drop));
  const gh_actor_motion sampled=*m;uint8_t current[0x1944];memcpy(current,e,sizeof(current));
  for(unsigned bad=hurt?17:12;;bad--){
   *m=sampled;memcpy(e,current,sizeof(current));held->attach_stage=5;
   switch(bad){
    case 1:held->attach_stage=4;break;
    case 2:m->original_call.release_previous=0;break;
    case 3:m->original_call.blend_frames=m->blend_frames=hurt?10:2;break;
    case 4:m->sequence_time++;break;
    case 5:m->original_call.candidate_offset=m->sequence_offset=word(r+0x3e0);break;
    case 6:m->original_call.motion_offset=m->motion.offset=word(r+0x3dc);
           m->original_call.candidate_offset=m->sequence_offset=word(r+0x3e0);break;
    case 7:e[0x2f7]=1;break;
    case 8:e[0x3ac]=1;break;
    case 9:m->b.borrowed_resource_handle=1;break;
    case 10:m->sequence_time=91;memcpy(e+0x41c,&m->sequence_time,4);break;
    case 11:e[0x17c3]=1;break;
    case 13:e[0x17ac]--;break;
    case 14:e[0x17b4]--;break;
    case 15:e[0x3ac]^=0x10;break;
    case 16:memcpy(e+0x17ac,&hp,4);break;
    case 17:e[0x17ac]+=20;break;
   }
   init->random=input;gh_game_mt expected=input;
   gh_enemy202_hit_call call={0};
   const int status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,bad==12?3:rank,&pc);
   if(bad){
    CHECK(status&&pc==0x20a178&&!call.phase&&!call.reacted&&death_half(e+0x54a)==hp&&
          !memcmp(&input,&init->random,sizeof(input)));
    continue;
   }
   if(status)fprintf(stderr,"row%X state%X rank%u sample%.0f pc%X phase%u\n",row,state,rank,m->sequence_time,pc,call.phase);
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==(combo?427751908u:i>=10?1030425447u:hurt?3449280273u:counter?1479363409u:3929222021u));
   if(rank==2)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==(combo?1794798510u:counter?1950445148u:3402310450u));
   if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!status&&!pc&&call.phase==5&&call.reacted==!counter&&word(e+0x2f4)==(counter?0x7000u:0x101u)&&
     death_half(e+0x54a)==(counter?hp:hp-damage)&&word(e+0x17ac)==hp&&word(e+0x17b4)==damage&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,rank,&pc)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(!counter){
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
      word(e+0x5b4)==(15u<<(draw&1u)));
    call.phase=9;for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&
      call.impact.bank==0x58&&call.impact.index==0x10&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   break;
  }
 }
 if(!combo)puts("PASS R101 OM361 Give12 lethal 1..12 HP, 784/78C SEQ0/10, no counter MT, stun and impact");
 printf("PASS R101 OM361 Give%X 24DA80 retakes, 784/78C both sides of SEQ10, previous loss, HP/MT, stun and impact\n",combo?0x19:0x12);return 0;
}

static int bind_r101_attached_test_item(gh_enemy_actor *enemy,gh_enemy_weapon_init **held)
{
 enemy->timers=(gh_enemy_timers){0};
 CHECK(gh_enemy_timers_with_weapon_00205ae4(&enemy->timers,&enemy->nodes,enemy->b.numeric_policy,
    enemy->b.actors,enemy->b.weapon_scroll,&enemy->b.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&
    enemy->timers.frontier==0x2064fc);
 *held=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
 CHECK(*held&&gh_registered_equipment_owner(&enemy->entry,*held,0x361));
 return 0;
}

/* The caller has published skill29 or 37 through the collision ledger. */
static int check_r101_attached_take(gh_enemy_ems *owner,gh_disc *disc,const gh_bundle *room_bundle,const gh_effect_create_bindings *effects,
 gh_enemy_actor *enemy,gh_game_title_player *player,gh_enemy_actor *receiver)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *e=entry->object.view.bytes,*p=player->view.bytes,*hit=enemy->hitareas.units[0].bytes;
 const gh_actor_motion motion=*m;const gh_enemy_request request=entry->request;
 const gh_enemy_timers timers=enemy->timers;const int16_t room=entry->b.work->room;
 const uint32_t manager=word(init->enemies+0x514);const gh_game_mt random=init->random;
 const uint8_t *r=entry->resource.bytes;
 const int combo=word(p+0x5e8)==37,punch=death_half(hit+0x46)==7;
 CHECK(entry->request.dependency_kind==0x203&&entry->initialize.model.occurrence==1&&
    word(r+0x3e4)==0x206840&&word(r+0x3e8)==0x2092c0&&word(hit+0x60)==3&&
    (punch||(word(hit+0x44)==(combo?0x19000au:0x12000au)&&
      word(hit+0x4c)==(combo?10u:12u)&&(combo||word(p+0x5e8)==29))));
 uint8_t *parts=malloc(model->part_count*0x220);CHECK(parts);
 for(unsigned j=0;j<model->part_count;j++)memcpy(parts+j*0x220,model->parts[j].bytes,0x220);
 entry->b.work->room=0x101;entry->request.entry_number=13;entry->request.appearance=e[0x1650]=0;
 entry->request.flags=1;memcpy(e+0x640,&(uint16_t){13},2);memcpy(e+0x1644,&entry->request.flags,4);
 gh_enemy_weapon_init *held=NULL;
 CHECK(!bind_r101_attached_test_item(enemy,&held));
 memcpy(p+0x2f4,&(uint32_t){0x10b00},4);memcpy(p+0x15f4,&(uint32_t){0x520},4);
 memset(p+0x5fc,0,4);init->heat[0x10]=0;memset(init->enemies+0x514,0,4);
 memcpy(e+0x548,&(uint32_t){0x004a004a},4);memset(e+0x54c,0,4);memset(e+0x770,0,4);
 memcpy(e+0x16d0,&(uint32_t){0x04200402},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
 memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
 memset(e+0x16e8,0,8);memset(e+0x5b4,0,8);memset(e+0x17ac,0,12);
 e[0x17b9]=0;memset(e+0x17ba,1,4);e[0x17bf]=e[0x17c1]=e[0x17c3]=0;
 memcpy(e+0x760,&(uint32_t){1022280832},4);memcpy(e+0x5a8,&(float){1},4);
 md1_combo_fall_snapshot drop={0};
 if(!combo)CHECK(!check_r101_entry_take(enemy,player,held,punch));
 if(punch)goto release_entry;
 if(!combo)CHECK(!check_r101_combo_take(disc,room_bundle,effects,enemy,player,held));
 if(!combo)CHECK(!check_r101_attached_guard(enemy,player,held));
 CHECK(!check_r101_attached_swings(disc,room_bundle,effects,enemy,player,held,receiver));
 if(combo){
  CHECK(gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held&&!gh_enemy_timers_release_native(&enemy->timers));
  CHECK(!bind_r101_attached_test_item(enemy,&held));
 }
 CHECK(!check_r101_attached_recoveries(enemy,player,held,&drop));
 if(combo)CHECK(!check_r101_attached_drop(owner,enemy,receiver,held,disc,room_bundle));
 else{
  CHECK(!check_r101_combo_fall(disc,room_bundle,effects,enemy,player,held,&drop,1));
  CHECK(!gh_enemy_timers_release_native(&enemy->timers)&&!bind_r101_attached_test_item(enemy,&held));
  CHECK(!check_r101_combo_fall(disc,room_bundle,effects,enemy,player,held,&drop,2));
 }
release_entry:
 CHECK(!gh_enemy_timers_release_native(&enemy->timers));enemy->timers=timers;
 memcpy(init->enemies+0x514,&manager,4);init->random=random;*m=motion;entry->request=request;entry->b.work->room=room;
 for(unsigned j=0;j<model->part_count;j++)memcpy(model->parts[j].bytes,parts+j*0x220,0x220);
 free(parts);return 0;
}
