/* Two 253DE8 entries. Use the real 78C retake for detach at the end
 * of the fixture, after both 4CC mirrors have reused the attachment.
 * detach 1 releases at 253E6C, 2 retains to the mandatory 25E630 call. */
typedef struct {
 gh_actor_motion motion;gh_game_mt mt;gh_enemy202_hit_call call;uint8_t actor[0x1944];
} md1_combo_fall_snapshot;

typedef struct {
 r103_md2_voice_rig *rig;unsigned issued;int32_t bank;uint32_t keys[2];
 linked_voice_environment env;linked_voice_random random;
} md1_fall_audio;

static gh_actor_motion_status md1_fall_sound(void *opaque,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *pc)
{
 md1_fall_audio *s=opaque;
 if(s->issued>1||q->bank!=(s->issued==0)||q->program!=(s->issued?0xb4:0)||
    (s->issued&&(!q->sequence_owner||q->sequence_record[0]!=13)))return GH_ACTOR_MOTION_ARGUMENT;
 uint32_t *key=s->keys+s->issued;
 const int bank=q->bank?s->bank:0;
 const gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(s->rig->voices,s,key,
   q->model,-1,bank,q->program,0,0,linked_voice_probe,&s->env,linked_voice_draw,
   &s->random,key,q,s->rig->banks);
 if(status||!*key){
  *pc=gh_se_voice_frontier(s->rig->voices);
  fprintf(stderr,"MD1 fall voice bank%d cue%X status%d pc%X\n",bank,q->program,status,*pc);
  return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 s->issued++;*handle=*key;*pc=0;return GH_ACTOR_MOTION_OK;
}

#include "r101_attached_fall_retake_fixture.inc"
#include "r101_attached_ground_take_fixture.inc"
#include "r101_attached_getup_sound_fixture.inc"

/* Called on the real held OM361 fatal253DE8 after native frame2,
 * before mandatory25E630 drops the attachment. No synthetic fallC1. */
static int check_md1_held_fatal_retake(gh_enemy_actor *enemy,gh_title_player_view *player,gh_enemy_weapon_init *held)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes;uint8_t saved[0x1944],before[0x1944],heat[sizeof(init->heat)];
 memcpy(saved,p,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));const gh_game_mt initial=init->random;
 const gh_actor_motion issued=*m;const gh_object_view resource=entry->resource;const uint32_t score=word(entry->b.save.bytes+0x1c);
 CHECK(gh_enemy_timers_held_weapon(&enemy->timers)==held&&gh_registered_equipment_owner(entry,held,0x361)&&
  !death_half(p+0x54a)&&word(p+0x17ac)==2&&word(p+0x17b4)==12&&word(p+0x2f4)==0x10701u&&
  m->sequence_time==2&&death_half(p+0x3ac)==4&&m->original_call.complete&&m->original_call.release_previous);
 memcpy(entry->b.save.bytes+0x1c,&(uint16_t){72},2);unsigned rank=0;
 CHECK(!gh_core_save_game_level_001fa010(entry->b.save,entry->b.boot_elf,entry->b.boot_elf_bytes,&rank)&&rank==1);
 memset(p+0x54c,0,4);memcpy(p+0x17ca,&(uint16_t){7},2);memcpy(before,p,sizeof(before));
 gh_hitarea_object *body=&enemy->hitareas.units[0];const uint32_t packet=word(body->bytes+0x44),power=word(body->bytes+0x4c);
 CHECK(packet==0x12000au&&power==12);
 for(unsigned fault=0;fault<11;fault++){
  if(!fault)held->attach_stage=4;if(fault==1)entry->resource.source.generation++;
  if(fault==2)m->original_call.release_previous=0;if(fault==3)m->original_call.candidate_offset++;
  if(fault==4)m->sequence_time++;if(fault==5)p[0x17b8]=2;if(fault==6)p[0x17ca]=11;
  if(fault==7)p[0x17ac]=13;if(fault==8)p[0x3ac]^=8;
  if(fault==9)body->bytes[0x44]^=1;if(fault==10)body->bytes[0x4c]^=1;
  uint8_t refused[0x1944];memcpy(refused,p,sizeof(refused));gh_enemy202_hit_call bad={0};uint32_t pc=0;
  for(unsigned retry=0;retry<2;retry++)CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&pc==0x20a178&&
   !bad.phase&&!memcmp(refused,p,sizeof(refused))&&!memcmp(&initial,&init->random,sizeof(initial)));
  held->attach_stage=5;entry->resource=resource;*m=issued;memcpy(p,before,sizeof(before));
  memcpy(body->bytes+0x44,&packet,4);memcpy(body->bytes+0x4c,&power,4);
 }
 for(unsigned contact=0;contact<2;contact++){
  /* Second fresh packet sees the zero-saved receipt produced by the
   * first; timer expiry alone permits it, never a positive HP refund. */
  memset(p+0x54c,0,4);memcpy(p+0x17ca,&(uint16_t){7},2);
  const unsigned a=word(p+0x17a4),b=word(p+0x17a8);gh_enemy202_hit_call hit={0};uint32_t pc=0;
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.phase==5&&hit.reacted&&hit.effect==0x12&&
   word(p+0x2f4)==0x10701u&&!death_half(p+0x54a)&&!word(p+0x17ac)&&word(p+0x17b4)==12&&
   death_half(p+0x17ca)==10&&word(p+0x54c)==0x40400000u&&word(p+0x17a4)==a+12&&word(p+0x17a8)==b+12&&
   !memcmp(&issued,m,sizeof(issued))&&!memcmp(heat,init->heat,sizeof(heat))&&!memcmp(&initial,&init->random,sizeof(initial)));
  uint8_t complete[0x1944];memcpy(complete,p,sizeof(complete));const gh_enemy202_hit_call done=hit;
  for(unsigned retry=0;retry<3;retry++)CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&
   !memcmp(complete,p,sizeof(complete))&&!memcmp(&initial,&init->random,sizeof(initial)));
  entry->resource.source.generation++;
  CHECK(gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&pc==0x20a178&&!memcmp(&done,&hit,sizeof(hit))&&
   !memcmp(complete,p,sizeof(complete))&&!memcmp(&initial,&init->random,sizeof(initial)));entry->resource=resource;
 }
 memcpy(p,saved,sizeof(saved));*m=issued;entry->resource=resource;memcpy(entry->b.save.bytes+0x1c,&score,4);
 memcpy(init->heat,heat,sizeof(heat));init->random=initial;
 puts("PASS realR101 heldOM361 fatal5E0/5E8 frame2: saved2->0,17CA7->10,thenfreshsaved0Take;zeroMT/Heat,11refusals twice and completed retries");return 0;
}
static int check_r101_combo_fall(gh_disc *disc,const gh_bundle *room,
 const gh_effect_create_bindings *effects,gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_enemy_weapon_init *held,const md1_combo_fall_snapshot *post,int detach)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const uint8_t *elf=entry->b.boot_elf;const size_t bytes=entry->b.boot_elf_bytes;
 const gh_object_view resource=entry->resource;
 CHECK(post->mt.index==(detach?546:320)&&post->mt.words[0]==(detach?387749914u:909564390u)&&
   post->call.phase==10);
 *m=post->motion;memcpy(p,post->actor,sizeof(post->actor));
 const unsigned side=p[0x17c3],row=side?0x5e8:0x5e0;
 gh_game_mt next=post->mt;uint32_t draw;
 /* The isolated impact stops at phase 10. Replay the observed MT cursor
  * after the remaining services, run80/alt 2073 and run80/turn 1983. */
 /* The adjacent MT cursor is a branch test for the retained case. */
 for(unsigned i=0;i<(detach?(unsigned)detach:8u);i++)CHECK(!gh_game_mt_next_0030f348(&next,&draw));
 init->random=next;
 CHECK(!gh_game_mt_next_0030f348(&next,&draw)&&draw==(detach==2?2909310577u:detach?2455308016u:3149911541u));
 gh_enemy202_hit_call hit=post->call;hit.phase=12;
 for(unsigned fault=0;fault<8;fault++){
  gh_enemy202_move bad={.stage=8,.damage=hit};
  const gh_game_mt before=init->random;
  if(!fault)held->attach_stage=4;
  if(fault==1)m->original_call.release_previous=0;
  if(fault==2)p[0x17ca]++;
  if(fault==3)p[0x17ac]=0;
  if(fault==4)++entry->resource.source.generation;
  if(fault==5)p[0x17c3]^=1;
  if(fault==6)bad.damage.effect=0x19;
  if(fault==7)bad.damage.reacted=0;
  CHECK(gh_enemy202_move_00208be0(&bad,enemy,&player->view,elf,bytes)&&bad.frontier==0x24c0f0&&
    !bad.state1_phase&&!memcmp(&before,&init->random,sizeof(before)));
  held->attach_stage=5;*m=post->motion;memcpy(p,post->actor,sizeof(post->actor));entry->resource=resource;
 }
 gh_game_effects *prior=entry->b.effects,*fx=calloc(1,sizeof(*fx));
 size_t core_bytes;uint8_t *core=load(disc,"etc/core.dat",&core_bytes);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(fx&&esp&&emit&&core&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,room));
 entry->b.effects=fx;gh_effect_create_bindings impact=*effects;
 impact.storage=(gh_effect_release_bindings){.effects=fx,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060,.context=fx,.actor_match=gh_effect_create_actor_match};
 r103_md2_voice_rig rig={0};md1_fall_audio audio={.rig=&rig};
 CHECK(!r103_md2_voice_open(&rig,disc,m->b.model)&&
   !gh_se_voice_bind_external_adx(rig.voices,disc,&rig.control,elf,bytes)&&
   !gh_enemy_se_resolve_002cb418(rig.banks,0x203,&audio.bank)&&audio.bank>0);
 gh_enemy_se_banks *banks=entry->b.banks;entry->b.banks=rig.banks;
 m->b.sound=md1_fall_sound;m->b.sound_context=&audio;
 attached_recoil_release release={.storage=&impact.storage};
 m->b.effect=attached_release;m->b.context=&release;
 p[0x570]=65;p[0x571]=1;memcpy(p+0x574,&(uint32_t){2},4);
 gh_enemy202_move move={.stage=8,.damage=hit,.impact_bindings=impact};
 if(detach==1){
  gh_game_scene_tables *actors=enemy->b.actors;
  CHECK(actors&&actors->actors_ready);actors->actors_ready=0;
  for(unsigned retry=0;retry<2;retry++)
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes)&&move.frontier==0x131e10&&
       move.state1_phase==18&&enemy->timers.room_weapon_drop_stage==1&&!release.attempts&&
       !audio.issued&&!memcmp(&init->random,&next,sizeof(next)));
  actors->actors_ready=1;
 }
 int result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
 if(!result||move.frontier!=0x306200)fprintf(stderr,"MD1 fall drop%d side%u pc%X phase%u idx%u row%X\n",
    detach,side,move.frontier,move.state1_phase,init->random.index,move.reaction_resource_offset);
 CHECK(result&&move.frontier==0x306200&&release.attempts==1&&move.state1_phase==7&&
    move.reaction_resource_offset==row&&!audio.issued&&!memcmp(&next,&init->random,sizeof(next)));
 CHECK(detach==1?gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held:
    gh_enemy_timers_held_weapon_runtime(&enemy->timers)==held);
 move.substate67_motion.flags^=2;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes)&&move.frontier==0x253de8&&
   !audio.issued&&release.attempts==1&&!memcmp(&next,&init->random,sizeof(next)));
 move.substate67_motion.flags^=2;
 for(unsigned frame=0;frame<=(detach?34u:47u);frame++){
  if(frame){
   move=(gh_enemy202_move){.stage=8,.impact_bindings=impact};
   p[0x434]&=(uint8_t)~8u;p[0x16d1]&=(uint8_t)~0x10u;
  }
  result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
  if((result&&move.frontier!=0x26ef60)||m->sequence_time!=frame)fprintf(stderr,"MD1 fall drop%d side%u frame%u pc%X phase%u idx%u time%f cues%u\n",
    detach,side,frame,move.frontier,move.state1_phase,init->random.index,m->sequence_time,audio.issued);
  CHECK(result&&move.frontier==0x26ef60&&move.pending_ai_pc==0x253de8&&m->sequence_time==frame&&
     word(p+0x2f4)==(detach&&frame==34?0x102u:frame==47?0xd01u:0x10701u)&&death_half(p+0x54a)==(detach?0:frame>2?38:50)&&
     m->motion.offset==word(resource.bytes+row)&&
     m->sequence_offset==word(resource.bytes+row+4)&&m->original_call.flags==2*side&&
     m->original_call.release_previous&&m->blend_frames==5&&audio.issued==(frame<13?1u:2u));
  if(!frame){
   CHECK(move.death_effect_create.complete&&move.death_effect_create.count==6&&
      move.death_effect_create.request.index==0x2f+side);
   /* This actor was loaded through the real EMS/resource managers;
    * these six views come from the native 253DE8 producer above. */
   CHECK(gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model));
   for(unsigned i=0;i<6;i++){
    gh_effect_emitter_view v;CHECK(!gh_effect_create_emitter_at(fx,i,&v)&&gh_effect_knockdown_emitter_is_bound(&v));
    CHECK(v.creator == fx && v.creator_identity && v.serial && v.initialized &&
          v.model == &entry->initialize.model.model &&
          v.record.bytes == move.death_effect_create.est.bytes + 16 + i * 0x2f0);
    const gh_object_view issued_resource = entry->resource;
    const gh_game_mt before_epoch = init->random;
    uint8_t emitted[0x260];
    memcpy(emitted, v.payload, sizeof(emitted));
    for (unsigned bad_epoch = 0; bad_epoch < 2; bad_epoch++) {
      if (!bad_epoch)
        ++entry->resource.source.generation;
      else
        ++entry->resource.source.owner_identity;
      CHECK(!gh_enemy_entry_model_has_registered_resource(v.model));
      gh_effect_emitter_view still_issued;
      CHECK(!gh_effect_create_emitter_at(fx, i, &still_issued) && still_issued.serial == v.serial &&
            still_issued.creator_identity == v.creator_identity &&
            still_issued.record.bytes == v.record.bytes);
      for (unsigned retry = 0; retry < 2; retry++)
        CHECK(!gh_effect_knockdown_emitter_is_bound(&v) &&
              !gh_effect_knockdown_emitter_is_bound(&still_issued) &&
              !memcmp(emitted, v.payload, sizeof(emitted)) &&
              !memcmp(&before_epoch, &init->random, sizeof(before_epoch)));
      entry->resource = issued_resource;
      CHECK(gh_enemy_entry_model_has_registered_resource(v.model) &&
            gh_effect_knockdown_emitter_is_bound(&v));
    }
   }
  }
  if(!detach&&frame==2)CHECK(!check_md1_retake(enemy,&player->view,held));
  if(!detach&&frame==3)CHECK(!check_md1_ground_take(enemy,&player->view,row));
  if(detach==2&&frame==2)CHECK(!check_md1_held_fatal_retake(enemy,&player->view,held));
  if(detach==1&&frame==2){
   /* Replay the same 5E0 sample after the real release with a live
    * receiver, then with the last two HP. A stale weapon cannot own
    * 20DA18 even if the current motion is still valid. */
   uint8_t original[0x1944],heat[sizeof(init->heat)];
   memcpy(original,p,sizeof(original));memcpy(heat,init->heat,sizeof(heat));
   const gh_game_mt before=init->random;
   for(unsigned hp=2;hp<=26;hp+=24)for(unsigned bad=0;bad<=1;++bad){
    memcpy(p,original,sizeof(original));memcpy(init->heat,heat,sizeof(heat));
    memset(p+0x54c,0,4);memcpy(p+0x17ca,&(uint16_t){7},2);
    memcpy(p+0x54a,&hp,2);memcpy(p+0x17ac,&(uint32_t){hp+12},4);
    memcpy(p+0x16d0,&(uint32_t){0x04201002},4);
    gh_game_mt_seed_0030f2b0(&init->random,0xd8a9523du);
    for(unsigned j=0;j<10*624+358;j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&draw));
    gh_game_mt expected=init->random;
    if(bad)held->weapon->loose_source_handle++;
    gh_enemy202_hit_call take={0};uint32_t pc=0;
    const int rc=gh_enemy202_hit_0020a178(&take,enemy,&player->view,5,&pc);
    if(bad){
     held->weapon->loose_source_handle--;
     CHECK(rc&&pc==0x20a7e0&&take.phase==3&&!memcmp(&expected,&init->random,sizeof(expected)));
     continue;
    }
    if(rc)fprintf(stderr,"released MD1 hp%u rc%d pc%X phase%u flags%X state%X\n",hp,rc,pc,take.phase,death_half(p+0x3ac),word(p+0x2f4));
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw%6==2);
    CHECK(!rc&&take.phase==5&&take.reacted&&word(p+0x2f4)==0x10701&&
       death_half(p+0x54a)==(hp==2?0:14)&&word(p+0x17ac)==hp&&word(p+0x17b4)==12&&
       !memcmp(&expected,&init->random,sizeof(expected)));
    CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,5,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   memcpy(p,original,sizeof(original));memcpy(init->heat,heat,sizeof(heat));init->random=before;
   gh_enemy202_hit_call again={0};uint32_t pc=0;
   memset(p+0x54c,0,4);memcpy(p+0x17ca,&(uint16_t){7},2);
   int rc=gh_enemy202_hit_0020a178(&again,enemy,&player->view,1,&pc);
   if(rc||!again.reacted)fprintf(stderr,"MD1 fall rehit pc%X phase%u hp%u previous%u power%u\n",
     pc,again.phase,death_half(p+0x54a),word(p+0x17ac),word(p+0x17b4));
   CHECK(!rc&&again.phase==5&&again.reacted&&word(p+0x2f4)==0x10701&&
     !word(p+0x17ac)&&word(p+0x17b4)==12&&!death_half(p+0x54a));
  }
  if(frame==13)CHECK(move.death_effect_create.complete&&move.death_effect_create.request.index==2);
  CHECK(!gh_se_voice_update(rig.voices));
 }
 if(detach==2){
  gh_game_scene_tables *actors=enemy->b.actors;
  const gh_game_mt before=init->random;
  CHECK(actors&&actors->actors_ready&&death_half(p+0x54a)==0&&word(p+0x17ac)==2);
  actors->actors_ready=0;
  move=(gh_enemy202_move){.stage=8,.impact_bindings=impact};
  for(unsigned attempt=0;attempt<2;attempt++){
   result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
   if(move.frontier!=0x131e10)fprintf(stderr,"MD1 death drop pc%X phase%u held%u\n",
      move.frontier,move.death_phase,enemy->timers.room_weapon_drop_stage);
   CHECK(result&&move.frontier==0x131e10&&!move.death_phase&&enemy->timers.room_weapon_drop_stage==1&&
     !memcmp(&before,&init->random,sizeof(before)));
  }
  actors->actors_ready=1;
  result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
  CHECK(move.death_phase&&!enemy->timers.room_weapon_drop_stage&&
    gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held&&gh_registered_em03_loose361(entry,held));
  /* A Give12 arrives while 25ED00 is still playing 380. The first
   * contact replaces saved HP 2 with zero and cannot restore it. */
  uint32_t pc=0;const uint8_t *land=resource.bytes+0x380;
  memcpy(p+0x2f4,&(uint32_t){0x10102},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memset(p+0x17ca,0,2);memset(p+0x54c,0,4);p[0x17b0]=0;
  gh_actor_motion_call landing={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&landing,m,&m->b,word(land),word(land+4),0,5,0,1)&&
     !gh_actor_motion_call_step_002a8578(&landing));
  memcpy(p+0x430,&(float){26},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(p+0x3ac)==0x208);
  memcpy(p+0x430,&(float){27},4);
  const gh_game_mt initial=init->random;gh_game_mt expected=initial;
  for(unsigned i=0;i<2;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned bad=4;;--bad){
   if(bad==4)held->attach_stage=4;
   if(bad==3)p[0x17ac]=13;
   if(bad==2)m->original_call.candidate_offset+=4;
   if(bad==1)p[0x3ac]^=0x10u;
   gh_enemy202_hit_call kick={0};
   int rc=gh_enemy202_hit_0020a178(&kick,enemy,&player->view,3,&pc);
   if(bad){
    CHECK(rc&&!kick.phase&&!memcmp(&initial,&init->random,sizeof(initial)));
    held->attach_stage=5;p[0x17ac]=2;m->original_call.candidate_offset=word(land+4);p[0x3ac]=8;
    continue;
   }
   if(rc)fprintf(stderr,"MD1 landed pc%X phase%u prior%u flags%X time%f\n",pc,kick.phase,word(p+0x17ac),word(p+0x16d4),m->sequence_time);
   CHECK(!rc&&kick.phase==5&&kick.reacted&&!death_half(p+0x54a)&&!word(p+0x17ac)&&
      word(p+0x17b4)==12&&word(p+0x2f4)==0x701&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&kick,enemy,&player->view,3,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   p[0x17b0]=14;p[0x17ca]=9;
   CHECK(gh_enemy_em03_unarmed_knockdown(enemy,&player->view));
   move=(gh_enemy202_move){.stage=8,.impact_bindings=impact};
   result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
   CHECK(move.pending_ai_pc==0x253de8&&move.state1_phase>=7&&
      move.reaction_resource_offset==0x5e0&&!memcmp(&expected,&init->random,sizeof(expected)));
   break;
  }
  /* Reuse the released item and the issued 5E0. A surviving MD1
   * reaches 257948 and selects 368. The weapon remains collectible. */
  CHECK(gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held);
  memcpy(p+0x54a,&(uint16_t){14},2);memcpy(p+0x17ac,&(uint32_t){26},4);
  memcpy(p+0x2f4,&(uint32_t){0xd01},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memset(p+0x5b4,0,4);memset(p+0x17cc,0,4);
  memcpy(p+0x430,&(float){47},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(p+0x3ac)==0x218);
  memcpy(p+0x430,&(float){48},4);p[0x436]=1;
  gh_enemy202_move stale={.stage=8,.impact_bindings=impact};
  ++held->weapon->loose_source_handle;
  CHECK(gh_enemy202_move_00208be0(&stale,enemy,&player->view,elf,bytes)&&stale.frontier==0x24c0f0);
  --held->weapon->loose_source_handle;
  move=(gh_enemy202_move){.stage=8,.impact_bindings=impact};
  result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
  if(move.frontier!=0x26ef60)fprintf(stderr,"released getup pc%X state%X step%u\n",move.frontier,word(p+0x2f4),move.state1_phase);
  CHECK(result&&move.frontier==0x26ef60&&move.pending_ai_pc==0x257948&&
     word(p+0x2f4)==0x10d01&&m->motion.offset==word(resource.bytes+0x368)&&
     m->sequence_offset==word(resource.bytes+0x36c)&&m->original_call.release_previous&&
     m->blend_frames==10&&gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held);
  memcpy(p+0x430,&(float){3},4);
  CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&death_half(p+0x3ac)==0x208);
  memcpy(p+0x430,&(float){4},4);memset(p+0x54c,0,4);memset(p+0x17ca,0,2);p[0x17b0]=0;
  expected=init->random;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));int recover=!(draw&7u);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));recover|=draw%3u==0;
  gh_enemy202_hit_call rise={0};
  CHECK(!gh_enemy202_hit_0020a178(&rise,enemy,&player->view,5,&pc)&&rise.phase==5&&
     rise.reacted==!recover&&word(p+0x2f4)==(recover?0x1401u:0x701u)&&
     death_half(p+0x54a)==(recover?14:2)&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 if(!detach){
  CHECK(p[0x436]&&(death_half(p+0x3ac)&0x200));
  /* This isolated stage-8 entry skips the 2090C4 timer prepass. */
  p[0x434]&=(uint8_t)~8u;p[0x16d1]&=(uint8_t)~0x10u;
  for(unsigned fault=0;fault<4;fault++){
   gh_enemy202_move bad={.stage=8,.impact_bindings=impact};
   const gh_game_mt before=init->random;
   if(!fault)held->attach_stage=4;
   if(fault==1)m->original_call.release_previous=0;
   if(fault==2)p[0x436]=0;
   if(fault==3)p[0x17c3]^=1;
   CHECK(gh_enemy202_move_00208be0(&bad,enemy,&player->view,elf,bytes)&&
     bad.frontier==0x24c0f0&&!memcmp(&before,&init->random,sizeof(before))&&
     m->motion.offset==word(resource.bytes+row));
   held->attach_stage=5;m->original_call.release_previous=1;p[0x436]=1;p[0x17c3]=(uint8_t)side;
  }
  move=(gh_enemy202_move){.stage=8,.impact_bindings=impact};
  result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,bytes);
  if(!result||move.frontier!=0x26ef60)fprintf(stderr,"MD1 getup side%u pc%X phase%u sub%u state%X time%f\n",
    side,move.frontier,move.state1_phase,move.substate67_stage,word(p+0x2f4),m->sequence_time);
  CHECK(result&&move.frontier==0x26ef60&&move.pending_ai_pc==0x257948&&
    word(p+0x2f4)==0x10d01&&m->motion.offset==word(resource.bytes+0x7a4)&&
    m->sequence_offset==word(resource.bytes+0x7a8)&&m->original_call.flags==2*side&&
    m->original_call.release_previous&&m->blend_frames==10);
  CHECK(!check_md1_ground_take(enemy,&player->view,0x7a4));
  CHECK(!check_md1_getup_sound(enemy,&player->view,&impact,&rig));
 }
 CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&audio)&&!m->b.model->sound_borrowers);
 entry->b.banks=banks;CHECK(!r103_md2_voice_close(&rig));entry->b.effects=prior;
 gh_effect_create_forget_on_owner_destroy(fx);free(fx);free(esp);free(emit);free(core);
 printf("PASS R101 253DE8 MD1 %s %X drop%d C1 retry and 58:%X, frame13 B4 and dust\n",
    detach?"2->0, frame34 0102":"74->50->38, frame47 0D01 then 7A4",row,detach,0x2f+side);
 *m=post->motion;memcpy(p,post->actor,sizeof(post->actor));init->random=post->mt;
 return 0;
}
