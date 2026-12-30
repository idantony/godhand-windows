static gh_actor_motion_status md2_expired_guard_sound(void *ctx,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 arena_front_probe *probe=ctx;
 CHECK(cue->model==&probe->entry->initialize.model.model&&cue->actor==&probe->entry->object.view);
 if(probe->calls==2){
  CHECK(cue->bank==1&&cue->program==0x2a);
 }else{
  CHECK(probe->calls==3&&!cue->bank&&cue->program==0xf6);
  ++probe->calls;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;
 }
 ++probe->calls;
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* 20B02C routes the real Give12 through the same active B74 timer
 * even when 23AFD8 started with the zero-impulse variant. */
static int check_md2_triangle_guard(gh_enemy_actor *enemy,gh_game_title_player *player,
 arena_front_probe *probe,const gh_object_opacity_environment *opacity)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 uint8_t *packet=enemy->hitareas.units[0].bytes;
 memcpy(p+0x2f4,&(uint32_t){0x6900},4);
 for(unsigned i=0;i<3;i++){
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&
   !gh_enemy202_move_00208be0(&move,enemy,&player->view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
   move.original_returned&&move.pending_ai_pc==0x23afd8);
 }
 CHECK(m->motion.offset==0x3b2980&&m->sequence_offset==0x3b3a40&&m->sequence_time==2&&
   word(p+0x430)==0x40400000&&word(p+0x2f4)==0x16900&&!word(p+0x3ac)&&!word(p+0x604));
 memcpy(player->view.bytes+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(player->view.bytes+0x5e8,&(uint32_t){29},4);
 memcpy(p+0x760,&(uint32_t){1035129152},4);memcpy(p+0x104,&(uint32_t){3223625132u},4);
 memcpy(entry->object.view.alias_f0,(uint32_t[]){1093722019,1023546272,3266814547u},12);
 memcpy(player->view.alias_f0,(uint32_t[]){1093150876,1023546272,3266950961u},12);
 memcpy(p+0x173c,&(uint32_t){1088184240},4);memset(p+0x54c,0,4);
 memcpy(packet+0x44,&(uint16_t){10},2);memcpy(packet+0x46,&(uint16_t){0x12},2);memcpy(packet+0x4c,&(uint32_t){12},4);
 memcpy(p+0x54a,&(uint16_t){100},2);
 CHECK(gh_enemy_guard_issued_row(entry,m,m->flags)==0xb74&&
   gh_enemy_guard_sampled(entry,m,p,m->flags,0,0));
 gh_game_mt expected=init->random;probe->calls=0;uint32_t pc=0,draw;
 gh_enemy202_hit_call call={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
 if(pc!=0x2cba48)fprintf(stderr,"B74 triangle pc%x phase%u HP%u\n",pc,call.phase,word(p+0x548)>>16);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe->calls==1&&call.effect==0x12&&
   word(p+0x2f4)==0x01006900&&word(p+0x17ac)==100&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==100&&
   word(p+0x173c)==1088184240&&!memcmp(&expected,&init->random,sizeof(expected)));
 const gh_enemy202_hit_call paused=call;
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)packet[0x44]=100;
  if(bad==1)packet[0x4c]=11;
  if(bad==2)call.effect=0;
  if(bad==3)m->original_call.release_previous=0;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,bad==4?1:2,&pc)&&pc==0x274238&&
   probe->calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  packet[0x44]=10;packet[0x4c]=12;m->original_call.release_previous=1;call=paused;
 }
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&
   !gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&call.phase==5&&
   probe->calls==2&&p[0x17bf]==draw%3&&!memcmp(&expected,&init->random,sizeof(expected)));
 /* Rank three can meet either variant of the B74 guard.
  * 20B168 consumes one draw whether the timer survives or clears. */
 const size_t size=entry->object.view.size;uint8_t *base=malloc(size);
 CHECK(base);memcpy(base,p,size);
 const gh_game_mt original=init->random;
 unsigned outcomes=0;
 for(unsigned seed=1;seed<=32&&outcomes!=15;seed++)
 for(unsigned variant=0;variant<2;variant++){
  memcpy(p,base,size);memcpy(p+0x2f4,&(uint32_t){variant?0x01016900:0x16900},4);
  memcpy(p+0x54a,&(uint16_t){27},2);memset(p+0x54c,0,4);
  memcpy(p+0x16e8,&(uint32_t){45},4);memset(p+0x16ec,0,4);
  gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const int clear=gh_frame_unit_bits_0030f518_word(draw)<=0x3f000000u;
  probe->calls=0;call=(gh_enemy202_hit_call){0};
  status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,3,&pc);
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe->calls==1&&
    word(p+0x2f4)==0x01006900u&&word(p+0x17ac)==27&&word(p+0x17b4)==12&&
    (word(p+0x548)>>16)==27&&word(p+0x16e8)==65&&
    word(p+0x173c)==(clear?0u:1088184240u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  packet[0x44]=11;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,3,&pc)&&pc==0x274238&&
    probe->calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  packet[0x44]=10;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&
    !gh_enemy202_hit_0020a178(&call,enemy,&player->view,3,&pc)&&call.phase==5&&
    probe->calls==2&&p[0x17bf]==draw%3&&!memcmp(&init->random,&expected,sizeof(expected)));
  outcomes|=(clear?1u:2u)<<(variant*2);
 }
 CHECK(outcomes==15);memcpy(p,base,size);free(base);init->random=original;
 puts("PASS R103 MD2 B74 Give12 rank two and three, both timer outcomes and one reset after resume");return 0;
}

/* Continue the actual 23AFD8 guard bound by the front-counter fixture. */
static int check_md2_guard_retake(gh_enemy_actor *enemy,gh_game_title_player *player,arena_front_probe *probe,
 const gh_object_opacity_environment *opacity,const gh_effect_create_bindings *effects)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes;
 const void *elf=entry->b.boot_elf;const size_t size=entry->b.boot_elf_bytes;
 uint32_t pc=0;
 CHECK(m->motion.offset==0x3b2980&&m->sequence_offset==0x3b3a40);
 for(unsigned i=0;i<16;i++){
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size);
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x23afd8);
 }
 CHECK(word(p+0x16d0)==0x04202402&&word(p+0x430)==0x41880000&&word(p+0x2f4)==0x01016900&&!word(p+0x3ac));
 memcpy(player->view.bytes+0x2f4,&(uint32_t){0x0b00},4);
 memcpy(player->view.bytes+0x5e8,&(uint32_t){10},4);
 /* Reuse the observed actor and player geometry, facing and remaining timer. */
 memset(p+0x54c,0,4);
 memcpy(p+0x760,&(uint32_t){1013814784},4);memcpy(p+0x104,&(uint32_t){1073292602},4);
 memcpy(entry->object.view.alias_f0,(uint32_t[]){1099514918,1023546272,3267111334u},12);
 memcpy(player->view.alias_f0,(uint32_t[]){1100169407,1023546272,3267173137u},12);
 memcpy(p+0x173c,&(uint32_t){0x41872e50},4);
 const gh_object_view r=entry->resource;const gh_actor_motion active=*m;
 uint8_t *snapshot=malloc(entry->object.view.size);
 CHECK(snapshot);memcpy(snapshot,p,entry->object.view.size);
 probe->calls=0;
 for(unsigned trial=0;trial<15;trial++){
  memcpy(p,snapshot,entry->object.view.size);*m=active;entry->resource=r;
  memcpy(p+0x54a,&(uint16_t){118},2);
  gh_enemy202_hit_call pending={.phase=3};gh_game_mt before=init->random;
  if(!trial)entry->resource.source.generation++;
  if(trial==1)m->original_call.release_previous=0;
  if(trial==2)m->motion.offset=m->original_call.motion_offset=word(r.bytes+0xb7c);
  if(trial==3)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0xb80);
  if(trial==4)m->b.borrowed_resource_snapshot_known=1;
  if(trial==5)m->blend_frames=m->original_call.blend_frames=2;
  if(trial==6)p[0x17ac]++;
  if(trial==7)p[0x17b4]++;
  if(trial==8)p[0x17bc]=1;
  if(trial==9)p[0x2f7]=0;
  if(trial==10)p[0x17c3]=1;
  if(trial==11)memcpy(p+0x760,&(float){2},4);
  if(trial==12)memcpy(p+0x104,&(float){-1},4);
  if(trial==13)pending.counter.phase=2;
  if(trial==14)memset(p+0x173c,0,4);
  gh_actor_motion_status rejected=gh_enemy202_hit_0020a178(&pending,enemy,&player->view,2,&pc);
  if(trial<14){
   if(trial==11||trial==12)CHECK(pc==0x20b394);
   CHECK(rejected&&pc&&pending.phase==3&&(word(p+0x548)>>16)==118);
  }else CHECK(!rejected&&pending.phase==5&&pending.reacted&&word(p+0x2f4)==0x6f00&&(word(p+0x548)>>16)==122);
  CHECK(!probe->calls&&!memcmp(&before,&init->random,sizeof(before)));
 }
 memcpy(p,snapshot,entry->object.view.size);free(snapshot);*m=active;entry->resource=r;
 gh_enemy202_hit_call call={0};gh_game_mt expected=init->random;
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe->calls==1&&
    word(p+0x2f4)==0x01006900&&word(p+0x17ac)==122&&word(p+0x17b4)==4&&(word(p+0x548)>>16)==122&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(word(p+0x173c)==0x41872e50u&&!call.reacted);
 for(unsigned bad=0;bad<8;bad++){
  const gh_enemy202_hit_call paused=call;
  if(!bad)entry->resource.source.generation++;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)call.counter.sound.program++;
  if(bad==3)call.counter.resource.source.generation++;
  if(bad==4)call.counter.owner=NULL;
  if(bad==5)p[0x54a]--;
  if(bad==6)enemy->hitareas.units[0].bytes[0x4c]++;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player->view,bad==7?1:2,&pc)&&pc==0x274238&&
     probe->calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(bad==5)p[0x54a]++;
  if(bad==6)enemy->hitareas.units[0].bytes[0x4c]--;
  call=paused;entry->resource=r;*m=active;
 }
 uint32_t reset=0;
 CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&call.phase==5&&
    probe->calls==2&&p[0x17bf]==reset%3&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,2,&pc)&&probe->calls==2&&
    word(p+0x173c)==0x41872e50u&&word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 /* Re-enter B74 with the retained duration. After 17 ticks the last
  * positive interval crosses zero, but 6900 is still active. */
 for(unsigned i=0;i<19;i++){
  gh_enemy202_move move={.stage=3,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,opacity));
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size);
  CHECK(!status&&move.original_returned&&move.pending_ai_pc==0x23afd8);
 }
 CHECK(word(p+0x173c)==0xbdd1b000u&&word(p+0x430)==0x41980000u&&word(p+0x2f4)==0x01016900u);
 memcpy(player->view.bytes+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(player->view.bytes+0x5e8,&(uint32_t){13},4);
 memcpy(p+0x760,&(uint32_t){1018670848},4);memcpy(p+0x104,&(uint32_t){1073205334},4);
 memcpy(entry->object.view.alias_f0,(uint32_t[]){1099027521,1023546272,3267061990u},12);
 memcpy(player->view.alias_f0,(uint32_t[]){1099627596,1023546272,3267123248u},12);
 uint8_t *packet=enemy->hitareas.units[0].bytes;
 /* Replay the phase-three branch with all canonical Square pairs.
  * Mismatched programs must not turn the expired guard into a deflect. */
 static const unsigned combinations[][2]={{3,100},{4,100},{6,10},{3,10},{4,10},{6,100},{5,100}};
 for(unsigned i=0;i<sizeof(combinations)/sizeof(*combinations);i++){
  const unsigned power=combinations[i][0],program=combinations[i][1];
  memcpy(packet+0x44,&program,2);memcpy(packet+0x4c,&power,4);
  memcpy(p+0x17b4,&power,4);memcpy(p+0x54a,&(uint16_t){122-power},2);
  gh_enemy202_hit_call check={.phase=3};expected=init->random;
  status=gh_enemy202_hit_0020a178(&check,enemy,&player->view,2,&pc);
  if(i<3)CHECK(!status&&check.phase==5&&check.reacted&&word(p+0x2f4)==0x6f00&&(word(p+0x548)>>16)==122);
  else CHECK(status&&pc==0x20a7e0&&check.phase==3&&word(p+0x2f4)==0x01016900&&(word(p+0x548)>>16)==122-power);
  CHECK(probe->calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p+0x2f4,&(uint32_t){0x01016900},4);
 }
 memcpy(p+0x54a,&(uint16_t){122},2);memcpy(p+0x17b4,&(uint32_t){4},4);
 memcpy(packet+0x44,&(uint16_t){10},2);memcpy(packet+0x4c,&(uint32_t){6},4);
 memset(p+0x54c,0,4);expected=init->random;
 gh_enemy202_hit_call last={0};
 status=gh_enemy202_hit_0020a178(&last,enemy,&player->view,2,&pc);
 CHECK(!status&&last.phase==5&&last.reacted&&word(p+0x2f4)==0x6f00&&(word(p+0x548)>>16)==122&&
    word(p+0x17ac)==122&&word(p+0x17b4)==6&&probe->calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 m->b.sound=md2_expired_guard_sound;
 /* 43B358 takes the same unarmed B64 entry on rank three. Exercise
  * the pending Move directly, with a stale resource as a negative. */
 const uint32_t score=word(entry->b.save.bytes+0x1c);
 memcpy(entry->b.save.bytes+0x1c,&(uint16_t){3000},2);
 gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x23d7d0,.player_aux_698_known=1};
 m->b.borrowed_resource_handle=1;
 CHECK(gh_enemy202_move_00208be0(&invalid,enemy,&player->view,elf,size)&&invalid.frontier==0x23d7d0);
 m->b.borrowed_resource_handle=0;
 gh_enemy202_move deflect={.stage=2,.damage=last,.player_aux_698_known=1,.impact_bindings=*effects};
 CHECK(!gh_enemy202_move_bind_opacity(&deflect,opacity));
 status=gh_enemy202_move_00208be0(&deflect,enemy,&player->view,elf,size);
 CHECK(status==GH_ACTOR_MOTION_CALLEE&&deflect.damage.phase==12&&probe->calls==4&&deflect.frontier==0x2cba48&&deflect.pending_ai_pc==0x23d7d0&&
    m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==1&&!m->flags&&
    m->motion.offset==word(r.bytes+0xb64)&&m->sequence_offset==word(r.bytes+0xb68));
 memcpy(entry->b.save.bytes+0x1c,&score,4);
 puts("PASS R103 MD2 B74 rank2 retake, 20B1B0 one reset, 20B1E8 to 23D7D0 B64, 3 pairs, 4 mismatches, 14 entry and 8 retry refusals");
 return 0;
}
