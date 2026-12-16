#include "attack_interval_fixture.h"

/* A real factory receiver and native PL00 Give -> collision ledger -> Take. */
static int verify_released_formation_take(const gh_enemy_actor_bindings *b,gh_enemy_actor *enemy,
 gh_game_title_player *player,gh_game_player_init_tail *tail,
 const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger,const uint8_t *elf,size_t elf_size,
 const gh_scene_nearcheck *navigation,const gh_object_opacity_environment *opacity,
 const gh_effect_create_bindings *effects,unsigned row,int early_combo)
{
 gh_game_init_state *init=enemy->entry.b.init;uint8_t *p=enemy->entry.object.view.bytes,*pl=player->view.bytes;
 const gh_actor_motion saved_motion=enemy->motion.motion;
 gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint32_t pc=0;
 uint8_t saved[0x1978],saved_player[GH_TITLE_PLAYER_BYTES],saved_body[0x70],heat[sizeof(init->heat)];
 memcpy(saved,p,sizeof(saved));memcpy(saved_player,pl,sizeof(saved_player));memcpy(heat,init->heat,sizeof(heat));
 CHECK(body->size<=sizeof(saved_body));memcpy(saved_body,body->bytes,body->size);const gh_game_mt random=init->random;
 gh_collision_pair_shape shapes[5],receiver;const uint8_t *node,*center;
 uint8_t gives[5][0x70],geometry[5][GH_COLLISION_RECORD_BYTES];
 CHECK(!gh_hitarea_node_at(body,0,&node,&receiver)&&!gh_collision_pair_shape_position(&receiver,&center));
 for(unsigned i=0;i<5;++i){
  CHECK(tail->give_objects[i].size<=sizeof(gives[i])&&!gh_hitarea_node_at(&tail->give_objects[i],0,&node,&shapes[i]));
  memcpy(gives[i],tail->give_objects[i].bytes,tail->give_objects[i].size);memcpy(geometry[i],shapes[i].record,sizeof(geometry[i]));
 }
 float matrix[16];memcpy(matrix,b->shapes.math->identity,sizeof(matrix));memcpy(matrix+12,center,12);
 memcpy(pl+0x80,matrix,sizeof(matrix));memcpy(player->view.alias_f0,center,12);memset(pl+0x100,0,12);
 memcpy(pl+0x3ac,&(uint16_t){1},2);memcpy(pl+0x1610,&(float){1},4);
 const int square=row!=0,swing=row==0x474||row==0x4a4;
 CHECK(!early_combo||row==0x4cc);
 const unsigned skill=early_combo?0:swing?13:square?4:29,power=early_combo?3:swing?6:square?4:12;
 const unsigned effect=square?7:0x12,program=square&&!swing?100:10;
 const unsigned damage=square?2*power:power,original_hp=swing?62:74,remaining=original_hp-damage;
 const size_t parameter=0x3bc7d0-0xff000+skill*0x14;
 CHECK(parameter+4<=elf_size&&word(elf+parameter)==power&&(!square||held));
 if(square)memcpy(pl+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(pl+0x5e8,&(uint32_t){skill},4);memcpy(pl+0x1660,&(uint32_t){1},4);
 memcpy(pl+0x1668,elf+parameter,4);memcpy(pl+0x1670,&(uint32_t){effect},4);
 memset(pl+0x1678,0,4);memcpy(pl+0x1680,&(uint16_t){program},2);
 memset(p+0x54c,0,4);if(!held)memset(p+0x16c4,0,4);memcpy(p+0x250,&(uint32_t){word(p+0x250)&~0x8000u},4);
 memcpy(pl+0x250,&(uint32_t){word(pl+0x250)&~0x8000u},4);
 if(square)CHECK(!gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc)&&
   !gh_hitarea_object_set_active_001fd668(body,1,&pc));
 CHECK(!gh_player_attack_hitarea_0010a438(&player->view,tail->give_objects,&pc)&&
   !gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   body->bytes[0x46]==effect&&word(body->bytes+0x4c)==power&&!word(body->bytes+0x40)&&
   (word(body->bytes+0x44)&0xffffu)==program&&word(body->bytes+0x60)==3);
 memcpy(p+0x2f4,&(uint32_t){0x00011500},4);memcpy(p+0x3ac,&(uint16_t){0x80},2);
 if(held){
  CHECK(held->parent==&enemy->entry.object.view&&held->weapon->kind==0x363);
  memcpy(p+0x2f4,&(uint32_t){0x00014700},4);memcpy(p+0x3ac,&(uint16_t){0x800},2);
 }
 memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
 memcpy(p+0x54a,&(uint16_t){original_hp},2);memset(p+0x770,0,4);memset(p+0x1740,0,4);memset(p+0x1734,0,4);
 memset(p+0x17ca,0,2);memset(pl+0x5fc,0,4);init->heat[0x10]=0;
 gh_actor_motion *m=&enemy->motion.motion;
 if(square){
  const uint8_t *data=enemy->entry.resource.bytes;
  gh_actor_motion_call combo={0};
  p[0x17c3]=0;memset(p+0x17cc,0,4);memset(p+0x760,0,4);
  const unsigned motion=swing?0x14700:row==0x4cc?0x51600:0x71600;
  uint16_t timeline[128];
  const unsigned duration=test_attack_intervals(data,enemy->entry.resource.file_extent,row,row+4,timeline,128);
  unsigned sample=early_combo?2:row==0x4cc?23:row==0x4a4?15:0;
  while(sample<duration&&timeline[sample]!=0x900)sample++;
  CHECK(sample<duration&&(row!=0x4cc||sample==(early_combo?2u:23u))&&(row!=0x4a4||sample==15));
  memcpy(p+0x2f4,&(uint32_t){motion-0x10000},4);
  memcpy(p+0x16d0,&(uint32_t){early_combo?0x04200002:0x04200102},4);
  memcpy(p+0x16d4,&(uint32_t){swing||early_combo?0x08000400:0x08000000},4);
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&combo,m,&m->b,
    word(data+row),word(data+row+4),0,swing?3:2,0,1)&&!gh_actor_motion_call_step_002a8578(&combo)&&combo.complete);
  memcpy(p+0x2f4,&motion,4);memcpy(p+0x430,&(float){sample},4);
  memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  m->b.sound=record_stamp19_attack_sound;m->b.sound_context=enemy;
  int ended=0;
  m->sequence_held_weapon=&held->weapon->object.view;
  const int step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  m->sequence_held_weapon=NULL;
  /* The 474 sweep advances at its authored SEQ rate. The sampled time
   * remains in 41C, distinct from the next animation clock in 430. */
  float next;memcpy(&next,p+0x430,4);
  const int advanced=row==0x474?(next>sample+1.0f&&next<sample+2.0f):next==sample+1.0f;
  if(step||ended||m->sequence_time!=sample||!advanced||death_half(p+0x3ac)!=0x900)
   fprintf(stderr,"MD4 sample row%X status%d PC%08X ended%d time%g expected%u clock%08X flags%04X\n",
     row,step,pc,ended,m->sequence_time,sample,word(p+0x430),death_half(p+0x3ac));
  CHECK(!step&&!ended&&m->sequence_time==sample&&advanced&&!memcmp(p+0x41c,&m->sequence_time,4)&&death_half(p+0x3ac)==0x900);
 }
 const gh_actor_motion issued=*m;
 if(swing){
  /* Retain the factory swing through standing death. Stop inside 1CF4A8
   * on a bad hand index so the same actor can run the nonlethal Take. */
  const uint32_t hand=held->model.external_parent_index;
  const uint32_t state=word(p+0x2f4),hp=word(p+0x548);
  const gh_game_mt before=init->random;
  held->model.external_parent_index=hand+1;
  for(unsigned fault=0;fault<6;fault++){
   memcpy(p+0x2f4,&(uint32_t){fault==1?0x102:2},4);
   memcpy(p+0x54a,&(uint16_t){0},2);
   if(fault==2)m->b.borrowed_resource_snapshot_known=1;
   if(fault==3)m->original_call.release_previous=0;
   if(fault==4)p[0x17c3]=1;
   gh_enemy202_move probe={.stage=8,.dispatch_pc=0x25e600};
   if(fault==5){probe.wait_resource=enemy->entry.resource.source;probe.wait_resource.generation++;}
   const unsigned expected_pc=fault==3?0x25e600u:fault?0x26b1e8u:0x1cf4a8u;
   for(unsigned retry=0;retry<2;retry++){
    const gh_actor_motion_status rc=gh_enemy202_move_00208be0(&probe,enemy,&player->view,elf,elf_size);
    if(!rc||probe.frontier!=expected_pc)
      fprintf(stderr,"MD4 death row%X fault%u status%d pc%X\n",row,fault,rc,probe.frontier);
    CHECK(rc&&probe.frontier==expected_pc&&!probe.death_phase&&
      !enemy->timers.room_weapon_drop_stage&&gh_enemy_timers_held_weapon(&enemy->timers)==held&&
      held->model.external_owner==held&&!memcmp(&before,&init->random,sizeof(before)));
   }
   *m=issued;p[0x17c3]=0;
  }
  held->model.external_parent_index=hand;enemy->timers.frontier=0;
  memcpy(p+0x2f4,&state,4);memcpy(p+0x548,&hp,4);
 }
 const gh_enemy_request request=enemy->entry.request;const gh_actor_model *identity=enemy->entry.initialize.model.model.native_identity;
 uint8_t take[0x64];memcpy(take,body->bytes,sizeof(take));const uint32_t hp=word(p+0x548),state=word(p+0x2f4);
 for(unsigned bad=0;bad<(square?19u:held?12u:9u);++bad){
  if(bad==0)enemy->entry.published=0;if(bad==1)enemy->entry.initialize.model.model.native_identity=NULL;
  if(bad==2)enemy->entry.request.appearance=1;if(bad==3)enemy->entry.request.dependency_flags=1;
  if(bad==4)memcpy(body->bytes+0x4c,&(uint32_t){11},4);if(bad==5)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(bad==6)memcpy(body->bytes+0x40,&(uint32_t){1},4);if(bad==7)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(bad==8)memcpy(body->bytes+0x46,&(uint16_t){0x13},2);
  if(bad==9)held->parent=&player->view;
  if(bad==10)held->model.external_owner=NULL;
  if(bad==11)memcpy(p+0x6ec,&(uint32_t){1},4);
  if(bad==12)m->original_call.release_previous=0;
  if(bad==13)m->original_call.candidate_offset^=4;
  if(bad==14)m->sequence_time++;
  if(bad==15)m->b.borrowed_resource_handle=1;
  if(bad==16)memcpy(p+0x2f4,&(uint32_t){row==0x4cc?0x71600:0x51600},4);
  if(bad==17)memcpy(p+0x17ca,&(uint16_t){1},2);
  if(bad==18)memcpy(p+0x54a,&(uint16_t){damage},2);
  const uint32_t old_hp=word(p+0x548),old_state=word(p+0x2f4);
  const gh_game_mt before=init->random;gh_enemy202_hit_call reject={0};
  for(unsigned retry=0;retry<2;++retry)CHECK(gh_enemy202_hit_0020a178(&reject,enemy,&player->view,1,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x20a178&&!reject.phase&&word(p+0x548)==old_hp&&word(p+0x2f4)==old_state&&!memcmp(&before,&init->random,sizeof(before)));
  *m=issued;memcpy(p+0x548,&hp,4);memcpy(p+0x2f4,&state,4);memset(p+0x17ca,0,2);
  enemy->entry.published=1;enemy->entry.initialize.model.model.native_identity=(gh_actor_model *)identity;enemy->entry.request=request;
  if(held){held->parent=&enemy->entry.object.view;held->model.external_owner=held;memset(p+0x6ec,0,4);}
  else memset(p+0x16c4,0,4);
  memcpy(body->bytes,take,sizeof(take));
 }
 const gh_game_mt start=init->random;
 gh_enemy202_hit_call hit={0};const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
 fprintf(stderr,"FORMATION_TAKE dep%X status%d pc%08X phase%u hp%u state%08X\n",word(p+0x564),status,pc,hit.phase,word(p+0x548)>>16,word(p+0x2f4));
 CHECK(!status&&!pc&&hit.phase==5&&hit.effect==(square?0:0x12));
 if(square){
  gh_game_mt expected=start;uint32_t draw;
  /* Selector-one CAC8 draws once. SEQ100 exits D140 at 20D218. */
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(hit.reacted&&word(p+0x17ac)==original_hp);
 }
 gh_game_mt after=init->random;uint8_t completed[sizeof(saved)];memcpy(completed,p,sizeof(completed));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&!memcmp(completed,p,sizeof(completed))&&!memcmp(&after,&init->random,sizeof(after)));
 if(square){
  const gh_actor_model *model=&enemy->entry.initialize.model.model;
  const uint32_t stun=word(p+0x5b4);
  CHECK(gh_enemy_em02_combo_critical_post(model));
  m->original_call.candidate_offset+=4;
  CHECK(!gh_enemy_em02_combo_critical_post(model)&&gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    pc==0x208f34&&word(p+0x5b4)==stun);
  m->original_call.candidate_offset-=4;
  memcpy(p+0x17ac,&(uint32_t){original_hp-1},4);
  CHECK(!gh_enemy_em02_combo_critical_post(model)&&gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    pc==0x208f34&&word(p+0x5b4)==stun);
  memcpy(p+0x17ac,&original_hp,4);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==stun+30&&word(p+0x5b8)==0x42b40000);
  CHECK(!memcmp(&init->random,&after,sizeof(after)));
  uint32_t draw;
  for(unsigned axis=0;axis<3;axis++)CHECK(!gh_game_mt_next_0030f348(&after,&draw));
  hit.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&hit.phase==10&&
    hit.impact.bank==0x58&&hit.impact.index==(init->enemies[0x538]?0:0x12)&&
    hit.impact.heat_after_critical&&!memcmp(&init->random,&after,sizeof(after)));
  CHECK(gh_enemy_em02_combo_critical_post(model)&&!gh_enemy202_impact_00271810(&hit,enemy,&player->view,&pc)&&
    !memcmp(&init->random,&after,sizeof(after)));
 }
 /* The just-settled Take enters the original24C0F0 ->24DA80 table. */
 CHECK((word(p+0x548)>>16)==remaining&&word(p+0x2f4)==0x0101&&word(p+0x17b4)==damage);
 enemy->motion.motion.b.sound=record_stamp19_attack_sound;enemy->motion.motion.b.sound_context=enemy;
 memset(p+0x104,0,4);float front[3];memcpy(front,enemy->entry.object.view.alias_f0,12);front[2]+=1;
 memcpy(player->view.alias_f0,front,12);
 gh_enemy202_move reaction={0};
 CHECK(!gh_enemy202_move_bind_impact(&reaction,effects));
 /* Select the existing no-player-auxiliary fixture domain explicitly. The
  * complete saved Player, including this guest slot, is restored below. */
 memset(pl+0x698,0,4);
 CHECK(!gh_enemy202_move_bind_player_aux_698(&reaction,NULL));
 CHECK(!gh_enemy202_move_bind_navigation(&reaction,navigation)&&!gh_enemy202_move_bind_opacity(&reaction,opacity));
 if(held){
  /* Select both outcomes from the fixture's MT stream. No changes to
   * gameplay inputs or to the actual Take's random prefix. */
  gh_game_mt cursor=after;uint32_t drop,variant;
  for(unsigned i=0;i<64;i++){
   gh_game_mt pick=cursor;CHECK(!gh_game_mt_next_0030f348(&pick,&drop));
   if(!(drop&3u))break;
   cursor=pick;
  }
  gh_game_mt selected=cursor;
  CHECK(!gh_game_mt_next_0030f348(&selected,&drop)&&!(drop&3u));
  init->random=cursor;
  const uint32_t parent_index=held->model.external_parent_index;
  held->model.external_parent_index=parent_index+1;
  const gh_enemy202_move unstarted=reaction;
  reaction.stage=8;
  for(int retry=0;retry<2;retry++){
   CHECK(gh_enemy202_move_00208be0(&reaction,enemy,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED);
   CHECK(reaction.frontier==0x1cf4a8&&reaction.state1_phase==28&&
       !memcmp(&selected,&init->random,sizeof(selected))&&
       !enemy->timers.loose&&gh_enemy_timers_held_weapon(&enemy->timers)==held&&
       !enemy->timers.room_weapon_drop_stage&&(word(p+0x548)>>16)==remaining);
  }
  held->model.external_parent_index=parent_index;reaction=unstarted;
  enemy->timers.frontier=0;
  cursor=after;
  for(unsigned i=0;i<64;i++){
   gh_game_mt pick=cursor;CHECK(!gh_game_mt_next_0030f348(&pick,&drop));
   if((drop&3u)&&!gh_game_mt_next_0030f348(&pick,&variant)&&(variant&1u))break;
   CHECK(!gh_game_mt_next_0030f348(&cursor,&drop));
  }
  init->random=cursor;
 }
 gh_game_mt reaction_mt=init->random;
 reaction.stage=8;
 gh_actor_motion_status resumed=gh_enemy202_move_00208be0(&reaction,enemy,&player->view,elf,elf_size);
 fprintf(stderr,"RELEASED_REACTION dep%X status%d pc%08X row%X phase%u state%08X\n",word(p+0x564),resumed,reaction.frontier,reaction.reaction_resource_offset,reaction.state1_phase,word(p+0x2f4));
 CHECK(!resumed&&reaction.pending_ai_pc==0x24da80&&
   (reaction.reaction_resource_offset==0x784||reaction.reaction_resource_offset==0x78c)&&p[0x2f6]==1);
 uint32_t clip_draw,delay_draw,short_draw,drop;
 if(held)CHECK(!gh_game_mt_next_0030f348(&reaction_mt,&drop)&&(drop&3u));
 CHECK(!gh_game_mt_next_0030f348(&reaction_mt,&clip_draw)&&!gh_game_mt_next_0030f348(&reaction_mt,&delay_draw)&&
   !gh_game_mt_next_0030f348(&reaction_mt,&short_draw));
 CHECK(reaction.reaction_resource_offset==0x784+(held?0u:(clip_draw&1u)*8u)&&!memcmp(&reaction_mt,&init->random,sizeof(reaction_mt)));
 if(square)CHECK(!gh_enemy_em02_combo_critical_post(&enemy->entry.initialize.model.model));
 if(held)CHECK((clip_draw&1u)&&gh_enemy_timers_held_weapon(&enemy->timers)==held);
 for(unsigned frame=0;frame<80&&p[0x2f4]==1;++frame){
  reaction=(gh_enemy202_move){0};
  CHECK(!gh_enemy202_move_bind_impact(&reaction,effects));
  CHECK(!gh_enemy202_move_bind_player_aux_698(&reaction,NULL));
  CHECK(!gh_enemy202_move_bind_navigation(&reaction,navigation)&&!gh_enemy202_move_bind_opacity(&reaction,opacity));
  reaction.stage=8;
  resumed=gh_enemy202_move_00208be0(&reaction,enemy,&player->view,elf,elf_size);
  if(resumed)fprintf(stderr,"RELEASED_RECOVERY dep%X frame%u status%d pc%08X state%08X phase%u\n",word(p+0x564),frame,resumed,reaction.frontier,word(p+0x2f4),reaction.state1_phase);
  CHECK(!resumed&&(word(p+0x548)>>16)==remaining);
 }
 CHECK(!p[0x2f4]&&(word(p+0x548)>>16)==remaining);
 for(unsigned i=0;i<5;++i){memcpy(tail->give_objects[i].bytes,gives[i],tail->give_objects[i].size);memcpy(shapes[i].record,geometry[i],sizeof(geometry[i]));}
 memcpy(p,saved,sizeof(saved));memcpy(pl,saved_player,sizeof(saved_player));memcpy(body->bytes,saved_body,body->size);memcpy(init->heat,heat,sizeof(heat));init->random=random;enemy->motion.motion=saved_motion;
 if(square)printf("PASS equipped EM02 skill%u vs %X, HP%u->%u, 19 negatives, stun +30, impact 3 MT, drop retry, 784 and recovery\n",skill,row,original_hp,remaining);
 else puts(held?"PASS equipped EM02 real PL00 skill29 -> Take 74 to 62, 12 negative retries, 784 override after draw, delay and recovery":
  "PASS released canonical formation real PL00 skill29 Give12/12 -> Take, 9 rejected identities/payloads retry without HP/state/MT, idempotent hit, original clip+delay+short-wait draws and recoil -> live decision");
 return 0;
}
