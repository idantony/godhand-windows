#include "game_enemy_destination.h"
typedef struct {
  gh_actor_model *model;
  unsigned direct, sequence;
  int program;
} approach_timed_probe;
static gh_actor_motion_status approach_timed_hook(void *context, const gh_motion_sound_request *q,
                                                  uint32_t *handle, uint32_t *pc)
{
  approach_timed_probe *probe = context;
  *handle = 0;
  if (q->sequence_owner) {
    probe->sequence++;
    *pc = 0;
    return GH_ACTOR_MOTION_OK;
  }
  C(q->model == probe->model && gh_enemy_approach_sound_request(probe->model, q));
  gh_motion_sound_request copied = *q;
  C(!gh_enemy_approach_sound_request(probe->model, &copied));
  const int16_t program = q->program;
  C(program == probe->program && q->bank == 1 && q->actor == &probe->model->enemy_entry->object.view);
  probe->direct++;
  if (probe->direct == 1) {
    *pc = 0;
    return GH_ACTOR_MOTION_OK;
  }
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

static void check_street_em27_return(gh_enemy_actor *enemy,const gh_actor_motion_bindings *mb,
 gh_title_player_view *player,const uint8_t *elf,size_t elf_bytes,unsigned mirror)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *p=entry->object.view.bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view r=entry->resource;
 gh_game_init_state *init=entry->b.init;const gh_game_mt expected=init->random;
 /* 218C48 replaces the chase C0/C4 with C0/C8 in home mode.
  * Neither a stale pickup nor the chase pair can resume that walk. */
 *m=(gh_actor_motion){.b=*mb,.bound=1,.complete=1};
 p[0x17c3]=(uint8_t)mirror;
 put(p+0x2f4,0x1300);put(p+0x16c4,6);put(p+0x16d0,0x04200000);put(p+0x16d4,0x08000000);
 put(p+0x16c0,0x43e10000);put(p+0x104,0);put(p+0x5a8,0x3f800000);
 memset(entry->object.view.alias_f0,0,12);memcpy(p+0x16a0,player->alias_f0,12);
 gh_actor_motion_call bind={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,mb,word(r.bytes+0xc0),
    word(r.bytes+0xc4),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 for(unsigned bad=0;bad<3;bad++){
  gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x218c48};
  if(!bad)put(p+0x560,0x3e3);
  if(bad==1)p[0x2f6]=1;
  if(bad==2)put(p+0x6ec,1);
  C(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_bytes)&&reject.frontier==0x218c48&&
    !reject.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
  put(p+0x560,entry->exchange_item);p[0x2f6]=0;put(p+0x6ec,0);
 }
 enemy->b.canonical_rate=NULL;
 gh_enemy202_move move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x218c48};
 for(unsigned pass=0;pass<2;pass++){
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x157c18&&
    move.substate67_stage==96&&move.substate67_motion.complete&&word(p+0x2f4)==0x11300&&
    m->motion.offset==word(r.bytes+0xc0)&&m->sequence_offset==word(r.bytes+0xc8)&&
    m->original_call.release_previous&&m->original_call.blend_frames==10&&m->flags==2*mirror&&
    word(p+0x5f0)==90&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* A stale walk cannot stand in for the already issued home idle. */
 put(p+0x2f4,0x10300);put(p+0x16c0,0);put(p+0x16ec,0);
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2112f0};
 C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2112f0&&
   !move.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
 p[0x2f6]=0;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2112f0};
 for(unsigned pass=0;pass<2;pass++){
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x157c18&&
    move.substate67_stage==81&&move.substate67_motion.complete&&word(p+0x2f4)==0x10300&&
    m->motion.offset==word(r.bytes+0x98)&&m->sequence_offset==word(r.bytes+0x9c)&&
    m->original_call.release_previous&&m->original_call.blend_frames==10&&m->flags==2*mirror&&
    word(p+0x5f0)==9&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* 211BB4 and 211BDC both finish at 2705D8. The random decision
  * at 211B64, when required, has already been made at stage 91. */
 put(p+0x1734,0);p[0x1864]=0;
 memset(p+0x16a0,0,12);put(p+0x16a8,0x40400000);
 for(unsigned attempt=0;attempt<4;attempt++){
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2112f0,.substate67_stage=91};
  m->original_call.candidate_offset=m->sequence_offset+(attempt==0?4:0);
  put(p+0x6ec,attempt==1?1:0);
  put(p+0x16c0,attempt==2?0x3f800000:0);
  (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
  if(attempt<2)C(move.frontier==0x2705d8&&word(p+0x2f4)==0x10300);
  else C(move.frontier!=0x2705d8&&word(p+0x2f4)==(attempt==2?0x1300u:0u));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(attempt==2)put(p+0x2f4,0x10300);
 }
}

static void check_r101_fall_parts(gh_enemy_ems_live live,gh_game_title_player *actor,gh_game_effects *effects)
{
 gh_enemy_entry *entry=&live.enemy202->entry;
 const int side=entry->request.appearance==6;
 gh_game_effects *previous=entry->b.effects;entry->b.effects=effects;
 /* 253DE8 publishes all six 58:2F/30 emitters on the same skeleton.
  * Each row retains its side and part after the AI changes actions. */
 for(unsigned index=side?0x30:0x2f;index<=0x30;index++){
  gh_effect_view rows={0};
  C(!gh_effect_est_at_00306030(effects,0x58,index,&rows)&&rows.size==16+6*0x2f0);
  uint8_t payload[0x260]={0};put(payload+0x18c,(index<<16)|0x58);
  for(unsigned i=0;i<6;i++){
   const uint8_t *record=rows.bytes+16+i*0x2f0;
   C(record[0xbe]<live.model->part_count);
   gh_effect_emitter_view fall={.model=live.model,.actor=&actor->view,.selector=&actor->view,.initialized=1,
     .part=live.model->parts+record[0xbe],.record={.bytes=record,.size=0x2f0},
     .payload=payload,.payload_size=sizeof(payload)};
   C(gh_effect_knockdown_emitter_is_bound(&fall));
   ++entry->resource.source.generation;C(!gh_effect_knockdown_emitter_is_bound(&fall));--entry->resource.source.generation;
   put(payload+0x18c,((index==0x30?0x2fu:0x30u)<<16)|0x58);C(!gh_effect_knockdown_emitter_is_bound(&fall));
   put(payload+0x18c,(index<<16)|0x58);
   if(!side){
    const uint32_t item=word(actor->view.bytes+0x560);
    put(actor->view.bytes+0x560,0x3e3);C(!gh_effect_knockdown_emitter_is_bound(&fall));put(actor->view.bytes+0x560,item);
   }
   fall.part=live.model->parts;C(!gh_effect_knockdown_emitter_is_bound(&fall));
  }
 }
 entry->b.effects=previous;
}

/* The two upper gate guards retain their own MD0, unlike the fixed
 * card drop on stamp 9. Check a real attack tail and the next walk. */
static void check_r101_gate_guard(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,uint8_t stamp,gh_game_effects *effects)
{
 unsigned i=0;
 while(i<room->active[8]&&room->active[12+i*24+0x13]!=stamp)++i;
 C(i<room->active[8]);
 uint8_t *row=room->active+12+i*24;const uint8_t enabled=row[11];row[11]&=0x7f;
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call set={0};uint32_t pc=0,handle=0;
 C(!gh_enemy_ems_set_002952d0(owner,&set,stamp,&actor,&pc)&&actor);
 row[11]=enabled;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 C(entry->request.entry_number==stamp&&entry->request.appearance==4&&gh_enemy_entry_has_exchange_item(entry));
 /* CORE58:2 is attached to the original part-zero owner. */
 gh_game_effects *prior_effects=entry->b.effects;entry->b.effects=effects;
 gh_effect_view dust={0};
 C(entry->b.effects&&!gh_effect_est_at_00306030(entry->b.effects,0x58,2,&dust)&&dust.size==16+0x2f0);
 uint8_t dust_payload[0x260]={0};put(dust_payload+0x18c,0x20058);put(dust_payload+0x110,UINT32_MAX);
 gh_effect_emitter_view v={.model=live.model,.actor=&actor->view,.selector=&actor->view,.initialized=1,
   .part=live.model->parts,.record={.bytes=dust.bytes+16,.size=0x2f0},
   .payload=dust_payload,.payload_size=sizeof(dust_payload)};
 C(gh_effect_stamp19_death_part_is_bound(&v));
 ++entry->resource.source.generation;C(!gh_effect_stamp19_death_part_is_bound(&v));--entry->resource.source.generation;
 const uint32_t item=word(actor->view.bytes+0x560);
 put(actor->view.bytes+0x560,0x3e3);C(!gh_effect_stamp19_death_part_is_bound(&v));put(actor->view.bytes+0x560,item);
 v.part++;C(!gh_effect_stamp19_death_part_is_bound(&v));v.part--;
 v.record.bytes++;C(!gh_effect_stamp19_death_part_is_bound(&v));v.record.bytes--;
 C(gh_effect_stamp19_death_part_is_bound(&v)&&gh_enemy_entry_model_is_r101_gate_guard(live.model));
 check_r101_fall_parts(live,actor,effects);
 entry->b.effects=prior_effects;
 C(!verify_registered_unarmed_take(owner,&enemy->b,elf,elf_bytes,stamp,2,30,0x3e,
    UINT32_MAX,0,0x3fc00000,45,85));
 C(!verify_registered_unarmed_take(owner,&enemy->b,elf,elf_bytes,stamp,2,40,0x3f,
    UINT32_MAX,0,0x3fc00000,60,80));
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_actor_motion *previous=live.model->motion_owner;
 const float *rate=enemy->b.canonical_rate;
 const gh_object_view r=entry->resource;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);C(saved);memcpy(saved,p,actor->view.size);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x548,0x640064);put(raw+0x15f4,0);
 memcpy(player.alias_f0,(float[]){0,0,7},12);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt before=init->random;
 for(unsigned side=0;side<2;side++){
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x11500);p[0x17c3]=(uint8_t)side;put(p+0x570,0xffff);
  put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000400);put(p+0x16c4,0);put(p+0x16c0,0);
  put(p+0x1734,0x3f800000);put(p+0x618,0x40800000);put(p+0x104,0);put(p+0x5a8,0x3f800000);
  memcpy(p+0x16a0,player.alias_f0,12);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x150),
    word(r.bytes+0x158),0,10,2*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x436]=1;p[0x1864]=1;put(p+0x3ac,0x10);put(p+0x430,0x42300000);
  m->step_dt=m->sequence_window=1.5f;m->sequence_time=43.499996f;
  memcpy(p+0x41c,&m->sequence_time,4);
  for(unsigned bad=0;bad<5;bad++){
   gh_enemy202_move end={.stage=10,.pending_ai_pc=0x21a538,.substate67_stage=166,.state71_exit=1};
   if(bad==0)put(p+0x560,0x3e3);
   if(bad==1)put(p+0x6ec,1);
   if(bad==2)p[0x436]=0;
   if(bad==3)m->original_call.release_previous=0;
   int rc=gh_enemy202_move_00208be0(&end,enemy,&player,elf,elf_bytes);
   if(bad<4)C(rc&&word(p+0x2f4)==0x11500&&end.frontier==(bad<2?0x21a538u:0x2705d8u));
   else C(word(p+0x2f4)==0x8900);
   C(!memcmp(&init->random,&before,sizeof(before)));
   put(p+0x560,entry->exchange_item);put(p+0x6ec,0);p[0x436]=1;m->original_call.release_previous=1;
  }
  /* Both guards use 234DE0's own short catch. Preserve the authored
   * sequence and tracking count when the first Advance is retried. */
  enemy->b.canonical_rate=NULL;
  uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t prior_score=word(score);
  memcpy(score,&(uint16_t){side?4000:3000},2);
  put(p+0x2f4,0x4b00);p[0x17c3]=(uint8_t)side;
  for(unsigned fault=0;fault<3;fault++){
   gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x234d30};
   if(!fault)put(p+0x560,0x3e3);
   if(fault==1)++entry->resource.source.generation;
   if(fault==2)put(p+0x6ec,1);
   C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elf_bytes)&&reject.frontier==0x234d30&&
     word(p+0x2f4)==0x4b00&&!memcmp(&before,&init->random,sizeof(before)));
   put(p+0x560,item);put(p+0x6ec,0);
   if(fault==1)--entry->resource.source.generation;
  }
  gh_enemy202_move grab={.stage=10,.pending_ai_pc=0x234d30};
  for(unsigned pass=0;pass<2;pass++){
   C(gh_enemy202_move_00208be0(&grab,enemy,&player,elf,elf_bytes)&&grab.frontier==0x157c18&&
     word(p+0x2f4)==0x14b00&&m->motion.offset==word(r.bytes+0x50c)&&
     m->sequence_offset==word(r.bytes+(side?0x514:0x510))&&m->flags==2*side&&
     m->original_call.release_previous&&m->original_call.blend_frames==10&&
     word(p+0x5f0)==(side?19u:16u)&&!memcmp(&init->random,&before,sizeof(before)));
  }
  put(score,prior_score);
  put(p+0x2f4,0x500);put(p+0x1734,0);p[0x1864]=0;
  for(unsigned stale=0;stale<2;stale++){
   gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x2130c8};
   if(!stale)p[0x2f7]=1;else p[0x17c3]=2;
   C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elf_bytes)&&reject.frontier==0x2130c8&&
     !reject.substate67_motion.active&&!memcmp(&before,&init->random,sizeof(before)));
   p[0x2f7]=0;p[0x17c3]=(uint8_t)side;
  }
  gh_enemy202_move walk={.stage=10,.pending_ai_pc=0x2130c8};
  gh_game_mt expected=before;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned pass=0;pass<2;pass++){
   C(gh_enemy202_move_00208be0(&walk,enemy,&player,elf,elf_bytes)&&walk.frontier==0x157c18&&
     word(p+0x2f4)==0x10500&&m->motion.offset==word(r.bytes+0xb0)&&m->sequence_offset==word(r.bytes+0xb4)&&
     word(p+0x5f4)==120+draw%60&&m->flags==2*side&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* Formation 1B8 hands off at the last sample. The B8 chase
   * wraps and may call the selector twice on that same step. */
  for(unsigned chase=0;chase<2;chase++){
   init->random=before;memcpy(p,saved,actor->view.size);
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,chase?0x01000700:0x4200);p[0x17c3]=(uint8_t)side;put(p+0x570,0xffff);
   put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000000);put(p+0x16c4,0);put(p+0x16c0,0);
   put(p+0x1734,chase?0:0x3f800000);put(p+0x618,0x4175facb);put(p+0x104,0);put(p+0x5a8,0x3f800000);
   memset(actor->view.alias_f0,0,12);put(p+0x54c,0);p[0x1864]=0;
   const unsigned row=chase?0xb8:0x1b8;
   bind=(gh_actor_motion_call){0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row),word(r.bytes+row+4),
     0,chase?10:5,2*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,chase?0x428a0000:0x42700000);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended&&
     m->sequence_time==(chase?69:60)&&p[0x436]&&m->motion.frames==(chase?70u:61u));
   for(unsigned rejected=0;rejected<3;rejected++){
    gh_enemy202_move choose={.stage=10,.pending_ai_pc=chase?0x213ea8:0x230f20,.substate67_stage=chase?203:233};
    if(!rejected)p[0x436]=0;
    if(rejected==1)m->original_call.release_previous=0;
    gh_enemy202_move_00208be0(&choose,enemy,&player,elf,elf_bytes);
    if(rejected<2)C(choose.frontier==0x2705d8&&word(p+0x2f4)==(chase?0x1010700u:0x14200u));
    else C(choose.frontier!=0x2705d8&&word(p+0x2f4)==(chase?0:0x8900u));
    C(!memcmp(&init->random,&before,sizeof(before)));
    p[0x436]=1;m->original_call.release_previous=1;
   }
   if (chase) {
     /* A close-range attack probe can use the just-wrapped stride after
     * its first decision changed the action. It needs the same endpoint. */
     put(p + 0x618, 0x40800000);
     put(p + 0x16c0, 0x3f800000);
     gh_enemy202_move attack = {.stage = 10, .pending_ai_pc = 0x213ea8, .substate67_stage = 209};
     const uint32_t endpoint = word(p + 0x430);
     put(p + 0x430, endpoint + 1);
     C(gh_enemy202_move_00208be0(&attack, enemy, &player, elf, elf_bytes) && attack.frontier == 0x262aa8 &&
       !word(p + 0x2f4) && !memcmp(&init->random, &before, sizeof(before)));
     put(p + 0x430, endpoint);
     gh_enemy202_move_00208be0(&attack, enemy, &player, elf, elf_bytes);
     C(attack.frontier != 0x262aa8 && word(p + 0x2f4) == 0x1300 &&
       !memcmp(&init->random, &before, sizeof(before)));
   }
  }
  for(unsigned variant=0;variant<2;variant++){
   memcpy(p,saved,actor->view.size);init->random=before;
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,0x900u|(variant<<24));p[0x17c3]=(uint8_t)side;put(p+0x570,0xffff);
   put(p+0x16d0,0x04200402);put(p+0x16d4,0);put(p+0x16c4,0);put(p+0x16c0,0);
   put(p+0x1734,0x3f800000);put(p+0x618,0x4175facb);put(p+0x104,0);put(p+0x5a8,0x3f800000);
   p[0x1864]=0;const unsigned row=(side^variant)?0xd4:0xcc;
   bind=(gh_actor_motion_call){0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row),word(r.bytes+row+4),
     0,10,2*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0x42a40000);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended&&
     m->sequence_time==82&&p[0x436]&&m->motion.frames==83);
   gh_enemy202_move choose={.stage=10,.pending_ai_pc=0x2147d0,.substate67_stage=106};
   p[0x2f7]^=1;
   C(gh_enemy202_move_00208be0(&choose,enemy,&player,elf,elf_bytes)&&choose.frontier==0x2705d8);
   p[0x2f7]^=1;
   gh_enemy202_move_00208be0(&choose,enemy,&player,elf,elf_bytes);
   C(choose.frontier!=0x2705d8&&word(p+0x2f4)==0x8900u&&!memcmp(&init->random,&before,sizeof(before)));
  }
 }
 for(unsigned side=0;side<2;side++){
  memcpy(p,saved,actor->view.size);init->random=before;
  check_street_em27_return(enemy,&mb,&player,elf,elf_bytes,side);
 }
 /* 254414 can select the flip after either strike. Exercise the
  * first landing window and the last frame on both 5E0 and 5E8. */
 uint8_t *rank=entry->b.save.bytes+0x1c;const uint32_t old_rank=word(rank);
 for(unsigned first=0;first<2;first++)
 for(unsigned side=0;side<2;side++)for(unsigned fault=0;fault<(first?8u:6u);fault++){
  const unsigned hp=first?298:286,power=first?24:12;
  memcpy(rank,&(uint16_t){first&&fault==6?0:4000},2);
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x1401);p[0x17c3]=(uint8_t)side;
  const unsigned row=side?0x5e8:0x5e0;
  gh_actor_motion_call fall={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+row),
    word(r.bytes+row+4),0,5,2*(side^(fault==3)),1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
  put(p+0x548,(hp<<16)|322);put(p+0x17ac,hp+power-(fault==0));put(p+0x17b4,power);
  p[0x17b8]=fault==5&&first?1:2;
  put(p+0x16d0,0x4200002);put(p+0x16d4,0x08000000);put(p+0x3ac,first?0x20c:0x218);
  put(p+0x54c,0x40a00000);put(p+0x5f0,0);
  m->sequence_time=first?13:47;m->sequence_window=1;memcpy(p+0x41c,&m->sequence_time,4);
  put(p+0x430,first?0x41600000:0x423c0000);p[0x436]=(uint8_t)!first;
  if(fault==1)put(p+0x560,0x3e3);
  if(fault==2)m->original_call.release_previous=0;
  if(fault==4)++entry->resource.source.generation;
  gh_enemy202_move flip={.stage=8};gh_game_mt after=before;uint32_t draw;
  int rc=gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_bytes);
  if(fault==4)--entry->resource.source.generation;
  if(fault<(first?7u:5u))C(rc&&flip.frontier==0x24c0f0&&!flip.state1_phase);
  else{
   C(!gh_game_mt_next_0030f348(&after,&draw));
   /* The fixture withholds the frame rate. Retrying Advance must
    * keep the first clip, mirror and random position. */
   C(rc&&flip.frontier==0x157c18&&m->flags==2*(draw&1u)&&m->blend_frames==3&&
     m->motion.offset==word(r.bytes+0x618)&&m->sequence_offset==word(r.bytes+0x61c));
   C(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_bytes)&&flip.frontier==0x157c18&&
     m->flags==2*(draw&1u)&&m->motion.offset==word(r.bytes+0x618));
  }
  C(!memcmp(&init->random,&after,sizeof(after))&&(word(p+0x548)>>16)==hp);
 }
 /* 257948 selected 368 on the guard. 20B528 sees the completed
  * SEQ208 before the next 0701 fall. Keep the previous drop intact. */
 memcpy(p,saved,actor->view.size);init->random=before;put(p+0x54c,0);
 put(raw+0x250,word(raw+0x250)&~0x8000u);put(p+0x250,word(p+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 gh_hitarea_object give[5],take,old=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,12,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 /* Give12 crosses the guard's mirrored 6B8 sweep before SEQ100. */
 for(unsigned bad=0;bad<3;bad++){
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x11500);p[0x17c3]=1;put(p+0x570,0xffff);
  gh_actor_motion_call sweep={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&sweep,m,&mb,word(r.bytes+0x6b8),
    word(r.bytes+0x6c0),0,10,2,1)&&!gh_actor_motion_call_step_002a8578(&sweep)&&sweep.complete);
  put(p+0x548,274u<<16|322u);put(p+0x17ac,274);put(p+0x17b4,12);
  put(p+0x16d0,0x04200102);put(p+0x16d4,0x08000400);put(p+0x54c,0);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);
  p[0x17b8]=2;p[0x17bc]=p[0x17bd]=2;
  put(p+0x41c,0x42100000);put(p+0x430,0x42140000);put(p+0x3ac,0xc0);
  p[0x436]=0;m->sequence_time=36;m->sequence_window=1;m->step_dt=1;
  put(p+0x760,0);put(p+0x5a8,0x3f800000);
  if(!bad)p[0x17c3]=0;
  if(bad==1)m->original_call.candidate_offset+=4;
  gh_game_mt after=before;
  if(bad==2){
   /* Selector two skips CAC8. Exercise D398's single refund draw. */
   uint32_t draw;unsigned attempts=0;
   do{
    init->random=after;
    C(++attempts<64&&!gh_game_mt_next_0030f348(&after,&draw));
   }while(draw&3u);
  }
  gh_enemy202_hit_call hit={0};
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(bad<2)C(rc&&pc==0x20a178&&!hit.phase&&word(p+0x548)>>16==274&&
    !memcmp(&before,&init->random,sizeof(before)));
  else {
   if(rc)fprintf(stderr,"GATE_SWEEP pc%X phase%u rc%d\n",pc,hit.phase,rc);
   /* D398 restores HP. The caller clears the attack bit after Take. */
   C(!rc&&hit.phase==5&&!hit.reacted&&word(p+0x17ac)==274&&word(p+0x17b4)==12&&
     word(p+0x548)>>16==274&&word(p+0x2f4)==0x7000&&word(p+0x16d4)==0x08000400&&
     word(p+0x54c)==0x40000000&&word(p+0x17c4)==UINT32_MAX&&
     !memcmp(&after,&init->random,sizeof(after)));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(&after,&init->random,sizeof(after)));
  }
 }
 for(unsigned fault=0;fault<=3;fault++){
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x10d01);p[0x17c3]=0;put(p+0x570,0xffff);
  gh_actor_motion_call rise={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&rise,m,&mb,word(r.bytes+0x368),
    word(r.bytes+0x36c),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&rise)&&rise.complete);
  put(p+0x548,286u<<16|322u);put(p+0x17ac,298);put(p+0x17b4,12);p[0x17b8]=2;
  put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);
  put(p+0x41c,0x40400000);put(p+0x430,0x40800000);put(p+0x3ac,0x208);
  p[0x436]=0;m->sequence_time=3;m->sequence_window=1;m->step_dt=1;
  if(!fault)put(p+0x560,0x3e3);
  if(fault==1)m->original_call.release_previous=0;
  if(fault==2)put(p+0x17ac,297);
  gh_enemy202_hit_call hit={0};
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(fault<3){
   C(rc&&pc==0x20a178&&!hit.phase&&word(p+0x548)>>16==286&&!memcmp(&before,&init->random,sizeof(before)));
  }else{
   gh_game_mt expected=before;uint32_t first,second;
   C(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&second));
   const int restored=!(first&1u)||second%3u==0;
   if(rc)fprintf(stderr,"GATE_RISE %u status%d pc%X phase%u\n",stamp,rc,pc,hit.phase);
   C(!rc&&hit.phase==5&&hit.reacted==!restored&&word(p+0x17ac)==286&&
     word(p+0x548)>>16==(restored?286u:274u)&&word(p+0x2f4)==(restored?0x1401u:0x701u)&&
     gh_enemy_entry_has_exchange_item(entry)&&!memcmp(&expected,&init->random,sizeof(expected)));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 enemy->hitareas.units[0]=old;
 for(unsigned i=0;i<5;i++)C(!gh_hitarea_shapes_abort_object(give+i,&pc)&&
    !gh_hitarea_object_release_empty_001fe278(give+i,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 put(rank,old_rank);
 init->random=before;enemy->b.canonical_rate=rate;
 memcpy(p,saved,actor->view.size);free(saved);*m=original;live.model->motion_owner=previous;
}

/* Exercise the same retained Give against MD1, transformed MD0 and
 * the MD2 card carrier. A sliding actor can already be recovering
 * when an earlier hit is consumed. */
/* Re-enter the same guard after the first counter. MD1 draws once at
 * 20CB18, MD2 skips that probe. Both roll at 20B168 and reset at 20B1C0. */
static void north_guard_retakes(gh_enemy_ems_live live,gh_boot_work *work,
 gh_game_init_state *init,const uint8_t *elf,size_t elf_bytes)
{
 gh_enemy_actor *enemy=live.enemy202;gh_game_title_player *actor=live.actor;
 gh_actor_motion *m=&enemy->motion.motion,original=*m;
 const gh_actor_motion *old_owner=live.model->motion_owner;
 const gh_object_view r=enemy->entry.resource;
 const gh_motion_ik_globals *old_blend=live.model->blend_globals;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);C(saved);
 memcpy(saved,p,actor->view.size);
 const int side=enemy->entry.request.entry_number==33,carrier=enemy->entry.request.entry_number==7;
 const int md2=carrier||side;
 const unsigned hp=side?95:carrier?88:74,rank=carrier?3:5,slot=md2?0xb74:0x7c4;
 put(p+0x54c,0);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x548,0x640064);
 put(p+0x250,word(p+0x250)&~0x8000u);put(raw+0x250,word(raw+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 gh_hitarea_object give[5],take,old=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings lb;uint32_t pause[2],pc=0;float matrices[2][16];
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,12,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};stamp9_6b_sound_probe voice={.pause=1};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release,
   .sound=stamp9_6b_record_sound,.sound_context=&voice};
 const gh_game_mt before = init->random;
 gh_game_mt expected = before;
 uint32_t draw;
 /* Reuse this registered MD1 and its published Give12 at every rank.
  * 23AFD8 may retain pursuit bit 20000000 on the same 7C4 sample.
  * MD2 keeps its existing rank/behavior and separate guard dispatch. */
 for (unsigned trial = 0; trial < (md2 ? 1u : 10u); trial++) {
   const unsigned rank = md2 ? (carrier ? 3u : 5u) : 1u + trial / 2;
   const uint32_t pursuit = !md2 && (trial & 1) ? 0x20000000u : 0;
   init->random = before;
   voice = (stamp9_6b_sound_probe){.pause = 1};
   *m = (gh_actor_motion){.b = mb, .bound = 1, .complete = 1};
   live.model->motion_owner = m;
   put(p + 0x2f4, 0x1016900);
   p[0x17c3] = 0;
   put(p + 0x104, 0);
   put(p + 0x570, 0xffff);
   put(p + 0x5a8, 0x3f800000);
   gh_actor_motion_call bind = {0};
   int opened = gh_actor_motion_call_open_parameters_002a8578(&bind, m, &mb, word(r.bytes + slot),
                                                              word(r.bytes + slot + 4), 0, 3, 0, 1);
   if (!opened)
     opened = gh_actor_motion_call_step_002a8578(&bind);
   if (opened)
     fprintf(stderr, "NORTH_GUARD md2%d bind%d pc%X stage%u pair%X/%X detail%u\n", md2, opened,
             bind.frontier, bind.stage, word(r.bytes + slot), word(r.bytes + slot + 4), m->detail);
   C(!opened && bind.complete);
   put(p + 0x548, (hp << 16) | (md2 ? 148u : 74u));
   put(p + 0x17ac, 0);
   put(p + 0x17b4, 0);
   put(p + 0x16d0, (side ? 0x24202402u : carrier ? 0x04202602u : 0x04202402u) | pursuit);
   put(p + 0x16d4, 0x08000000);
   put(p + 0x54c, 0);
   put(p + 0x16e8, 100);
   put(p + 0x16ec, 0);
   put(p + 0x1734, 0);
   put(p + 0x1740, 0);
   put(p + 0x173c, 0x41400000);
   put(p + 0x760, 0);
   p[0x17bc] = !md2;
   p[0x17bd] = 1;
   p[0x17ca] = p[0x17cb] = 0;
   put(p + 0x3ac, 0);
   m->sequence_time = 2;
   m->sequence_window = 0;
   m->step_dt = 1;
   put(p + 0x41c, 0x40000000);
   put(p + 0x430, 0x40400000);
   expected = before;
   gh_enemy202_hit_call hit = {0};
   if (!md2)
     C(!gh_game_mt_next_0030f348(&expected, &draw));
   if (rank >= 3)
     C(!gh_game_mt_next_0030f348(&expected, &draw));
   int rc = gh_enemy202_hit_0020a178(&hit, enemy, &player, rank, &pc);
   if (pc != 0x2cba48)
     fprintf(stderr, "NORTH_GUARD md2%d status%d pc%X stage%u hp%u\n", md2, rc, pc, hit.phase,
             word(p + 0x548) >> 16);
   C(rc && pc == 0x2cba48 && voice.calls == 1 && !voice.bank && voice.program == 0x7c &&
     word(p + 0x17ac) == hp && word(p + 0x17b4) == 12 && word(p + 0x548) >> 16 == hp &&
     word(p + 0x2f4) == 0x1006900 && !memcmp(&init->random, &expected, sizeof(expected)));
   m->original_call.candidate_offset += 4;
   C(gh_enemy202_hit_0020a178(&hit, enemy, &player, rank, &pc) && pc == 0x274238 && voice.calls == 1 &&
     !memcmp(&init->random, &expected, sizeof(expected)));
   m->original_call.candidate_offset -= 4;
   /* A paused cue reauthenticates the issued guard, Take ledger,
  * unarmed owner and finite timer before another sound or draw. */
   if (!md2) {
     uint8_t *guard_saved = malloc(actor->view.size);
     C(guard_saved);
     memcpy(guard_saved, p, actor->view.size);
     const gh_actor_motion guard_motion = *m;
     for (unsigned bad = 0; bad < 11; bad++) {
       unsigned bad_rank = rank;
       switch (bad) {
       case 0:
         put(p + 0x16d0, word(p + 0x16d0) | 0x80000000u);
         break;
       case 1:
         put(p + 0x16d4, 0);
         break;
       case 2:
         put(p + 0x2f4, 0x01006901);
         break;
       case 3:
         put(p + 0x17b4, 11);
         break;
       case 4:
         put(p + 0x17ac, hp - 1);
         break;
       case 5:
         put(p + 0x173c, 0x7fc00000);
         break;
       case 6:
         p[0x1650] ^= 1;
         break;
       case 7:
         m->b.resource_bytes = 0;
         break;
       case 8:
         m->original_call.motion_offset += 4;
         break;
       case 9:
         bad_rank = 0;
         break;
       case 10:
         bad_rank = 6;
         break;
       }
       C(gh_enemy202_hit_0020a178(&hit, enemy, &player, bad_rank, &pc) && pc == 0x274238 &&
         voice.calls == 1 && !memcmp(&init->random, &expected, sizeof(expected)));
       memcpy(p, guard_saved, actor->view.size);
       *m = guard_motion;
     }
     free(guard_saved);
   }
   voice.pause = 0;
   C(!gh_game_mt_next_0030f348(&expected, &draw));
   C(!gh_enemy202_hit_0020a178(&hit, enemy, &player, rank, &pc) && hit.phase == 5);
   C(!gh_enemy202_hit_0020a178(&hit, enemy, &player, rank, &pc) && voice.calls == 2 &&
     word(p + 0x548) >> 16 == hp && p[0x17bf] == draw % 3 &&
     !memcmp(&init->random, &expected, sizeof(expected)));
 }
 /* 20DA68 still sees the saved two HP. Run both outcomes of the
  * selector-one draw on the issued 5E0 sample, then retry the same hit. */
 if(!md2)for(unsigned recover=0;recover<2;recover++){
  memcpy(p,saved,actor->view.size);release=(turn_release_probe){0};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x570,0xffff);put(p+0x2f4,0x10701);p[0x17c3]=0;
  gh_actor_motion_call fall={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+0x5e0),
    word(r.bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
  put(p+0x548,(2u<<16)|74u);put(p+0x17ac,26);put(p+0x17b4,24);
  put(p+0x16d0,0x04201002);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  p[0x17b8]=p[0x17bd]=1;p[0x17ca]=7;p[0x17cb]=0;put(p+0x3ac,4);
  m->sequence_time=2;m->sequence_window=1;m->step_dt=1;put(p+0x41c,0x40000000);put(p+0x430,0x40400000);
  for(unsigned seed=0;;seed++){
   C(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw%6==0)==recover)break;
  }
  gh_enemy202_hit_call contact={0};
  m->original_call.candidate_offset+=4;
  const gh_game_mt prior=init->random;
  int rejected=gh_enemy202_hit_0020a178(&contact,enemy,&player,5,&pc);
  if(pc!=0x20a7e0)fprintf(stderr,"NORTH_FALL bad%u pc%X phase%u hp%u\n",recover,pc,contact.phase,word(p+0x548)>>16);
  C(rejected&&pc==0x20a7e0&&contact.phase==3&&word(p+0x548)==74&&word(p+0x17ac)==2&&
    !memcmp(&init->random,&prior,sizeof(prior)));
  m->original_call.candidate_offset-=4;
  C(!gh_enemy202_hit_0020a178(&contact,enemy,&player,5,&pc)&&contact.phase==5&&contact.reacted==!recover);
  C(!gh_enemy202_hit_0020a178(&contact,enemy,&player,5,&pc)&&word(p+0x17ac)==2&&word(p+0x17b4)==12&&
    word(p+0x548)>>16==(recover?2u:0u)&&word(p+0x2f4)==(recover?0x901u:0x10701u)&&
    !memcmp(&init->random,&expected,sizeof(expected)));
 }
 /* 274FE8 keeps the carrier's 100 -> 88 Take while 257948 rolls
  * for a side. A blocked C1 release must retain that choice. */
 if(carrier){
  uint8_t *score=enemy->entry.b.save.bytes+0x1c;const uint32_t score_before=word(score);
  memcpy(score,&(uint16_t){4000},2);
  for(unsigned bad=0;bad<=4;bad++){
   memcpy(p,saved,actor->view.size);init->random=expected=before;
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,0x10701);p[0x17c3]=0;put(p+0x570,0xffff);
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+0xabc),
     word(r.bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(p+0x2f4,0xd01);put(p+0x548,88u<<16|148u);put(p+0x17ac,100);put(p+0x17b4,12);
   put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x5b4,0);put(p+0x17cc,0);
   put(p+0x3ac,0x218);put(p+0x41c,0x42580000);put(p+0x430,0x42580000);p[0x436]=1;
   m->sequence_time=54;m->sequence_window=1;
   put(p+0x570,321);put(p+0x574,2);release=(turn_release_probe){.pause=1};
   if(bad==1)put(p+0x560,0x3c3);
   if(bad==2)put(p+0x17ac,99);
   if(bad==3)put(p+0x6ec,1);
   if(bad==4)m->original_call.candidate_offset+=4;
   gh_enemy202_move rise={.stage=8};
   C(gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elf_bytes));
   if(bad)C(rise.frontier==0x24c0f0&&!release.sentinel_calls);
   else{
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    const size_t row=draw&1?0xb04:0xb14;
    C(rise.frontier==0x306200&&release.sentinel_calls==1&&
      rise.substate67_motion.motion_offset==word(r.bytes+row)&&
      rise.substate67_motion.candidate_offset==word(r.bytes+row+4));
    C(gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elf_bytes)&&
      rise.frontier==0x306200&&release.sentinel_calls==2);
   }
   C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* Grounded Give12 on each issued recovery row. At rank five 20B630
   * rolls twice. Only a successful counter draws the flip direction. */
  for(unsigned side=0;side<2;side++)for(unsigned refund=0;refund<2;refund++){
   const size_t row=side?0xb14:0xb04;
   memcpy(p,saved,actor->view.size);release=(turn_release_probe){0};
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,0x10d01);p[0x17c3]=0;put(p+0x570,0xffff);
   gh_actor_motion_call rise={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&rise,m,&mb,word(r.bytes+row),
     word(r.bytes+row+4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&rise)&&rise.complete);
   put(p+0x548,(88u<<16)|148u);put(p+0x17ac,100);put(p+0x17b4,12);
   put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x54c,0);
   put(p+0x5b4,0);put(p+0x17cc,0);put(p+0x1734,0);put(p+0x1740,0);
   p[0x17ca]=p[0x17cb]=0;put(p+0x3ac,0x208);put(p+0x41c,0x41a80000);put(p+0x430,0x41b00000);
   m->sequence_time=21;m->sequence_window=1;m->step_dt=1;
   for(unsigned seed=0;;seed++){
    uint32_t a,b;C(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    C(!gh_game_mt_next_0030f348(&expected,&a)&&!gh_game_mt_next_0030f348(&expected,&b));
    if((a&7u)&&(b%3u==0)==refund)break;
   }
   const gh_game_mt prior=init->random;
   for(unsigned bad=0;bad<3;bad++){
    if(bad==0)put(p+0x560,0x3c3);
    if(bad==1)m->original_call.candidate_offset+=4;
    if(bad==2)put(p+0x3ac,8);
    gh_enemy202_hit_call refuse={0};
    C(gh_enemy202_hit_0020a178(&refuse,enemy,&player,5,&pc)&&pc==0x20a178&&!refuse.phase&&
      word(p+0x548)>>16==88&&!memcmp(&init->random,&prior,sizeof(prior)));
    put(p+0x560,0x3e3);put(p+0x3ac,0x208);if(bad==1)m->original_call.candidate_offset-=4;
   }
   gh_enemy202_hit_call again={0};
   for(unsigned pass=0;pass<2;pass++){
    int result=gh_enemy202_hit_0020a178(&again,enemy,&player,5,&pc);
    if(result)fprintf(stderr,"carrier row%zX refund%u pc%X phase%u\n",row,refund,pc,again.phase);
    C(!result&&again.phase==5&&again.reacted==!refund&&word(p+0x17ac)==88&&
      word(p+0x548)>>16==(refund?88u:76u)&&word(p+0x2f4)==(refund?0x1401u:0x701u)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
   if(refund){
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    gh_enemy202_move flip={.stage=8};
    C(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_bytes)&&
      flip.frontier==0x26ef60&&m->motion.offset==word(r.bytes+0xb2c)&&
      m->sequence_offset==word(r.bytes+0xb30)&&m->flags==2u*(draw&1u)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
  }
  put(score,score_before);
 }
 /* The threshold is crossed on a second Give12 while 9D8 is live.
  * Retry the two sound requests independently without replaying 28FB88. */
 if(carrier)for(unsigned level=3;level<=5;level+=2){
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.complete=1,.bound=1};live.model->motion_owner=m;
  put(p+0x570,0xffff);put(p+0x2f4,0x10101);p[0x17c3]=0;
  gh_actor_motion_call recoil={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&recoil,m,&mb,word(r.bytes+0x9d8),
    word(r.bytes+0x9dc),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&recoil)&&recoil.complete);
  put(p+0x548,40u<<16|148u);put(p+0x17ac,52);put(p+0x17b4,12);
  put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  put(p+0x16e8,200);put(p+0x16ec,0);put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);
  p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,0);put(p+0x41c,0x42400000);put(p+0x430,0x42440000);
  m->sequence_time=48;m->sequence_window=1;m->step_dt=1;
  voice=(stamp9_6b_sound_probe){.pause=1};
  gh_enemy202_hit_call contact={0};
  for(unsigned pass=0;pass<3;pass++){
   voice.pause=pass?2:1;
   int rc=gh_enemy202_hit_0020a178(&contact,enemy,&player,level,&pc);
   if(pc!=0x2cba48)fprintf(stderr,"pressure %u pass%u rc%d pc%X phase%u\n",level,pass,rc,pc,contact.phase);
   C(rc&&pc==0x2cba48&&voice.calls==(pass?pass+2:1)&&voice.bank==!!pass&&
     (unsigned)voice.program==(pass?word(p+0x424)+0x14:0xf7)&&word(p+0x548)>>16==28&&
     word(p+0x17ac)==40&&word(p+0x17b4)==12&&word(p+0x16e8)==220&&!word(p+0x16ec)&&
     !memcmp(&init->random,&before,sizeof(before)));
  }
  voice.pause=0;
  C(!gh_enemy202_hit_0020a178(&contact,enemy,&player,level,&pc)&&contact.phase==5&&
    !word(p+0x16e8)&&word(p+0x16ec)==300&&voice.calls==5&&word(p+0x548)>>16==28);
  C(!gh_enemy202_hit_0020a178(&contact,enemy,&player,level,&pc)&&voice.calls==5&&word(p+0x548)>>16==28);
 }
 /* 20BBB0 observes four remaining HP on the 9D0 recoil. The ABC
  * landing later selects the second em20 model once at rank five. */
 if(carrier){
  memcpy(p,saved,actor->view.size);init->random=expected=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x570,0xffff);put(p+0x2f4,0x10101);p[0x17c3]=0;
  gh_actor_motion_call recoil={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&recoil,m,&mb,word(r.bytes+0x9d0),
    word(r.bytes+0x9d4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&recoil)&&recoil.complete);
  put(p+0x548,4u<<16|148u);put(p+0x17ac,16);put(p+0x17b4,12);
  put(p+0x16d0,0x04200a02);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  put(p+0x16e8,0);put(p+0x16ec,200);put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);
  p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,0);put(p+0x41c,0x40000000);put(p+0x430,0x40400000);
  m->sequence_time=2;m->sequence_window=1;m->step_dt=1;
  gh_enemy202_hit_call kick={0};voice=(stamp9_6b_sound_probe){0};
  int rc=gh_enemy202_hit_0020a178(&kick,enemy,&player,5,&pc);
  if(rc)fprintf(stderr,"LAST_KICK pc%X phase%u status%d\n",pc,kick.phase,rc);
  C(!rc&&kick.phase==5&&kick.reacted&&word(p+0x548)>>16==0&&word(p+0x17ac)==4&&
    word(p+0x17b4)==12&&word(p+0x2f4)==0x701&&!memcmp(&init->random,&expected,sizeof(expected)));
  C(!gh_enemy202_hit_0020a178(&kick,enemy,&player,5,&pc)&&word(p+0x17ac)==4);
  gh_actor_motion_call fall={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+0xabc),
    word(r.bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
  m->sequence_time=35;m->sequence_window=1;m->step_dt=1;
  put(p+0x41c,0x420c0000);put(p+0x430,0x42100000);put(p+0x3ac,0x218);
  put(p+0x2f4,0x10701);put(p+0x16d0,0x04201202);put(p+0x16ec,0);
  uint8_t *score=enemy->entry.b.save.bytes+0x1c;const uint32_t score_before=word(score);
  const uint8_t wait=init->enemies[0x53e];init->enemies[0x53e]=0;
  memcpy(score,&(uint16_t){4000},2);
  gh_enemy202_move landing={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,.state1_phase=13};
  C(enemy->take_debit.valid && enemy->take_debit.item==word(p+0x560));
  for(unsigned fault=0;fault<6;fault++){
   gh_enemy202_move bad=landing;
   if(!fault)put(p+0x17ac,13);
   if(fault==1)put(p+0x560,0);
   if(fault==2)m->original_call.release_previous=0;
   if(fault==3)put(p+0x560,0xffff);
   if(fault==4)enemy->take_debit.generation++;
   if(fault==5)enemy->take_debit.item++;
   C(gh_enemy202_move_00208be0(&bad,enemy,&player,elf,elf_bytes)&&
     !init->enemies[0x53e]&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(fault==4)enemy->take_debit.generation--;
   if(fault==5)enemy->take_debit.item--;
   put(p+0x17ac,4);put(p+0x560,0x3e3);m->original_call.release_previous=1;
  }
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned retry=0;retry<2;retry++){
   rc=gh_enemy202_move_00208be0(&landing,enemy,&player,elf,elf_bytes);
   if(landing.frontier!=0x2905d0)fprintf(stderr,"LAST_FALL pc%X phase%u rc%d\n",landing.frontier,landing.state1_phase,rc);
   C(rc&&landing.frontier==0x2905d0&&landing.transform_submit_stage==1&&
     landing.pending_transform_resource==0x220&&landing.death_transform_request.object_kind==0x220&&
     landing.death_transform_request.dependency_kind==0x221&&landing.death_transform_request.flags==0x02000000&&
     init->enemies[0x53e]==7&&word(p+0x560)==0x3e3&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  put(score,score_before);init->enemies[0x53e]=wait;
 }
 /* Same published Take on the wide strike, then on either completed
  * falling clip. Exercise both branches of 20B630 before Move rebinds. */
 if(side){
  uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
  for(unsigned test=0;test<6;test++){
   const unsigned wide=test<2,mirror=test&1;
   const unsigned row=wide?0x8f0:mirror?0xac4:0xabc;
   memcpy(p,saved,actor->view.size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
   release=(turn_release_probe){0};*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x570,0xffff);put(p+0x2f4,wide?0x14500:0x10701);p[0x17c3]=(uint8_t)mirror;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row),
     word(r.bytes+row+(wide?8:4)),0,wide?10:5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x548,(35u<<16)|148u);put(p+0x17ac,47);put(p+0x17b4,12);
   put(p+0x16d0,wide?0x24200002:0x24201002);put(p+0x16d4,wide?0x08000400:0x08000000);put(p+0x54c,0);
   put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
   p[0x17ca]=p[0x17cb]=p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,wide?0x900:0x218);
   m->sequence_time=wide?18.f:(float)m->motion.frames-4;m->sequence_window=wide?1.5f:1.f;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+m->sequence_window},4);
   const int recovered=test>=4;
   expected=init->random=before;
   if(!wide){
    for(unsigned seed=1;seed<=64;seed++){
     uint32_t a,b;gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
     C(!gh_game_mt_next_0030f348(&expected,&a)&&!gh_game_mt_next_0030f348(&expected,&b));
     if((!(a&7)||!(b%3))==recovered)break;
     C(seed<64);
    }
   }
   gh_enemy202_hit_call bad={0};m->original_call.candidate_offset++;
   C(gh_enemy202_hit_0020a178(&bad,enemy,&player,5,&pc)&&word(p+0x548)>>16==35&&
     pc==(wide?0x20a4e8u:0x20a178u));
   m->original_call.candidate_offset--;p[0x17ca]=p[0x17cb]=0;
   gh_enemy202_hit_call trial={0};
   const int rc=gh_enemy202_hit_0020a178(&trial,enemy,&player,5,&pc);
   if(rc)fprintf(stderr,"side grounded %u pc%X phase%u hp%u\n",test,pc,trial.phase,word(p+0x548)>>16);
   C(!rc&&trial.phase==5&&trial.reacted==!recovered&&word(p+0x17ac)==35&&
     word(p+0x17b4)==(wide?24u:12u)&&word(p+0x548)>>16==(wide?11u:recovered?35u:23u)&&
     word(p+0x2f4)==(recovered?0x1401u:0x701u));
   C(!gh_enemy202_hit_0020a178(&trial,enemy,&player,5,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(recovered){
    p[0x17b8]=1;put(p+0x570,321);put(p+0x574,2);release=(turn_release_probe){.pause=1};
    gh_enemy202_move flip={.stage=8};
    C(!gh_game_mt_next_0030f348(&expected,&draw));
    for(unsigned retry=0;retry<2;retry++){
     if(retry){
      flip.substate67_motion.candidate_offset+=4;
      C(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_bytes)&&flip.frontier==0x259a88&&
        release.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
      flip.substate67_motion.candidate_offset-=4;
     }
     int rc=gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_bytes);
     if(flip.frontier!=0x306200)fprintf(stderr,"side flip %u pc%X status%d\n",mirror,flip.frontier,rc);
     C(rc&&flip.frontier==0x306200&&release.sentinel_calls==1+retry&&
       p[0x17c3]==(draw&1u)&&flip.substate67_motion.motion_offset==word(r.bytes+0xb2c)&&
       flip.substate67_motion.candidate_offset==word(r.bytes+0xb30)&&
       !memcmp(&expected,&init->random,sizeof(expected)));
    }
   }
  }
  /* The uncharged opening sample can exhaust HP before the two
   * 26ECD0 sounds. Neither retry may debit HP or advance the RNG. */
  for(unsigned mirror=0;mirror<=1;mirror++){
   memcpy(p,saved,actor->view.size);init->random=before;
   release=(turn_release_probe){0};*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x570,0xffff);put(p+0x2f4,0x14500);p[0x17c3]=(uint8_t)mirror;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x8f0),
     word(r.bytes+0x8f8),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x548,11u<<16|148u);put(p+0x17ac,23);put(p+0x17b4,12);
   put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000400);put(p+0x54c,0);
   put(p+0x16e8,190);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
   p[0x17ca]=p[0x17cb]=p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,0);
   m->sequence_time=1;m->sequence_window=1;m->step_dt=1;
   put(p+0x41c,0x3f800000);put(p+0x430,0x40000000);
   gh_enemy202_hit_call final={0};voice=(stamp9_6b_sound_probe){.pause=1};
   for(unsigned pass=0;pass<2;pass++){
    voice.pause=pass+1;
    int rc=gh_enemy202_hit_0020a178(&final,enemy,&player,5,&pc);
    if(pc!=0x2cba48)fprintf(stderr,"side wide %u pass%u rc%d pc%X phase%u\n",mirror,pass,rc,pc,final.phase);
    C(rc&&pc==0x2cba48&&voice.calls==1+2*pass&&voice.bank==pass&&
      (unsigned)voice.program==(pass?word(p+0x424)+0x14:0xf7)&&word(p+0x548)==148&&
      word(p+0x17ac)==11&&word(p+0x17b4)==12&&word(p+0x16e8)==210&&!word(p+0x16ec));
    m->original_call.candidate_offset+=4;
    C(gh_enemy202_hit_0020a178(&final,enemy,&player,5,&pc)&&pc==0x26ecd0&&voice.calls==1+2*pass);
    m->original_call.candidate_offset-=4;
   }
   voice.pause=0;
   C(!gh_enemy202_hit_0020a178(&final,enemy,&player,5,&pc)&&final.phase==5&&final.reacted&&
     !word(p+0x16e8)&&word(p+0x16ec)==300&&word(p+0x2f4)==0x701&&voice.calls==4);
   C(!gh_enemy202_hit_0020a178(&final,enemy,&player,5,&pc)&&word(p+0x548)==148&&
     word(p+0x17ac)==11&&word(p+0x17b4)==12&&voice.calls==4&&!memcmp(&init->random,&before,sizeof(before)));
   /* A second published Give reaches 20BA0C during the falling clip.
    * It must retain 01/07 and replace the saved 11 with zero. */
   const unsigned row=mirror?0xac4:0xabc;
   gh_actor_motion_call fall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+row),
     word(r.bytes+row+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(p+0x2f4,0x10701);put(p+0x16d0,0x24201002);put(p+0x16d4,0x08000000);
   put(p+0x41c,0x40000000);put(p+0x430,0x40400000);put(p+0x3ac,4);
   m->sequence_time=2;m->sequence_window=1;m->step_dt=1;
   p[0x17ca]=p[0x17cb]=0;put(p+0x54c,0);
   gh_enemy202_hit_call next={0};
   m->original_call.candidate_offset+=4;
   int rejected=gh_enemy202_hit_0020a178(&next,enemy,&player,5,&pc);
   if(pc!=0x20a178)fprintf(stderr,"side stale %u rc%d pc%X phase%u saved%u\n",mirror,rejected,pc,next.phase,word(p+0x17ac));
   C(rejected&&pc==0x20a178&&!next.phase&&word(p+0x17ac)==11);
   m->original_call.candidate_offset-=4;
   int rc=gh_enemy202_hit_0020a178(&next,enemy,&player,5,&pc);
   if(rc)fprintf(stderr,"side follow %u rc%d pc%X phase%u\n",mirror,rc,pc,next.phase);
   C(!rc&&next.phase==5&&next.reacted&&word(p+0x2f4)==0x10701&&word(p+0x548)==148&&
     !word(p+0x17ac)&&word(p+0x17b4)==12&&voice.calls==4&&!memcmp(&init->random,&before,sizeof(before)));
   const unsigned landed=mirror?0xb3c:0xb44;
   gh_actor_motion_call end={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&end,m,&mb,word(r.bytes+landed),
     word(r.bytes+landed+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&end)&&end.complete);
   put(p+0x2f4,0x10102);put(p+0x16d0,0x24200002);
   put(p+0x41c,0x41700000);put(p+0x430,0x41800000);put(p+0x3ac,mirror?8:0x208);
   m->sequence_time=15;m->sequence_window=1;m->step_dt=1;
   p[0x17ca]=p[0x17cb]=0;put(p+0x54c,0);
   gh_enemy202_hit_call grounded={0};expected=before;
   C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
   m->original_call.release_previous=0;
   C(gh_enemy202_hit_0020a178(&grounded,enemy,&player,5,&pc)&&pc==0x20a178&&!grounded.phase&&
     !memcmp(&init->random,&before,sizeof(before)));
   m->original_call.release_previous=1;
   rc=gh_enemy202_hit_0020a178(&grounded,enemy,&player,5,&pc);
   if(rc)fprintf(stderr,"side landed %u rc%d pc%X phase%u\n",mirror,rc,pc,grounded.phase);
   C(!rc&&grounded.phase==5&&grounded.reacted&&word(p+0x2f4)==0x701&&word(p+0x548)==148&&
     !word(p+0x17ac)&&word(p+0x17b4)==12&&voice.calls==4);
   C(!gh_enemy202_hit_0020a178(&grounded,enemy,&player,5,&pc)&&!memcmp(&init->random,&expected,sizeof(expected)));
  }
  memcpy(init->heat,heat,sizeof(heat));
 }
 /* The upstairs carrier is braced before the first SEQ800 frame. A
  * failed validation after the debit must not spend another twelve HP. */
 if(md2)for(unsigned late=0;late<=1;late++){
  memcpy(p,saved,actor->view.size);init->random=before;release=(turn_release_probe){0};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x570,0xffff);put(p+0x2f4,0x14b00);p[0x17c3]=0;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0xc5c),
    word(r.bytes+(side?0xc64:0xc60)),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(124u<<16)|148u);put(p+0x17ac,0);put(p+0x17b4,0);
  put(p+0x16d0,side?0x24a00002:0x04a00202);put(p+0x16d4,0x08000400);put(p+0x54c,0);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  p[0x17ca]=p[0x17cb]=0;put(p+0x3ac,late?0x800:0);
  m->sequence_time=late?11.f:4.f;m->sequence_window=0;m->step_dt=1;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
  if(pc!=0x20a7e0)fprintf(stderr,"BRACE stale late%u rc%d pc%X phase%u hp%u\n",late,rc,pc,hit.phase,word(p+0x548)>>16);
  C(rc&&pc==0x20a7e0&&hit.phase==3&&word(p+0x548)>>16==112);
  m->original_call.candidate_offset-=4;
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.phase==5&&hit.reacted);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&word(p+0x2f4)==0x14b00&&
    word(p+0x17ac)==124&&word(p+0x17b4)==12&&word(p+0x548)>>16==112&&
    !memcmp(&init->random,&before,sizeof(before)));
 }
 enemy->hitareas.units[0]=old;
 for(unsigned i=0;i<5;i++)C(!gh_hitarea_shapes_abort_object(give+i,&pc)&&
    !gh_hitarea_object_release_empty_001fe278(give+i,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 init->random=before;memcpy(p,saved,actor->view.size);free(saved);
 *m=original;live.model->motion_owner=old_owner;live.model->blend_globals=old_blend;
}

static void check_upper_slide_from(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_bytes,unsigned from)
{
 gh_game_title_player *sender=NULL;uint32_t handle=0,pc=0;
 C(!gh_enemy_manager_get_00290868(init,from,&sender)&&sender);
 gh_enemy_ems_live source={0};
 C(!gh_enemy_ems_handle_for_actor(owner,sender,&handle)&&!gh_enemy_ems_live_at(owner,handle,&source)&&
   source.enemy202&&gh_enemy_entry_model_is_r101_slide_owner(source.model));
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x2f4,0x1010600);
 const uint32_t old_source=word(sender->view.bytes+0x2f4),manager=word(init->enemies+0x514);
 const uint8_t heat=init->heat[0x10];
 init->heat[0x10]=0;put(init->enemies+0x514,0);
 const int side=from==33;
 const unsigned stamps[]={side?24u:0u,10,11,from==7?20u:7u};
 for(unsigned i=0;i<(side?1u:4u);i++){
  gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};
  C(!gh_enemy_manager_get_00290868(init,stamps[i],&actor));
  if(!actor){
   gh_enemy_ems_set_call set={0};
   C(!stamps[i]&&!gh_enemy_ems_set_002952d0(owner,&set,0,&actor,&pc)&&actor);
  }
  C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
  gh_enemy_actor *enemy=live.enemy202;
  gh_hitarea_object *body=&enemy->hitareas.units[0];
  uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),packet[0x64];
  C(saved&&body->bytes&&body->size>=sizeof(packet));
  memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));
  gh_title_player_view **sender_slot=&init->hitarea_native->last_hit_actors[body->index],*old=*sender_slot;
  const gh_game_mt before=init->random;
  if(from==20&&(i==0||i==3))north_guard_retakes(live,enemy->entry.b.work,init,elf,elf_bytes);
  const unsigned hp=i==0?74:i==3?148:322;
  *sender_slot=&sender->view;
  put(body->bytes+0x40,UINT32_MAX);put(body->bytes+0x44,0x002e0000);
  put(body->bytes+0x4c,10);put(body->bytes+0x60,3);
  for(unsigned alternate=0;alternate<2;alternate++){
   memcpy(p,saved,actor->view.size);init->random=before;
   const int crossing=from==7&&i==3&&!alternate;
   put(sender->view.bytes+0x2f4,alternate?0x61900:0x31900);
   put(p+0x2f4,side?0x11600:!i?0x11500:i==3?(crossing?0x31900:alternate?0x14500:0x11500):(alternate?0x11600:0x10500));
   put(p+0x548,hp<<16|hp);put(p+0x54c,0);put(p+0x3ac,crossing?0x921:0);put(p+0x770,0);
   put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000000);put(p+0x1740,0);put(p+0x1734,0);
   put(p+0x16e8,0);put(p+0x16ec,0);p[0x17bc]=i?2:1;p[0x17bd]=1;
   if(side){
    put(p+0x16d0,0x24200002);
    C(p[0x1650]==6);
    p[0x1650]=0;C(!gh_enemy_registered_body_collateral_take(enemy));p[0x1650]=6;
    put(p+0x6ec,1);C(!gh_enemy_registered_body_collateral_take(enemy));put(p+0x6ec,0);
   }
   C(gh_enemy_registered_body_collateral_take(enemy));
   if(from==7){
    C(word(sender->view.bytes+0x560)==0x3e3);
    put(sender->view.bytes+0x560,0x3c3);C(!gh_enemy_registered_body_collateral_take(enemy));
    put(sender->view.bytes+0x560,0x3e3);
   }
   gh_title_player_view clone=sender->view;
   *sender_slot=&clone;C(!gh_enemy_registered_body_collateral_take(enemy));
   *sender_slot=&actor->view;C(!gh_enemy_registered_body_collateral_take(enemy));*sender_slot=&sender->view;
   const unsigned offsets[]={0x40,0x44,0x46,0x4c,0x60};
   for(unsigned j=0;j<5;j++){
    body->bytes[offsets[j]]^=1;C(!gh_enemy_registered_body_collateral_take(enemy));body->bytes[offsets[j]]^=1;
   }
   for(unsigned j=0;j<2;j++){
    gh_enemy_entry *e=j?&enemy->entry:&source.enemy202->entry;
    ++e->resource.source.generation;C(!gh_enemy_registered_body_collateral_take(enemy));--e->resource.source.generation;
   }
   /* The sliding receiver has bit 1000. 20A178 sets its contact
    * timer and returns before 28FB88. Keep the previous kick. */
   if(crossing){
    put(p+0x16d0,0x04301002);put(p+0x548,124u<<16|148u);put(p+0x17ac,136);put(p+0x17b4,12);
    put(p+0x17ca,0);p[0x17bc]=0;
    gh_enemy202_hit_call skip={0};
    for(unsigned pass=0;pass<2;pass++)
     C(!gh_enemy202_hit_0020a178(&skip,enemy,&player,5,&pc)&&!skip.reacted&&skip.phase==5&&
       skip.effect==0x2e&&word(p+0x2f4)==0x31900&&word(p+0x548)>>16==124&&
       word(p+0x17ac)==136&&word(p+0x17b4)==12&&p[0x17ca]==10&&
       !memcmp(&before,&init->random,sizeof(before)));
    continue;
   }
   gh_game_mt expected=before;uint32_t draw;
   if(!i)C(!gh_game_mt_next_0030f348(&expected,&draw));
   gh_enemy202_hit_call hit={0};
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.reacted&&hit.phase==5&&hit.effect==0x2e);
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&word(p+0x2f4)==0x1101&&
     word(p+0x17ac)==hp&&word(p+0x17b4)==10&&(word(p+0x548)>>16)==hp-10&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   /* 271518 consumes three draws to jitter the impact position. */
   for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
   hit.phase=9;
   C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
     hit.impact.bank==0x58&&hit.impact.index==0x10);
   C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&(word(p+0x548)>>16)==hp-10&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(i==3)C(word(p+0x560)==(from==7?0xffffu:0x3e3u));
  }
  *sender_slot=old;memcpy(body->bytes,packet,sizeof(packet));memcpy(p,saved,actor->view.size);free(saved);
  init->random=before;
 }
 put(sender->view.bytes+0x2f4,old_source);init->heat[0x10]=heat;put(init->enemies+0x514,manager);
}
static void check_upper_slide_contacts(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_bytes)
{
 check_upper_slide_from(owner,init,elf,elf_bytes,20);
 check_upper_slide_from(owner,init,elf,elf_bytes,7);
 puts("PASS R101 slide from both MD2s on distinct targets with retained source, ten damage, rank draw and impact retry");
}

static void north_activation_packet(uint8_t *raw,gh_hitarea_object *take)
{
 put(raw+0x2f4,0x10800);put(raw+0x15f4,16);raw[0x1684]=1;
 for(unsigned side=0;side<2;side++){
  put(raw+0x1660+side*4,0x17);put(raw+0x1668+side*4,5);
  put(raw+0x1670+side*4,0x2a);put(raw+0x1678+side*4,0);
  memcpy(raw+0x1680+side*2,&(uint16_t){10},2);
 }
 put(take->bytes+0x44,0x2a000a);put(take->bytes+0x4c,5);
}

static void check_wave4_partner(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,unsigned stamp)
{
 unsigned i=0;
 while(i<room->active[8]&&room->active[12+i*24+0x13]!=stamp)++i;
 C(i<room->active[8]);
 uint8_t *row=room->active+12+i*24;const uint8_t original=row[11];row[11]&=0x7f;
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call set={0};uint32_t pc=0,handle=0;
 C(!gh_enemy_ems_set_002952d0(owner,&set,(uint8_t)stamp,&actor,&pc)&&actor);
 row[11]=original;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original_motion=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 const gh_object_view r=enemy->entry.resource;uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 const gh_motion_ik_globals *old_blend=live.model->blend_globals;
 C(saved&&gh_enemy_entry_model_is_r101_wave4(live.model)&&word(p+0x564)==0x227);
 memcpy(saved,p,actor->view.size);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt before=init->random;
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x548,0x640064);
 p[0x1650]=4;C(!gh_enemy_entry_model_is_r101_wave4(live.model));p[0x1650]=6;
 enemy->entry.request.dependency_flags=0;C(!gh_enemy_entry_model_is_r101_wave4(live.model));
 enemy->entry.request.dependency_flags=1;
 for(unsigned pass=0;pass<5;pass++){
  memcpy(p,saved,actor->view.size);p[0x17c3]=p[0x1864]=0;put(p+0x54c,0);
  put(p+0x104,0);put(p+0x570,0xffff);put(p+0x5a8,0x3f800000);
  put(p+0x2f4,pass?0x6500:0x11500);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call bind={0};release=(turn_release_probe){0};
  const unsigned from[]={0x19c,0xc0,0x1b8,0xb0,0xb8};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+from[pass]),
    word(r.bytes+from[pass]+(pass?4:8)),0,pass==2?5:10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  m->sequence_time=pass==2?3.f:pass?21.f:0.f;m->sequence_window=m->step_dt=1;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  if(!pass){
   m->sequence_effect_gate=1;p[0x410]|=0x80;put(p+0x3ac,0x10000);
   const uint8_t *cue=gh_effect_registered_em27_short_source(live.model,&actor->view);
   C(cue&&cue[7]==0x58&&cue[8]==0x46&&cue[10]==3&&gh_effect_registered_em27_short_record(live.model,&actor->view)==cue);
   gh_title_player_view copy=actor->view;
   C(!gh_effect_registered_em27_short_source(live.model,&copy));
   m->original_call.candidate_offset++;
   C(!gh_effect_registered_em27_short_source(live.model,&actor->view));
   continue;
  }
  const uint32_t bits_sample=pass==2?0x40400000u:0x41a80000u;
  put(p+0x430,bits_sample);
  C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    word(p+0x41c)==bits_sample&&word(p+0x3ac)==(pass==2?0x20u:0));
  put(p+0x430,pass==2?0x40800000:0x41b00000);put(p+0x570,321);put(p+0x574,2);
  release=(turn_release_probe){.pause=1};
  if(pass==2){
   gh_enemy202_move bad={.stage=10,.pending_ai_pc=0x2311a8};
   m->original_call.blend_frames=10;
   C(gh_enemy202_move_00208be0(&bad,enemy,&player,elf,elf_bytes)&&bad.frontier==0x2311a8&&
     !release.sentinel_calls&&!bad.substate67_motion.active);
   m->original_call.blend_frames=5;
  }
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2311a8};
  gh_actor_motion_call *next=&move.substate67_motion;
  int rc=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(move.frontier!=0x306200)fprintf(stderr,"WAVE4_PARTNER rc%d pc%X release%u stage%u\n",rc,move.frontier,release.sentinel_calls,move.substate67_stage);
  C(rc&&move.frontier==0x306200&&
    release.sentinel_calls==1&&next->release_previous&&!next->start_frame_bits&&next->blend_frames==10&&
    !next->flags&&next->motion_offset==word(r.bytes+0x1c0)&&next->candidate_offset==word(r.bytes+0x1c4));
  next->candidate_offset++;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2311a8&&release.sentinel_calls==1);
  next->candidate_offset--;next->next.borrowed_resource_snapshot_known=1;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2311a8&&release.sentinel_calls==1);
  next->next.borrowed_resource_snapshot_known=0;release.pause=0;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2cba48&&
    next->complete&&release.sentinel_calls==2);
  m->original_call.release_previous=0;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2311a8&&release.sentinel_calls==2);
 }
 C(!memcmp(&before,&init->random,sizeof(before)));
 /* Interrupt rank-five attacks with PL00's published Give12.
  * Check the same clip at impact and after the Give bit has cleared. */
 memcpy(p,saved,actor->view.size);
 const uint32_t manager=word(init->enemies+0x514);
 uint8_t *rank=enemy->entry.b.save.bytes+0x1c;const uint32_t prior=word(rank);
 const uint8_t heat=init->heat[0x10];
 put(init->enemies+0x514,0);memcpy(rank,&(uint16_t){4000},2);
 init->heat[0x10]=0;put(p+0x54c,0);
 put(p+0x250,word(p+0x250)&~0x8000u);put(raw+0x250,word(raw+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 /* 26E258 includes squared distance 25. 2193B4 passes t1=0, so the escape
  * releases the previous turn via 2A84A8 before binding. */
 const float *old_rate=enemy->b.canonical_rate;
 uint8_t warning[20];memcpy(warning,init->enemies+0x520,sizeof(warning));
 memcpy(init->enemies+0x520,(float[]){995,0,1000,1},16);put(init->enemies+0x530,2);
 for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,actor->view.size);put(p+0x250,word(p+0x250)&~0x8000u);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
  memcpy(p+0x16a0,(float[]){1010,0,1000,1},16);
  put(p+0x54c,0);put(p+0x104,0);put(p+0x570,0xffff);put(p+0x5a8,0x3f800000);
  put(p+0x2f4,0x10800);p[0x17c3]=(uint8_t)mirror;
  put(p+0x618,0x42600000);put(p+0x16c0,0);put(p+0x16d0,0x24008000);put(p+0x16d4,1);
  put(p+0x1734,0);put(p+0x16d8,0);put(p+0x760,0);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call turn={0};release=(turn_release_probe){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&turn,m,&mb,word(r.bytes+0xe4),
    word(r.bytes+0xe8),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&turn)&&turn.complete);
  put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0);
  int finished=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&finished,&pc)&&!finished);
  gh_enemy202_move escape={.stage=10,.pending_ai_pc=0x214298,.substate67_stage=59};
  gh_enemy202_move_00208be0(&escape,enemy,&player,elf,elf_bytes);
  if(word(p+0x2f4)!=0x1001300)fprintf(stderr,"W4_ESCAPE stamp%u pc%X act%X mode%u stage%u\n",
   stamp,escape.frontier,word(p+0x2f4),word(p+0x16c4),escape.substate67_stage);
  C(word(p+0x2f4)==0x1001300&&word(p+0x16c4)==7&&word(p+0x16c0)==0x42700000&&
    !memcmp(p+0x16b0,(float[]){1010,0,1000},12)&&!memcmp(&before,&init->random,sizeof(before)));
  enemy->b.canonical_rate=NULL;
  escape=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x218c48};
  gh_enemy202_move_00208be0(&escape,enemy,&player,elf,elf_bytes);
  if(escape.frontier!=0x157c18)fprintf(stderr,"W4_BIND stamp%u pc%X act%X mode%u stage%u\n",
   stamp,escape.frontier,word(p+0x2f4),word(p+0x16c4),escape.substate67_stage);
  C(escape.frontier==0x157c18&&m->original_call.complete&&m->original_call.release_previous&&
    m->original_call.blend_frames==10&&m->original_call.flags==2*mirror&&
    m->motion.offset==word(r.bytes+0x114)&&m->sequence_offset==word(r.bytes+0x118)&&
    word(p+0x2f4)==0x1011300&&!memcmp(&before,&init->random,sizeof(before)));
  enemy->b.canonical_rate=old_rate;
 }
 memcpy(init->enemies+0x520,warning,sizeof(warning));
 memcpy(p,saved,actor->view.size);put(p+0x54c,0);
 put(p+0x250,word(p+0x250)&~0x8000u);memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 gh_hitarea_object give[5],take,old=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 /* The OM frame clears both Give groups after publication. Keep the
  * collision ledger's actual Take and the registered sender for entry. */
 {
  gh_room_pools *pools=enemy->entry.b.pools;
  gh_om_factory factory={.bindings={.pools=pools,.work=work}};
  gh_om364_state *state=calloc(1,sizeof(*state));C(state);
  uint8_t data[0x680]={0};put(data+0x214,0x4282f0);put(data+0x2fc,0x03640000);put(data+0x2f4,3);
  gh_om_object bomb={.runtime_kind=0x364,.runtime_resource_id=0xffff,.registered=1,.runtime_created=1,
   .view={.bytes=data,.size=sizeof(data),.original_vtable214=0x4282f0,.alias_f0=data+0xb0},
   .initialization=&state->common};
  memcpy(bomb.view.alias_f0,(float[]){1000,0,1001,1},16);
  C(!gh_room_object_register(pools,&bomb,&factory,GH_ROOM_OBJECT_OM,9,&bomb.handle));
  state->setup_stage=8;
  put(p+0x548,0x1420142);put(p+0x2f4,0x11300);put(p+0x16c4,7);
  put(p+0x16d0,0x24200402);put(p+0x16d4,0);put(p+0x3ac,0);put(p+0x17b8,0x1020202);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x770,0);
  p[0x17bc]=2;p[0x17bd]=1;
  publish_em27_strike(enemy,actor,&bomb.view,&player,elf,elf_bytes,50,give,&take,matrices,&lb,pause);
  C(word(take.bytes+0x44)==0x300000&&word(take.bytes+0x4c)==50);
  enemy->hitareas.units[0]=take;
  int present=0;
  C(!gh_hitarea_object_create_001fe0e8(init,&bomb.view,0,give+1,&present,&pc)&&present);
  state->areas[0]=give[0];state->areas[1]=give[1];state->areas_created[0]=state->areas_created[1]=1;
  gh_enemy202_hit_call hit={0};
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!hit.phase&&word(p+0x548)>>16==322);
  put(give->bytes+0x44,0);put(give->bytes+0x4c,0);
  const gh_game_mt rng=init->random;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(rc)fprintf(stderr,"W4_GRENADE rc%d pc%X phase%u flags%X act%X\n",rc,pc,hit.phase,word(take.bytes+0x60),word(p+0x2f4));
  C(!rc&&hit.phase==5&&hit.reacted&&gh_enemy_wave4_grenade_post(enemy)&&
    word(p+0x17ac)==322&&word(p+0x548)>>16==272&&word(p+0x17b4)==50&&
    !memcmp(&rng,&init->random,sizeof(rng)));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&word(p+0x548)>>16==272);
  C(!gh_room_object_unregister(pools,bomb.handle,&factory)&&!gh_enemy_wave4_grenade_post(enemy));
  for(unsigned side=0;side<2;side++)C(!gh_hitarea_shapes_abort_object(give+side,&pc)&&
    !gh_hitarea_object_release_empty_001fe278(give+side,&pc));
  C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
  free(state);enemy->hitareas.units[0]=old;
  for(unsigned mirror=0;mirror<2;mirror++){
   put(p+0x2f4,0x2000801);p[0x17c3]=(uint8_t)mirror;
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   gh_actor_motion_call air={0};
   put(p+0x570,0xffff);
   C(!gh_actor_motion_call_open_parameters_002a8578(&air,m,&mb,word(r.bytes+0x5b8),
     word(r.bytes+0x5bc),0,3,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&air)&&air.complete);
   for(unsigned phase=1;phase<=5;phase++){
    p[0x2f6]=(uint8_t)phase;
    C(gh_actor_motion_bound_wave4_blast(m)==(phase==1||phase==2||phase==4));
   }
   p[0x2f6]=1;m->original_call.candidate_offset++;
   C(!gh_actor_motion_bound_wave4_blast(m));m->original_call.candidate_offset--;
   put(p+0x17ac,321);C(!gh_actor_motion_bound_wave4_blast(m));put(p+0x17ac,322);
  }
 }
 /* The real fourth wave retains MD0 after TXE0 selects runtime227.
  * 21A538's 144/150 and 21FD50's 138 all keep the authored SEQ100
  * amplification: publish Square3, then pay3 or6 with saturated HP.
  * Unlike a live counter, a lethal Square must not consume another MT. */
 {
   memcpy(p, saved, actor->view.size);
   put(p + 0x54c, 0);
   put(p + 0x250, word(p + 0x250) & ~0x8000u);
   put(raw + 0x250, word(raw + 0x250) & ~0x8000u);
   put(raw + 0x15f4, 0);
   put(raw + 0x2f4, 0x11500);
   init->heat[0x10] = 0;
   memcpy(actor->view.alias_f0, (float[]){1000, 0, 1000, 1}, 16);
   memcpy(player.alias_f0, (float[]){1000, 0, 1001, 1}, 16);
   publish_em27_strike(enemy, actor, NULL, &player, elf, elf_bytes, 3, give, &take, matrices, &lb, pause);
   enemy->hitareas.units[0] = take;
   C(word(take.bytes + 0x44) == 0x00070064u && word(take.bytes + 0x4c) == 3 &&
     word(take.bytes + 0x60) == 3);
   static const unsigned square_rows[] = {0x144, 0x150, 0x138};
   for (unsigned k = 0; k < 3; k++)
     for (unsigned doubled = 0; doubled < 2; doubled++)
       for (unsigned mirror = 0; mirror < 2; mirror++) {
         const unsigned at = square_rows[k], power = doubled ? 6u : 3u, hp = power - (mirror != 0);
         const uint32_t action = at == 0x138 ? 0x11600u : 0x11500u;
         memcpy(p, saved, actor->view.size);
         init->random = before;
         put(p + 0x250, word(p + 0x250) & ~0x8000u);
         put(p + 0x2f4, action);
         put(p + 0x548, (hp << 16) | 322u);
         put(p + 0x54c, 0);
         put(p + 0x16d0, 0x24200002);
         put(p + 0x16d4, 0x08000400);
         put(p + 0x16ec, 0);
         put(p + 0x1734, 0);
         put(p + 0x1740, 0);
         put(p + 0x17cc, 0);
         put(p + 0x6ec, 0);
         put(p + 0x17ac, 0);
         put(p + 0x17b4, 0);
         put(p + 0x17b8, 0x01020202);
         p[0x17bc] = p[0x17bd] = 2;
         put(p + 0x570, 0xffff);
         put(p + 0x104, 0);
         put(p + 0x5a8, 0x3f800000);
         p[0x17c3] = (uint8_t)mirror;
         memcpy(actor->view.alias_f0, (float[]){1000, 0, 1000, 1}, 16);
         stamp9_6b_sound_probe square_voice = {0};
         gh_actor_motion_bindings square_mb = mb;
         square_mb.sound = stamp9_6b_record_sound;
         square_mb.sound_context = &square_voice;
         *m = (gh_actor_motion){.b = square_mb, .bound = 1, .complete = 1};
         live.model->motion_owner = m;
         gh_actor_motion_call square_bind = {0};
         release = (turn_release_probe){0};
         C(!gh_actor_motion_call_open_parameters_002a8578(&square_bind, m, &square_mb, word(r.bytes + at),
                                                          word(r.bytes + at + 8), 0, 10, 2u * mirror, 1) &&
           !gh_actor_motion_call_step_002a8578(&square_bind) && square_bind.complete);
         const float sample = doubled ? 20.f : 10.f;
         memcpy(p + 0x430, &sample, 4);
         C(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc) &&
           !!(word(p + 0x3ac) & 0x100u) == (int)doubled && m->sequence_time == sample);
         const gh_game_mt square_rng = init->random;
         const uint32_t sampled_flags = word(p + 0x3ac);
         /* The published hit is paid before 20A7E0 validates the interrupted attack.
 * Restoring the original call lets phase 3 resume without another debit. */
         const unsigned before_voices = square_voice.calls;
         m->original_call.release_previous = 0;
         gh_enemy202_hit_call square = {0};
         C(gh_enemy202_hit_0020a178(&square, enemy, &player, 1, &pc) && pc == 0x20a7e0 &&
           square.phase == 3 && word(p + 0x2f4) == action && !(word(p + 0x548) >> 16) &&
           word(p + 0x17ac) == hp && word(p + 0x17b4) == power && square_voice.calls == before_voices &&
           !memcmp(&square_rng, &init->random, sizeof(square_rng)));
         m->original_call.release_previous = 1;
         const int rc = gh_enemy202_hit_0020a178(&square, enemy, &player, 1, &pc);
         if (rc)
           fprintf(stderr, "W4_SQUARE row%X doubled%u mirror%u pc%X phase%u hp%u flags%X\n", at, doubled,
                   mirror, pc, square.phase, word(p + 0x548) >> 16, sampled_flags);
         C(!rc && square.phase == 5 && square.reacted && !square.effect && word(p + 0x2f4) == 2 &&
           !(word(p + 0x548) >> 16) && word(p + 0x17ac) == hp && word(p + 0x17b4) == power &&
           !memcmp(&square_rng, &init->random, sizeof(square_rng)));
         const unsigned voices = square_voice.calls;
         C(!gh_enemy202_hit_0020a178(&square, enemy, &player, 1, &pc) && word(p + 0x2f4) == 2 &&
           !(word(p + 0x548) >> 16) && word(p + 0x17ac) == hp && word(p + 0x17b4) == power &&
           square_voice.calls == voices && !memcmp(&square_rng, &init->random, sizeof(square_rng)));
       }
   enemy->hitareas.units[0] = old;
   C(!gh_hitarea_shapes_abort_object(give, &pc) && !gh_hitarea_object_release_empty_001fe278(give, &pc));
   C(!gh_hitarea_shapes_abort_object(&take, &pc) && !gh_hitarea_object_release_empty_001fe278(&take, &pc));
 }
 memcpy(p,saved,actor->view.size);put(p+0x54c,0);put(p+0x250,word(p+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);init->random=before;
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,12,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 init->heat[0x10]=1;
 put(raw+0x15f4,0x10);put(raw+0x2f4,0x10b00);
 static const struct {unsigned row,action,behavior,status,flags;float time,step;} clips[]={
  {0x138,0x11600,0x24300002,0x08000000,0x9c1,19.199997f,1.2f},
  {0x6b8,0x11500,0x24300002,0x08000400,0xdc2,93.f,1.f},
  {0x150,0x11500,0x24200002,0x08000400,0x180,19.499996f,1.5f},
  {0x138,0x11600,0x24200002,0x08000000,0x8c0,10.799998f,1.2f},
  {0x098,0x01600,0x24200402,0x08000000,0,0,1.2f},
  {0x50c,0x14b00,0x24200002,0x08000400,0,0,1.f}
 };
 for(unsigned test=0;test<sizeof(clips)/sizeof(*clips);test++)for(unsigned mirror=0;mirror<2;mirror++){
  const unsigned at=clips[test].row,critical=!!(clips[test].flags&0x100);
  if(at==0x98&&mirror)continue;
  memcpy(p,saved,actor->view.size);init->random=before;
  put(p+0x250,word(p+0x250)&~0x8000u);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
  put(p+0x2f4,clips[test].action);
  put(p+0x548,0x01420142);put(p+0x54c,0);put(p+0x5a8,0x3f800000);put(p+0x570,0xffff);
  p[0x17c3]=(uint8_t)mirror;put(p+0x104,0);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call bind={0};release=(turn_release_probe){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+at),word(r.bytes+at+(at==0x98?4:8)),
    0,10,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x16d0,clips[test].behavior);put(p+0x16d4,clips[test].status);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  put(p+0x5b4,0);memset(p+0x17ca,0,2);put(p+0x3ac,clips[test].flags);
  m->sequence_time=clips[test].time;
  m->sequence_window=m->step_dt=clips[test].step;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+m->step_dt},4);
  if(at==0x50c){
   for(unsigned valid=0;valid<=1;valid++){
    gh_enemy202_move tail={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x234d30,.substate67_stage=180};
    m->original_call.release_previous=valid;
    int rc=gh_enemy202_move_00208be0(&tail,enemy,&player,elf,elf_bytes);
    if(tail.frontier!=(valid?0x26ef60u:0x26f1d8u))fprintf(stderr,"W4_GRAB valid%u pc%X\n",valid,tail.frontier);
    C(rc&&tail.frontier==(valid?0x26ef60u:0x26f1d8u)&&!memcmp(&init->random,&before,sizeof(before)));
   }
   continue;
  }
  gh_enemy202_hit_call hit={0};
  C(gh_enemy_em27_triangle_take(enemy,p));
  m->original_call.candidate_offset+=4;
  C(!gh_enemy_em27_triangle_take(enemy,p)&&gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&
    pc==0x20a178&&!hit.phase&&word(p+0x548)>>16==322&&!memcmp(&init->random,&before,sizeof(before)));
  m->original_call.candidate_offset-=4;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(rc)fprintf(stderr,"W4_HIT row%X mirror%u rc%d pc%X phase%u\n",at,mirror,rc,pc,hit.phase);
  C(!rc&&hit.phase==5&&hit.reacted&&hit.effect==0x12&&word(p+0x2f4)==(critical?0x701u:0x101u));
  const gh_game_mt done=init->random;
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(&done,&init->random,sizeof(done)));
  C(word(p+0x17ac)==322&&word(p+0x17b4)==(critical?24u:12u)&&word(p+0x548)>>16==(critical?274u:298u));
  C(gh_enemy_em27_critical_post(live.model)==(int)critical);
  put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);
  if(!critical){
   C(gh_enemy_em27_triangle_take(enemy,p));
   put(p+0x17ac,321);C(!gh_enemy_em27_triangle_take(enemy,p));
   continue;
  }
  C(gh_enemy_em27_critical_post(live.model));
  put(p+0x17ac,321);C(!gh_enemy_em27_critical_post(live.model));put(p+0x17ac,322);
  m->original_call.release_previous=0;C(!gh_enemy_em27_critical_post(live.model));
 }
 /* A 1B8 leader can lose its recovery draw and retain a positive
  * HP balance on entry to 253DE8. A 39C guard has a separate draw
  * and must restore the original HP exactly once across a paused 7C. */
 for(unsigned guard=0;guard<2;guard++){
  init->heat[0x10]=0;init->random=before;
  memcpy(p,saved,actor->view.size);put(p+0x250,word(p+0x250)&~0x8000u);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
  put(p+0x2f4,guard?0x1016900:0x701);p[0x17c3]=0;put(p+0x570,0xffff);
  put(p+0x104,0);put(p+0x5a8,0x3f800000);put(p+0x54c,0);
  put(p+0x548,((guard?272u:286u)<<16)|322);put(p+0x17ac,guard?272:298);put(p+0x17b4,12);
  put(p+0x16d0,guard?0x24202402:0x24200002);put(p+0x16d4,0x08000000);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x760,0);
  put(p+0x173c,guard?0x40e00000:0);put(p+0x17cc,0);put(p+0x17b8,0x01020202);
  p[0x17bc]=p[0x17bd]=2;p[0x17ca]=p[0x17cb]=0;
  stamp9_6b_sound_probe voice={.pause=1};
  gh_actor_motion_bindings source=mb;source.sound=stamp9_6b_record_sound;source.sound_context=&voice;
  *m=(gh_actor_motion){.b=source,.bound=1,.complete=1};live.model->motion_owner=m;
  const unsigned row=guard?0x39c:0x1b8;
  gh_actor_motion_call bind={0};release=(turn_release_probe){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&source,word(r.bytes+row),word(r.bytes+row+4),
    0,guard?3:5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  m->sequence_time=guard?2:16;m->sequence_window=m->step_dt=1;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  put(p+0x3ac,guard?0xc0:0x820);
  if(!guard){
   C(gh_enemy_r105_kick_fall(enemy));
   m->original_call.blend_frames=10;C(!gh_enemy_r105_kick_fall(enemy));
   continue;
  }
  gh_enemy202_hit_call hit={0};gh_game_mt expected=before;uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(pc!=0x2cba48)fprintf(stderr,"W4_GUARD rc%d pc%X phase%u calls%u hp%u\n",rc,pc,hit.phase,voice.calls,word(p+0x548)>>16);
  C(rc&&pc==0x2cba48&&voice.calls==1&&!voice.bank&&voice.program==0x7c&&
    word(p+0x548)>>16==272&&word(p+0x2f4)==0x1006900&&!memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x274238&&voice.calls==1&&
    !memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call.candidate_offset-=4;voice.pause=0;
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&voice.calls==2&&
    word(p+0x548)>>16==272&&p[0x17bf]==draw%3&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 enemy->hitareas.units[0]=old;
 for(unsigned j=0;j<5;j++)C(!gh_hitarea_shapes_abort_object(give+j,&pc)&&
    !gh_hitarea_object_release_empty_001fe278(give+j,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 /* Republish a centered Give2A. The 20A4CC branch adds Heat on the
  * active swing, but this Give keeps its original five points. */
 init->heat[0x10]=0;init->random=before;
 memcpy(p,saved,actor->view.size);
 put(p+0x250,word(p+0x250)&~0x8000u);put(p+0x54c,0);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,3,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 put(raw+0x2f4,0x10900);put(raw+0x5e8,29);put(raw+0x15f4,0x10);raw[0x1684]=1;
 for(unsigned i=0;i<2;i++){
  put(raw+0x1660+i*4,0x17);put(raw+0x1668+i*4,5);put(raw+0x1670+i*4,0x2a);put(raw+0x1678+i*4,0);
 }
 put(raw+0x1680,0xa000a);
 C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
 put(p+0x54c,0);put(give->bytes+0x44,0x2a000a);put(give->bytes+0x4c,5);
 C(!gh_hitarea_object_set_active_001fd668(give,1,&pc)&&!gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_hitarea_frame ledger={0};
 C(!gh_frame_counter_advance(work)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 C(word(take.bytes+0x44)==0x2a000a&&word(take.bytes+0x4c)==5);
 static const struct {unsigned row,action,flags,active,mirror;float time,step;} bursts[]={
  {0x138,0x11600,0x9c1,0,0,39.600010f,1.2f},
  {0x150,0x11500,0x880,0,1,16.499996f,1.5f},
  {0x12c,0x11500,0x840,1,0,9.999995f,1.249999f},
  {0x1b8,0x14200,0,1,0,38.f,1.f}
 };
 for(unsigned k=0;k<sizeof(bursts)/sizeof(*bursts);k++){
  const unsigned at=bursts[k].row,on=bursts[k].active,mirror=bursts[k].mirror;
  init->heat[0x10]=(uint8_t)on;put(raw+0x2f4,on?0x10800:0x10900);
  put(p+0x2f4,bursts[k].action);put(p+0x548,0x00fa0142);put(p+0x54c,0);
  put(p+0x570,0xffff);p[0x17c3]=(uint8_t)mirror;put(p+0x5a8,0x3f800000);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call bind={0};release=(turn_release_probe){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+at),word(r.bytes+at+(at==0x1b8?4:8)),
    0,at==0x1b8?5:10,2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x16d0,at==0x138?0x24300002:0x24200002);put(p+0x16d4,at==0x12c||at==0x150?0x08000400:0x08000000);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  put(p+0x5b4,0);memset(p+0x17ca,0,2);put(p+0x3ac,bursts[k].flags);
  put(p+0x17ac,274);put(p+0x17b4,12);
  m->sequence_time=bursts[k].time;
  m->sequence_window=m->step_dt=bursts[k].step;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+m->step_dt},4);
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!hit.phase&&word(p+0x548)>>16==250);
  m->original_call.candidate_offset-=4;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(rc)fprintf(stderr,"W4_HEAT row%X rc%d pc%X phase%u\n",at,rc,pc,hit.phase);
  C(!rc&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==0x101);
  C(word(p+0x17ac)==250&&word(p+0x17b4)==5&&word(p+0x548)>>16==245);
  C(gh_enemy_em27_critical_post(live.model)==(at==0x138));
  C(on?gh_enemy_em27_activation_take(enemy,p,&player):gh_enemy_heat_exhaustion_post(enemy,p,&player));
  put(p+0x17ac,249);C(!gh_enemy_em27_critical_post(live.model));
 }
 enemy->hitareas.units[0]=old;
 C(!gh_hitarea_shapes_abort_object(give,&pc)&&!gh_hitarea_object_release_empty_001fe278(give,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 init->random=before;memcpy(p,saved,actor->view.size);free(saved);
 put(rank,prior);put(init->enemies+0x514,manager);init->heat[0x10]=heat;
 *m=original_motion;live.model->motion_owner=old_owner;live.model->blend_globals=old_blend;
}

/* 21D194's alternate C1 keeps the 8E4 motion but emits a different
 * EST. An EST from the other sequence must not authenticate on retry. */
static void check_md3_strike(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,unsigned stamp)
{
 unsigned i=0;
 while(i<room->active[8]&&room->active[12+i*24+0x13]!=stamp)++i;
 C(i<room->active[8]);
 uint8_t *row=room->active+12+i*24;const uint8_t original=row[11];row[11]&=0x7f;
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call set={0};uint32_t pc=0,handle=0;
 C(!gh_enemy_ems_set_002952d0(owner,&set,(uint8_t)stamp,&actor,&pc)&&actor);
 row[11]=original;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original_motion=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 const gh_object_view r=enemy->entry.resource;uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 const gh_motion_ik_globals *old_blend=live.model->blend_globals;
 C(saved&&enemy->entry.initialize.model.occurrence==3&&word(p+0x564)==0x20f);
 memcpy(saved,p,actor->view.size);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt before=init->random;const uint32_t manager=word(init->enemies+0x514);
 uint8_t *rank=enemy->entry.b.save.bytes+0x1c;const uint32_t prior=word(rank);
 const uint8_t heat=init->heat[0x10];init->heat[0x10]=0;
 put(init->enemies+0x514,0);memcpy(rank,&(uint16_t){4000},2);
 put(p+0x54c,0);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x548,0x640064);
 put(p+0x250,word(p+0x250)&~0x8000u);put(raw+0x250,word(raw+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 gh_hitarea_object give[5],take,old=enemy->hitareas.units[0];
 gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,12,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 /* Real registered20F approach: the original plan selects its own
  * MOT/SEQ, production157C18 samples it, then213D34 issues the timed cue.
  * The hook suspends the actual request, not a constructed sound proof. */
 {
   uint8_t *snapshot = malloc(actor->view.size), *part_snapshot = malloc(live.model->part_count * 0x220);
   C(snapshot && part_snapshot);
   memcpy(snapshot, p, actor->view.size);
   const gh_actor_motion restore = *m;
   const gh_game_mt random = init->random;
   const turn_release_probe restore_release = release;
   for (unsigned j = 0; j < live.model->part_count; ++j)
     memcpy(part_snapshot + j * 0x220, live.model->parts[j].bytes, 0x220);
   put(p + 0x2f4, 0x600);
   p[0x17c3] = 0;
   put(p + 0x5f4, 0);
   put(p + 0x5f0, 90);
   put(p + 0x618, 0x42c80000);
   put(p + 0x5a8, 0x3f800000);
   put(p + 0x738, 0);
   put(p + 0x16d0, 0x04200002);
   put(p + 0x16d4, 0x08000000);
   memcpy(p + 0x16a0, player.alias_f0, 12);
   gh_enemy_approach_plan plan;
   C(!gh_enemy_approach_00213768(elf, elf_bytes, 0x20f, word(p + 0x16d4), &plan) && !plan.choose_sequence &&
     plan.row + 8 <= r.file_extent);
   approach_timed_probe probe = {.model = live.model, .program = (int16_t)(word(p + 0x424) + 6)};
   gh_actor_motion_bindings binding = mb;
   binding.sound = approach_timed_hook;
   binding.sound_context = &probe;
   *m = (gh_actor_motion){.b = binding, .bound = 1, .complete = 1};
   live.model->motion_owner = m;
   const float *saved_rate = enemy->b.canonical_rate;
   enemy->b.canonical_rate = NULL;
   gh_enemy202_move timed = {.stage = 10, .pending_ai_pc = 0x213710};
   const int entering = gh_enemy202_move_00208be0(&timed, enemy, &player, elf, elf_bytes);
   if (timed.frontier != 0x157c18 || probe.direct != 1)
     fprintf(stderr, "APPROACH entering%d pc%X stage%u direct%u active%d hp%X flags%X row%X\n", entering,
             timed.frontier, timed.substate67_stage, probe.direct, gh_enemy_actor_active(&enemy->entry),
             word(p + 0x548), word(p + 0x1644), plan.row);
   C(entering && timed.frontier == 0x157c18 && timed.substate67_stage == 75 && probe.direct == 1 &&
     m->motion.offset == word(r.bytes + plan.row) && m->sequence_offset == word(r.bytes + plan.row + 4) &&
     word(p + 0x5f4) >= 120 && word(p + 0x5f4) < 180);
   const float running = 1;
   enemy->b.canonical_rate = &running;
   put(p + 0x5f4, 0);
   const int rc = gh_enemy202_move_00208be0(&timed, enemy, &player, elf, elf_bytes);
   if (timed.frontier != 0x2cba48 || probe.direct != 2)
     fprintf(stderr, "MD3_TIMED status%d pc%X stage%u timer%u dep%X row%X active%u\n", rc, timed.frontier,
             timed.substate67_stage, word(p + 0x5f4), word(p + 0x564), plan.row,
             gh_enemy_actor_active(&enemy->entry));
   C(rc && timed.frontier == 0x2cba48 && probe.direct == 2 && word(p + 0x5f4) >= 120 &&
     word(p + 0x5f4) < 180);
   const gh_game_mt issued_mt = init->random;
   const gh_actor_motion issued = *m;
   uint8_t *paused = malloc(actor->view.size);
   C(paused);
   memcpy(paused, p, actor->view.size);
   const unsigned sequence_calls = probe.sequence;
   C(gh_enemy202_move_00208be0(&timed, enemy, &player, elf, elf_bytes) && timed.frontier == 0x2cba48 &&
     probe.direct == 3 && probe.sequence == sequence_calls && !memcmp(paused, p, actor->view.size) &&
     !memcmp(&issued, m, sizeof(issued)) && !memcmp(&issued_mt, &init->random, sizeof(issued_mt)));
   gh_enemy202_move bad = timed;
   probe.direct = 0;
   ++m->original_call.candidate_offset;
   C(gh_enemy202_move_00208be0(&bad, enemy, &player, elf, elf_bytes) && bad.frontier == 0x213710 &&
     !probe.direct && !memcmp(paused, p, actor->view.size) &&
     !memcmp(&issued_mt, &init->random, sizeof(issued_mt)));
   memcpy(p, snapshot, actor->view.size);
   *m = restore;
   live.model->motion_owner = m;
   for (unsigned j = 0; j < live.model->part_count; ++j)
     memcpy(live.model->parts[j].bytes, part_snapshot + j * 0x220, 0x220);
   enemy->b.canonical_rate = saved_rate;
   init->random = random;
   release = restore_release;
   free(paused);
   free(part_snapshot);
   free(snapshot);
 }
 /* Real MD3 MOT/SEQ pairs, both hands. 22B410 sets raw T1=0;
  * 2A85B0 calls 2A84A8 and sets the typed release_previous flag.
  * It then samples in the same frame. Pausing before the sample must not
  * repeat steering. A bad held handle must not advance the clip twice. */
 const float *rate=enemy->b.canonical_rate;
 for(unsigned phase=0;phase<=4;phase+=2)for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,actor->view.size);init->random=before;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,(phase<<16)|0x3600);p[0x17c3]=(uint8_t)mirror;
  put(p+0x548,13u<<16|37u);put(p+0x104,0);put(p+0x5a8,0x3f800000);
  put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);put(p+0x5fc,1);
  put(p+0x570,0xffff);put(p+0x6e4,0);put(p+0x6e8,0);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
  memcpy(p+0x16a0,(float[]){1002,0,1001},12);
  const unsigned at=0xddc+phase*4;
  gh_enemy202_move held={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x22b358};
  enemy->b.canonical_rate=NULL;
  uint32_t yaw=0;
  for(unsigned retry=0;retry<2;retry++){
   int rc=gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes);
   if(held.frontier!=0x157c18)fprintf(stderr,"MD3_HELD phase%u mirror%u pc%X rc%d stage%u\n",
     phase,mirror,held.frontier,rc,held.substate67_stage);
   C(rc&&held.frontier==0x157c18&&p[0x2f6]==phase+1&&p[0x186a]==2&&word(p+0x5fc)==!!phase);
   C(m->original_call.complete&&m->original_call.release_previous&&
     held.substate67_motion.complete&&held.substate67_motion.release_previous&&
     !m->start_frame_bits&&m->flags==2*mirror&&
     m->motion.offset==word(r.bytes+at)&&m->sequence_offset==word(r.bytes+at+4)&&m->blend_frames==3);
   C(word(p+0x16dc)==100&&word(p+0x16e0)==150&&(word(p+0x16d4)&0x400)&&
     !!(word(p+0x16d0)&0x400)==!!phase&&!memcmp(&init->random,&before,sizeof(before)));
   if(retry)C(yaw==word(p+0x104));
   yaw=word(p+0x104);
  }
  enemy->b.canonical_rate=rate;
  gh_enemy202_move stale={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x22b358};
  /* Keep the negative: a forged non-releasing receipt cannot resume the
   * released C1. Repeated rejection must not steer, sample or consume MT. */
  const uint32_t rejected_sample=word(p+0x430),rejected_phase=p[0x2f6];
  m->original_call.release_previous=0;
  for(unsigned reject_retry=0;reject_retry<2;reject_retry++)
   C(gh_enemy202_move_00208be0(&stale,enemy,&player,elf,elf_bytes)&&stale.frontier==0x22b430&&
     word(p+0x104)==yaw&&word(p+0x430)==rejected_sample&&p[0x2f6]==rejected_phase&&
     !memcmp(&init->random,&before,sizeof(before)));
  m->original_call.release_previous=1;
  put(p+0x6e4+4*mirror,0x80000001u);
  memcpy(p+0x618,&(float){phase==2?(mirror?2.25f:2.f):(mirror?6.25f:7.f)},4);
  const unsigned next=phase==0?1:mirror?phase+1:phase==2?4:2;
  uint32_t sample=0;
  for(unsigned retry=0;retry<2;retry++){
   int rc=gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes);
   if(held.frontier!=0x1b1a80)fprintf(stderr,"MD3_FUSE phase%u mirror%u pc%X rc%d stage%u\n",
     phase,mirror,held.frontier,rc,held.substate67_stage);
   C(rc&&held.frontier==0x1b1a80&&p[0x2f6]==next&&!memcmp(&init->random,&before,sizeof(before)));
   if(retry)C(sample==word(p+0x430));
   sample=word(p+0x430);
  }
  if(phase==2&&!mirror){
   /* Stop after the first fuse, then between the two 26A938 calls.
    * Retrying either point must leave the completed side untouched. */
   gh_room_pools *pools=enemy->entry.b.pools;
   gh_om_factory factory={.bindings={.pools=pools,.work=work}};
   gh_om364_state *state=calloc(2,sizeof(*state));C(state);
   gh_om_object objects[2]={0};uint8_t data[2][0x680]={0};
   const uint32_t scale=word(init->enemies+0x548);
   const float one=1;enemy->b.canonical_rate=&one;put(init->enemies+0x548,0x3f800000);
   held.projectile_factory=&factory;
   for(unsigned hand=0;hand<2;hand++){
    gh_om_object *o=objects+hand;
    o->runtime_kind=0x364;o->registered=o->runtime_created=1;
    o->view=(gh_title_player_view){.bytes=data[hand],.size=0x680,.original_vtable214=0x4282f0};
    o->initialization=&state[hand].common;
    state[hand].parent=live.model;state[hand].parent_handle=handle;
    put(data[hand]+0x600,handle);put(data[hand]+0x604,10);
    put(data[hand]+0x630,hand?0x3f000000:0x40000000);
    C(!gh_room_object_register(pools,o,&factory,GH_ROOM_OBJECT_OM,9,&o->handle));
    put(p+0x6e4+hand*4,o->handle);
   }
   /* A valid object in the wrong hand cannot consume the second fuse. */
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes)&&held.frontier==0x1b1a80&&
      word(data[0]+0x630)==0x3f800000&&word(data[1]+0x630)==0x3f000000&&
      !memcmp(&init->random,&before,sizeof(before))&&sample==word(p+0x430));
   }
   put(data[1]+0x604,16);
   C(gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes)&&held.frontier==0x1b1760&&
     word(data[0]+0x630)==0x3f800000&&word(data[1]+0x630)==0xbf000000&&
     !memcmp(&init->random,&before,sizeof(before)));
   gh_game_mt expected=before;uint32_t draw;
   for(unsigned hand=0;hand<2;hand++){
    state[hand].fuse_sound_submitted=data[hand][0x667]=1;
    for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
    int rc=gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes);
    if(!hand){
     C(rc&&held.frontier==0x1b1760&&word(p+0x6e8)==objects[1].handle);
     C(gh_enemy202_move_00208be0(&held,enemy,&player,elf,elf_bytes)&&held.frontier==0x1b1760);
    }
    C(!word(p+0x6e4+hand*4)&&!state[hand].parent&&!state[hand].parent_handle&&
      !word(data[hand]+0x600)&&word(data[hand]+0x630)==(hand?0xbf000000u:0x3f800000u)&&
      !memcmp(&init->random,&expected,sizeof(expected)));
   }
   for(unsigned j=0;j<2;j++)C(!gh_room_object_unregister(pools,objects[j].handle,&factory));
   put(init->enemies+0x548,scale);enemy->b.canonical_rate=rate;free(state);
  }
 }
 /* Interruption of either original attack and both subsequent hurt
  * directions. Compare a living and a lethal retake in each clip. */
 static const struct {
  unsigned row,action,blend,release,hp,mask;
 } clips[]={
  {0x104c,0x66300,3,1,37,0}, {0x104c,0x66300,3,1,13,0xc000}, {0xd40,0x1000800,5,1,37,0},
  {0xfec,0x4b00,10,1,37,0},  {0xd10,0x1300,10,1,37,0},
  {0x784,0x101,2,1,25,0},    {0x78c,0x101,2,1,25,0}, {0x540,0x20101,2,1,25,0},
  {0x784,0x101,2,1,1,0},     {0x78c,0x101,2,1,1,0},  {0x540,0x20101,2,1,1,0},
  {0xefc,0x701,5,1,0,4},     {0xd18,0,10,1,13,0},
  {0xd10,0x1001300,10,1,13,0}, {0xd30,0x800,5,1,37,0},
  {0xd28,0x800,5,1,37,0},     {0xd48,0x1000800,5,1,13,0},
  {0xdc4,0x3400,3,1,37,0},     {0xdd0,0x1003400,3,1,37,0},
  {0x103c,0x26300,3,1,37,0}, {0xd10,0x1300,10,1,25,0},
  {0xd08,0x1000a00,3,1,13,0},         {0x1044,0x46300,3,1,37,0},
  {0xfec,0x4b00,10,1,37,0x900}, {0xfec,0x4b00,10,1,25,0x900},
  {0xfec,0x4b00,10,1,37,0x920},
  {0xf64,0x102,5,1,0,8},     {0xf6c,0x102,5,1,0,0x208},
  {0xde4,0x23600,3,1,13,0},   {0xdec,0x43600,3,1,13,0}, {0x103c,0x26300,3,1,13,0},
 };
 for(unsigned k=0;k<sizeof(clips)/sizeof(*clips);k++)for(unsigned mirror=0;mirror<2;mirror++){
  const unsigned at=clips[k].row,hp=clips[k].hp;
  const int turn=at==0xd40||at==0xd30||at==0xd28||at==0xd48,grab=at==0xfec&&!clips[k].mask,rear=at==0x540,escape=at==0xd10;
  const int airborne=at==0xefc,idle=at==0xd18;
  const int retake=clips[k].blend==2,landed=!hp&&!airborne,lethal=hp<=12;
  const int windup=at==0xfec&&!grab,ended=at==0xd08||at==0xdd0,critical=windup&&hp==37;
  const int rising=windup&&clips[k].mask==0x920;
  const unsigned debit=critical?24:12,remaining=lethal?0:hp-debit,reaction=airborne?0x10701:0x701;
  memcpy(p,saved,actor->view.size);init->random=before;
  put(p+0x250,word(p+0x250)&~0x8000u);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,clips[k].action);p[0x17c3]=(uint8_t)mirror;
  put(p+0x104,0);put(p+0x570,0xffff);put(p+0x5a8,0x3f800000);
  if(landed){
   put(p+0x548,37);put(p+0x17ac,1);put(p+0x17b4,12);put(p+0x3ac,clips[k].mask);
  }
  gh_actor_motion_call bind={0};release=(turn_release_probe){0};
  const unsigned row_id=airborne&&mirror?0xf04:at;
  int opened=gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row_id),word(r.bytes+row_id+(at==0xdc4?8:4)),
    0,clips[k].blend,2*mirror+((rear||at==0xd08)?0x40:0),clips[k].release);
  if(!opened)opened=gh_actor_motion_call_step_002a8578(&bind);
  if(opened)fprintf(stderr,"MD3_BIND k%u mirror%u rc%d pc%X stage%u detail%u\n",k,mirror,opened,bind.frontier,bind.stage,m->detail);
  C(!opened&&bind.complete);
  if(idle)put(p+0x2f4,0x1001300);
  else if(ended){p[0x436]=1;put(p+0x2f4,0);}
  else if(escape&&hp==25)put(p+0x2f4,0x1000800);
  else if(at==0x103c&&hp==37)p[0x2f6]=4;
  else ++p[0x2f6];
  put(p+0x548,hp<<16|37u);put(p+0x17ac,landed?1:retake?hp+12:0);put(p+0x17b4,retake||!hp?12:0);
  /* A lethal OM364 blast left 13/50 before the new Take. */
  if(at==0xf64&&mirror){put(p+0x17ac,13);put(p+0x17b4,50);}
  put(p+0x16d0,airborne?0x24201002:(escape||idle||at==0xde4||at==0xdec)?0x24200402:grab?0x24200202:0x24200002);
  put(p+0x16d4,(grab||windup)?0x08000400:turn?(at==0xd48?1:0x08000001):escape&&hp==13?0:escape&&hp==25?1:0x08000000);
  put(p+0x54c,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);put(p+0x5b4,0);
  put(p+0x16e8,0);put(p+0x16ec,0);p[0x17ca]=p[0x17cb]=0;put(p+0x3ac,clips[k].mask);
  p[0x17bc]=p[0x17bb]=p[0x17ba]=p[0x17b9]=0;p[0x17bd]=2;
  if(windup&&!critical)p[0x17ca]=1;
  m->sequence_time=at==0x104c&&clips[k].mask?32:ended?m->motion.frames-1:rising?57:windup?44:at==0xdc4?69:(retake||airborne)?2:(grab||idle)?0:turn?9:10;m->sequence_window=m->step_dt=turn?1.5f:2.f;
  if(windup)m->sequence_window=m->step_dt=1;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+m->step_dt},4);
  if(grab){
   for(unsigned tail_end=0;tail_end<2;tail_end++)for(unsigned valid=0;valid<2;valid++){
    if(tail_end){
     put(p+0x2f4,0);put(p+0x3ac,8);p[0x436]=1;
     m->sequence_time=101;m->sequence_window=m->step_dt=1;
     memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){102},4);
    }
    gh_enemy202_move tail={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x234d30,.substate67_stage=180};
    m->original_call.release_previous=valid;
    int rc=gh_enemy202_move_00208be0(&tail,enemy,&player,elf,elf_bytes);
    if(tail.frontier!=(valid?0x26ef60u:0x26f1d8u))fprintf(stderr,"MD3_GRAB valid%u rc%d pc%X\n",valid,rc,tail.frontier);
    C(rc&&tail.frontier==(valid?0x26ef60u:0x26f1d8u)&&!memcmp(&init->random,&before,sizeof(before)));
   }
   continue;
  }
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset+=4;
  C(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x20a178&&!hit.phase&&
     word(p+0x548)>>16==hp&&!memcmp(&init->random,&before,sizeof(before)));
  m->original_call.candidate_offset-=4;
  if(retake||(at==0xf64&&mirror)){
   put(p+0x17ac,hp);
   C(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x20a178&&!hit.phase&&
     word(p+0x548)>>16==hp&&!memcmp(&init->random,&before,sizeof(before)));
   put(p+0x17ac,retake?hp+12:13);
  }
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(rc)fprintf(stderr,"MD3_STRIKE row%X mirror%u rc%d pc%X phase%u\n",at,mirror,rc,pc,hit.phase);
  C(!rc&&hit.phase==5&&hit.reacted&&hit.effect==0x12);
  rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  C(!rc&&word(p+0x2f4)==reaction);
  C(word(p+0x17ac)==hp&&word(p+0x17b4)==debit&&word(p+0x548)>>16==remaining);
  gh_game_mt expected=before;uint32_t draw;
  /* Even at zero HP the grounded rank-five counter consumes two draws.
   * The cleared snapshot prevents restoring life or adding pressure. */
  if(landed)for(unsigned j=0;j<2;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(word(p+0x16e8)==(hp?20u:0u)&&!memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call.release_previous=!clips[k].release;
  C(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&!word(p+0x5b4)&&
    !memcmp(&init->random,&expected,sizeof(expected)));
  m->original_call.release_previous=clips[k].release;
  C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(p+0x5b4)==(critical?3u:1u)*(15u<<(draw&1u))&&!memcmp(&init->random,&expected,sizeof(expected)));
  for(unsigned j=0;j<3;j++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  if(lethal){
   C(gh_enemy202_is_r101_em0f_defeat(&actor->view));
   put(p+0x17ac,13);C(!gh_enemy202_is_r101_em0f_defeat(&actor->view));put(p+0x17ac,hp);
  }else C(!gh_enemy202_is_r101_em0f_defeat(&actor->view));
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&
    hit.impact.bank==0x58&&hit.impact.index==(critical?(init->enemies[0x538]?0:0x12):0x10)&&hit.impact.heat_after_critical==critical);
  C(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&word(p+0x548)>>16==remaining&&
    !memcmp(&init->random,&expected,sizeof(expected)));
  /* An interrupted release has already invalidated the old invocation.
   * Retry the same C1 and reject a different resource or motion pair
   * before any additional release, damage or random draw. */
  if(rising||(at==0x104c&&!clips[k].mask)||(at==0x540&&hp==25)||(at==0x784&&hp==1)){
   /* 20BF38 takes the knockdown even on a light standing hit. */
   const unsigned reason = 0x253de8, target = mirror ? 0xf04 : 0xefc;
   put(p+0x16d0,word(p+0x16d0)|0x1000u);
   put(p+0x570,321);put(p+0x574,2);release=(turn_release_probe){.pause=1};
   gh_enemy202_move resume={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=reason,
     .state1_phase=7,.reaction_resource_offset=target};
   gh_actor_motion_call *c=&resume.substate67_motion;
   for(unsigned n=0;n<2;n++){
    rc=gh_enemy202_move_00208be0(&resume,enemy,&player,elf,elf_bytes);
    if(resume.frontier!=0x306200)fprintf(stderr,"MD3_RELEASE %X %u pc%X rc%d phase%u\n",target,n,resume.frontier,rc,resume.state1_phase);
    C(rc&&resume.frontier==0x306200&&release.sentinel_calls==n+1&&!m->original_call.complete&&
      c->active&&!c->complete&&c->motion_offset==word(r.bytes+target)&&
      c->candidate_offset==word(r.bytes+target+4)&&c->release_previous&&
      c->flags==2u*mirror&&c->blend_frames==5);
    if(!n){
     const gh_actor_motion_call valid=*c;
     for(unsigned bad=0;bad<11;bad++){
      switch(bad){
       case 0:c->candidate_offset+=4;break;
       case 1:c->motion_offset+=4;break;
       case 2:c->next.resource_bytes--;break;
       case 3:c->flags^=2;break;
       case 4:c->blend_frames++;break;
       case 5:c->release_previous=0;break;
       case 6:c->next.model=NULL;break;
       case 7:c->next.work=NULL;break;
       case 8:c->next.resource++;break;
       case 9:c->start_frame_bits=0x3f800000;break;
       default:resume.reaction_resource_offset+=8;break;
      }
      rc=gh_enemy202_move_00208be0(&resume,enemy,&player,elf,elf_bytes);
      C(rc&&resume.frontier==reason&&release.sentinel_calls==1&&
        !memcmp(&init->random,&expected,sizeof(expected))&&word(p+0x548)>>16==remaining);
      *c=valid;resume.reaction_resource_offset=target;
     }
    }
   }
   release.pause=0;
   (void)gh_enemy202_move_00208be0(&resume,enemy,&player,elf,elf_bytes);
   C(c->complete&&release.sentinel_calls==3&&m->original_call.complete&&m->original_call.release_previous&&
     m->original_call.motion_offset==word(r.bytes+target)&&m->original_call.candidate_offset==word(r.bytes+target+4)&&
     word(p+0x548)>>16==remaining);
  }
 }
 /* Actual SetEm EM02/MD3 owner; equal-sized foreign sources stay rejected. */
 memcpy(p, saved, actor->view.size);
 *m = (gh_actor_motion){.b = mb};
 live.model->motion_owner = m;
 put(p + 0x548, 37);
 put(p + 0x17ac, 1);
 put(p + 0x17b4, 3);
 put(p + 0x6ec, 0);
 put(p + 0x16d0, 0x24200002);
 put(p + 0x16d4, 0x08000000);
 p[0x17c3] = 0;
 C(gh_r101_md3_square_death_resource(&m->b));
 const gh_actor_motion_bindings valid_source = m->b;
 m->b.resource++;
 C(!gh_r101_md3_square_death_resource(&m->b));
 m->b = valid_source;
 m->b.resource_bytes--;
 C(!gh_r101_md3_square_death_resource(&m->b));
 m->b = valid_source;
 const uint16_t original_dependency = enemy->entry.request.dependency_kind;
 enemy->entry.request.dependency_kind = 0x200;
 C(!gh_r101_md3_square_death_resource(&m->b));
 enemy->entry.request.dependency_kind = original_dependency;
 const unsigned original_occurrence = enemy->entry.initialize.model.occurrence;
 enemy->entry.initialize.model.occurrence = 2;
 C(!gh_r101_md3_square_death_resource(&m->b));
 enemy->entry.initialize.model.occurrence = original_occurrence;
 put(p + 0x17b4, 4);
 C(!gh_r101_md3_square_death_resource(&m->b));
 put(p + 0x17b4, 3);
 C(gh_r101_md3_square_death_resource(&m->b));
 enemy->hitareas.units[0]=old;
 for(unsigned j=0;j<5;j++)C(!gh_hitarea_shapes_abort_object(give+j,&pc)&&
    !gh_hitarea_object_release_empty_001fe278(give+j,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 init->random=before;memcpy(p,saved,actor->view.size);free(saved);
 put(rank,prior);put(init->enemies+0x514,manager);init->heat[0x10]=heat;
 *m=original_motion;live.model->motion_owner=old_owner;live.model->blend_globals=old_blend;
}

/* Both activation and exhaustion can cross 26ECD0 during an issued
 * strike. Pause the first voice, then resume and repeat the finished call. */
static void check_wave_pressure_retry(gh_enemy_actor *enemy, const gh_title_player_view *player,
                                      const gh_game_mt *expected)
{
  gh_actor_motion *m = &enemy->motion.motion;
  const gh_actor_motion_bindings saved = m->b;
  const uint8_t *p = enemy->entry.object.view.bytes;
  const unsigned hp = word(p + 0x548) >> 16;
  const gh_game_mt *mt = &enemy->entry.b.init->random;
  stamp9_6b_sound_probe voices = {.pause = 1};
  m->b.sound = stamp9_6b_record_sound;
  m->b.sound_context = &voices;
  gh_enemy202_hit_call hit = {0};
  uint32_t pc = 0;
  C(hp > 5 && word(p + 0x16e8) == 196);
  C(gh_enemy202_hit_0020a178(&hit, enemy, player, 5, &pc) && pc == 0x2cba48 && voices.calls == 1 &&
    !voices.bank && voices.program == 0xf7 && word(p + 0x17ac) == hp && word(p + 0x17b4) == 5 &&
    (word(p + 0x548) >> 16) == hp - 5 && word(p + 0x16e8) == 201);
  voices.pause = 0;
  for (unsigned repeat = 0; repeat < 2; repeat++)
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 5, &pc) && !pc && hit.phase == 5 && hit.reacted &&
      voices.calls == 3 && voices.bank == 1 && (unsigned)voices.program == word(p + 0x424) + 0x14 &&
      word(p + 0x2f4) == 0x101 && word(p + 0x17ac) == hp && (word(p + 0x548) >> 16) == hp - 5 &&
      !word(p + 0x16e8) && word(p + 0x16ec) == 300 && !memcmp(mt, expected, sizeof(*expected)));
  m->b.sound = saved.sound;
  m->b.sound_context = saved.sound_context;
}

static void check_north_timed_strike(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,unsigned stamp)
{
 unsigned i=0;
 while(i<room->active[8]&&room->active[12+i*24+0x13]!=stamp)++i;
 C(i<room->active[8]);
 uint8_t *row=room->active+12+i*24;const uint8_t original=row[11];row[11]&=0x7f;
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call set={0};uint32_t pc=0,handle=0;
 C(!gh_enemy_ems_set_002952d0(owner,&set,(uint8_t)stamp,&actor,&pc)&&actor);
 row[11]=original;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original_motion=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 const gh_object_view r=enemy->entry.resource;uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 const gh_motion_ik_globals *old_blend=live.model->blend_globals;
 C(saved&&enemy->entry.initialize.model.occurrence==2&&word(p+0x564)==0x20a);
 memcpy(saved,p,actor->view.size);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt expected=init->random;
 C(enemy->entry.request.entry_number==stamp&&word(p+0x564)==0x20a);
 if(stamp==7){
  /* REL0528 sets the card after the real EMS call. */
  put(p+0x560,0x3e3);put(saved+0x560,0x3e3);
 }
 /* 21D0A0 issues either SEQ on 930. The 37.5 sample owns Give37
  * even when +430 has advanced to 39 or the player rank changes. */
 for(unsigned alt=0;alt<2;alt++)for(unsigned side=0;side<2;side++){
  memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x11500);p[0x17c3]=(uint8_t)side;
  gh_actor_motion_call far={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&far,m,&mb,word(r.bytes+0x930),
    word(r.bytes+(alt?0x938:0x934)),0,10,2*side,1)&&!gh_actor_motion_call_step_002a8578(&far)&&far.complete);
  put(p+0x1870,12);put(p+0x1874,15);put(p+0x1878,0x37);put(p+0x187c,UINT32_MAX);put(p+0x1880,0);
  put(p+0x114,0x3f800000);put(p+0x76c,0x3f800000);put(p+0x16ec,0);
  put(p+0x3ac,0x901);put(p+0x430,0x421c0000);m->sequence_window=1.5f;
  gh_enemy202_move area={.enemy=enemy,.pending_ai_pc=0x21a538,
    .runtime={&enemy->entry,&enemy->b,&enemy->nodes,&enemy->hitareas,m,&enemy->timers}};
  for(unsigned fault=0;fault<5;fault++){
   m->sequence_time=fault==0?36:37.5f;memcpy(p+0x41c,&m->sequence_time,4);
   if(fault==1)m->original_call.candidate_offset+=4;
   if(fault==2)++enemy->entry.resource.source.generation;
   if(fault==3)p[0x17c3]^=1;
   const int result=gh_enemy_attack_area_00260b30(&area);
   if(fault==1)m->original_call.candidate_offset-=4;
   if(fault==2)--enemy->entry.resource.source.generation;
   if(fault==3)p[0x17c3]^=1;
   if(fault<4)C(result&&area.frontier==0x260b30);
   else C(!result&&word(enemy->hitareas.units[4].bytes+0x4c)==15&&
          word(enemy->hitareas.units[4].bytes+0x44)>>16==0x37);
   C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 /* Independent evidence for both issued columns, including frame-one sweeps. */
 const struct {
   unsigned row, member[2], frames, frame, flags;
 } trails[] = {
     {0x8e4, {0x20, 0x24}, 77, 0, 7}, {0x8cc, {0x1e, 0x22}, 61, 0, 7}, {0x8d8, {0x1d, 0x26}, 91, 1, 3}};
 for (unsigned i = 0; i < 3; i++)
   for (unsigned alt = 0; alt < 2; alt++)
     for (unsigned side = 0; side < 2; side++) {
       memcpy(p, saved, actor->view.size);
       *m = (gh_actor_motion){.b = mb, .bound = 1, .complete = 1};
       live.model->motion_owner = m;
       put(p + 0x2f4, 0x11500);
       p[0x17c3] = (uint8_t)side;
       put(p + 0x114, 0x3f800000);
       gh_actor_motion_call bind = {0};
       const unsigned row_id = trails[i].row;
       C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &mb, word(r.bytes + row_id),
                                                        word(r.bytes + row_id + (alt ? 8 : 4)), 0, 10,
                                                        2 * side, 1) &&
         !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
       const unsigned member = trails[i].member[alt];
       const uint8_t *seq = r.bytes + m->sequence_offset, *record = seq + (word(seq + 0x14) & 0xffffu);
       C(m->motion.frames == trails[i].frames && word(seq + 0x14) >> 16 == 1 &&
         word(record + 4) == (0x58000000u | trails[i].frame) &&
         word(record + 8) == ((trails[i].flags << 16) | 0xff00u | member) &&
         gh_effect_registered_md2_attack_record(live.model, &actor->view, 0) == record &&
         gh_effect_registered_md2_attack_record(live.model, &actor->view, row_id) == record &&
         !gh_effect_registered_md2_attack_record(live.model, &actor->view, trails[(i + 1) % 3].row));
       ++enemy->entry.resource.source.generation;
       C(!gh_effect_registered_md2_attack_record(live.model, &actor->view, 0));
       --enemy->entry.resource.source.generation;
       gh_effect_create_call call = {0};
       gh_effect_create_request req = {
           .actor = &actor->view, .bank = 0x58, .selector = -1, .index = trails[i].member[!alt]};
       C(gh_effect_create_actor_sequence_model_0014fb48(&call, &req, word(p + 0x114), live.model) ==
         GH_EFFECT_UNSUPPORTED);
       req.index = member;
       p[0x17c3] ^= 1;
       C(!gh_effect_registered_md2_attack_record(live.model, &actor->view, 0) &&
         gh_effect_create_actor_sequence_model_0014fb48(&call, &req, word(p + 0x114), live.model) ==
             GH_EFFECT_UNSUPPORTED);
       p[0x17c3] ^= 1;
       m->original_call.release_previous = 0;
       C(!gh_effect_registered_md2_attack_record(live.model, &actor->view, 0) &&
         gh_effect_create_actor_sequence_model_0014fb48(&call, &req, word(p + 0x114), live.model) ==
             GH_EFFECT_UNSUPPORTED);
       m->original_call.release_previous = 1;
       C(!gh_effect_create_actor_sequence_model_0014fb48(&call, &req, word(p + 0x114), live.model) &&
         call.active && call.configuration_model == live.model && call.request.index == member &&
         !memcmp(&init->random, &expected, sizeof(expected)));
     }
 if(stamp==33){
  memcpy(p,saved,actor->view.size);*m=original_motion;live.model->motion_owner=old_owner;
  live.model->blend_globals=old_blend;
  north_guard_retakes(live,work,init,elf,elf_bytes);
  C(gh_enemy_entry_model_is_r101_slide_owner(live.model)&&!gh_enemy_entry_model_is_md2_grab_lender(live.model));
  for(unsigned j=0;j<4;j++){
   uint8_t *field=p+(unsigned[]){0x560,0x6ec,0x1644,0x1650}[j];
   *field^=1;C(!gh_enemy_entry_model_is_r101_slide_owner(live.model));*field^=1;
  }
  /* A Heat kick can interrupt 8E4 before its SEQ100 interval or
   * catch the released C5C grab. Both still own their alternate SEQ. */
  gh_hitarea_object *body=&enemy->hitareas.units[0];
  uint8_t packet[0x64],raw[GH_TITLE_PLAYER_BYTES]={0};
  gh_title_player_view player={0};
  C(body->bytes&&body->size>=sizeof(packet)&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
  memcpy(packet,body->bytes,sizeof(packet));
  gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*prior=*source;
  const uint8_t old_heat=init->heat[0x10];init->heat[0x10]=1;
  *source=&player;memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x15f4,0x530);
  put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);
  put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
  for(unsigned grab=0;grab<2;grab++){
   memcpy(p,saved,actor->view.size);release=(turn_release_probe){0};
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   const unsigned at=grab?0xc5c:0x8e4;
   put(p+0x2f4,grab?0x14b00:0x11500);p[0x17c3]=0;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+at),word(r.bytes+at+8),
      0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x2f4,0x101);put(p+0x548,124u<<16|148u);put(p+0x17ac,148);put(p+0x17b4,12);
   put(p+0x16d0,0x24200002);put(p+0x16d4,grab?0x08000000:0x08000400);
   m->sequence_time=grab?52.499996f:9.999995f;m->sequence_window=grab?1.5f:1.25f;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+m->sequence_window},4);
   put(p+0x3ac,grab?0:0x8800);
   C(gh_enemy_md2_heat_reaction(enemy,&player));
   for(unsigned fault=0;fault<6;fault++){
    uint8_t *field=fault==0?body->bytes+0x4c:fault==1?p+0x3ac:fault==2?p+0x17ac:
      fault==3?p+0x1650:fault==4?init->heat+0x10:p+0x17c3;
    *field^=1;C(!gh_enemy_md2_heat_reaction(enemy,&player));*field^=1;
   }
   m->original_call.candidate_offset++;
   C(!gh_enemy_md2_heat_reaction(enemy,&player)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* The same actor receives 1142E0 after the last Heat kick.
   * 20A5E4 now retains five and the rank-five pressure increments once. */
  uint8_t old_heat_data[sizeof(init->heat)];memcpy(old_heat_data,init->heat,sizeof(old_heat_data));
  north_activation_packet(raw,body);put(raw+0x2f4,0x10900);init->heat[0x10]=0;
  for(unsigned fault=0;fault<7;fault++){
   memcpy(p,saved,actor->view.size);release=(turn_release_probe){0};
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,0x11500);p[0x17c3]=0;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x8e4),word(r.bytes+0x8ec),
     0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x548,124u<<16|148u);put(p+0x17ac,fault==2?147:148);put(p+0x17b4,12);
   put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000400);put(p+0x54c,0);
   put(p+0x16e8,fault==3?196:100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
   p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,fault==4?0x8800:0);
   m->sequence_time=46.24999f;m->sequence_window=1.25f;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1.25f},4);
   if(fault==1)m->original_call.candidate_offset++;
   if(fault==5)p[0x17c3]=1;
   if(fault==6)raw[0x1684]=0;
   if(fault==3){check_wave_pressure_retry(enemy,&player,&expected);continue;}
   gh_enemy202_hit_call hit={0};pc=0;
   const int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
   if(!!rc!=!!fault)fprintf(stderr,"MD2 exhaustion bad%u pc%X phase%u hp%u state%X\n",
     fault,pc,hit.phase,word(p+0x548)>>16,word(p+0x2f4));
   if(fault)C(rc&&!hit.phase&&word(p+0x548)>>16==124&&word(p+0x16e8)==100);
   else{
    C(!rc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&gh_enemy_heat_exhaustion_post(enemy,p,&player));
    C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&word(p+0x17ac)==124&&
      word(p+0x548)>>16==119&&word(p+0x17b4)==5&&word(p+0x16e8)==105);
    put(p+0x16d4,0x08000000);C(gh_enemy_heat_exhaustion_post(enemy,p,&player));
   }
   C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
  memcpy(init->heat,old_heat_data,sizeof(old_heat_data));
  init->heat[0x10]=old_heat;*source=prior;memcpy(body->bytes,packet,sizeof(packet));
  memcpy(p,saved,actor->view.size);free(saved);*m=original_motion;live.model->motion_owner=old_owner;
  live.model->blend_globals=old_blend;
  puts("PASS R101 side MD2 8E4, 8CC and 8D8 trails with authenticated stamp and resource");
  return;
 }
 if(stamp==7){
  C(word(p+0x560)==0x3e3);
  C(gh_enemy_entry_model_is_md2_grab_lender(live.model));
  enemy->entry.request.flags=0;C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));
  enemy->entry.request.flags=0x08000000u;
  put(p+0x1644,0);C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));put(p+0x1644,0x08000000u);
  p[0x1650]=0;C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));p[0x1650]=1;
  C(gh_enemy_entry_model_is_md2_grab_lender(live.model));
  memcpy(p,saved,actor->view.size);free(saved);*m=original_motion;live.model->motion_owner=old_owner;
  live.model->blend_globals=old_blend;
  puts("PASS R101 MD2 card carrier with both 8E4 sequences and alternate 8CC and 8D8");
  return;
 }
 memcpy(p,saved,actor->view.size);*m=original_motion;live.model->motion_owner=old_owner;
 /* 11BAF8 borrows C88 through this live EMS entry. The lender must
  * retain the room appearance, model occurrence and published handle. */
 C(gh_enemy_entry_model_is_md2_grab_lender(live.model));
 p[0x1650]^=1;C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));p[0x1650]^=1;
 put(p+0x6ec,1);C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));put(p+0x6ec,0);
 const uint32_t saved_handle=enemy->entry.handle;
 enemy->entry.handle=0;C(!gh_enemy_entry_model_is_md2_grab_lender(live.model));
 enemy->entry.handle=saved_handle;C(gh_enemy_entry_model_is_md2_grab_lender(live.model));
 /* 254414 uses the latest debit, and 2740D8 selects the mirror once. */
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x548,0x640064);
 uint8_t *score=enemy->entry.b.save.bytes+0x1c;const uint32_t old_score=word(score);
 memcpy(score,&(uint16_t){4000},2);
 for(unsigned power=12;power<=24;power+=12)
 for(unsigned side=0;side<2;side++)for(unsigned bad=0;bad<5;bad++){
  init->random=expected;
  memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x1401);p[0x17c3]=(uint8_t)side;
  gh_actor_motion_call bind={0};
  /* A real completed bind with opposite flags must fail before the roll. */
  const unsigned fall=side?0xac4:0xabc;
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+fall),
    word(r.bytes+fall+4),0,5,2*(side^(bad==3)),1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(112u<<16)|148u);put(p+0x17ac,bad==0?148:112+power);put(p+0x17b4,power);
  put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x5f0,0);put(p+0x17cc,0);
  put(p+0x3ac,0x20c);put(p+0x41c,0x41400000);put(p+0x430,0x41500000);m->sequence_time=bad==1?11:12;
  if(bad==2)m->original_call.release_previous=0;
  gh_enemy202_move move={.stage=8};gh_game_mt after=expected;
  int status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(bad<4)C(status&&move.frontier==0x24c0f0&&!move.state1_phase);
  else{
   uint32_t mirror;C(!gh_game_mt_next_0030f348(&after,&mirror));
   if(move.frontier!=0x26ef60)fprintf(stderr,"NORTH_FLIP pc%X stage%u state%X\n",
       move.frontier,move.substate67_stage,word(p+0x2f4));
   C(status&&move.frontier==0x26ef60&&m->motion.offset==word(r.bytes+0xb2c)&&
     m->sequence_offset==word(r.bytes+0xb30)&&m->flags==2u*(mirror&1u));
  }
  C(!memcmp(&init->random,&after,sizeof(after)));
 }
 /* 274FE8 can select the ordinary get-up. Retry the release
  * without consuming a second B04/B14 selection. */
 for(unsigned bad=0;bad<2;bad++){
  init->random=expected;memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0xd01);p[0x17c3]=0;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0xabc),
    word(r.bytes+0xac0),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(40u<<16)|148u);put(p+0x17ac,bad?64:52);put(p+0x17b4,12);
  put(p+0x16d0,0x04200282);put(p+0x16d4,0x08000000);put(p+0x5b4,0);put(p+0x17cc,0);
  put(p+0x3ac,0x218);put(p+0x41c,0x42580000);put(p+0x430,0x42580000);m->sequence_time=54;
  p[0x570]=65;p[0x571]=1;put(p+0x574,2);release=(turn_release_probe){.pause=1};
  gh_game_mt after=expected;gh_enemy202_move move={.stage=8};
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes));
  if(bad)C(move.frontier==0x24c0f0&&!release.sentinel_calls);
  else{
   uint32_t draw;C(!gh_game_mt_next_0030f348(&after,&draw));
   const unsigned getup=draw&1u?0xb04:0xb14;
   C(move.frontier==0x306200&&release.sentinel_calls==1&&
     move.substate67_motion.motion_offset==word(r.bytes+getup)&&
     move.substate67_motion.candidate_offset==word(r.bytes+getup+4));
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x306200&&release.sentinel_calls==2);
  }
  C(!memcmp(&init->random,&after,sizeof(after)));
 }
 /* 2236E8 finishes its untouched 9A8 slide on sample 37. B0C is
  * fixed when the 200 bit is clear. No extra MT draw on a C1 retry. */
 for(unsigned bad=0;bad<=8;bad++){
  init->random=expected;memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x71900);p[0x17c3]=0;release=(turn_release_probe){0};
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x9a8),
    word(r.bytes+0x9ac),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x2f4,0xd01);put(p+0x548,148u<<16|148u);put(p+0x17ac,0);put(p+0x17b4,0);
  put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000400);put(p+0x5b4,0);put(p+0x17cc,0);
  put(p+0x3ac,8);put(p+0x41c,0x42140000);put(p+0x430,0x42140000);p[0x436]=1;m->sequence_time=37;
  put(p+0x570,321);put(p+0x574,2);release=(turn_release_probe){.pause=1};
  if(bad==1)put(p+0x430,0x42100000);
  if(bad==2)m->original_call.release_previous=0;
  if(bad==3)put(p+0x17b4,5);
  if(bad==4)m->sequence_offset+=4;
  if(bad==5)p[0x436]=0;
  if(bad==6)put(p+0x3ac,0x208);
  if(bad>=7){
   put(p+0x548,124u<<16|148u);put(p+0x17ac,bad==7?135:136);put(p+0x17b4,12);
  }
  gh_enemy202_move rise={.stage=8};
  C(gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elf_bytes));
  if(bad&&bad!=8)C(rise.frontier==0x24c0f0&&!release.sentinel_calls);
  else{
   if(rise.frontier!=0x306200)fprintf(stderr,"slide rise %08X stage%u calls%u row%zX\n",rise.frontier,rise.substate67_stage,release.sentinel_calls,rise.substate67_motion.motion_offset);
   C(rise.frontier==0x306200&&release.sentinel_calls==1&&
     rise.substate67_motion.motion_offset==word(r.bytes+0xb0c)&&
     rise.substate67_motion.candidate_offset==word(r.bytes+0xb10));
   C(gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elf_bytes)&&
     rise.frontier==0x306200&&release.sentinel_calls==2);
  }
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* 232500 retains the preceding step's mirror. At rank five
  * 232FA0 binds 8F0/8F8 with no additional draw. */
 for(unsigned side=0;side<3;side++){
  init->random=expected;memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  release=(turn_release_probe){0};put(p+0x2f4,0x4500);p[0x17c3]=(uint8_t)side;
  put(p+0x548,(16u<<16)|148u);put(p+0x6ec,0);put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);
  gh_enemy202_move attack={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x232500};
  C(gh_enemy202_move_00208be0(&attack,enemy,&player,elf,elf_bytes));
  if(side>1)C(attack.frontier==0x232500&&!attack.substate67_motion.active);
  else{
   if(attack.frontier!=0x26ef60)fprintf(stderr,"NORTH_WIDE side%u pc%X stage%u seq%zX\n",
     side,attack.frontier,attack.substate67_stage,m->sequence_offset);
   C(attack.frontier==0x26ef60&&attack.reaction_resource_offset==0x8f0&&
     m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==10&&
     m->flags==2*side&&m->motion.offset==word(r.bytes+0x8f0)&&m->sequence_offset==word(r.bytes+0x8f8));
   for(unsigned off=0x1870;off<=0x1884;off+=0x14)
    C(word(p+off)==0x29&&word(p+off+4)==20&&word(p+off+8)==0x42&&(word(p+off+16)&0xffffu)==0xf6);
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
 }
 /* 21FC4C reads the completed interval on both SEQs. A stale 10
  * one frame before the boundary must not start another action. */
 static const struct {unsigned row,first;} follow[]={
  {0x8cc,39},{0x8d8,66},{0x8e4,61},{0x8f0,46},
  {0x918,40},{0x924,51},{0x930,88},{0x93c,40},{0xc5c,85}
 };
 for(unsigned j=0;j<sizeof(follow)/sizeof(follow[0]);j++)
 for(unsigned alt=0;alt<2;alt++)
 for(unsigned wide=0;wide<=(follow[j].row==0x8f0);wide++)
 for(unsigned scenario=0;scenario<(follow[j].row==0xc5c?5u:wide?4u:2u);scenario++){
  const int exited=!wide&&scenario>=2,bad=wide?scenario!=0:scenario==1||scenario>2;
  init->random=expected;memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  const int grab=follow[j].row==0xc5c;
  const unsigned action=exited?0:grab?0x14b00:wide?0x14500:0x11500;
  release=(turn_release_probe){0};put(p+0x2f4,action);p[0x17c3]=(uint8_t)alt;put(p+0x17cc,0);
  gh_actor_motion_call bind={0};
  const unsigned slot=follow[j].row;
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+slot),
    word(r.bytes+slot+4+4*alt),0,10,2*alt,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(4u<<16)|148u);put(p+0x6ec,0);put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000400);
  put(p+0x1734,0x3f800000);put(p+0x16c0,0);put(p+0x618,0x40800000);put(p+0x760,0);
  put(p+0x3ac,0x10);p[0x1864]=0;put(raw+0x15f4,0);
  m->sequence_time=exited?106.5f:(float)(follow[j].first-bad);m->sequence_window=0;
  if(wide){
   m->sequence_time=scenario==1?45.f:46.5f;
   if(scenario==2)p[0x17c3]^=1;
   if(scenario==3)put(p+0x3ac,0);
  }
  m->step_dt=wide?1.5f:1.f;p[0x436]=exited&&scenario!=3;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){exited?107.f:m->sequence_time+m->step_dt},4);
  gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,
    .pending_ai_pc=grab?0x234d30:wide?0x232500:0x21a538,.substate67_stage=grab?180:169,
    .state71_exit=exited&&scenario!=4};
  int status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  /* An inconsistent side fails in the caller. No SEQ10 leaves the
   * same action running without entering the next-action selector. */
  const uint32_t expect_pc=wide&&scenario==2?0x232500u:
    bad&&!(wide&&scenario==3)?0x262aa8u:0x26ef60u;
  if(move.frontier!=expect_pc)
   fprintf(stderr,"NORTH_TAIL row%X alt%u scenario%u status%d pc%X state%X stage%u\n",
    slot,alt,scenario,status,move.frontier,word(p+0x2f4),move.substate67_stage);
  C(status&&move.frontier==expect_pc&&
    word(p+0x2f4)==(bad?action:0x8900u)&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 /* A kick lands before bit 100. Authenticate the actual published
  * player Take, the interrupted wide kick and the single 24DD3C draw. */
 memcpy(p,saved,actor->view.size);init->random=expected;
 put(p+0x54c,0);put(p+0x250,word(p+0x250)&~0x8000u);put(raw+0x250,word(raw+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 const gh_hitarea_object old_take=enemy->hitareas.units[0];
 gh_hitarea_object give[5],take;gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,12,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 /* The rank-five 4B grab uses C64 with the same motion as C60.
  * The wrong issued call stops after Take. A retry must keep HP. */
 {
  init->random=expected;release=(turn_release_probe){0};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x14b00);p[0x17c3]=0;put(p+0x570,0xffff);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0xc5c),
    word(r.bytes+0xc64),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,124u<<16|148u);put(p+0x17ac,136);put(p+0x17b4,12);
  put(p+0x16d0,0x04a00102);put(p+0x16d4,0x08000400);put(p+0x54c,0);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  p[0x17ca]=p[0x17cb]=0;put(p+0x3ac,0x800);
  m->sequence_time=22.5f;m->sequence_window=1.5f;m->step_dt=1.5f;
  put(p+0x41c,0x41b40000);put(p+0x430,0x41c00000);
  gh_enemy202_hit_call hit={0};
  m->original_call.candidate_offset=word(r.bytes+0xc60);
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(pc!=0x20a7e0)fprintf(stderr,"ALT_BRACE pc%X phase%u rc%d\n",pc,hit.phase,rc);
  C(rc&&pc==0x20a7e0&&hit.phase==3&&word(p+0x548)>>16==112);
  m->original_call.candidate_offset=word(r.bytes+0xc64);
  C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&hit.reacted&&
    word(p+0x2f4)==0x14b00&&word(p+0x17ac)==124&&word(p+0x548)>>16==112&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(p,saved,actor->view.size);put(p+0x54c,0);put(p+0x250,word(p+0x250)&~0x8000u);
  memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 }
 for(unsigned fault=0;fault<4;fault++){
  init->random=expected;release=(turn_release_probe){0};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x101);p[0x17c3]=1;put(p+0x104,0);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x8f0),word(r.bytes+0x8f8),
    0,10,2,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(4u<<16)|148u);put(p+0x17ac,fault==0?28:16);put(p+0x17b4,12);
  put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x5b4,0);put(p+0x17cc,0);
  put(p+0x3ac,0x800);put(p+0x41c,0x41000000);put(p+0x430,0x41100000);m->sequence_time=8;
  if(fault==1)m->original_call.release_previous=0;
  if(fault==2)put(p+0x3ac,0x900);
  stamp9_6b_sound_probe voice={.pause=1};
  m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&voice;
  gh_enemy202_move reply={.stage=8};gh_game_mt after=expected;
  C(gh_enemy202_move_00208be0(&reply,enemy,&player,elf,elf_bytes));
  if(fault<3)C(reply.frontier==0x24c0f0&&!reply.state1_phase);
  else{
   uint32_t draw;C(!gh_game_mt_next_0030f348(&after,&draw));
   const unsigned hurt=draw&1u?0x9d0:0x9d8;
   C(reply.frontier==0x2cba48&&reply.state1_phase==8&&voice.calls==1&&voice.bank==1&&
     voice.program==(int16_t)word(p+0x424)&&m->motion.offset==word(r.bytes+hurt)&&
     m->sequence_offset==word(r.bytes+hurt+4)&&m->flags==2&&m->blend_frames==2);
   C(!memcmp(&init->random,&after,sizeof(after)));
   C(gh_enemy202_move_00208be0(&reply,enemy,&player,elf,elf_bytes)&&
     reply.frontier==0x2cba48&&voice.calls==2&&reply.state1_phase==8);
  }
  C(!memcmp(&init->random,&after,sizeof(after)));
 }
 /* Interrupt each 21A538 track with a published Give12. The completed
  * sample is authoritative even when the next cursor has another mask. */
 {
  uint8_t before[sizeof(init->heat)];memcpy(before,init->heat,sizeof(before));
  const unsigned cases[][3]={{0x93c,21,0x900},{0x8d8,35,0xc900},{0x918,20,0x900},
    {0x8cc,17,0x8900},{0x924,22,0x900},{0x930,33,0x900},{0x8f0,19,0x900},{0x8e4,15,0x8900}};
  for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++)for(unsigned side=0;side<2;side++){
   memcpy(p,saved,actor->view.size);init->random=expected;memcpy(init->heat,before,sizeof(before));
   release=(turn_release_probe){0};*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   put(p+0x2f4,0x11500);p[0x17c3]=(uint8_t)side;put(p+0x104,0);
   gh_actor_motion_call bind={0};
   const unsigned off=cases[i][0];
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+off),word(r.bytes+off+8),
     0,10,2*side,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x548,(148u<<16)|148u);put(p+0x17ac,0);put(p+0x17b4,0);
   put(p+0x16d0,stamp==7?0x04200202:0x04200002);put(p+0x16d4,0x08000400);put(p+0x54c,0);
   put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
   put(p+0x3ac,cases[i][2]);m->sequence_time=(float)cases[i][1];m->sequence_window=0;
   memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1.5f},4);
   for(unsigned bad=0;bad<3;bad++){
    /* Each independent contact starts before 20A394 sets +17CA.
     * The rejected call has already completed that initial phase. */
    p[0x17ca]=p[0x17cb]=0;
    if(!bad)m->original_call.candidate_offset+=4;
    if(bad==1)p[0x17c3]^=1;
    if(bad==2)put(p+0x3ac,cases[i][2]^0x800);
    gh_enemy202_hit_call reject={0};
    const int rejected=gh_enemy202_hit_0020a178(&reject,enemy,&player,5,&pc);
    if(!rejected||word(p+0x17ac)||word(p+0x548)>>16!=148||word(p+0x16e8)!=100)
      fprintf(stderr,"MD2 reject %u %X mirror%u bad%u pc%X phase%u hp%u old%u pressure%u seq%X state%X timer%u\n",
        stamp,off,side,bad,pc,reject.phase,word(p+0x548)>>16,word(p+0x17ac),word(p+0x16e8),
        word(p+0x3ac),word(p+0x2f4),p[0x17ca]);
    C(rejected&&pc==0x20a4e8&&reject.phase==2&&p[0x17ca]==10&&
      !word(p+0x17ac)&&word(p+0x548)>>16==148&&word(p+0x16e8)==100);
    if(!bad)m->original_call.candidate_offset-=4;
    if(bad==1)p[0x17c3]^=1;
    if(bad==2)put(p+0x3ac,cases[i][2]);
   }
   p[0x17ca]=p[0x17cb]=0;
   gh_enemy202_hit_call hit={0};pc=0;
   int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
   if(rc||word(p+0x2f4)!=0x701)fprintf(stderr,"MD2 melee %u row%X side%u pc%X phase%u state%X hp%u\n",
     stamp,off,side,pc,hit.phase,word(p+0x2f4),word(p+0x548)>>16);
   C(!rc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701);
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&word(p+0x17ac)==148&&
     word(p+0x17b4)==24&&word(p+0x548)>>16==124&&!memcmp(&init->random,&expected,sizeof(expected)));
  }
  memcpy(init->heat,before,sizeof(before));init->random=expected;
 }
 /* Give2A retains power five on both sides of SEQ100. The lethal
  * arm takes 20BC2C directly and the other reaches the standing hit. */
 uint8_t heat_save[sizeof(init->heat)];memcpy(heat_save,init->heat,sizeof(heat_save));
 north_activation_packet(raw,&take);
 for(unsigned critical=0;critical<2;critical++)for(unsigned lethal=0;lethal<2;lethal++)
 for(unsigned fault=0;fault<7;fault++){
  const unsigned hp=lethal?4:16;
  init->random=expected;memcpy(init->heat,heat_save,sizeof(heat_save));init->heat[0x10]=1;
  memcpy(p,saved,actor->view.size);release=(turn_release_probe){0};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x11500);p[0x17c3]=1;put(p+0x104,0);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x8e4),word(r.bytes+0x8ec),
    0,10,2,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(hp<<16)|148u);put(p+0x17ac,lethal?16:40);put(p+0x17b4,lethal?12:24);
  put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000400);put(p+0x54c,0);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  p[0x17bc]=0;p[0x17bd]=1;put(p+0x3ac,critical?0x4900:0);
  m->sequence_time=critical?29.99999f:43.75f;m->sequence_window=0;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1.25f},4);
  if(fault==1)m->original_call.release_previous=0;
  if(fault==2)put(p+0x3ac,critical?0:0x4900);
  if(fault==3)p[0x17c3]=0;
  if(fault==4)put(p+0x16e8,196);
  put(raw+0x1674,fault==5?0:0x2a);put(take.bytes+0x4c,fault==6?6:5);
  if(fault==4&&!critical&&!lethal){check_wave_pressure_retry(enemy,&player,&expected);continue;}
  gh_enemy202_hit_call hit={0};pc=0;
  int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
  if(!!rc!=!!fault)fprintf(stderr,"NORTH_HEAT crit%u lethal%u bad%u pc%X phase%u hp%u state%X\n",
   critical,lethal,fault,pc,hit.phase,word(p+0x548)>>16,word(p+0x2f4));
  if(fault)C(rc&&!hit.phase&&(word(p+0x548)>>16)==hp&&word(p+0x16e8)==(fault==4?196u:100u));
  else{
   C(!rc&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==(lethal?0x301u:0x101u));
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc));
   C(word(p+0x17ac)==hp&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==(lethal?0u:11u)&&word(p+0x16e8)==105);
   C(gh_enemy_md2_activation_reaction(enemy,&player));
   C(gh_enemy_md2_activation_critical(live.model)==(int)critical);
   put(p+0x16d4,0x08000000);
   C(gh_enemy_md2_activation_reaction(enemy,&player));
   put(p+0x17ac,hp+2);
   C(!gh_enemy_md2_activation_reaction(enemy,&player)&&!gh_enemy_md2_activation_critical(live.model));
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
 }
 memcpy(init->heat,heat_save,sizeof(heat_save));
 /* The clamped Give2A still uses dependency 20A. The four switch
  * labels select A30/A50 and A38/A58. The former 222 slot selects
  * unrelated default clips, even when its power and phase agree. */
 for(unsigned face=0;face<2;face++)for(unsigned land=0;land<2;land++){
  memcpy(p,saved,actor->view.size);
  put(p+0x548,148);put(p+0x17ac,4);put(p+0x17b4,5);
  put(p+0x2f4,0x401u|((land?4u:2u)<<16)|(face<<24));p[0x17c3]=0;
  const unsigned row_id = (face ? 0xa50 : 0xa30) + 8 * land;
  const unsigned other = (face ? 0xa30 : 0xa50) + 8 * land;
  const unsigned wrong = (face ? 0x59c : 0x578) + 12 * land;
  C(!gh_actor_motion_registered_em0a_wall_clip(&mb, word(r.bytes + wrong), word(r.bytes + wrong + 4)));
  const unsigned motion=word(r.bytes+row_id),seq=word(r.bytes+row_id+4);
  C(gh_actor_motion_registered_em0a_wall_clip(&mb,motion,seq));
  C(!gh_actor_motion_registered_em0a_wall_clip(&mb,word(r.bytes+other),word(r.bytes+other+4)));
  C(!gh_actor_motion_registered_em0a_wall_clip(&mb,motion,word(r.bytes+other+4)));
  p[0x2f6]++;
  C(gh_actor_motion_registered_em0a_wall_clip(&mb,motion,seq));
  put(p+0x17ac,6);C(!gh_actor_motion_registered_em0a_wall_clip(&mb,motion,seq));
  put(p+0x17ac,4);put(p+0x548,(1u<<16)|148u);C(!gh_actor_motion_registered_em0a_wall_clip(&mb,motion,seq));
 }
 enemy->hitareas.units[0]=old_take;
 for(unsigned i=0;i<5;i++)C(!gh_hitarea_shapes_abort_object(give+i,&pc)&&
   !gh_hitarea_object_release_empty_001fe278(give+i,&pc));
 C(!gh_hitarea_shapes_abort_object(&take,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 init->random=expected;put(score,old_score);
 memcpy(p,saved,actor->view.size);free(saved);*m=original_motion;live.model->motion_owner=old_owner;
 live.model->blend_globals=old_blend;
 puts("PASS north EM0A grab lender, 8CC/8E4 sequences and ABC/AC4 landing rolls");
}

/* A new R101 group is set on the north approach. The leader is
 * EM00 -> EM27 with appearance zero. Its entry selector runs once,
 * after the 20FBB8 draw, before starting the normal idle C1. */
/* Both faces dispatch a distinct pair at impact and on recovery.
 * Keep the same C1, retained pulse and ten-point wall loss throughout. */
static void check_north_wall_rows(gh_actor_motion *m,uint8_t *p,gh_game_effects *effects)
{
 const gh_actor_motion flight=*m;
 const gh_actor_motion_bindings mb=m->b;
 const uint8_t *r=mb.resource;
 const unsigned flags=2u*p[0x17c3];
 put(p+0x548,(26u<<16)|322u);put(p+0x6f4,0);
 for(unsigned face=0;face<2;face++){
  *m=flight;put(p+0x2f4,0x20401|(face<<24));
  C(!gh_actor_motion_bound_em27_recoil(m)&&gh_actor_motion_bound_em27_wall(m));
  for(unsigned phase=2;phase<=4;phase+=2){
   p[0x2f6]=(uint8_t)phase;
   const size_t row=(face?0x59c:0x578)+(phase==4?12u:0u);
   const size_t opposite=face?row-0x24:row+0x24;
   C(gh_actor_motion_bound_em27_wall(m));
   C(!gh_actor_motion_parameters_supported(&mb,word(r+opposite),word(r+opposite+4),0,3,flags)&&
     !gh_actor_motion_parameters_supported(&mb,word(r+row),word(r+row+4),0,3,flags^2)&&
     !gh_actor_motion_parameters_supported(&mb,word(r+row),word(r+row+4),0,2,flags));
   put(p+0x17ac,40);C(!gh_actor_motion_bound_em27_wall(m));put(p+0x17ac,41);
   gh_actor_motion_call wall={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&wall,m,&mb,word(r+row),word(r+row+4),
     0,3,flags,1)&&!gh_actor_motion_call_step_002a8578(&wall)&&wall.complete);
   p[0x2f6]++;
   C(gh_actor_motion_bound_em27_wall(m));
   if(phase==4){
    const gh_actor_model *model=mb.model;
    const gh_title_player_view *actor=&model->enemy_entry->object.view;
    const uint32_t old=word(p+0x16d0);put(p+0x16d0,old&~0x80u);
    gh_effect_create_call issue={0};
    C(gh_effect_create_registered_card_stun_part4_00306900(&issue,actor,model)==GH_EFFECT_UNSUPPORTED);
    gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0,4,&est)&&est.size>=16+2*0x2f0);
    uint8_t payload[0x260]={0};put(payload+0x18c,0x40000);put(payload+0x110,3);payload[0x1ec]=4;
    for(unsigned i=0;i<2;i++){
     gh_effect_emitter_view v={.model=model,.actor=actor,.selector=actor,.initialized=1,.part=model->parts+4,
       .record={.bytes=est.bytes+16+i*0x2f0,.size=0x2f0},.payload=payload,.payload_size=sizeof(payload)};
     C(gh_effect_player_attachment_emitter_is_bound(&v));
     const uint32_t item=word(p+0x560);put(p+0x560,0x3e3);
     C(!gh_effect_player_attachment_emitter_is_bound(&v));put(p+0x560,item);
     v.part=model->parts+3;C(!gh_effect_player_attachment_emitter_is_bound(&v));
    }
    put(p+0x16d0,old);
   }
   p[0x2f7]^=1;C(!gh_actor_motion_bound_em27_wall(m));p[0x2f7]^=1;
   m->original_call.release_previous=0;C(!gh_actor_motion_bound_em27_wall(m));m->original_call.release_previous=1;
  }
 }
 *m=flight;put(p+0x2f4,0x301);put(p+0x548,(36u<<16)|322u);
}

static void check_em27_default_entry(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,gh_game_effects *effects)
{
 unsigned index=0;
 while(index<room->active[8]&&room->active[12+index*24+0x13]!=21)++index;
 C(index<room->active[8]);
 uint8_t *row=room->active+12+index*24;const uint8_t check_flag=row[11];
 gh_game_title_player *actor=NULL;gh_enemy_ems_set_call spawn={0};uint32_t pc=0,handle=0;
 row[11]&=0x7f;
 C(!gh_enemy_ems_set_002952d0(owner,&spawn,21,&actor,&pc)&&actor);
 row[11]=check_flag;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&live.model&&gh_enemy_entry_model_has_registered_resource(live.model));
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion original=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);C(saved);
 memcpy(saved,p,actor->view.size);
 C(!entry->request.appearance&&entry->request.dependency_kind==0x200&&word(p+0x564)==0x227&&
   gh_enemy_entry_model_is_placed_em27(live.model));
 const gh_object_view r=entry->resource;
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x2f4,0x10b00);put(raw+0x548,11u<<16);
 memcpy(player.alias_f0,(float[]){0,0,7},12);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 const gh_game_mt expected=init->random;
 for(unsigned mirror=0;mirror<2;mirror++){
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  memcpy(p,saved,actor->view.size);
  put(p+0x2f4,0x100);p[0x17c3]=(uint8_t)mirror;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0x98),word(r.bytes+0x9c),
    0,0,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x2f4,0x20100);put(p+0x16d0,0x04208600);put(p+0x16d4,0x08000000);
  put(p+0x16c0,0);put(p+0x1734,0);p[0x1864]=0;put(p+0x104,0);memset(actor->view.alias_f0,0,12);
  memcpy(p+0x16a0,player.alias_f0,12);
  m->sequence_time=57;put(p+0x41c,0x42640000);put(p+0x430,0x42680000);
  const gh_actor_motion active=*m;
  for(unsigned fault=1;fault<=5;fault++){
   *m=active;
   if(fault==1)m->original_call.candidate_offset+=4;
   if(fault==2)m->original_call.release_previous=0;
   if(fault==3)m->original_call.flags^=2;
   if(fault==4)put(p+0x708,1);
   if(fault==5)entry->request.appearance++;
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8,.substate67_stage=93};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2705d8&&
      move.substate67_stage==93&&word(p+0x2f4)==0x20100&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(fault==4)put(p+0x708,0);
   if(fault==5)entry->request.appearance--;
  }
  *m=active;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fbb8,.substate67_stage=93};
  gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
  if(move.frontier==0x2705d8||word(p+0x2f4))fprintf(stderr,"NORTH_ENTRY pc%X state%X hp%u mirror%u\n",
     move.frontier,word(p+0x2f4),word(p+0x548)>>16,mirror);
  C(move.frontier!=0x2705d8&&!word(p+0x2f4)&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Suspend just before advancing the new motion. The second call
   * must retain the same C1, rate, tracking duration and MT position. */
  const float *saved_rate=enemy->b.canonical_rate;
  enemy->b.canonical_rate=NULL;
  uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
  memcpy(score,&(uint16_t){mirror?4000:3000},2);
  gh_game_mt after=expected;
  for(unsigned k=0;k<4;k++){
   const unsigned state=k==0?0:k==1?0x600:k==2?0x4b00:0x500;
   const unsigned row_id=k==0?0x98:k==1?0xc0:k==2?0x50c:0xb0;
   const unsigned seq=row_id+(k==2&&mirror?8:4);
   put(p+0x2f4,state);put(p+0x618,0x42600000);put(p+0x5a8,0x3f800000);
   p[0x17c3]=(uint8_t)mirror;
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=k==0?0x211c08:k==1?0x213710:k==2?0x234d30:0x2130c8};
   uint32_t draw=0;
   if(k==1||k==3)C(!gh_game_mt_next_0030f348(&after,&draw));
   for(unsigned resume=0;resume<2;resume++){
    int status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
    if(move.frontier!=0x157c18||m->sequence_offset!=word(r.bytes+seq))
     fprintf(stderr,"NORTH_BIND mode%X phase%u pc%X seq%zX/%X mt%u/%u\n",
      state,move.substate67_stage,move.frontier,m->sequence_offset,word(r.bytes+seq),init->random.index,after.index);
    C(status&&move.frontier==0x157c18&&word(p+0x2f4)==(0x10000|state)&&
      m->motion.offset==word(r.bytes+row_id)&&m->sequence_offset==word(r.bytes+seq)&&
      m->original_call.complete&&m->original_call.blend_frames==10&&m->flags==2*mirror&&
      !memcmp(&init->random,&after,sizeof(after)));
    if(k==1)C(word(p+0x5f0)==90);
    if(k==1||k==3)C(word(p+0x5f4)==120+draw%60u);
    /* 20 * 0.9f rounds toward zero before the integer conversion.
     * The first turn then consumes one of the 17 or 20 steps. */
    if(k==2){
     if(word(p+0x5f0)!=(mirror?19u:16u))
      fprintf(stderr,"NORTH_TRACK mirror%u count%u\n",mirror,word(p+0x5f0));
     C(word(p+0x5f0)==(mirror?19u:16u));
    }
   }
  }
  put(score,old_score);init->random=expected;enemy->b.canonical_rate=saved_rate;
  /* 2147D0 chooses CC or D4 once, then 214D10 can ask for
   * an attack while the 83-frame sidestep is still in motion. */
  for(unsigned variant=0;variant<2;variant++){
   const unsigned side_row=(variant^mirror)?0xd4:0xcc;
   const unsigned state=0x900u|(variant<<24);
   memcpy(p,saved,actor->view.size);*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};
   put(p+0x2f4,state);p[0x17c3]=(uint8_t)mirror;put(p+0x618,0x42600000);
   put(p+0x5a8,0x3f800000);put(p+0x104,0);memset(actor->view.alias_f0,0,12);
   put(p+0x16d0,0x04000002);put(p+0x16d4,0x08000000);put(p+0x16d8,0);
   const uint32_t drop=word(p+0x560);
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2147d0};
   put(p+0x560,0x3e3);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x2147d0&&!move.substate67_stage&&word(p+0x2f4)==state&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   put(p+0x560,drop);
   enemy->b.canonical_rate=NULL;
   for(unsigned pass=0;pass<2;pass++){
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
      move.frontier==0x157c18&&move.reaction_resource_offset==side_row&&
      word(p+0x2f4)==(state|0x10000)&&m->motion.offset==word(r.bytes+side_row)&&
      m->sequence_offset==word(r.bytes+side_row+4)&&m->motion.frames==83&&
      m->original_call.complete&&m->original_call.blend_frames==10&&
      m->original_call.release_previous&&m->flags==2*mirror&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   enemy->b.canonical_rate=saved_rate;
   put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0);
   int wrapped=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&wrapped,&pc)&&!wrapped);
   put(p+0x16c0,0x41200000);put(p+0x1734,0);put(p+0x760,0);
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x2147d0,.substate67_stage=109};
   p[0x2f7]^=1;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x262aa8&&move.substate67_stage==109&&!memcmp(&expected,&init->random,sizeof(expected)));
   p[0x2f7]^=1;
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(move.frontier!=0x262aa8&&word(p+0x2f4)==0x1300&&
     word(p+0x560)==drop&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* 214298 asks for an attack both during the turn and on
   * its last sample. A cleared action must retain the last sample. */
  for(unsigned right=0;right<2;right++)for(unsigned pass=0;pass<4;pass++){
   memcpy(p,saved,actor->view.size);*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};
   const unsigned turn_row=right?0xe4:0xdc;
   put(p+0x2f4,0x10800);p[0x17c3]=(uint8_t)mirror;
   bind=(gh_actor_motion_call){0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+turn_row),
     word(r.bytes+turn_row+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,pass?0x41200000:0);
   int finished=0;
   stamp9_6b_sound_probe footstep={0};
   int turn_status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&finished,&pc);
   if(turn_status){
    C(pass&&turn_status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&m->sequence_pending==4);
    m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&footstep;
    turn_status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&finished,&pc);
    C(footstep.calls==1&&!m->sequence_pending);
   }
   C(!turn_status&&finished==!!pass);
   const unsigned action=pass==2?0:pass==3?0x1010800u:0x10800u;
   put(p+0x16c4,pass==3?6:0);
   put(p+0x2f4,action);put(p+0x618,0x42600000);put(p+0x16c0,0x41200000);
   put(p+0x16d0,0x04200002);put(p+0x16d4,0x08000001);put(p+0x1734,0);
   put(p+0x16d8,0);put(p+0x760,0);
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x214298,.substate67_stage=pass==1||pass==3?56:59};
   if(pass)p[0x436]=0;else m->original_call.blend_frames=10;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&
     move.frontier==0x262aa8&&word(p+0x2f4)==action&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(pass)p[0x436]=1;else m->original_call.blend_frames=5;
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   C(move.frontier!=0x262aa8&&word(p+0x2f4)==0x1300&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  put(p+0x16c4,0);
  /* 214184 clears 0700 after the last B8 sample. 2141EC can
   * immediately ask again at distance > 3 using the same call. */
  put(p+0x2f4,0x01000700);put(p+0x618,0x4175facb);put(p+0x16c0,0);put(p+0x1734,0);
  put(p+0x104,0);memset(actor->view.alias_f0,0,12);p[0x1864]=0;
  put(p+0x16d0,0x04200602);put(p+0x16d4,0x08000000);put(p+0x54c,0);
  bind=(gh_actor_motion_call){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+0xb8),word(r.bytes+0xbc),
    0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0x428a0000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended&&
    m->sequence_time==69&&m->motion.frames==70&&p[0x436]);
  for(unsigned stage=203;stage<=207;stage+=4){
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x213ea8,.substate67_stage=stage};
   p[0x436]=0;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2705d8&&
     !memcmp(&init->random,&expected,sizeof(expected)));
   p[0x436]=1;
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   if(move.frontier==0x2705d8||word(p+0x2f4))fprintf(stderr,"NORTH_WRAP phase%u pc%X state%X\n",
     stage,move.frontier,word(p+0x2f4));
   C(move.frontier!=0x2705d8&&!word(p+0x2f4)&&!memcmp(&init->random,&expected,sizeof(expected)));
  }
  memcpy(p,saved,actor->view.size);
  check_street_em27_return(enemy,&mb,&player,elf,elf_bytes,mirror);
  enemy->b.canonical_rate=saved_rate;
  /* 211C08 switches the phase before the attack check. The previous
   * MD0 call is authoritative for both transitions, even on a retry. */
  for(unsigned turn=0;turn<2;turn++)for(unsigned wrong=0;wrong<2;wrong++){
   memcpy(p,saved,actor->view.size);*m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};
   const unsigned row_id=(turn^wrong)?0xb0:0x98;
   put(p+0x2f4,turn?0:0x20000);p[0x17c3]=(uint8_t)mirror;
   bind=(gh_actor_motion_call){0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row_id),word(r.bytes+row_id+4),
      0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   /* The real 211C08 attack call follows 157C18, not merely C1 bind.
    * Sample either directory before testing its phase/row compatibility;
    * the wrong-row controls must retain an otherwise valid sample too. */
   put(p + 0x444, 0x3f800000);
   put(p + 0x3a8, 0x3f800000);
   put(p + 0x430, 0);
   int idle_ended = 0;
   C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &idle_ended, &pc) && !idle_ended &&
     !memcmp(&init->random, &expected, sizeof(expected)));
   put(p+0x618,0x42600000);put(p+0x16c0,0x41200000);put(p+0x760,0);put(p+0x6ec,0);
   put(p+0x16d0,0x04200202);put(p+0x16d4,0x08000000);put(p+0x1734,0);
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46};
   gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
   if((move.frontier==0x262aa8)!=wrong||(!wrong&&word(p+0x2f4)!=0x1300))
    fprintf(stderr,"NORTH_IDLE row%X turn%u mirror%u pc%X state%X\n",row_id,turn,mirror,move.frontier,word(p+0x2f4));
   C((move.frontier==0x262aa8)==wrong&&word(p+0x2f4)==(wrong?(turn?0u:0x20000u):0x1300u)&&
     !memcmp(&init->random,&expected,sizeof(expected)));
  }
 }
 /* Exercise the real entry-21 body with an ordinary Give12. The carrier's
  * key, a changed item, and a stale SEQ must fail before the counter roll. */
 *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
 memcpy(p,saved,actor->view.size);
 const gh_hitarea_object original_take=enemy->hitareas.units[0];
 gh_hitarea_object give[5],take;gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
 put(p+0x54c,0);put(p+0x250,word(p+0x250)&~0x8000u);put(raw+0x250,word(raw+0x250)&~0x8000u);
 memcpy(actor->view.alias_f0,(float[]){1000,0,1000,1},16);
 memcpy(player.alias_f0,(float[]){1000,0,1001,1},16);
 put(raw+0x548,0x640064);put(raw+0x5fc,0);
 publish_em27_strike(enemy,actor,NULL,&player,elf,elf_bytes,3,give,&take,matrices,&lb,pause);
 enemy->hitareas.units[0]=take;
 C(!gh_hitarea_object_set_active_001fd668(give,0,&pc));
 put(give->bytes+0x44,0x12000a);put(give->bytes+0x4c,12);
 put(p+0x54c,0);put(raw+0x5fc,0);put(raw+0x15f4,0x520);
 C(!gh_hitarea_object_set_active_001fd668(give,1,&pc)&&!gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_hitarea_frame ledger={0};
 C(!gh_frame_counter_advance(work)&&
   !gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const unsigned item=entry->exchange_item;
 C(gh_enemy_entry_has_exchange_item(entry));
 uint8_t old_heat[sizeof(init->heat)];memcpy(old_heat,init->heat,sizeof(old_heat));
 gh_game_mt seeds[2];uint32_t draw;
 gh_game_mt_seed_0030f2b0(&seeds[0],0xd8a9523du);
 for(unsigned j=0;j<84*624+238;j++){
  if(j==82*624+208)seeds[1]=seeds[0];
  C(!gh_game_mt_next_0030f348(&seeds[0],&draw));
 }
 for(unsigned clip=0;clip<8;clip++)for(unsigned mirror=0;mirror<2;mirror++)
 for(unsigned hit=0;hit<2;hit++){
  const int evade=clip==1,combo=clip==2,grab=clip==4||clip==7,queued=clip==5;
  const unsigned row_id=queued?0xb0:grab?0x50c:evade?0xec:combo?0x138:0x6b8;
  const unsigned seq_id=row_id+((queued||evade||(clip==7&&!hit))?4:8);
  const unsigned state=queued?0x4b00:grab?0x14b00:evade?0x01010a00:combo?0x11600:0x11500;
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};
  memcpy(p,saved,actor->view.size);
  put(p+0x2f4,state);p[0x17c3]=(uint8_t)mirror;
  put(p+0x570,0xffff);put(p+0x5a8,0x3f800000);put(p+0x6ec,0);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row_id),
    word(r.bytes+seq_id),0,evade?3:10,(evade?0x40:0)+2*mirror,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,0x01420142);put(p+0x54c,0);
  put(p+0x16d0,queued?0x04200602:0x04200202);put(p+0x16d4,(evade||queued)?0x08000000:0x08000400);
  put(p+0x760,996429952u);put(p+0x17ac,0);put(p+0x17b4,0);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x1734,0);put(p+0x1740,0);put(p+0x17cc,0);
  put(p+0x17a4,0);put(p+0x17a8,0);p[0x17bf]=0;p[0x17c1]=0;memset(p+0x17ca,0,2);
  put(p+0x5b4,0);put(p+0x3ac,queued?0:grab?0x800:evade?0:combo?0x8c0:0xc0);
  /* The grab cursor crosses into bit 100 after sampling the interrupt. */
  m->sequence_time=queued?30.0f:grab?19.5f:evade?1.3f:combo?7.2f:37.0f;
  memcpy(p+0x41c,&m->sequence_time,4);
  memcpy(p+0x430,&(float){queued?31.0f:grab?21.0f:evade?2.6f:combo?8.4f:38.0f},4);
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);put(raw+0x15f4,0x520);
  init->random=seeds[hit];
  for(unsigned fault=0;fault<3;fault++){
   gh_enemy202_hit_call bad={0};
   if(fault<2)put(p+0x560,fault?(item==0x9c1?0x3c3:0x9c1):0x3e3);
   else m->original_call.candidate_offset+=4;
   C(gh_enemy202_hit_0020a178(&bad,enemy,&player,5,&pc)&&!bad.phase&&
     word(p+0x548)==0x01420142&&!memcmp(&init->random,&seeds[hit],sizeof(init->random)));
   if(fault==2)m->original_call.candidate_offset-=4;
   put(p+0x560,item);
  }
  /* Both 234DE0 candidates overlap SEQ100 and 800 at 22.5.
   * Interrupting the grab after wall recovery is independent of Heat. */
  if(clip==7){
   put(p+0x16d0,0x04200302);put(p+0x548,(26u<<16)|322u);put(p+0x17ac,41);put(p+0x17b4,5);
   m->sequence_time=22.5f;put(p+0x41c,0x41b40000);put(p+0x430,0x41c00000);
   for(unsigned fault=0;fault<3;fault++){
    gh_enemy202_hit_call bad={0};put(p+0x3ac,fault==0?0x800:0x900);
    if(fault==1)put(p+0x560,0x3e3);
    if(fault==2)m->original_call.release_previous=0;
    C(gh_enemy202_hit_0020a178(&bad,enemy,&player,5,&pc)&&!bad.phase&&(word(p+0x548)>>16)==26&&
      !memcmp(&init->random,&seeds[hit],sizeof(init->random)));
    put(p+0x560,item);m->original_call.release_previous=1;
   }
   gh_enemy202_hit_call impact={0};
   int rc=gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc);
   if(rc)fprintf(stderr,"NORTH_GRAB %u %u pc%X phase%u hp%u\n",mirror,hit,pc,impact.phase,word(p+0x548)>>16);
   C(!rc&&impact.phase==5&&impact.reacted&&word(p+0x2f4)==0x701&&word(p+0x17ac)==26&&
     word(p+0x17b4)==24&&(word(p+0x548)>>16)==2&&gh_enemy_em27_critical_post(live.model)&&
     !memcmp(&init->random,&seeds[hit],sizeof(init->random)));
   C(!gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc)&&(word(p+0x548)>>16)==2);
   put(p+0x17ac,41);C(!gh_enemy_em27_critical_post(live.model));put(p+0x17ac,26);
   /* A second contact reaches 20DA68 on 5E0/5E8. The saved HP is
    * positive even after 28FB88 has clamped the new HP to zero. */
   gh_actor_motion_call fall={0};const unsigned row=mirror?0x5e8:0x5e0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+row),
     word(r.bytes+row+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(p+0x2f4,0x10701);put(p+0x16d0,0x04201302);put(p+0x16d4,0x08000000);
   put(p+0x54c,0);put(p+0x5f0,0);memset(p+0x17ca,0,2);put(p+0x3ac,4);
   m->sequence_time=2;put(p+0x41c,0x40000000);put(p+0x430,0x40400000);
   gh_game_mt after=seeds[hit];C(!gh_game_mt_next_0030f348(&after,&draw));
   const int recover=!(draw&3u);C(recover==!hit);
   gh_enemy202_hit_call second={0};
   rc=gh_enemy202_hit_0020a178(&second,enemy,&player,5,&pc);
   if(rc||second.reacted==recover)fprintf(stderr,"NORTH_AIR %u %u pc%X phase%u hp%u state%X\n",
      mirror,hit,pc,second.phase,word(p+0x548)>>16,word(p+0x2f4));
   C(!rc&&second.phase==5&&second.reacted==!recover&&word(p+0x2f4)==(recover?0x901:0x10701)&&
     word(p+0x17ac)==2&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==(recover?2:0)&&
     !memcmp(&init->random,&after,sizeof(after)));
   C(!gh_enemy202_hit_0020a178(&second,enemy,&player,5,&pc)&&!memcmp(&init->random,&after,sizeof(after)));
   if(recover)continue;
   /* Enter 254264 with a submitted fall. The nonzero 294998 delay
    * is consumed once, before any transform draw or factory work. */
   const uint8_t old_delay=init->enemies[0x53e];init->enemies[0x53e]=6;
   put(p+0x16d0,0x04200302);put(p+0x16d4,0x08000000);
   gh_enemy202_move land={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,
     .state1_phase=13,.wait_resource=r.source};
   for(unsigned fault=0;fault<3;fault++){
    gh_enemy202_move bad=land;
    if(!fault)m->original_call.candidate_offset+=4;
    if(fault==1)put(p+0x560,0x3e3);
    if(fault==2)bad.wait_resource.generation++;
    C(gh_enemy202_move_00208be0(&bad,enemy,&player,elf,elf_bytes)&&init->enemies[0x53e]==6&&
      word(p+0x2f4)==0x10701&&!memcmp(&init->random,&after,sizeof(after)));
    if(!fault)m->original_call.candidate_offset-=4;
    put(p+0x560,item);
   }
   (void)gh_enemy202_move_00208be0(&land,enemy,&player,elf,elf_bytes);
   if(word(p+0x2f4)!=0x102)fprintf(stderr,"NORTH_LAND pc%X state%X phase%u\n",
       land.frontier,word(p+0x2f4),land.state1_phase);
   C(word(p+0x2f4)==0x102&&init->enemies[0x53e]==5&&!memcmp(&init->random,&after,sizeof(after)));
   init->enemies[0x53e]=old_delay;
   /* The landed body can receive another published kick. At rank 5
    * 20B630 takes two draws but the new HP snapshot forbids a refund. */
   gh_actor_motion_call ground={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&ground,m,&mb,word(r.bytes+0x380),word(r.bytes+0x384),
     0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&ground)&&ground.complete);
   put(p+0x2f4,0x10102);put(p+0x54c,0);put(p+0x3ac,0x208);put(p+0x5f0,0);memset(p+0x17ca,0,2);
   m->sequence_time=16;put(p+0x41c,0x41800000);put(p+0x430,0x41880000);
   for(unsigned j=0;j<2;j++)C(!gh_game_mt_next_0030f348(&after,&draw));
   gh_enemy202_hit_call last={0};rc=gh_enemy202_hit_0020a178(&last,enemy,&player,5,&pc);
   if(rc||!last.reacted)fprintf(stderr,"NORTH_GROUND %u pc%X phase%u state%X\n",mirror,pc,last.phase,word(p+0x2f4));
   C(!rc&&last.phase==5&&last.reacted&&word(p+0x2f4)==0x701&&!word(p+0x17ac)&&
     !(word(p+0x548)>>16)&&!memcmp(&init->random,&after,sizeof(after)));
   C(!gh_enemy202_hit_0020a178(&last,enemy,&player,5,&pc)&&!memcmp(&init->random,&after,sizeof(after)));
   /* Re-enter on the restarted fall. At 20DA68 saved HP is zero,
    * so the active air interval cannot spend another counter draw. */
   put(p+0x16d0,0x04200302);put(p+0x16d4,0x08000000);
   gh_enemy202_move again={.stage=8};
   C(gh_enemy202_move_00208be0(&again,enemy,&player,elf,elf_bytes)&&
     again.frontier==0x2a8608&&again.state1_phase==8&&again.substate67_motion.complete);
   C(m->motion.offset==word(r.bytes+(p[0x17c3]?0x5e8:0x5e0)));
   const gh_game_mt restarted=init->random;
   put(p+0x2f4,0x10701);put(p+0x16d0,0x04201302);put(p+0x16d4,0x08000000);
   put(p+0x54c,0);put(p+0x3ac,4);memset(p+0x17ca,0,2);
   m->sequence_time=2;put(p+0x41c,0x40000000);put(p+0x430,0x40400000);
   gh_enemy202_hit_call repeat={0};
   C(!gh_enemy202_hit_0020a178(&repeat,enemy,&player,5,&pc)&&repeat.phase==5&&repeat.reacted&&
     !word(p+0x17ac)&&word(p+0x2f4)==0x10701&&!(word(p+0x548)>>16)&&
     !memcmp(&init->random,&restarted,sizeof(restarted)));
   continue;
  }
  /* The same kick is still live at sample 89. The hit doubles the
   * retained power and Heat doubles only the debit. Both mirrors then
   * issue a five-frame fall before 274FE8 selects the flip. */
  if(clip==6){
   if(!hit)continue;
   init->heat[0x10]=1;put(raw+0x15f4,0x510);
   m->sequence_time=89;put(p+0x41c,0x42b20000);put(p+0x430,0x42b40000);put(p+0x3ac,0xdc2);
   put(p+0x16d0,0x04300302);put(p+0x548,(161u<<16)|322u);put(p+0x17ac,166);put(p+0x17b4,5);
   for(unsigned fault=0;fault<3;fault++){
    gh_enemy202_hit_call bad={0};
    if(fault==0)put(p+0x3ac,0xdc0);
    if(fault==1)m->original_call.candidate_offset-=4;
    if(fault==2)put(p+0x560,0x3e3);
    C(gh_enemy202_hit_0020a178(&bad,enemy,&player,5,&pc)&&!bad.phase&&
      (word(p+0x548)>>16)==161&&!memcmp(&init->random,&seeds[hit],sizeof(init->random)));
    if(fault==1)m->original_call.candidate_offset+=4;
    put(p+0x560,item);put(p+0x3ac,0xdc2);
   }
   gh_enemy202_hit_call impact={0};
   C(!gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc)&&impact.phase==5&&impact.reacted&&
     word(p+0x2f4)==0x701&&word(p+0x17ac)==161&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==113&&
     gh_enemy_em27_critical_post(live.model)&&!memcmp(&init->random,&seeds[hit],sizeof(init->random)));
   put(p+0x17ac,137);C(!gh_enemy_em27_critical_post(live.model));put(p+0x17ac,161);
   m->original_call.release_previous=0;C(!gh_enemy_em27_critical_post(live.model));m->original_call.release_previous=1;
   gh_actor_motion_call fall={0};
   const unsigned row=mirror?0x5e8:0x5e0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&mb,word(r.bytes+row),
     word(r.bytes+row+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&fall)&&fall.complete);
   put(p+0x2f4,0x1401);put(p+0x3ac,0x20c);put(p+0x54c,0x40a00000);put(p+0x5f0,0);
   m->sequence_time=13;put(p+0x41c,0x41500000);put(p+0x430,0x41600000);
   for(unsigned fault=0;fault<3;fault++){
    gh_enemy202_move move={.stage=8};gh_game_mt after=seeds[hit];
    put(p+0x17ac,fault==0?137:161);m->original_call.release_previous=fault!=1;
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes));
    if(fault<2)C(move.frontier==0x24c0f0&&!move.state1_phase);
    else{
     C(!gh_game_mt_next_0030f348(&after,&draw));
     C(move.frontier==0x26ef60&&m->flags==2u*(draw&1u)&&m->blend_frames==3&&
       m->motion.offset==word(r.bytes+0x618)&&m->sequence_offset==word(r.bytes+0x61c));
    }
    C(!memcmp(&init->random,&after,sizeof(after)));
   }
   continue;
  }
  /* Before the 6B8 kick winds down, 20A4CC uses the original
   * sample at 63, including 100. CORE 01 reads the same clip and
   * HP snapshot even after Take has selected the fall. */
  if(clip==3){
   if(!hit)continue;
   m->sequence_time=63;put(p+0x41c,0x427c0000);put(p+0x430,0x42800000);put(p+0x3ac,0xdc0);
   put(p+0x548,(274u<<16)|322u);put(p+0x17ac,286);put(p+0x17b4,12);
   gh_enemy202_hit_call impact={0};
   C(!gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc)&&impact.reacted&&impact.phase==5&&
     word(p+0x2f4)==0x701&&word(p+0x17b4)==24&&word(p+0x17ac)==274&&(word(p+0x548)>>16)==250&&
     gh_enemy_em27_critical_post(live.model)&&!memcmp(&init->random,&seeds[hit],sizeof(init->random)));
   put(p+0x17ac,273);C(!gh_enemy_em27_critical_post(live.model));put(p+0x17ac,274);
   put(p+0x560,0x3e3);C(!gh_enemy_em27_critical_post(live.model));put(p+0x560,item);
   m->original_call.release_previous=0;C(!gh_enemy_em27_critical_post(live.model));
   continue;
  }
  gh_enemy202_hit_call kick={0};gh_game_mt after=seeds[hit];
  C(!gh_game_mt_next_0030f348(&after,&draw)&&draw==(hit?1343832029u:1177193840u));
  if(hit)for(unsigned roll=0;roll<2;roll++)C(!gh_game_mt_next_0030f348(&after,&draw));
  int status=gh_enemy202_hit_0020a178(&kick,enemy,&player,5,&pc);
  if(status||kick.reacted!=hit||memcmp(&init->random,&after,sizeof(after)))
   fprintf(stderr,"NORTH_KICK hit%u clip%u pc%X phase%u state%X HP%u MT%u/%u item%X\n",
     hit,clip,pc,kick.phase,word(p+0x2f4),word(p+0x548)>>16,init->random.index,after.index,item);
  C(!status&&kick.phase==5&&kick.reacted==hit&&word(p+0x2f4)==(hit?0x101u:0x7000u)&&
    word(p+0x17ac)==322&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==(hit?310:322)&&
    gh_enemy_entry_has_exchange_item(entry)&&!memcmp(&init->random,&after,sizeof(after)));
  if(!hit)C(gh_enemy_em27_counter_sample(enemy,p));
  C(!gh_enemy202_hit_0020a178(&kick,enemy,&player,5,&pc)&&!memcmp(&init->random,&after,sizeof(after)));
 }
 /* Retain the issued 138/140, 5F0 and 5E0/5E8 pairs through a
  * three-kick Heat chain. 20A5DC refreshes the previous HP only after
  * the incoming sample has been checked. Each retry must stay inert. */
 for(unsigned step=0;step<3;step++)for(unsigned mirror=0;mirror<2;mirror++){
  init->random=seeds[1];memset(init->heat,0,sizeof(init->heat));init->heat[0x10]=1;
  put(raw+0x15f4,0x510);put(raw+0x5e8,29);
  memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  const unsigned hp=113-24*step,clip=step==2?(mirror?0x5e8:0x5e0):step?0x5f0:0x138;
  const unsigned seq=clip+(step?4:8),flags=step==2?0x218:step?0:0x8c0;
  put(p+0x2f4,step==2?0x10701:step?0x10f01:0x11600);p[0x17c3]=(uint8_t)mirror;
  put(p+0x570,0xffff);put(p+0x5a8,0x3f800000);put(p+0x6ec,0);
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+clip),
    word(r.bytes+seq),0,step==2?5:step?3:10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(hp<<16)|322);put(p+0x54c,0);put(p+0x17ac,step?hp+24:161);put(p+0x17b4,step?12:24);
  put(p+0x16d0,step==2?0x04201382:step?0x04200382:0x04200302);
  put(p+0x16d4,step?0x08000000:0x08000400);put(p+0x17cc,step?0x42400000:0);
  put(p+0x16ec,0);put(p+0x16e8,step?0:180);put(p+0x1734,0);put(p+0x1740,0);
  put(p+0x760,996429952u);put(p+0x3ac,flags);put(p+0x5b4,0);memset(p+0x17ca,0,2);
  m->sequence_time=step==2?44:step?30:0;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1},4);
  for(unsigned bad=0;bad<4;bad++){
   gh_enemy202_hit_call reject={0};
   if(bad==0)m->original_call.candidate_offset+=4;
   if(bad==1)put(p+0x560,0x3e3);
   if(bad==2)put(p+0x3ac,flags^1u);
   if(bad==3){if(step)put(p+0x17ac,hp);else put(p+0x6ec,1);}
   C(gh_enemy202_hit_0020a178(&reject,enemy,&player,5,&pc)&&!reject.phase&&
     (word(p+0x548)>>16)==hp&&!memcmp(&init->random,&seeds[1],sizeof(init->random)));
   if(!bad)m->original_call.candidate_offset-=4;
   put(p+0x560,item);put(p+0x3ac,flags);put(p+0x6ec,0);put(p+0x17ac,step?hp+24:161);
  }
  gh_enemy202_hit_call impact={0};
  int rc=gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc);
  if(rc||!impact.reacted)fprintf(stderr,"NORTH_HEAT step%u side%u rc%d pc%X phase%u hp%u state%X\n",
       step,mirror,rc,pc,impact.phase,word(p+0x548)>>16,word(p+0x2f4));
  C(!rc&&impact.reacted&&impact.phase==5&&word(p+0x2f4)==(step?0x701u:0x101u)&&
    word(p+0x17ac)==hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==hp-24);
  const gh_game_mt after=init->random;
  C(!gh_enemy202_hit_0020a178(&impact,enemy,&player,5,&pc)&&(word(p+0x548)>>16)==hp-24&&
    !memcmp(&init->random,&after,sizeof(after)));
  if(!step){
   gh_actor_motion_call recoil={0};put(p+0x17cc,0x43160000);
   C(!gh_actor_motion_call_open_parameters_002a8578(&recoil,m,&mb,word(r.bytes+0x2e0),
     word(r.bytes+0x2e4),0,2,2u*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&recoil)&&recoil.complete);
   put(p+0x2f4,0x10101);put(p+0x16d0,0x04200302);
   /* The marker is issued only after Move releases the attack brace. */
   gh_effect_create_call pending={0};
   C(gh_effect_create_registered_card_stun_part4_00306900(&pending,&actor->view,live.model)==GH_EFFECT_UNSUPPORTED);
   put(p+0x16d4,word(p+0x16d4)&~0x400u);
   gh_effect_create_call fx={0};put(p+0x17ac,hp-12);
   C(gh_effect_create_registered_card_stun_part4_00306900(&fx,&actor->view,live.model)==GH_EFFECT_UNSUPPORTED);
   put(p+0x17ac,hp);
   C(!gh_effect_create_registered_card_stun_part4_00306900(&fx,&actor->view,live.model));
  }
 }
 north_activation_packet(raw,&take);
 /* During the remaining stun, 26F1D8 skips the air counter draw
  * and 4314C0[2A-1] selects 20BAD4 even though HP is positive. */
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned fault=0;fault<8;fault++){
  init->random=expected;memset(init->heat,0,sizeof(init->heat));put(raw+0x2f4,0x10900);
  memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0x10701);p[0x17c3]=(uint8_t)mirror;
  const unsigned row=mirror?0x5e8:0x5e0;gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row),
    word(r.bytes+row+4),0,5,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(41u<<16)|322u);put(p+0x54c,0);put(p+0x17ac,fault==2?41:65);put(p+0x17b4,12);
  put(p+0x16d0,0x04201382);put(p+0x16d4,0x08000000);put(p+0x6ec,0);
  put(p+0x16e8,0);put(p+0x16ec,0);put(p+0x17cc,fault==3?0:0x42200000);put(p+0x1734,0);put(p+0x1740,0);
  put(p+0x3ac,fault==4?0x20c:4);m->sequence_time=8;put(p+0x41c,0x41000000);put(p+0x430,0x41100000);
  put(raw+0x1674,fault==5?0:0x2a);
  if(fault==1)put(p+0x560,0x3e3);
  if(fault==6)m->original_call.candidate_offset+=4;
  if(fault==7)m->original_call.release_previous=0;
  gh_enemy202_hit_call pulse={0};pc=0;
  int rc=gh_enemy202_hit_0020a178(&pulse,enemy,&player,5,&pc);
  if(!!rc!=!!fault)fprintf(stderr,"NORTH_EXIT side%u bad%u pc%X phase%u hp%u state%X\n",
     mirror,fault,pc,pulse.phase,word(p+0x548)>>16,word(p+0x2f4));
  if(fault)C(rc&&!pulse.phase&&(word(p+0x548)>>16)==41);
  else{
   C(!rc&&pulse.phase==5&&pulse.reacted&&pulse.effect==0x2a&&word(p+0x2f4)==0x301&&
     word(p+0x17ac)==41&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==36);
   C(!gh_enemy202_hit_0020a178(&pulse,enemy,&player,5,&pc)&&(word(p+0x548)>>16)==36);
   put(p+0x16d0,0x04200382);C(gh_enemy_heat_exhaustion_post(enemy,p,&player));
   put(p+0x16d0,0x04201382);
   for(unsigned clip=0x548;clip<=0x568;clip+=8){
    const int land=clip>=0x560;
    p[0x2f6]=land?2:0;gh_actor_motion_call fly={0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&fly,m,&mb,word(r.bytes+clip),
      word(r.bytes+clip+4),0,land?5:2,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&fly)&&fly.complete);
    if(land)p[0x2f6]=3;
    C(gh_actor_motion_bound_em27_recoil(m));
    C(!gh_actor_motion_parameters_supported(&mb,word(r.bytes+clip),word(r.bytes+clip+4),0,
      land?5u:2u,2u*(1-mirror)));
    if(clip==0x558)check_north_wall_rows(m,p,effects);
    if(!land)for(unsigned index=4;index<=8;index+=4){
     gh_effect_create_call trail={0};
     C(!gh_effect_create_enemy_knockdown_model_002a8608(&trail,&actor->view,index,live.model)&&
       trail.request.index==index&&trail.configuration_nested_flags==(mirror?0x80:0));
    }
    p[0x17c3]^=1;C(!gh_actor_motion_bound_em27_recoil(m));p[0x17c3]^=1;
    m->original_call.release_previous=0;C(!gh_actor_motion_bound_em27_recoil(m));m->original_call.release_previous=1;
    m->original_call.candidate_offset+=4;C(!gh_actor_motion_bound_em27_recoil(m));m->original_call.candidate_offset-=4;
    const uint32_t item=word(p+0x560);put(p+0x560,0x3e3);
    gh_effect_create_call bad={0};
    C(!gh_actor_motion_bound_em27_recoil(m)&&
      gh_effect_create_enemy_knockdown_model_002a8608(&bad,&actor->view,4,live.model)==GH_EFFECT_UNSUPPORTED);
    put(p+0x560,item);
   }
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
 }
 /* 257E64 follows 2705D8 even on the ending sample. A positive
  * 16C0 makes the subsequent 262AF8 decision observable without MT. */
 for(unsigned sample=0;sample<3;sample++)for(unsigned fault=0;fault<5;fault++){
  init->random=expected;memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  put(p+0x2f4,0xd01);put(p+0x548,(26u<<16)|322u);put(p+0x6ec,0);
  put(p+0x17ac,41);put(p+0x17b4,5);p[0x17c3]=0;
  gh_actor_motion_call stand={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&stand,m,&mb,word(r.bytes+0x360),
    word(r.bytes+0x364),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&stand)&&stand.complete);
  put(p+0x2f4,sample==0?0x10d01:sample==1?0:0x800);put(p+0x3ac,0x10);
  put(p+0x16d0,0x04200302);put(p+0x16d4,0x08000000);put(p+0x16c0,0x3f800000);
  put(p+0x618,0x42800000);put(p+0x760,0);put(p+0x17cc,0);
  m->sequence_time=fault==3?40.0f:sample?58.0f:42.0f;m->sequence_window=0;m->step_dt=1;
  memcpy(p+0x41c,&m->sequence_time,4);p[0x436]=(uint8_t)(sample!=0);
  put(p+0x430,sample?0x42680000:0x422c0000);
  if(fault==1)put(p+0x17ac,40);
  if(fault==2)m->original_call.release_previous=0;
  if(fault==4)m->original_call.candidate_offset+=4;
  gh_enemy202_move rise={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,
    .state1_phase=6,.substate67_stage=236,.wait_resource=r.source};
  (void)gh_enemy202_move_00208be0(&rise,enemy,&player,elf,elf_bytes);
  if((word(p+0x2f4)==0x1300)==!!fault)
   fprintf(stderr,"NORTH_RISE sample%u bad%u pc%X state%X stage%u\n",sample,fault,rise.frontier,word(p+0x2f4),rise.substate67_stage);
  C((word(p+0x2f4)==0x1300)==!fault&&!memcmp(&init->random,&expected,sizeof(expected)));
 }
 /* 114120 hits the exchanged MD0 while the grab or combo still owns
  * the last sample. The pressure rise and damage must run only once. */
 north_activation_packet(raw,&take);
 for(unsigned sample=0;sample<3;sample++)for(unsigned mirror=0;mirror<2;mirror++)
 for(unsigned fault=0;fault<6;fault++){
  init->random=expected;memcpy(init->heat,old_heat,sizeof(old_heat));init->heat[0x10]=1;
  memcpy(p,saved,actor->view.size);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  const unsigned row_id=sample==2?0x138:0x50c;
  put(p+0x2f4,sample==2?0x11600:0x14b00);p[0x17c3]=(uint8_t)mirror;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row_id),
    word(r.bytes+row_id+8),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  put(p+0x548,(166u<<16)|322u);put(p+0x54c,0);put(p+0x17ac,166);put(p+0x17b4,12);
  put(p+0x16d0,0x04200a02);put(p+0x16d4,0x08000000);put(p+0x6ec,0);
  put(p+0x16e8,100);put(p+0x16ec,0);put(p+0x17cc,0);put(p+0x1734,0);put(p+0x1740,0);
  put(p+0x3ac,sample==0);m->sequence_time=sample==0?26.999998f:sample==1?42.f:74.4f;
  memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){m->sequence_time+1.5f},4);
  if(fault==1)put(p+0x560,0x3e3);
  if(fault==2)m->original_call.candidate_offset-=4;
  if(fault==3)put(p+0x3ac,sample!=0);
  if(fault==4)put(p+0x16e8,196);
  put(raw+0x1674,fault==5?0:0x2a);
  gh_enemy202_hit_call wave={0};pc=0;
  int rc=gh_enemy202_hit_0020a178(&wave,enemy,&player,5,&pc);
  if(!!rc!=!!fault)fprintf(stderr,"NORTH_WAVE row%X m%u bad%u pc%X phase%u hp%u state%X\n",
    row_id,mirror,fault,pc,wave.phase,word(p+0x548)>>16,word(p+0x2f4));
  if(fault)C(rc&&!wave.phase&&(word(p+0x548)>>16)==166&&word(p+0x16e8)==(fault==4?196u:100u));
  else{
   C(!rc&&wave.phase==5&&wave.reacted&&wave.effect==0x2a&&word(p+0x2f4)==0x101);
   C(!gh_enemy202_hit_0020a178(&wave,enemy,&player,5,&pc)&&gh_enemy_em27_activation_take(enemy,p,&player));
   C(word(p+0x17ac)==166&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==161&&word(p+0x16e8)==105);
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
 }
 init->random=expected;memcpy(init->heat,old_heat,sizeof(old_heat));enemy->hitareas.units[0]=original_take;
 C(!gh_hitarea_shapes_abort_object(give,&pc)&&!gh_hitarea_shapes_abort_object(&take,&pc));
 C(!gh_hitarea_object_release_empty_001fe278(give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 puts("PASS north EM27 kick and counter, attack and retreat, retained assigned item");
 memcpy(p,saved,actor->view.size);free(saved);*m=original;live.model->motion_owner=old_owner;
}

/* R101 return: the same registered EM00 actor counters after 24DA80
 * or while closing a 235338 grab. Keep the live EMS and real MD0. */
static void r101_md0_wave_counter(gh_enemy_ems *owner,gh_room_state *room,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,unsigned stamp,gh_game_effects *effects)
{
 const int side=stamp==23;
 unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=stamp)++physical;
 C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;
 const uint8_t enabled=row[11];row[11]&=0x7f;
 uint32_t pc=0,handle=0;gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&set,stamp,&actor,&pc)&&actor);
 row[11]=enabled;
 gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 const gh_object_view r=entry->resource;
 uint8_t *p=actor->view.bytes;
 C(entry->initialize.model.occurrence==0&&gh_enemy_entry_model_is_default_counter(live.model)&&
   word(p+0x564)==0x200&&p[0x1650]==(side?6:4)&&r.file_extent>0x5f0);
 gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion original=*m;
 const gh_actor_motion *owner_motion=live.model->motion_owner;
 const gh_motion_ik_globals *previous_blend=live.model->blend_globals;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);put(raw+0x2f4,0x10b00);put(raw+0x5e8,29);put(raw+0x15f4,0x520);
 memcpy(player.alias_f0,(float[]){0,0,2},12);
 gh_game_camera *previous_camera=init->active_camera;const gh_game_camera identity=init->camera;
 gh_game_pl_camera plcam={0};C(!gh_game_camera_construct_pl_00139bc8(&plcam,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=plcam.identity;memcpy(plcam.fields+0x200,(float[]){0,0,2},12);memcpy(plcam.fields+0x210,(float[]){0,2,-3},12);
 gh_object_opacity_environment opacity={.init=init,.camera=&plcam,.current_player=&player,.player_binding_known=1};
 const gh_game_mt saved_mt=init->random;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64],heat[sizeof(init->heat)];
 uint8_t *saved=malloc(actor->view.size);C(saved&&body->bytes&&body->size>=sizeof(packet));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
 uint8_t *score=entry->b.save.bytes+0x1c;const uint32_t old_score=word(score);
 /* A registered plain MD0 keeps its interrupted short-attack C1
  * while 253DE8 consumes a SEQ100-amplified Give12. Pursuit belongs
  * to the action, independently of the occurrence's room/appearance.
  * The actual 150/154 pair owns frames21/22 and its SEQ100 interval. */
 {
   unsigned amplified_samples = 0;
   for (unsigned pursuit = 0; pursuit < 2; pursuit++) {
     const unsigned row_id = 0x150;
     memcpy(p, saved, actor->view.size);
     memcpy(init->heat, heat, sizeof(heat));
     init->heat[0x10] = 0;
     *source = &player;
     put(body->bytes + 0x40, 0);
     put(body->bytes + 0x44, 0x0012000a);
     put(body->bytes + 0x4c, 12);
     put(body->bytes + 0x60, 3);
     put(p + 0x2f4, 0x11500);
     put(p + 0x548, 74u << 16 | 74u);
     put(p + 0x16c4, 0);
     put(p + 0x16d0, 0x04200002u | (pursuit ? 0x20000000u : 0));
     put(p + 0x16d4, 0x08000000);
     put(p + 0x16ec, 0);
     p[0x17c3] = 0;
     p[0x17b8] = 1;
     put(p + 0x570, 0xffff);
     put(p + 0x104, 0);
     turn_release_probe release = {0};
     *m = (gh_actor_motion){.bound = 1,
                            .complete = 1,
                            .b = {.model = live.model,
                                  .work = work,
                                  .resource = r.bytes,
                                  .resource_bytes = r.file_extent,
                                  .ik_globals = &ik,
                                  .effect = turn_release,
                                  .context = &release}};
     live.model->motion_owner = m;
     gh_actor_motion_call bind = {0};
     C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, word(r.bytes + row_id),
                                                      word(r.bytes + row_id + 4), 0, 10, 0, 1) &&
       !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
     for (unsigned frame = 21; frame <= 22; frame++) {
       const float sample = (float)frame;
       put(p + 0x2f4, 0x11500);
       put(p + 0x444, 0x3f800000);
       put(p + 0x3a8, 0x3f800000);
       memcpy(p + 0x430, &sample, 4);
       C(!gh_actor_motion_sequence_002c7fd0(m, 1, GH_STATIC_BINARY32_REFERENCE, &pc));
       C((word(p + 0x3ac) & 0x100u) != 0);
       amplified_samples++;
       put(p + 0x2f4, 0x701);
       put(p + 0x548, 50u << 16 | 74u);
       put(p + 0x17ac, 74);
       put(p + 0x17b4, 24);
       p[0x17b0] = 14;
       memcpy(p + 0x17ca, &(uint16_t){9}, 2);
       const gh_game_mt before = init->random;
       C(gh_enemy_em00_unarmed_knockdown(enemy, &player));
       put(p + 0x17ac, 73);
       C(!gh_enemy_em00_unarmed_knockdown(enemy, &player));
       put(p + 0x17ac, 74);
       put(body->bytes + 0x4c, 24);
       C(!gh_enemy_em00_unarmed_knockdown(enemy, &player));
       put(body->bytes + 0x4c, 12);
       m->original_call.candidate_offset++;
       C(!gh_enemy_em00_unarmed_knockdown(enemy, &player));
       m->original_call.candidate_offset--;
       *source = NULL;
       C(!gh_enemy_em00_unarmed_knockdown(enemy, &player));
       *source = &player;
       C(!memcmp(&before, &init->random, sizeof(before)) && word(p + 0x548) == (50u << 16 | 74u));
     }
   }
   C(amplified_samples == 4);
   memcpy(p, saved, actor->view.size);
   memcpy(body->bytes, packet, sizeof(packet));
   memcpy(init->heat, heat, sizeof(heat));
   *source = old;
   *m = original;
   live.model->motion_owner = owner_motion;
   live.model->blend_globals = previous_blend;
 }
 if(side){
  check_r101_fall_parts(live,actor,effects);
  /* Same published Give12, including an interrupted linked pair.
   * SEQ100 doubles the retained power. Active Heat doubles the HP
   * debit independently, including on the final short recoil. */
  static const struct { unsigned row,delta,blend,action,hp,flags;float sample; } contacts[]={
   {0x1b8,4,5,0x14200,74,0x10,57},{0x1c0,4,10,0x16500,74,0,16},
   {0x1ac,8,10,0x11500,50,0,32},{0x18c,8,10,0x11500,74,0x900,14.4f},
   {0x2e8,4,2,0x10101,2,0x10,44},
   {0x12c,8,10,0x11500,2,0x840,8.75f},{0x1ac,8,10,0x11500,2,0x800,10.5f},
   {0x380,4,5,0x10102,0,0x208,10},{0x388,4,5,0x10102,0,0x208,10}
  };
  for(unsigned j=0;j<sizeof(contacts)/sizeof(*contacts);j++){
   const unsigned at=contacts[j].row,hp=contacts[j].hp,flags=contacts[j].flags;
   const int expired=flags==0x840||flags==0x800||flags==0x208;
   const unsigned power=expired?5:(flags&0x100)?24:12;
   memcpy(p,saved,actor->view.size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=!expired;
   memcpy(score,&(uint16_t){4000},2);*source=&player;put(raw+0x15f4,0x530);
   put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
   put(p+0x2f4,contacts[j].action);put(p+0x548,hp<<16|74u);put(p+0x54c,0);
   put(p+0x16d0,0x24200002);put(p+0x16d4,contacts[j].action==0x11500?0x08000400:0x08000000);
   put(p+0x17cc,0);put(p+0x1740,0);put(p+0x1734,0);put(p+0x770,0);put(p+0x16e8,0);
   put(p+0x17ac,!hp||hp==74?0:hp+24);put(p+0x17b4,hp==74?0:12);
   if(expired){north_activation_packet(raw,body);put(raw+0x2f4,0x10900);}
   p[0x17c3]=0;memset(p+0x17b9,1,5);
   put(p+0x760,0x3f800000);put(p+0x5a8,0x3f800000);put(p+0x104,0);memset(actor->view.alias_f0,0,12);
   turn_release_probe release={0};
   *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=live.model,.work=work,.resource=r.bytes,
     .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release}};
   live.model->motion_owner=m;gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+at),
     word(r.bytes+at+contacts[j].delta),0,contacts[j].blend,0,1)&&
     !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   m->sequence_time=contacts[j].sample;m->sequence_window=at==0x18c?1.2f:at==0x12c?1.25f:at==0x1ac&&expired?1.5f:1;
   put(p+0x3ac,flags);memcpy(p+0x41c,&m->sequence_time,4);
   memcpy(p+0x430,&(float){m->sequence_time+m->sequence_window},4);
   init->random=saved_mt;
   for(unsigned fault=0;fault<3;fault++){
    if(!fault)m->original_call.candidate_offset++;
    if(fault==1)p[0x3ac]^=4;
    if(fault==2)raw[expired?0x1684:0x15f4]^=0x10;
    gh_enemy202_hit_call invalid={0};
    C(gh_enemy202_hit_0020a178(&invalid,enemy,&player,5,&pc)&&!invalid.phase&&
      word(p+0x548)>>16==hp&&!memcmp(&init->random,&saved_mt,sizeof(saved_mt)));
    if(!fault)m->original_call.candidate_offset--;
    if(fault==1)p[0x3ac]^=4;
    if(fault==2)raw[expired?0x1684:0x15f4]^=0x10;
   }
   gh_enemy202_hit_call hit={0};
   const int rc=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
   if(rc||hit.phase!=5)fprintf(stderr,"Heat row%X pc%X phase%u hp%u action%X\n",at,pc,hit.phase,word(p+0x548)>>16,word(p+0x2f4));
   C(!rc&&hit.reacted&&hit.phase==5&&word(p+0x17ac)==hp&&word(p+0x17b4)==power&&
     word(p+0x2f4)==(expired?(hp?0x301u:0x1301u):hp<=power*2||power==24?0x701u:0x101u));
   const gh_game_mt after=init->random;
   C(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&word(p+0x17ac)==hp&&
     word(p+0x548)>>16==(hp>power*2?hp-power*2:0)&&!memcmp(&init->random,&after,sizeof(after)));
   if(expired){
    gh_game_mt expected=saved_mt;uint32_t draw;
    if(!hp)C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
    C(gh_enemy_md0_exhaustion_reaction(enemy,&player)&&!memcmp(&expected,&after,sizeof(after)));
    put(p+0x17ac,hp?6:1);C(!gh_enemy_md0_exhaustion_reaction(enemy,&player));put(p+0x17ac,hp);
    put(p+0x16d4,0x08000000);C(gh_enemy_md0_exhaustion_reaction(enemy,&player));
    if(!hp){
     stamp9_6b_sound_probe voice={.pause=1};
     m->b.sound=stamp9_6b_record_sound;m->b.sound_context=&voice;
     gh_enemy202_move move={.stage=8,.player_aux_698_known=1,.damage=hit};
     C(!gh_enemy202_move_bind_opacity(&move,&opacity));
     const unsigned count=p[0x1866];
     C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x2cba48&&
       move.pending_ai_pc==0x259548&&voice.calls==1&&p[0x1866]==(uint8_t)(count+1));
     C(!gh_game_mt_next_0030f348(&expected,&draw)&&p[0x17c3]==(draw&1)&&
       m->motion.offset==word(r.bytes+0x608)&&m->sequence_offset==word(r.bytes+0x60c)&&
       m->blend_frames==3&&m->flags==2*p[0x17c3]);
     m->original_call.candidate_offset++;
     C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x259548&&voice.calls==1);
     m->original_call.candidate_offset--;voice.pause=0;
     C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&voice.calls==2&&
       p[0x1866]==(uint8_t)(count+1)&&gh_actor_motion_bound_landed_wave(m)&&
       word(p+0x2f4)==0x11301u&&word(p+0x3ac)==0x208&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
   }
  }
  memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));
  init->random=saved_mt;memcpy(init->heat,heat,sizeof(heat));put(raw+0x15f4,0x520);
  memset(raw+0x1660,0,0x25);put(raw+0x2f4,0x10b00);
  put(score,old_score);*source=old;*m=original;live.model->motion_owner=owner_motion;live.model->blend_globals=previous_blend;
  {
  /* 2516C8's mode-four body contact is power one. The second actor
   * is still in the two-hit reaction when the cooldown expires. */
  gh_game_title_player *collider=NULL;
  C(!gh_enemy_manager_get_00290868(init,24,&collider)&&collider&&collider!=actor);
  const uint32_t from_state=word(collider->view.bytes+0x2f4),manager=word(init->enemies+0x514);
  put(init->enemies+0x514,0);init->heat[0x10]=0;
  put(collider->view.bytes+0x2f4,0x10901);
  *source=&collider->view;
  put(body->bytes+0x40,UINT32_MAX);put(body->bytes+0x44,0x002e0000);
  put(body->bytes+0x4c,1);put(body->bytes+0x60,3);
  put(p+0x2f4,0x10101);put(p+0x548,38u<<16|74u);put(p+0x54c,0);
  put(p+0x17ac,50);put(p+0x17b4,12);put(p+0x3ac,0);
  put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);
  put(p+0x770,0);put(p+0x1740,0);put(p+0x1734,0);p[0x17bc]=p[0x17bd]=1;
  for(unsigned bad=0;bad<4;bad++){
   uint8_t *field=bad==0?collider->view.bytes+0x2f5:bad==1?body->bytes+0x4c:bad==2?p+0x1650:p+0x17ac;
   *field^=1;
   gh_enemy202_hit_call deny={0};
   C(gh_enemy202_hit_0020a178(&deny,enemy,&player,5,&pc)&&!deny.phase&&
     word(p+0x548)>>16==38&&!memcmp(&saved_mt,&init->random,sizeof(saved_mt)));
   *field^=1;
  }
  gh_enemy202_hit_call bump={0};
  C(!gh_enemy202_hit_0020a178(&bump,enemy,&player,5,&pc)&&bump.phase==5&&bump.reacted&&
    word(p+0x2f4)==0x1101&&word(p+0x548)>>16==37&&word(p+0x17ac)==38&&word(p+0x17b4)==1);
  const gh_game_mt after_bump=init->random;
  C(!gh_enemy202_hit_0020a178(&bump,enemy,&player,5,&pc)&&word(p+0x548)>>16==37&&
    !memcmp(&after_bump,&init->random,sizeof(after_bump)));
  put(collider->view.bytes+0x2f4,from_state);put(init->enemies+0x514,manager);
  init->random=saved_mt;memcpy(init->heat,heat,sizeof(heat));
  /* The same 50C call feeds CORE01 before the first Move and the
   * amplified fall afterwards. The later rise has its own SEQ208. */
  for(unsigned phase=0;phase<3;phase++){
   const unsigned row_id=phase==2?0x368:0x50c;
   const unsigned seq=row_id+(phase==1?8:4);
   memcpy(p,saved,actor->view.size);*source=&player;
   put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);
   put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
   put(p+0x2f4,phase==2?0x10d01:0x14b00);put(p+0x548,37u<<16|74u);put(p+0x54c,0);
   put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);
   put(p+0x16ec,0);p[0x17c3]=0;p[0x17b8]=1;
   turn_release_probe release={0};
   *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=live.model,.work=work,.resource=r.bytes,
     .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release}};
   live.model->motion_owner=m;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row_id),word(r.bytes+seq),
     0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   const float sample=phase==2?3.0f:22.499996f;memcpy(p+0x430,&sample,4);
   C(!gh_actor_motion_sequence_002c7fd0(m,phase==2?1.0f:1.5f,GH_STATIC_BINARY32_REFERENCE,&pc)&&
     (word(p+0x3ac)&0xffff)==(phase==2?0x208:0x900));
   put(p+0x2f4,0x701);put(p+0x548,phase==2?74:13u<<16|74u);
   put(p+0x17ac,phase==2?1:37);put(p+0x17b4,phase==2?12:24);
   p[0x17b0]=15;memcpy(p+0x17ca,&(uint16_t){10},2);
   C(gh_enemy_em00_critical_post(live.model)==(phase!=2));
   p[0x17b0]=14;memcpy(p+0x17ca,&(uint16_t){9},2);
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
   m->original_call.candidate_offset++;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
   m->original_call.candidate_offset--;p[0x1650]=0;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  }
  }
  /* 20A524 retains the final two HP until 28FB88 consumes Give12.
   * Both orientations still own the 213710 approach at 253DE8. */
  for(unsigned mirror=0;mirror<2;mirror++){
   memcpy(p,saved,actor->view.size);*source=&player;
   put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);
   put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
   put(p+0x2f4,0x10600);put(p+0x548,2u<<16|74u);put(p+0x54c,0);
   put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);
   put(p+0x16ec,0);p[0x17c3]=(uint8_t)mirror;
   turn_release_probe release={0};
   *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=live.model,.work=work,.resource=r.bytes,
     .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release}};
   live.model->motion_owner=m;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0xc0),word(r.bytes+0xc4),
     0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x430,0x41980000);
   C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&!(word(p+0x3ac)&0xffff));
   put(p+0x2f4,0x701);put(p+0x548,74);put(p+0x17ac,2);put(p+0x17b4,12);
   p[0x17b0]=14;memcpy(p+0x17ca,&(uint16_t){9},2);
   C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
   p[0x17c3]^=1;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));p[0x17c3]^=1;
   put(p+0x17ac,0);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
   put(p+0x17ac,13);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));put(p+0x17ac,2);
   m->original_call.candidate_offset++;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
  }
  /* 20D398 refunds the raw Take during several 21A538 swings. The
   * original actor retains its selected low or high sequence at 23E784. */
  static const unsigned refund[][4]={{0x12c,11,0x840,4},{0x18c,8,0x800,4},
      {0x19c,6,0x800,4},{0x19c,3,0x800,8}};
  for(unsigned i=0;i<sizeof(refund)/sizeof(*refund);i++){
   const unsigned clip=refund[i][0];
   memcpy(p,saved,actor->view.size);put(p+0x2f4,0x11500);put(p+0x548,14u<<16|74u);
   put(p+0x16d0,0x24200002);put(p+0x16d4,0x08000000);p[0x17c3]=0;
   turn_release_probe release={0};
   *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=live.model,.work=work,.resource=r.bytes,
     .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release}};
   live.model->motion_owner=m;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+clip),word(r.bytes+clip+refund[i][3]),
     0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   const float time=refund[i][3]==8?3.599999f:(float)refund[i][1];
   put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);memcpy(p+0x430,&time,4);
   int ended=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
     m->sequence_time==time&&(word(p+0x3ac)&65535)==refund[i][2]);
   put(p+0x2f4,0x7000);put(p+0x17ac,14);put(p+0x17b4,12);
   C(gh_enemy_em00_attack_counter_sample(enemy,p));
   p[0x3ad]^=8;C(!gh_enemy_em00_attack_counter_sample(enemy,p));p[0x3ad]^=8;
   p[0x17ac]++;C(!gh_enemy_em00_attack_counter_sample(enemy,p));p[0x17ac]--;
   p[0x17c3]=1;C(!gh_enemy_em00_attack_counter_sample(enemy,p));p[0x17c3]=0;
   m->original_call.candidate_offset++;C(!gh_enemy_em00_attack_counter_sample(enemy,p));
  }
  /* The same 230F20 leader takes Give12 on both sides of SEQ100.
   * A second contact during 253DE8 uses the already bound 5E0. */
  for(unsigned trial=0;trial<3;trial++){
   const int falling=trial==2;
   const unsigned row=falling?0x5e0:0x1b8,hp=falling?50:74,power=trial==1?24:12;
   memcpy(p,saved,actor->view.size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
   memcpy(score,&(uint16_t){4000},2);*source=&player;
   put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
   put(p+0x2f4,falling?0x10701:0x14200);put(p+0x548,hp<<16|74);put(p+0x54c,0);
   put(p+0x16d0,falling?0x24201002:0x24200002);put(p+0x16d4,0x08000000);
   put(p+0x17cc,0);put(p+0x1740,0);put(p+0x1734,0);p[0x17c3]=0;
   put(p+0x760,0x3f800000);put(p+0x5a8,0x3f800000);put(p+0x104,0);memset(actor->view.alias_f0,0,12);
   turn_release_probe release={0};
   const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
     .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
   *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
   gh_actor_motion_call bind={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+row),word(r.bytes+row+4),
     0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
   put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);
   put(p+0x430,falling?0x40000000:trial?0x41b80000:0x41980000);
   C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
     (word(p+0x3ac)&65535)==(falling?4u:trial?0x920u:0x820u));
   gh_game_mt expected;uint32_t draw;gh_game_mt_seed_0030f2b0(&expected,1);
   init->random=expected;
   if(power==12)C(!gh_game_mt_next_0030f348(&expected,&draw)&&draw%6);
   gh_enemy202_move move={.stage=2};
   int result=gh_enemy202_hit_0020a178(&move.damage,enemy,&player,5,&pc);
   if(result||move.damage.phase!=5||!move.damage.reacted)
    fprintf(stderr,"side trial%u rc%d pc%X phase%u reaction%u hp%u saved%u power%u flags%X mode%u choice%u motion%u rng%u\n",
     trial,result,pc,move.damage.phase,move.damage.reacted,word(p+0x548)>>16,word(p+0x17ac),word(p+0x17b4),
     word(p+0x16d0),p[0x17bd],p[0x17b8],m->motion.frames,init->random.index);
   C(!result&&move.damage.phase==5&&move.damage.reacted);
   C(word(p+0x17ac)==hp&&word(p+0x17b4)==power&&word(p+0x548)>>16==hp-power&&
      word(p+0x2f4)==(falling?0x10701u:0x701u)&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!falling){
    p[0x17b0]=14;memcpy(p+0x17ca,&(uint16_t){9},2);
    C(gh_enemy_em00_unarmed_knockdown(enemy,&player));
    put(p+0x17ac,hp-1);C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));put(p+0x17ac,hp);
    m->original_call.candidate_offset++;C(!gh_enemy_em00_unarmed_knockdown(enemy,&player));
   }
  }
  puts("PASS R101 side arena 230F20 Give12, doubled damage and a second airborne Take");
  /* After 259A88 the mirrored 98/9C idle yields to B0/B4. */
  memcpy(p,saved,actor->view.size);p[0x17c3]=1;put(p+0x2f4,0);
  put(p+0x5a8,0x3f800000);put(p+0x618,0x40800000);put(p+0x1734,0);put(p+0x104,0);
  memset(actor->view.alias_f0,0,12);memcpy(p+0x16a0,(float[]){0,0,4},12);
  turn_release_probe release={0};
  const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
    .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call idle={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&mb,word(r.bytes+0x98),word(r.bytes+0x9c),
    0,10,2,1)&&!gh_actor_motion_call_step_002a8578(&idle)&&idle.complete);
  put(p+0x2f4,0x500);
  const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
  gh_game_mt expected=init->random;
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)p[0x17c3]=2;
   if(bad==1)p[0x2f7]=1;
   if(bad==2)put(p+0x6ec,1);
   gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x2130c8};
   C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elf_bytes)&&reject.frontier==0x2130c8&&
     !reject.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
   p[0x17c3]=1;p[0x2f7]=0;put(p+0x6ec,0);
  }
  uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move walk={.stage=10,.pending_ai_pc=0x2130c8};
  for(unsigned pass=0;pass<2;pass++)
   C(gh_enemy202_move_00208be0(&walk,enemy,&player,elf,elf_bytes)&&walk.frontier==0x157c18&&
     word(p+0x2f4)==0x10500&&m->motion.offset==word(r.bytes+0xb0)&&m->sequence_offset==word(r.bytes+0xb4)&&
     m->flags==2&&word(p+0x5f4)==120+draw%60&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* A later Give12 interrupted the two-frame front recoil. 20CEE8
   * restored HP, so 214DE0 seeks frame five without another draw. */
  memcpy(p,saved,actor->view.size);put(p+0x2f4,0xa00);put(p+0x16d0,0x24200002);
  put(p+0x16d4,0x08000000);p[0x17c3]=0;put(p+0x17c4,UINT32_MAX);put(p+0x17c8,0);
  put(p+0x548,50u<<16|74);put(p+0x17ac,50);put(p+0x17b4,12);
  put(p+0x5a8,0x3f800000);put(p+0x104,0);put(p+0x54c,0);memset(actor->view.alias_f0,0,12);
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  gh_actor_motion_call recoil={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&recoil,m,&mb,word(r.bytes+0x2e0),word(r.bytes+0x2e4),
    0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&recoil)&&recoil.complete);
  put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,0x40000000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&m->sequence_time==2);
  gh_enemy202_move evade={.stage=10,.pending_ai_pc=0x214de0,.damage={.phase=5,.effect=0x12}};
  for(unsigned bad=0;bad<4;bad++){
   gh_enemy202_move reject=evade;
   if(!bad)put(p+0x17ac,62);
   if(bad==1)reject.damage.reacted=1;
   if(bad==2)put(body->bytes+0x4c,11);
   if(bad==3)m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&reject,enemy,&player,elf,elf_bytes)&&reject.frontier==0x214de0&&
     !reject.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
   put(p+0x17ac,50);put(body->bytes+0x4c,12);
   if(bad==3)m->original_call.candidate_offset--;
  }
  for(unsigned pass=0;pass<2;pass++)
   C(gh_enemy202_move_00208be0(&evade,enemy,&player,elf,elf_bytes)&&evade.frontier==0x157c18&&
     word(p+0x2f4)==0x10a00&&m->motion.offset==word(r.bytes+0xec)&&m->sequence_offset==word(r.bytes+0xf0)&&
     m->original_call.start_frame_bits==0x40a00000&&m->flags==0x40&&word(p+0x54c)==0x41700000&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  enemy->b.canonical_rate=rate;
  goto restore_wave;
 }
 for(unsigned test=0;test<8;test++){
  const unsigned approach=test>=6,grab=!approach&&(test&1),rank=test<2?2:test<4?3:5;
  memcpy(p,saved,actor->view.size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(score,&(uint16_t){rank==2?1000:rank==3?3000:4000},2);*source=&player;
  put(body->bytes+0x40,0);put(body->bytes+0x44,0x0012000a);put(body->bytes+0x4c,12);put(body->bytes+0x60,3);
  const unsigned hp=approach||grab?74:62;
  put(p+0x2f4,approach?0x6b00:grab?0x4b00:0x101);put(p+0x548,hp<<16|74);put(p+0x54c,0);
  put(p+0x16d0,approach?0x04008000:0x04200002);put(p+0x16d4,0x08000000);put(p+0x17cc,0);put(p+0x1740,0);put(p+0x1734,0);
  put(p+0x760,0x3f800000);put(p+0x5a8,0x3f800000);put(p+0x104,0);memset(actor->view.alias_f0,0,12);
  turn_release_probe release={0};
  const gh_actor_motion_bindings mb={.model=live.model,.work=work,.resource=r.bytes,
   .resource_bytes=r.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
  *m=(gh_actor_motion){.b=mb,.bound=1,.complete=1};live.model->motion_owner=m;
  const unsigned clip=approach?(test==6?0x3c4:0x3ec):grab?0x50c:rank==2?0x2e0:0x2e8;
  p[0x17c3]=!approach&&rank==5;
  gh_actor_motion_call bind={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&mb,word(r.bytes+clip),word(r.bytes+clip+(grab&&rank==5?8:4)),
    0,grab||approach?10:2,2*p[0x17c3],1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;put(p+0x444,0x3f800000);put(p+0x3a8,0x3f800000);put(p+0x430,approach?0x41700000:grab?0x41400000:0x40000000);
  int ended=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&m->sequence_time==(approach?15:grab?12:2)&&(word(p+0x3ac)&65535)==(grab?0x800u:0));
  gh_game_mt expected;uint32_t draw;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);
  /* The two return contacts at 9841/9784 start two draws before
   * the reported stops (block 80, index 565 or 302). */
  for(unsigned i=0;i<80*624+((test&1)?300:563);++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  init->random=expected;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  C(!gh_enemy202_hit_0020a178(&move.damage,enemy,&player,2,&pc)&&
    move.damage.effect==0x12&&!move.damage.reacted&&move.damage.phase==5&&word(p+0x2f4)==0x7000&&
    word(p+0x17ac)==hp&&(word(p+0x548)>>16)==hp&&
    !gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&init->random,&expected,sizeof(expected)));
  release.pause=1;memcpy(p+0x570,&(uint16_t){321},2);put(p+0x574,2);
  const gh_actor_motion prior=*m;
  const uint32_t next=word(p+0x430);
  for(unsigned bad=0;bad<14;++bad){
   gh_enemy202_move attempt=move;
   if(bad==0)attempt.damage.reacted=1;
   if(bad==1)*source=NULL;
   if(bad==2)p[0x17ac]++;
   if(bad==3)p[0x640]++;
   if(bad==4)m->original_call.release_previous=0;
   if(bad==5)m->b.borrowed_resource_handle=1;
   if(bad==6)put(p+0x430,0);
   if(bad==7)p[0x436]=1;
   if(bad==8)m->sequence_time++;
   if(bad==9)p[0x3ad]^=8;
   if(bad==10)m->blend_frames=m->original_call.blend_frames=5;
   if(bad==11)m->sequence_offset=m->original_call.candidate_offset=
       word(r.bytes+(grab?(rank==5?0x510:0x514):clip==0x2e0?0x2ec:0x2e4));
   if(bad==12)body->bytes[0x4c]=11;
   if(bad==13)put(p+0x738,1);
   C(gh_enemy202_move_00208be0(&attempt,enemy,&player,elf,elf_bytes)&&attempt.frontier==0x23e6b0&&
    !release.sentinel_calls&&!memcmp(&expected,&init->random,sizeof(expected)));
   *m=prior;*source=&player;p[0x17ac]=(uint8_t)hp;p[0x640]=12;
   put(p+0x430,next);p[0x436]=0;p[0x3ad]=grab?8:0;body->bytes[0x4c]=12;put(p+0x738,0);
  }
  const int alternate=(test&1)&&rank>=3;
  const size_t counter=alternate?0x3b4:0x3ac;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x306200&&
    move.pending_ai_pc==0x23e6b0&&move.reaction_resource_offset==counter&&release.sentinel_calls==1&&
    word(p+0x54c)==(alternate?0x41200000u:0x40a00000u)&&
    !gh_game_mt_next_0030f348(&expected,&draw)&&draw==((test&1)?2313237688u:964030179u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_call pending=move.substate67_motion;
  C(pending.active&&!pending.complete&&pending.release_previous&&pending.flags==2*p[0x17c3]&&
    pending.blend_frames==2&&pending.start_frame_bits==0x40000000u&&
    pending.motion_offset==word(r.bytes+counter)&&pending.candidate_offset==word(r.bytes+counter+4));
  for(unsigned bad=0;bad<6;++bad){
   if(bad==0)move.substate67_motion.start_frame_bits=0;
   if(bad==1)move.substate67_motion.blend_frames++;
   if(bad==2)move.substate67_motion.flags^=2;
   if(bad==3)move.substate67_motion.candidate_offset++;
   if(bad==4)move.substate67_motion.release_previous=0;
   if(bad==5)put(p+0x54c,0);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x23eca4&&
     release.sentinel_calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion=pending;put(p+0x54c,alternate?0x41200000u:0x40a00000u);
  }
  release.pause=0;
  C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
    release.sentinel_calls==2&&word(p+0x2f4)==0x17000&&word(p+0x5f0)==9&&
    m->original_call.complete&&m->motion.offset==pending.motion_offset&&m->sequence_offset==pending.candidate_offset&&
    m->sequence_time==2&&word(p+0x430)==(alternate?0x40400000u:0x40800000u)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  /* Sample the first SEQ10 gate. Rank five forces 1600 without a draw. */
  put(p+0x430,alternate?0x41f00000:0x41200000);
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  m->original_call.candidate_offset++;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x23e6b0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.candidate_offset--;
  C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
    (word(p+0x3ac)&0x10)&&word(p+0x2f4)==(rank<5?0x1500u:0x1600u)&&
    (rank==5||!gh_game_mt_next_0030f348(&expected,&draw))&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(rank==5){
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
   C(!gh_enemy202_move_bind_opacity(&move,&opacity));
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x21fd50&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
   release.pause=1;memcpy(p+0x570,&(uint16_t){321},2);put(p+0x574,2);
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x306200&&
      move.substate67_motion.active&&move.substate67_motion.candidate_offset==word(r.bytes+0x140)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.candidate_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.frontier==0x21fd50&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion.candidate_offset--;release.pause=0;
   C(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)&&move.original_returned&&
      word(p+0x2f4)==0x11600&&m->motion.offset==word(r.bytes+0x138)&&m->sequence_offset==word(r.bytes+0x140)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 puts("PASS R101 MD0 20D398 from 2E0/2E8, 6B and 50C to 23E6B0, C1 retry, 3AC/3B4, 1500/1600 and rank-five 138/140");
restore_wave:
 live.model->blend_globals=previous_blend;
 init->active_camera=previous_camera;init->camera=identity;
 put(score,old_score);*source=old;init->random=saved_mt;memcpy(init->heat,heat,sizeof(heat));memcpy(body->bytes,packet,sizeof(packet));
 memcpy(p,saved,actor->view.size);*m=original;live.model->motion_owner=owner_motion;free(saved);
}
