#include "game_om382.h"
#include "game_actor_motion_card_air.h"
/* R102 stamp3: original 0200 factory -> registered MD0/0200.
 * Pose/HP are explicit component inputs; Give/Take comes from real collision. */
#include "registered_room363_drop_fixture.inc"
#include "registered_room363_counter_fixture.inc"
#include "game_enemy_counter_timer.h"

typedef struct {unsigned calls,pause;int16_t program;unsigned bank;} exchange_rise_sound_probe;
static gh_actor_motion_status exchange_rise_record_sound(void *ctx,const gh_motion_sound_request *r,
 uint32_t *handle,uint32_t *pc)
{
 exchange_rise_sound_probe *s=ctx;
 CHECK(r&&r->actor&&r->model);
 s->calls++;s->program=r->program;s->bank=r->bank;
 if(s->pause==1||(s->pause==2&&r->bank)){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=s->calls;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Actual R102 stamp4, after258290 has released its registered OM363.
 * The original C1/sample and PL00 collision ledger supply the certificate. */
static int check_released_rank3_grounded_rise(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=&entry->initialize.model.model;
 gh_game_init_state *init=entry->b.init;gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *p=entry->object.view.bytes;
 CHECK(entry->b.work->room==0x102&&entry->request.entry_number==4&&gh_enemy_em27_unarmed_exchange(enemy)&&p[0x17b8]==2);
 const size_t size=entry->object.view.size,parts_size=(size_t)model->parts_allocated*0x220;
 uint8_t *saved=malloc(size),*before=malloc(size),*parts=malloc(parts_size);CHECK(saved&&before&&parts);
 memcpy(saved,p,size);for(unsigned n=0;n<model->parts_allocated;n++)memcpy(parts+n*0x220u,model->parts[n].bytes,0x220);
 const gh_actor_motion original=*m;const gh_actor_model old_model=*model;const gh_object_view resource=entry->resource;
 const gh_enemy_timers timers=enemy->timers;const gh_game_mt random=init->random;
 uint8_t heat[sizeof(init->heat)],packet[0x70];CHECK(body->size<=sizeof(packet));memcpy(heat,init->heat,sizeof(heat));memcpy(packet,body->bytes,body->size);
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
   death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10);
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned crossing=0;crossing<2;crossing++)for(unsigned bad=0;bad<9;bad++){
  memcpy(p,saved,size);*m=original;*model=old_model;entry->resource=resource;enemy->timers=timers;
  for(unsigned n=0;n<model->parts_allocated;n++)memcpy(model->parts[n].bytes,parts+n*0x220u,0x220);
  memcpy(body->bytes,packet,body->size);memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(p+0x2f4,&(uint32_t){0x10d01},4);p[0x17c3]=(uint8_t)mirror;
  memcpy(p+0x54a,&(uint16_t){130},2);memcpy(p+0x17ac,&(uint32_t){142},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  memcpy(p+0x16d0,&(uint32_t){0x04200082},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);memcpy(p+0x17cc,&(float){99},4);
  memset(p+0x54c,0,4);memset(p+0x770,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17ca,0,2);
  memset(p+0x17a4,0,8);memset(p+0x16ec,0,4);memcpy(p+0x16e8,&(uint32_t){crossing?190:0},4);
  gh_actor_motion_call issue={0};uint32_t pc=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,m,&m->b,word(resource.bytes+0x358),word(resource.bytes+0x35c),0,10,2*mirror,1)&&
   !gh_actor_motion_call_step_002a8578(&issue));
  memcpy(p+0x430,&(float){0},4);CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   m->sequence_time==0&&death_half(p+0x3ac)==0x208);memcpy(p+0x430,&(float){1},4);
  exchange_rise_sound_probe cue={.pause=1};m->b.sound=exchange_rise_record_sound;m->b.sound_context=&cue;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt initial=init->random;gh_game_mt expected=initial;uint32_t draw;
  if(bad==1)m->original_call.candidate_offset+=4;
  if(bad==2)enemy->timers.room_weapon_handle=1;
  if(bad==3)enemy->timers.room_weapon_drop_stage=1;
  if(bad==4)entry->resource.source.generation++;
  if(bad==5)p[0x17c3]^=1;
  if(bad==6)p[0x41c]^=1;
  if(bad==7)memcpy(p+0x17ac,&(uint32_t){141},4);
  if(bad==8)m->original_call.release_previous=0;
  memcpy(before,p,size);gh_enemy202_hit_call hit={0};
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
  if(bad){
   CHECK(status&&!hit.phase&&!cue.calls&&!memcmp(before,p,size)&&!memcmp(&initial,&init->random,sizeof(initial)));
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&!hit.phase&&!cue.calls&&
    !memcmp(before,p,size)&&!memcmp(&initial,&init->random,sizeof(initial)));continue;
  }
  if(crossing){
   CHECK(status&&pc==0x2cba48&&cue.calls==1&&!cue.bank&&cue.program==0xf7&&death_half(p+0x54a)==118&&
    word(p+0x17ac)==130&&word(p+0x16e8)==210&&!memcmp(&initial,&init->random,sizeof(initial)));
   CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x2cba48&&cue.calls==2&&
    death_half(p+0x54a)==118&&word(p+0x16e8)==210&&!memcmp(&initial,&init->random,sizeof(initial)));
   cue.pause=2;CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
    cue.calls==4&&cue.bank==1&&cue.program==(int16_t)(death_half(p+0x424)+0x14u)&&
    death_half(p+0x54a)==118&&!memcmp(&initial,&init->random,sizeof(initial)));
   cue.pause=0;
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
  }
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
  if(status)fprintf(stderr,"released358 rank3 mirror%u crossing%u status%u pc%X phase%u\n",mirror,crossing,status,pc,hit.phase);
  CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&death_half(p+0x54a)==118&&
   word(p+0x17ac)==130&&word(p+0x17b4)==12&&word(p+0x17a4)==12&&word(p+0x17a8)==12&&
   word(p+0x16e8)==(crossing?0u:20u)&&word(p+0x16ec)==(crossing?300u:0u)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(before,p,size);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&
   !memcmp(before,p,size)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 memcpy(p,saved,size);*m=original;*model=old_model;entry->resource=resource;enemy->timers=timers;
 for(unsigned n=0;n<model->parts_allocated;n++)memcpy(model->parts[n].bytes,parts+n*0x220u,0x220);
 memcpy(body->bytes,packet,body->size);memcpy(init->heat,heat,sizeof(heat));init->random=random;free(parts);free(before);free(saved);
 puts("PASS actual released R102 rank3 own358 sample0: HP130to118,stun blocks refund after2MT,both mirrors,pressure cue retries,8 strict preflights");return 0;
}

static gh_actor_motion_status room363_counter_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 unsigned *calls=context;
 CHECK(!cue->bank&&cue->program==0x7c&&cue->actor&&cue->model&&cue->actor->bytes==cue->model->root.bytes);
 if(!(*calls)++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Reuse the actual Square and Triangle collisions. Test 20D30C on a 21FD50 opening
 * clip, including a suspended 274238 sound and the post-cue reset. */
static int check_exchanged_room363_counter(gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_om_object *weapon)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 const gh_game_mt initial=init->random;
 const int kick=death_half(enemy->hitareas.units[0].bytes+0x46)==0x12;
 const unsigned pressure=kick?20:5;
 gh_actor_motion *motion=&enemy->motion.motion,old=*motion;
 uint8_t *a=entry->object.view.bytes,*before=malloc(entry->object.view.size);
 CHECK(before);memcpy(before,a,entry->object.view.size);
 const uint8_t *r=entry->resource.bytes;
 gh_actor_motion_call issue={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,motion,&motion->b,
    word(r+0x4c0),word(r+0x4c4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&issue));
 memcpy(a+0x2f4,&(uint32_t){0x31600},4);
 memcpy(a+0x16d0,&(uint32_t){0x04200002},4);memcpy(a+0x16d4,&(uint32_t){0x08000400},4);
 memcpy(a+0x54a,&(uint16_t){307},2);memcpy(a+0x430,&(float){1},4);
 memcpy(a+0x444,&(float){1},4);memcpy(a+0x3a8,&(float){1},4);
 uint32_t pc=0,draw,delay;int ended=0;
 motion->sequence_held_weapon=&weapon->view;
 CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&motion->sequence_time==1&&!death_half(a+0x3ac));
 motion->sequence_held_weapon=NULL;
 a[0x17bf]=1;a[0x17c1]=1;
 unsigned calls=0;
 motion->b.sound=room363_counter_sound;motion->b.sound_context=&calls;
 gh_game_mt expected;
 for(unsigned seed=1;;seed++){
    CHECK(seed<1024);
    gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    /* Give12 takes 20D398 before the shared 20CD00 probe. */
    if(kick){
     if(!(draw&3))continue;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    }
    if((draw&15)==3)continue;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(draw&3)continue;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(!(draw&3))break;
 }
 CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,2,&expected,&delay,&pc));
 gh_enemy202_hit_call take={0};
 int status=gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc);
 if(pc!=0x2cba48)fprintf(stderr,"EM27 counter %u pc%X phase%u state%X MT%u/%u HP%u\n",
  status,pc,take.phase,word(a+0x2f4),init->random.index,expected.index,death_half(a+0x54a));
 CHECK(status&&pc==0x2cba48&&calls==1&&death_half(a+0x54a)==307&&word(a+0x17ac)==307&&
   word(a+0x17b4)==(kick?12:4)&&word(a+0x16e8)==pressure&&word(a+0x2f4)==0x1006900&&word(a+0x173c)==delay&&
   !memcmp(&init->random,&expected,sizeof(expected)));
 if(kick){
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)take.pressure_sound.program++;
   if(bad==1)motion->original_call.candidate_offset++;
   if(bad==2)weapon->resource.source.generation++;
   CHECK(gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc)&&pc==0x274238&&calls==1&&
     word(a+0x16e8)==pressure&&death_half(a+0x54a)==307&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!bad)take.pressure_sound.program--;
   if(bad==1)motion->original_call.candidate_offset--;
   if(bad==2)weapon->resource.source.generation--;
  }
 }
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc)&&!pc&&calls==2&&
    take.phase==5&&!take.reacted&&a[0x17bf]==draw%3&&word(a+0x16e8)==pressure&&
    !memcmp(&init->random,&expected,sizeof(expected)));
 if(kick){
  init->random=initial;*motion=old;memcpy(a,before,entry->object.view.size);free(before);
  return 0;
 }
 /* After the timer expires the same Square deflects through 20B1E8.
  * Set the heading and advance the real 39C clip to sample 17. */
 gh_actor_motion_call guard={0};
 memcpy(a+0x16d4,&(uint32_t){0x08000000},4);
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&guard,motion,&motion->b,
    word(r+0x39c),word(r+0x3a0),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&guard));
 memcpy(a+0x2f4,&(uint32_t){0x1016900},4);memcpy(a+0x16d0,&(uint32_t){0x04202402},4);
 memset(a+0x173c,0,4);memset(a+0x54c,0,4);memset(a+0x104,0,4);
 memcpy(a+0x430,&(float){17},4);memcpy(a+0x444,&(float){1},4);memcpy(a+0x3a8,&(float){1},4);
 motion->sequence_held_weapon=&weapon->view;
 CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
   !ended&&motion->sequence_time==17&&death_half(a+0x3ac)==0xc0);
 motion->sequence_held_weapon=NULL;
 float xyz[3],target[3];memcpy(xyz,player->view.alias_f0,12);memcpy(target,entry->object.view.alias_f0,12);
 target[2]+=1;memcpy(player->view.alias_f0,target,12);
 gh_enemy202_hit_call expired={0};
 status=gh_enemy202_hit_0020a178(&expired,enemy,&player->view,2,&pc);
 if(status)fprintf(stderr,"EM27 expired guard status%u pc%X phase%u state%X pressure%u\n",
    status,pc,expired.phase,word(a+0x2f4),word(a+0x16e8));
 CHECK(!status&&!pc&&expired.reacted&&expired.phase==5&&word(a+0x2f4)==0x6f00&&calls==2&&
   word(a+0x16e8)==10&&death_half(a+0x54a)==307&&!memcmp(&init->random,&expected,sizeof(expected)));
 memcpy(player->view.alias_f0,xyz,12);
 init->random=initial;*motion=old;memcpy(a,before,entry->object.view.size);free(before);
 return 0;
}

#include "registered_em27_room363.h"

/* Use the real room object and its parent after 26AB20. The two Give
 * records below are the original 221E10/23387C inputs to the qualifiers. */
static int check_native_room363_give(gh_enemy_actor *enemy, gh_om_object *weapon)
{
  gh_actor_motion *m = &enemy->motion.motion;
  gh_actor_model *parent = &enemy->entry.initialize.model.model;
  gh_actor_model *child = &weapon->initialization->model;
  gh_game_init_state *init = enemy->entry.b.init;
  uint8_t *p = enemy->entry.object.view.bytes;
  const size_t size = enemy->entry.object.view.size;
  uint8_t *saved = malloc(size);
  CHECK(saved);
  memcpy(saved, p, size);
  const gh_actor_motion original = *m;
  const gh_game_mt random = init->random;
  const uint32_t hand = child->external_parent_index, handle = child->external_child_handle;
  const unsigned mirror = p[0x17c3];
  CHECK(mirror <= 1);
  for (unsigned sweep = 0; sweep < 2; sweep++)
    for (unsigned side = 0; side < 2; side++) {
      memcpy(p, saved, size);
      *m = original;
      p[0x17c3] = (uint8_t)mirror;
      const unsigned kind = side ? 0x3a : 0x3b;
      const size_t row = sweep ? (side ? 0x4a4 : 0x474) : (side ? 0x4cc : 0x4e0);
      const uint8_t *r = enemy->entry.resource.bytes;
      gh_actor_motion_call call = {0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(
                &call, m, &m->b, word(r + row), word(r + row + 4), 0, sweep ? 3 : 2, mirror ? 2 : 0, 1) &&
            !gh_actor_motion_call_step_002a8578(&call) && call.complete);
      memcpy(p + 0x2f4, &(uint32_t){sweep ? 0x14700u : side ? 0x51600u : 0x71600u}, 4);
      for (unsigned i = 0; i < 2; i++) {
        uint8_t *q = p + 0x1870 + 0x14 * i;
        const uint32_t type = sweep ? 0x12u : i ? 0x12u : 0x13u;
        const uint32_t power = sweep ? (kind == 0x3b ? 60u : 40u) : i ? 40u : 20u;
        const uint32_t k = sweep ? kind : i ? 0x3bu : 0x3au;
        memcpy(q, &type, 4);
        memcpy(q + 4, &power, 4);
        memcpy(q + 8, &k, 4);
        memset(q + 12, 0, 4);
        memcpy(q + 16, &(uint16_t){sweep ? 0x142 : 0x11d}, 2);
      }
      CHECK(gh_registered_room363_give_owner(parent, &weapon->view) == weapon &&
            !gh_registered_room363_give_owner(parent, &enemy->entry.object.view));
      CHECK(sweep ? gh_armed_sweep_give_matches(parent, kind, 0x142)
                  : gh_armed_combo_give_matches(parent, kind, 0x11d));
      CHECK(!(sweep ? gh_armed_sweep_give_matches(parent, kind, 0x140)
                    : gh_armed_combo_give_matches(parent, kind, 0x112)));
      child->external_parent_index = hand == 10 ? 16 : 10;
      CHECK(!gh_registered_room363_give_owner(parent, &weapon->view));
      child->external_parent_index = hand;
      child->external_child_handle = handle + 1;
      CHECK(!gh_registered_room363_give_owner(parent, &weapon->view));
      child->external_child_handle = handle;
      m->original_call.release_previous = 0;
      CHECK(!(sweep ? gh_armed_sweep_give_matches(parent, kind, 0x142)
                    : gh_armed_combo_give_matches(parent, kind, 0x11d)));
      m->original_call.release_previous = 1;
      for (unsigned i = 0; i < 2; i++)
        for (unsigned field = 0; field < 5; field++) {
          uint8_t *q = p + 0x1870 + 0x14 * i + 4 * field;
          q[0] ^= 1;
          if (sweep || i == (side ? 0u : 1u))
            CHECK(!(sweep ? gh_armed_sweep_give_matches(parent, kind, 0x142)
                          : gh_armed_combo_give_matches(parent, kind, 0x11d)));
          q[0] ^= 1;
        }
    }
  memcpy(p, saved, size);
  *m = original;
  free(saved);
  CHECK(!memcmp(&random, &init->random, sizeof(random)) &&
        gh_enemy_timers_room_weapon(&enemy->timers) == weapon);
  return 0;
}

/* Actual scene OM363 has completed26AB20. Enter the public Move on
 * its original21FD50 phase2; stop before the first animation sample.
 * No motion receipt, native owner or attachment is synthesized. */
static int check_room363_combo_first_move(gh_enemy_actor *enemy, gh_game_title_player *player,
                                          gh_om_object *weapon, const uint8_t *elf, size_t elf_size)
{
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *motion = &enemy->motion.motion;
  gh_actor_model *model = &entry->initialize.model.model;
  uint8_t *actor = entry->object.view.bytes;
  CHECK(gh_enemy_timers_room_weapon(&enemy->timers) == weapon &&
        !gh_enemy_timers_held_weapon(&enemy->timers) && weapon && weapon->runtime_kind == 0x363 &&
        gh_enemy_entry_model_has_registered_resource(model));
  const size_t bytes = entry->object.view.size;
  const size_t part_bytes = entry->b.pools->blocks[0].payload_bytes;
  uint8_t *saved = malloc(bytes), *paused = malloc(bytes), *parts = malloc(part_bytes * model->part_count);
  CHECK(saved && paused && parts);
  memcpy(saved, actor, bytes);
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(parts + i * part_bytes, model->parts[i].bytes, part_bytes);
  const gh_actor_motion original_motion = *motion;
  const gh_actor_model original_model = *model;
  const gh_game_mt random = entry->b.init->random;
  const float *rate = enemy->b.canonical_rate;
  enemy->b.canonical_rate = NULL;
  unsigned heat = 0;
  CHECK(!gh_core_save_game_level_001fa010(entry->b.save, elf, elf_size, &heat) && heat >= 1 && heat <= 5);
  const uint8_t *resource = entry->resource.bytes;
  const size_t sequence = heat == 5 ? 0x4c8u : 0x4c4u;
  const unsigned mirror = actor[0x17c3];
  for (unsigned phase = 0; phase <= 2; phase += 2) {
    memcpy(actor, saved, bytes);
    *model = original_model;
    *motion = original_motion;
    entry->b.init->random = random;
    for (unsigned i = 0; i < model->part_count; i++)
      memcpy(model->parts[i].bytes, parts + i * part_bytes, part_bytes);
    memcpy(actor + 0x2f4, &(uint32_t){0x1600u | (phase << 16)}, 4);
    actor[0x17c3] = (uint8_t)mirror;
    CHECK(!word(actor + 0x6ec));
    gh_enemy202_move frame = {.stage = 10, .pending_ai_pc = 0x21fd50};
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&frame, enemy, &player->view, elf, elf_size);
    if (status != GH_ACTOR_MOTION_UNSUPPORTED || frame.frontier != 0x157c18)
      fprintf(stderr, "room363 combo initial phase%u mirror%u status%u pc%08X stage%u\n", phase, mirror,
              status, frame.frontier, frame.substate67_stage);
    CHECK(status == GH_ACTOR_MOTION_UNSUPPORTED && frame.frontier == 0x157c18 &&
          frame.substate67_stage == 183 && frame.substate67_motion.complete &&
          frame.substate67_motion.release_previous && frame.reaction_resource_offset == 0x4c0 &&
          frame.substate67_motion.motion_offset == word(resource + 0x4c0) &&
          frame.substate67_motion.candidate_offset == word(resource + sequence) &&
          !motion->start_frame_bits && motion->blend_frames == 5 && motion->flags == 2u * mirror &&
          word(actor + 0x2f4) == 0x31600 && word(actor + 0x1870) == 0x13 && word(actor + 0x1874) == 20 &&
          word(actor + 0x1878) == 0x3a && !word(actor + 0x187c) && death_half(actor + 0x1880) == 0x11d &&
          word(actor + 0x1884) == 0x12 && word(actor + 0x1888) == 40 && word(actor + 0x188c) == 0x3b &&
          !word(actor + 0x1890) && death_half(actor + 0x1894) == 0x11d && word(actor + 0x5f4) == 1 &&
          !word(actor + 0x5fc) && !memcmp(&random, &entry->b.init->random, sizeof(random)) &&
          gh_enemy_timers_room_weapon(&enemy->timers) == weapon);
    memcpy(paused, actor, bytes);
    for (unsigned retry = 0; retry < 2; retry++) {
      CHECK(gh_enemy202_move_00208be0(&frame, enemy, &player->view, elf, elf_size) ==
                GH_ACTOR_MOTION_UNSUPPORTED &&
            frame.frontier == 0x157c18 && frame.substate67_stage == 183 &&
            frame.substate67_motion.complete &&
            frame.substate67_motion.candidate_offset == word(resource + sequence) &&
            !memcmp(paused, actor, bytes) && !memcmp(&random, &entry->b.init->random, sizeof(random)));
    }
  }
  memcpy(actor, saved, bytes);
  *model = original_model;
  *motion = original_motion;
  for (unsigned i = 0; i < model->part_count; i++)
    memcpy(model->parts[i].bytes, parts + i * part_bytes, part_bytes);
  entry->b.init->random = random;
  enemy->b.canonical_rate = rate;
  free(parts);
  free(paused);
  free(saved);
  puts(
      "PASS actual scene OM363 pickup -> public21FD50 phase0/2, attached hand, two original Give rows and4C0/4C4-or4C8, zeroMT on first bind and two retries before sample");
  return 0;
}

static int check_registered_room363_contact(unsigned square_rank,const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 const unsigned exchanged=square_rank!=0;
 const int kick=exchanged&&square_rank==3;
 const unsigned rank=kick?2:exchanged?square_rank:1;
 const uint32_t power=kick?12:rank==2?6:exchanged?4:12;
 const uint16_t program=square_rank==1?100:10;
 gh_enemy_actor_bindings b=*bindings;gh_game_init_state *init=b.entry.init;
 const uint16_t old_room=b.entry.work->room;const gh_game_mt saved_rng=init->random;
 uint8_t heat[sizeof(init->heat)],manager[sizeof(init->enemies)],saved_player[GH_TITLE_PLAYER_BYTES],saved_give[5][0x50];
 memcpy(heat,init->heat,sizeof(heat));memcpy(manager,init->enemies,sizeof(manager));
 memcpy(saved_player,player->view.bytes,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(saved_give[i],give[i].bytes,0x50);
 b.entry.work->room=0x102;b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elf_size;
 size_t room_bytes;uint8_t *room_data=load(disc,"st1/r102.dat",&room_bytes);CHECK(room_data);
 gh_bundle room_bundle;gh_bundle_entry ems;gh_game_prepare prepare={0};gh_room_state room;
 uint8_t game_state=0,stop_flag=1;int loaded=0;gh_em_scene_placements placements={.stop_flag=&stop_flag};
 CHECK(!gh_bundle_open(room_data,room_bytes,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&
  !gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x102,&game_state)&&
  !gh_room_state_select_002bebc8(&prepare,0x102,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,b.entry.work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};uint32_t pc=0;unsigned row;
 for(row=0;row<64;row++){int spawn=0;int16_t hp=0;
  CHECK(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc));
  if(spawn&&request.entry_number==(exchanged?4:3))break;
 }
 CHECK(row<64&&request.object_kind==0x202&&request.dependency_kind==0x200&&request.dependency_flags==exchanged);
 gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));CHECK(enemy);gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&original);
 if(status)fprintf(stderr,"EM00 room363 Give12 factory status%u pc%08X stage%u row%u flags%08X depflags%X\n",status,enemy->frontier,enemy->stage,row,request.flags,request.dependency_flags);
 CHECK(!status&&original==&enemy->entry.object&&enemy->entry.published&&enemy->hitareas.created[0]&&
  enemy->entry.initialize.model.occurrence==0&&word(enemy->entry.object.view.bytes+0x564)==(exchanged?0x227:0x200)&&
  gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model));
 gh_game_scene_tables room_actors={0};CHECK(!gh_scene_actors_0012e670(&room_actors,&room_bundle));
 enemy->b.actors=&room_actors;
 size_t weapon_bytes;uint8_t *weapon_data=load(disc,"om/om63.dat",&weapon_bytes);CHECK(weapon_data);
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 CHECK(!gh_game_objects_create(&slots,0,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
  !gh_game_objects_add_pinned_001fece0(objects,0x363,weapon_data,weapon_bytes,&added)&&added&&
  !gh_game_objects_set_file_extent(objects,0x363,weapon_data,weapon_bytes));
 gh_scene_dynamic_owner dynamic={0};CHECK(!gh_scene_dynamic_bind(&dynamic,&room_actors,b.entry.packet_heap));
 gh_om_initializer_bindings initializer={.work=b.entry.work,.packet_heap=b.entry.packet_heap,.fog_rgb=b.entry.fog_rgb,
  .init=init,.shapes=&b.shapes,.dynamic=&dynamic,.elf=elf,.elf_bytes=elf_size,.save=b.entry.save};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=b.entry.pools,.work=b.entry.work,.room_state=&room,.objects=objects,
  .room_objects=b.entry.room_objects,.factory_serial=&serial,.resources=&resources,.initializer=&initializer};
 gh_om_factory factory={0};CHECK(!gh_om_factory_bind(&factory,&fb,1));
 gh_om_runtime_create create={0};gh_om_object *weapon=NULL;
 CHECK(!gh_om_factory_create_0030fa98(&factory,&create,0x363,UINT16_MAX,&weapon)&&weapon&&
  !gh_om_factory_initialize_runtime_weapon_001c9268(&factory,weapon));
 gh_om382_state *weapon_state=(gh_om382_state*)weapon->initialization;
 memcpy(weapon->view.bytes+0x56a,&(uint16_t){2},2);
 float rate=1;uint8_t weapon_phase=1;gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.scene_tables=&room_actors};
 CHECK(!gh_om382_move_prefix_001c9860(weapon_state,&runtime,NULL,&weapon_phase,&rate,GH_STATIC_BINARY32_REFERENCE,&pc));
 gh_collision_scroll_mutation scroll={0};
 /* Same handler as the stand-alone swing. The preceding 488 C1 is the
  * registered exchanged MD0 pickup and the outgoing 4CC is still live. */
 if(exchanged){
  uint8_t *raw=enemy->entry.object.view.bytes;
  memcpy(raw+0x16c4,&(uint32_t){8},4);memcpy(raw+0x2f4,&(uint32_t){0x17300},4);raw[0x17c3]=0;
  gh_actor_motion_call start={0};gh_actor_motion *m=&enemy->motion.motion;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,m,&m->b,
   word(enemy->entry.resource.bytes+0x488),word(enemy->entry.resource.bytes+0x48c),0,3,0,1)&&
   !gh_actor_motion_call_step_002a8578(&start));
 }

 CHECK(!gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,&enemy->entry,&factory,weapon->handle,&room_actors,&scroll)&&
  gh_enemy_timers_room_weapon(&enemy->timers)==weapon&&!gh_enemy_timers_held_weapon(&enemy->timers));
 CHECK(!check_native_room363_give(enemy,weapon));
 /* Real room pickup complete: Move/pickup extensions hook here. */
 CHECK(!check_room363_combo_first_move(enemy,player,weapon,elf,elf_size));
 gh_actor_motion_call clip={0};gh_actor_motion *actual=&enemy->motion.motion;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&clip,actual,&actual->b,
  word(enemy->entry.resource.bytes+0x4cc),word(enemy->entry.resource.bytes+0x4d0),0,2,0,1)&&
  !gh_actor_motion_call_step_002a8578(&clip));
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const size_t bytes=enemy->entry.object.view.size;uint8_t *base=malloc(bytes),*before=malloc(bytes);CHECK(base&&before);memcpy(base,e,bytes);
 const gh_actor_motion_bindings motion=enemy->motion.motion.b;const gh_object_view resource=enemy->entry.resource;
 const uint8_t *node,*center;gh_collision_pair_shape shape;CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 float xyz[3],matrix[16]={0};memcpy(xyz,center,12);xyz[1]-=.75f;for(unsigned i=0;i<4;i++)matrix[i*5]=1;
 memcpy(p+0x80,matrix,64);memcpy(p+0xb0,xyz,12);memcpy(player->view.alias_f0,xyz,12);memset(p+0x100,0,12);
 memcpy(p+0x2f4,&(uint32_t){0x00010b00},4);memcpy(p+0x5e8,&(uint32_t){kick?29:rank==2?13:exchanged?4:29},4);memset(p+0x5fc,0,4);memset(p+0x15f4,0,4);
 memcpy(p+0x3ac,&(uint16_t){exchanged&&!kick?2:1},2);memcpy(p+0x1610,&(float){1},4);
 for(unsigned i=0;i<2;i++){memcpy(p+0x1660+4*i,&(uint32_t){1},4);memcpy(p+0x1668+4*i,&power,4);
  memcpy(p+0x1670+4*i,&(uint32_t){exchanged&&!kick?7:0x12},4);memset(p+0x1678+4*i,0,4);memcpy(p+0x1680+2*i,&program,2);}
 memset(e+0x54c,0,4);CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&
  !gh_player_attack_hitarea_0010a438(&player->view,give,&pc)&&
  !gh_collision_pairs_step_002b9d58(b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
  !word(body->bytes+0x40)&&word(body->bytes+0x60)==3);
 if(kick){
  CHECK(death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10);
  CHECK(!check_room363_swing_counter(enemy,player,weapon,elf,elf_size));
  CHECK(!check_exchanged_room363_counter(enemy,player,weapon));
  /* Give12 reached 20B1B0 on the live 39C guard. Selector two
   * skips the CAC8 draw. Rank three rolls the timer before 274238. */
  for(unsigned guard_rank=2;guard_rank<=3;guard_rank++){
   const gh_actor_motion old=*actual;const gh_game_mt saved=init->random;
   const size_t size=enemy->entry.object.view.size;
   uint8_t *snapshot=malloc(size);CHECK(snapshot);memcpy(snapshot,e,size);
   gh_actor_motion_call guard={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&guard,actual,&actual->b,
     word(resource.bytes+0x39c),word(resource.bytes+0x3a0),0,3,0,1)&&
     !gh_actor_motion_call_step_002a8578(&guard));
   memcpy(e+0x2f4,&(uint32_t){0x16900},4);e[0x17c3]=0;memset(e+0x104,0,4);
   memcpy(e+0x16c4,&(uint32_t){8},4);memcpy(e+0x16d0,&(uint32_t){0x04202402},4);
   memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memcpy(e+0x173c,&(float){16},4);
   memcpy(e+0x54a,&(uint16_t){262},2);memset(e+0x54c,0,4);memset(e+0x16e8,0,8);
   const float sample=guard_rank==2?0:2;
   memcpy(e+0x430,&sample,4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   float xyz[3],target[3];memcpy(xyz,player->view.alias_f0,12);
   memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=1;memcpy(player->view.alias_f0,target,12);
   unsigned requests=0;int ended=0;
   actual->sequence_held_weapon=&weapon->view;
   CHECK(!gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
      !ended&&actual->sequence_time==sample&&death_half(e+0x3ac)==0xc0);
   actual->sequence_held_weapon=NULL;
   actual->b.sound=room363_counter_sound;actual->b.sound_context=&requests;
   gh_enemy202_hit_call contact={0};
   actual->original_call.candidate_offset+=4;
   CHECK(gh_enemy202_hit_0020a178(&contact,enemy,&player->view,guard_rank,&pc)&&pc==0x20a178&&
     !contact.phase&&!requests&&death_half(e+0x54a)==262&&!memcmp(&saved,&init->random,sizeof(saved)));
   actual->original_call.candidate_offset-=4;
   gh_game_mt expected=saved;uint32_t reset,delay=0x41800000;
   if(guard_rank==3){
    CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
    if(gh_frame_unit_bits_0030f518_word(reset)<=0x3f000000u)delay=0;
   }
   status=gh_enemy202_hit_0020a178(&contact,enemy,&player->view,guard_rank,&pc);
   fprintf(stderr,"armed guard rank%u status%u pc%X phase%u action%X HP%u saved%u power%u pressure%u timer%X MT%u/%u calls%u\n",
     guard_rank,status,pc,contact.phase,word(e+0x2f4),death_half(e+0x54a),word(e+0x17ac),word(e+0x17b4),
     word(e+0x16e8),word(e+0x173c),init->random.index,expected.index,requests);
   CHECK(status&&pc==0x2cba48&&requests==1&&word(e+0x2f4)==0x1006900&&
     word(e+0x16e8)==20&&word(e+0x17ac)==262&&death_half(e+0x54a)==262&&word(e+0x17b4)==12&&
     word(e+0x173c)==delay&&!memcmp(&expected,&init->random,sizeof(expected)));
   enemy->timers.room_weapon_handle++;
   CHECK(gh_enemy202_hit_0020a178(&contact,enemy,&player->view,guard_rank,&pc)&&pc==0x274238&&
      requests==1&&word(e+0x16e8)==20&&!memcmp(&expected,&init->random,sizeof(expected)));
   enemy->timers.room_weapon_handle--;
   CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
   CHECK(!gh_enemy202_hit_0020a178(&contact,enemy,&player->view,guard_rank,&pc)&&contact.phase==5&&
     !contact.reacted&&requests==2&&word(e+0x16e8)==20&&death_half(e+0x54a)==262&&
     e[0x17bf]==reset%3u&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(player->view.alias_f0,xyz,12);memcpy(e,snapshot,size);free(snapshot);*actual=old;init->random=saved;
  }
  /* 24E168 has finished the front timer. Seed the completed recoil
   * and let the real 258290 drop fail and retry at its ground query. */
  gh_actor_motion_call recoil={0};
  e[0x17c3]=0;
  memcpy(e+0x2f4,&(uint32_t){0x101},4);
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&recoil,actual,&actual->b,
    word(resource.bytes+0x2e8),word(resource.bytes+0x2ec),0,2,0,1)&&
    !gh_actor_motion_call_step_002a8578(&recoil));
  memcpy(e+0x2f4,&(uint32_t){0xf01},4);memcpy(e+0x16c4,&(uint32_t){8},4);
  memcpy(e+0x54a,&(uint16_t){239},2);memcpy(e+0x17ac,&(uint32_t){251},4);
  memcpy(e+0x17b4,&(uint32_t){12},4);memcpy(e+0x17cc,&(float){135},4);
  memcpy(e+0x16d0,&(uint32_t){0x04200002},4);memcpy(e+0x16d4,&(uint32_t){0x08000001},4);
  memset(e+0x568,0,2);memcpy(e+0x5a8,&rate,4);memset(e+0x600,0,4);
  enemy->b.canonical_rate=&rate;
  gh_effect_create_call mark={0};
  CHECK(!gh_effect_create_registered_card_stun_part4_00306900(&mark,&enemy->entry.object.view,actual->b.model));
  e[0x16d0]|=0x80;
  const uint32_t held=enemy->timers.room_weapon_handle;
  const gh_game_mt before_drop=init->random;
  gh_enemy202_move frame={.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
  room_actors.actors_ready=0;
  status=gh_enemy202_move_00208be0(&frame,enemy,&player->view,elf,elf_size);
  if(frame.frontier!=0x131e10)fprintf(stderr,"stun drop %X status%u phase%u stage%u\n",
     frame.frontier,status,frame.state1_phase,enemy->timers.room_weapon_drop_stage);
  CHECK(status&&frame.frontier==0x131e10&&enemy->timers.room_weapon_drop_stage==1&&
    enemy->timers.room_weapon_handle==held&&!memcmp(&init->random,&before_drop,sizeof(before_drop)));
  room_actors.actors_ready=1;
  frame.wait_resource.generation++;
  CHECK(gh_enemy202_move_00208be0(&frame,enemy,&player->view,elf,elf_size)&&
    frame.frontier==0x2580b8&&enemy->timers.room_weapon_handle==held);
  frame.wait_resource.generation--;
  status=gh_enemy202_move_00208be0(&frame,enemy,&player->view,elf,elf_size);
  if(frame.frontier!=0x26ef60)fprintf(stderr,"stun resume %X status%u phase%u stage%u\n",
      frame.frontier,status,frame.state1_phase,enemy->timers.room_weapon_drop_stage);
  CHECK(status&&frame.frontier==0x26ef60&&word(e+0x2f4)==0x10f01&&
    !enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_drop_stage&&
    !weapon->initialization->model.external_parent&&actual->motion.offset==word(resource.bytes+0x5f0)&&
    actual->sequence_offset==word(resource.bytes+0x5f4)&&!memcmp(&init->random,&before_drop,sizeof(before_drop)));
  gh_effect_create_call after={0};
  const gh_actor_model copied=*actual->b.model;
  CHECK(gh_effect_create_registered_card_stun_part4_00306900(&after,&enemy->entry.object.view,&copied));
  CHECK(!gh_effect_create_registered_card_stun_part4_00306900(&after,&enemy->entry.object.view,actual->b.model));
  e[0x16d0]&=(uint8_t)~0x80;
  gh_effect_create_call stale={0};
  CHECK(gh_effect_create_registered_card_stun_part4_00306900(&stale,&enemy->entry.object.view,actual->b.model));
  /* 258290 released the real room object. The same Give12 must use
   * the current unarmed 5F0, 5E0 and 358 clips in the three intervals. */
  e[0x16d0]|=0x80;
  CHECK(gh_enemy_em27_unarmed_exchange(enemy));
  CHECK(!check_released_rank3_grounded_rise(enemy,player));
  enemy->timers.room_weapon_handle=held;
  CHECK(!gh_enemy_em27_unarmed_exchange(enemy));
  enemy->timers.room_weapon_handle=0;
  enemy->timers.room_weapon_drop_stage=1;
  CHECK(!gh_enemy_em27_unarmed_exchange(enemy));
  enemy->timers.room_weapon_drop_stage=0;
  memset(init->heat,0,sizeof(init->heat));
  uint8_t published[0x50];memcpy(published,body->bytes,sizeof(published));
  for(unsigned i=0;i<3;++i){
   const unsigned row=i==0?0x5f0:i==1?0x5e0:0x358;
   const unsigned state=i==0?0x10f01:i==1?0x10701:0x10d01;
   const unsigned hp=239-12*i;
   memcpy(body->bytes,published,sizeof(published));
   gh_actor_motion_call issue={0};
   if(i)CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,actual,&actual->b,
     word(resource.bytes+row),word(resource.bytes+row+4),0,i==1?5:10,0,1)&&
     !gh_actor_motion_call_step_002a8578(&issue));
   memcpy(e+0x2f4,&state,4);memcpy(e+0x16d0,&(uint32_t){i==1?0x04201082:0x04200082},4);
   memcpy(e+0x430,&(float){i?3:35},4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=2;
   memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17ca,0,2);
   memset(e+0x54c,0,4);memset(e+0x16ec,0,4);memcpy(e+0x16e8,&(uint32_t){i==2?190:0},4);
   int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&death_half(e+0x3ac)==(i==0?0:i==1?4:0x208));
   gh_game_mt expected=init->random;
   gh_enemy202_hit_call strike={0};
   for(unsigned bad=0;bad<3;bad++){
    if(!bad)actual->original_call.candidate_offset+=4;
    if(bad==1)enemy->timers.room_weapon_handle=held;
    if(bad==2)enemy->timers.room_weapon_drop_stage=1;
    memcpy(before,e,bytes);
    CHECK(gh_enemy202_hit_0020a178(&strike,enemy,&player->view,rank,&pc)&&pc==0x20a178&&
     !strike.phase&&!memcmp(before,e,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(!bad)actual->original_call.candidate_offset-=4;
    enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_drop_stage=0;
   }
   exchange_rise_sound_probe cues={.pause=1};
   if(i==2){
    actual->b.sound=exchange_rise_record_sound;actual->b.sound_context=&cues;
    CHECK(gh_enemy202_hit_0020a178(&strike,enemy,&player->view,rank,&pc)&&pc==0x2cba48&&
      cues.calls==1&&!cues.bank&&cues.program==0xf7&&word(e+0x16e8)==210&&death_half(e+0x54a)==hp-12);
    strike.pressure_sound.program++;
    CHECK(gh_enemy202_hit_0020a178(&strike,enemy,&player->view,rank,&pc)&&pc==0x2cba48&&cues.calls==1);
    strike.pressure_sound.program--;cues.pause=2;
    CHECK(gh_enemy202_hit_0020a178(&strike,enemy,&player->view,rank,&pc)&&pc==0x2cba48&&
      cues.calls==3&&cues.bank==1&&cues.program==(int16_t)(word(e+0x424)+0x14)&&
      !word(e+0x16ec)&&word(e+0x16e8)==210&&!memcmp(&expected,&init->random,sizeof(expected)));
    cues.pause=0;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   }
   status=gh_enemy202_hit_0020a178(&strike,enemy,&player->view,rank,&pc);
   fprintf(stderr,"exchange kick %X status%u pc%X phase%u hp%u state%X MT%u/%u\n",
    row,status,pc,strike.phase,death_half(e+0x54a),word(e+0x2f4),init->random.index,expected.index);
   CHECK(!status&&!pc&&strike.phase==5&&strike.reacted&&death_half(e+0x54a)==hp-12&&
    word(e+0x17ac)==hp&&word(e+0x17b4)==12&&word(e+0x2f4)==(i==1?0x10701:0x701)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   if(i==2)CHECK(cues.calls==4&&!word(e+0x16e8)&&word(e+0x16ec)==150&&!strike.pressure_sound.model);
  }
  /* The released 144 and 138 attacks have different authored windows.
   * Give12 during 840/C0 rolls the rank-two counter. Bit 100 doubles damage
   * and skips it. Retain the real collision and the detached factory. */
  actual->b.sound=motion.sound;actual->b.sound_context=motion.sound_context;
  static const struct {unsigned row,time,state,flags,blend,mirror,rank;} samples[]={
    {0x144,10,0x11500,0x840,10,0,2},{0x138,14,0x11600,0x9c0,10,0,2},
    {0x98,23,0x10000,0,10,1,2},{0x2e8,2,0x10101,0,2,1,2},
    {0x144,18,0x11500,0x940,10,1,2},{0x6b8,0,0x11500,0xc0,10,0,2},
    {0xc0,12,0x7300,0,10,1,2},{0x488,3,0x17300,0,3,1,2},
    {0x138,0,0x11600,0x8c0,10,0,2},{0x138,12,0x11600,0x8c0,10,1,2},
    {0x50c,2,0x14b00,0,10,0,2},{0x50c,19,0x14b00,0x800,10,1,2},
    {0x2e8,2,0x10101,0,2,0,3},{0x2e0,2,0x10101,0,2,1,3},
    {0x138,1,0x11600,0x8c0,10,0,3},{0x50c,13,0x14b00,0x800,10,0,3},
    {0x6b8,43,0x11500,0xc0,10,0,3},{0x6b8,52,0x11500,0x8c0,10,1,3},
    {0x144,6,0x11500,0x840,10,0,3},{0x138,13,0x11600,0x9c0,10,0,3},
    {0x138,17,0x11600,0x9c0,10,1,3},{0x144,18,0x11500,0x940,10,1,3},
    {0x138,0,0x11600,0x8c0,10,0,3}};
  const gh_actor_motion idle_source=*actual;
  uint8_t *saved_source=malloc(bytes);CHECK(saved_source);memcpy(saved_source,e,bytes);
  for(unsigned i=0;i<sizeof(samples)/sizeof(*samples);++i){
   *actual=idle_source;memcpy(e,saved_source,bytes);
   const unsigned sample_rank=samples[i].rank,row=samples[i].row,critical=!!(samples[i].flags&0x100);
   const int attack=samples[i].state==0x11500||samples[i].state==0x11600||samples[i].state==0x14b00;
   memcpy(body->bytes,published,sizeof(published));
   memcpy(e+0x2f4,&samples[i].state,4);e[0x17c3]=(uint8_t)samples[i].mirror;
   memcpy(e+0x16d0,&(uint32_t){(row==0x98||row==0xc0)?0x04200402:0x04200002},4);
   memcpy(e+0x16d4,&(uint32_t){attack?0x08000400:0x08000000},4);
   if(sample_rank==3&&row==0x2e8)e[0x16d4]|=1;
   memset(e+0x16e8,0,8);memset(e+0x54c,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
   memcpy(e+0x54a,&(uint16_t){167},2);memcpy(e+0x17ac,&(uint32_t){179},4);
   memcpy(e+0x17b4,&(uint32_t){12},4);
   gh_actor_motion_call issue={0};
   status=gh_actor_motion_call_open_parameters_002a8578(&issue,actual,&actual->b,
     word(resource.bytes+row),word(resource.bytes+row+((row==0xc0||row==0x6b8)?8:4)),0,samples[i].blend,2u*samples[i].mirror,1);
   if(!status)status=gh_actor_motion_call_step_002a8578(&issue);
   if(status)fprintf(stderr,"released bind %X status%u pc%X\n",row,status,issue.frontier);
   CHECK(!status);
   exchange_rise_sound_probe sample_cue={0};
   if(row==0x138||row==0x50c){
    actual->b.sound=exchange_rise_record_sound;actual->b.sound_context=&sample_cue;
   }
   memcpy(e+0x430,&(float){samples[i].time},4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   int ended=0;
   memset(e+0x3ac,0,2);
   status=gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(status||ended||death_half(e+0x3ac)!=samples[i].flags)
    fprintf(stderr,"released sample %X status%u pc%X end%d flags%X\n",row,status,pc,ended,death_half(e+0x3ac));
   CHECK(!status&&!ended&&death_half(e+0x3ac)==samples[i].flags);
   if(row==0x2e8&&sample_rank==2){
    gh_effect_create_call repeat={0};
    CHECK(gh_effect_create_registered_card_stun_part4_00306900(&repeat,&enemy->entry.object.view,actual->b.model));
    memcpy(e+0x17cc,&(float){135},4);
    actual->original_call.candidate_offset+=4;
    CHECK(gh_effect_create_registered_card_stun_part4_00306900(&repeat,&enemy->entry.object.view,actual->b.model));
    actual->original_call.candidate_offset-=4;
    CHECK(!gh_effect_create_registered_card_stun_part4_00306900(&repeat,&enemy->entry.object.view,actual->b.model));
    memset(e+0x17cc,0,4);
   }
   gh_game_mt expected=init->random;
   uint32_t draw;
   if(!critical)for(unsigned seed=1;;seed++){
      CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
      CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
      if(!(draw&3u))break;
   }
   gh_enemy202_hit_call hit={0};
   for(unsigned bad=0;bad<4;bad++){
    const gh_game_mt snapshot=init->random;
    if(!bad)actual->original_call.candidate_offset+=4;
    if(bad==1)enemy->timers.room_weapon_handle=held;
    if(bad==2)enemy->timers.room_weapon_drop_stage=1;
    if(bad==3)e[0x3ac]^=1;
    memcpy(before,e,bytes);
    CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,sample_rank,&pc)&&pc==0x20a178&&
      !hit.phase&&!memcmp(before,e,bytes)&&!memcmp(&snapshot,&init->random,sizeof(snapshot)));
    if(!bad)actual->original_call.candidate_offset-=4;
    if(bad==3)e[0x3ac]^=1;
    enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_drop_stage=0;
   }
   if(row==0x2e8&&sample_rank==3){
    /* The released 2E8 sample at time 2 and blend 2 takes Give12 at
     * rank3 with04200002/08000000 and noSEQ100:22->10 before26ECD0.
     * Retain this real C1/PL00 collision; restore it for the refund below. */
    const gh_actor_motion sampled=*actual;const gh_game_mt source_rng=init->random,source_expected=expected;
    const uint16_t source_rank=death_half(b.entry.save.bytes+0x1c);
    uint8_t *source_bytes=malloc(bytes),source_heat[sizeof(init->heat)],source_take[0x70];
    CHECK(source_bytes&&body->size<=sizeof(source_take));memcpy(source_bytes,e,bytes);
    memcpy(source_heat,init->heat,sizeof(source_heat));memcpy(source_take,body->bytes,body->size);
    memcpy(b.entry.save.bytes+0x1c,&(uint16_t){3048},2);
    memcpy(e+0x54a,&(uint16_t){22},2);memcpy(e+0x17ac,&(uint32_t){34},4);
    memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memcpy(e+0x16e8,&(uint32_t){200},4);
    memset(e+0x16ec,0,4);memset(e+0x17a4,0,8);memcpy(init->heat,&(float){100},4);memset(init->heat+4,0,8);
    memcpy(e+0x760,&(uint32_t){0x3d780834},4);e[0x17bf]=e[0x17c1]=0;
    CHECK(!critical&&!samples[i].mirror&&word(e+0x2f4)==0x10101&&word(e+0x16d0)==0x04200002&&
      actual->sequence_time==2&&samples[i].blend==2&&!death_half(e+0x3ac)&&
      death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10);
    /* Decline D398 and CD00. Count0 then takes only D140's threshold
     * roll: all three draws follow both successful pressure cues. */
    gh_game_mt after_pressure;
    for(unsigned seed=1;;seed++){
     CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);after_pressure=init->random;
     CHECK(!gh_game_mt_next_0030f348(&after_pressure,&draw));if(!(draw&3u))continue;
     CHECK(!gh_game_mt_next_0030f348(&after_pressure,&draw));if((draw&15u)==3)continue;
     CHECK(!gh_game_mt_next_0030f348(&after_pressure,&draw));break;
    }
    const gh_game_mt before_pressure=init->random;
    exchange_rise_sound_probe cues={.pause=1};gh_enemy202_hit_call pressure={0};
    actual->b.sound=exchange_rise_record_sound;actual->b.sound_context=&cues;
    status=gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc);
    CHECK(status&&pc==0x2cba48&&pressure.phase==40&&cues.calls==1&&!cues.bank&&cues.program==0xf7&&
      pressure.pressure_sound.model==actual->b.model&&pressure.pressure_sound.actor==&enemy->entry.object.view&&
      death_half(e+0x54a)==10&&word(e+0x17ac)==22&&word(e+0x17b4)==12&&
      word(e+0x17a4)==12&&word(e+0x17a8)==12&&word(e+0x16e8)==220&&!word(e+0x16ec)&&
      word(init->heat+4)==0x40000000u&&!memcmp(&before_pressure,&init->random,sizeof(before_pressure)));
    for(unsigned local=0;local<2;local++){
     const unsigned calls=cues.calls;memcpy(before,e,bytes);
     actual->original_call.candidate_offset+=4;
     CHECK(gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc)&&pc==0x26ecd0&&
       cues.calls==calls&&pressure.phase==(local?41:40)&&!memcmp(before,e,bytes)&&
       word(init->heat+4)==0x40000000u&&!memcmp(&before_pressure,&init->random,sizeof(before_pressure)));
     actual->original_call.candidate_offset-=4;
     CHECK(gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
       cues.calls==calls+1&&pressure.phase==(local?41:40)&&!memcmp(before,e,bytes)&&
       word(init->heat+4)==0x40000000u&&!memcmp(&before_pressure,&init->random,sizeof(before_pressure)));
     if(!local){
      CHECK(!cues.bank&&cues.program==0xf7);cues.pause=2;
      CHECK(gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
        pressure.phase==41&&cues.calls==4&&cues.bank==1&&
        cues.program==(int16_t)(uint16_t)(word(e+0x424)+0x14u)&&!memcmp(before,e,bytes)&&
        word(init->heat+4)==0x40000000u&&!memcmp(&before_pressure,&init->random,sizeof(before_pressure)));
     }else CHECK(cues.bank==1&&cues.program==(int16_t)(uint16_t)(word(e+0x424)+0x14u));
    }
    cues.pause=0;status=gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc);
    if(status)fprintf(stderr,"released2E8 pressure pc%X phase%u calls%u HP%u MT%u/%u\n",
      pc,pressure.phase,cues.calls,death_half(e+0x54a),init->random.index,after_pressure.index);
    CHECK(!status&&!pc&&cues.calls==6&&pressure.phase==5&&pressure.reacted&&!pressure.pressure_sound.model&&
      word(e+0x2f4)==0x101&&death_half(e+0x54a)==10&&word(e+0x17ac)==22&&word(e+0x17b4)==12&&
      word(e+0x17a4)==12&&word(e+0x17a8)==12&&!word(e+0x16e8)&&word(e+0x16ec)==300&&
      !word(e+0x16dc)&&e[0x17bf]==1&&word(init->heat+4)==0x40000000u&&
      !memcmp(&after_pressure,&init->random,sizeof(after_pressure)));
    memcpy(before,e,bytes);CHECK(!gh_enemy202_hit_0020a178(&pressure,enemy,&player->view,3,&pc)&&
      cues.calls==6&&!memcmp(before,e,bytes)&&word(init->heat+4)==0x40000000u&&
      !memcmp(&after_pressure,&init->random,sizeof(after_pressure)));
    *actual=sampled;memcpy(e,source_bytes,bytes);memcpy(init->heat,source_heat,sizeof(source_heat));
    memcpy(body->bytes,source_take,body->size);init->random=source_rng;expected=source_expected;
    memcpy(b.entry.save.bytes+0x1c,&source_rank,2);free(source_bytes);
   }
   if((row==0x138&&!critical)||row==0x50c){
    /* Force the non-reflex branch on the same contact. The first
     * draw misses 20D398, the next misses 20CD00. The two 20D140
     * draws select 274238, then the paused cue gates the reset. */
    gh_actor_motion initial_motion=*actual;
    memcpy(before,e,bytes);
    unsigned calls=0;uint32_t delay;
    e[0x17bf]=1;e[0x17c1]=1;
    actual->b.sound=room363_counter_sound;actual->b.sound_context=&calls;
    for(unsigned seed=1;;seed++){
     CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(!(draw&3))continue;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&15)==3)continue;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(draw&3)continue;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(!(draw&3))break;
    }
    CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,sample_rank,&expected,&delay,&pc));
    gh_enemy202_hit_call counter={0};
    status=gh_enemy202_hit_0020a178(&counter,enemy,&player->view,sample_rank,&pc);
    if(pc!=0x2cba48)fprintf(stderr,"released counter row%X pc%X phase%u hp%u MT%u/%u\n",
       row,pc,counter.phase,death_half(e+0x54a),init->random.index,expected.index);
    CHECK(status&&pc==0x2cba48&&calls==1&&word(e+0x2f4)==0x1006900&&word(e+0x173c)==delay&&
       death_half(e+0x54a)==167&&word(e+0x17ac)==167&&word(e+0x17b4)==12&&
       word(e+0x16e8)==20&&!memcmp(&expected,&init->random,sizeof(expected)));
    for(unsigned bad=0;bad<4;bad++){
     if(!bad)actual->original_call.candidate_offset+=4;
     if(bad==1)enemy->timers.room_weapon_handle=held;
     if(bad==2)e[0x17ac]++;
     if(bad==3)counter.pressure_sound.program++;
     CHECK(gh_enemy202_hit_0020a178(&counter,enemy,&player->view,sample_rank,&pc)&&pc==0x274238&&calls==1&&
       death_half(e+0x54a)==167&&!memcmp(&expected,&init->random,sizeof(expected)));
     if(!bad)actual->original_call.candidate_offset-=4;
     if(bad==1)enemy->timers.room_weapon_handle=0;
     if(bad==2)e[0x17ac]--;
     if(bad==3)counter.pressure_sound.program--;
    }
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!gh_enemy202_hit_0020a178(&counter,enemy,&player->view,sample_rank,&pc)&&calls==2&&
       counter.phase==5&&!counter.reacted&&e[0x17bf]==draw%3&&word(e+0x16e8)==20&&
       death_half(e+0x54a)==167&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(row==0x138&&!samples[i].time){
     /* The second kick lands on sample two of the unarmed 39C.
      * The defensive Take refunds again, without a selector-one draw. */
     float home[3],front[3];memcpy(home,player->view.alias_f0,12);
     memcpy(front,enemy->entry.object.view.alias_f0,12);front[2]+=1;memcpy(player->view.alias_f0,front,12);
     memset(e+0x104,0,4);memset(e+0x760,0,4);
     gh_enemy202_move guard={.stage=10,.pending_ai_pc=0x23afd8};
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
     status=gh_enemy202_move_00208be0(&guard,enemy,&player->view,elf,elf_size);
     if(guard.frontier!=0x26ef60)fprintf(stderr,"released guard move %X status%d state%X phase%u\n",
        guard.frontier,status,word(e+0x2f4),guard.substate67_stage);
     CHECK(status&&guard.frontier==0x26ef60&&word(e+0x2f4)==0x1016900&&
       actual->motion.offset==word(resource.bytes+0x39c)&&!memcmp(&expected,&init->random,sizeof(expected)));
     /* The next Move has cleared the outgoing attack and its
      * three-tick hit cooldown before testing the next body. */
     memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
     memset(e+0x54c,0,4);memcpy(e+0x430,&(float){2},4);calls=0;
     CHECK(!gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        !ended&&actual->sequence_time==2&&death_half(e+0x3ac)==0xc0);
     memcpy(body->bytes,published,sizeof(published));
     gh_enemy202_hit_call follow={0};
     /* The rank-three roll can clear the timer before the 7C request.
      * 274238 preserves that result while the guard bit remains set. */
     if(sample_rank==3){
      CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
      if(gh_frame_unit_bits_0030f518_word(draw)<=0x3f000000u)delay=0;
     }
     status=gh_enemy202_hit_0020a178(&follow,enemy,&player->view,sample_rank,&pc);
     if(pc!=0x2cba48)fprintf(stderr,"released guard follow rank%u pc%X status%d state%X phase%u\n",
        sample_rank,pc,status,word(e+0x2f4),follow.phase);
     CHECK(status&&pc==0x2cba48&&calls==1&&death_half(e+0x54a)==167&&word(e+0x173c)==delay&&
        word(e+0x16e8)==40&&!memcmp(&expected,&init->random,sizeof(expected)));
     enemy->timers.room_weapon_handle=held;
     CHECK(gh_enemy202_hit_0020a178(&follow,enemy,&player->view,sample_rank,&pc)&&pc==0x274238&&
        calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
     enemy->timers.room_weapon_handle=0;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
     CHECK(!gh_enemy202_hit_0020a178(&follow,enemy,&player->view,sample_rank,&pc)&&calls==2&&
        follow.phase==5&&!follow.reacted&&word(e+0x16e8)==40&&e[0x17bf]==draw%3&&
        death_half(e+0x54a)==167&&!memcmp(&expected,&init->random,sizeof(expected)));
     memcpy(player->view.alias_f0,home,12);
    }
    *actual=initial_motion;memcpy(e,before,bytes);memcpy(body->bytes,published,sizeof(published));
    for(unsigned seed=1;;seed++){
     CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
     CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(!(draw&3u))break;
    }
   }
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,sample_rank,&pc);
   fprintf(stderr,"released Take %X status%u pc%X phase%u hp%u state%X MT%u/%u\n",
      row,status,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4),init->random.index,expected.index);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==critical&&death_half(e+0x54a)==(critical?143:167)&&
     word(e+0x17ac)==167&&word(e+0x17b4)==(critical?24:12)&&word(e+0x2f4)==(critical?0x701:0x7000)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(critical)CHECK(gh_enemy_em27_critical_post(actual->b.model));
   else{
    /* Reproduce the caller's clearing of the outgoing attack before
     * 23E6B0. The 144 receipt cannot counter while still braced. */
    if(attack)CHECK(!gh_enemy_em27_counter_sample(enemy,e));
    memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
    memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
    CHECK(gh_enemy_em27_counter_sample(enemy,e)&&!gh_enemy_em27_pre_pickup_reply(enemy,e));
    CHECK(gh_enemy_em27_wave_counter_owner(actual->b.model));
   }
  }
  /* The street pair can take rank-three Give12 on the approach,
   * mid-turn or before 23C340 releases its 6B sample. All three
   * contacts still own the original published collision. */
  static const struct {unsigned row,seq,state,behavior,flags,blend,frame;} east[]={
   {0xc0,0xc8,0x11300,0x04200402,0x08000000,10,3},
   {0xdc,0xe0,0x1010800,0x04200002,0x08000001,5,6},
   {0x3d4,0x3d8,0x16b00,0x04008400,0x08000000,10,41}};
  for(unsigned i=0;i<sizeof(east)/sizeof(*east);i++){
   *actual=idle_source;memcpy(e,saved_source,bytes);memcpy(body->bytes,published,sizeof(published));
   memcpy(e+0x2f4,&east[i].state,4);e[0x17c3]=0;
   memcpy(e+0x16c4,&(uint32_t){i==2?0:8},4);
   memcpy(e+0x16d0,&east[i].behavior,4);memcpy(e+0x16d4,&east[i].flags,4);
   memset(e+0x16e8,0,8);memset(e+0x54c,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
   memcpy(e+0x54a,&(uint16_t){167},2);memset(e+0x17ac,0,4);memset(e+0x17b4,0,4);
   gh_actor_motion_call issue={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,actual,&actual->b,
     word(resource.bytes+east[i].row),word(resource.bytes+east[i].seq),0,east[i].blend,0,i!=2)&&
     !gh_actor_motion_call_step_002a8578(&issue));
   memcpy(e+0x430,&(float){east[i].frame},4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   int ended=0;memset(e+0x3ac,0,2);
   status=gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(status||ended||death_half(e+0x3ac))fprintf(stderr,"east sample row%X status%d pc%X end%d flags%X\n",
     east[i].row,status,pc,ended,death_half(e+0x3ac));
   CHECK(!status&&!ended&&!death_half(e+0x3ac));
   gh_game_mt expected;uint32_t draw;
   for(unsigned seed=0;;seed++){
    CHECK(seed<128);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(!(draw&3u))break;
   }
   gh_enemy202_hit_call hit={0};
   for(unsigned bad=0;bad<3;bad++){
    if(!bad)actual->original_call.candidate_offset+=4;
    if(bad==1)enemy->timers.room_weapon_handle=held;
    if(bad==2)actual->original_call.release_previous^=1;
    memcpy(before,e,bytes);const gh_game_mt snapshot=init->random;
    CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x20a178&&
      !hit.phase&&!memcmp(e,before,bytes)&&!memcmp(&snapshot,&init->random,sizeof(snapshot)));
    if(!bad)actual->original_call.candidate_offset-=4;
    if(bad==1)enemy->timers.room_weapon_handle=0;
    if(bad==2)actual->original_call.release_previous^=1;
   }
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
   if(status||hit.reacted)fprintf(stderr,"east Take row%X pc%X phase%u HP%u action%X\n",
     east[i].row,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4));
   CHECK(!status&&!hit.reacted&&hit.phase==5&&word(e+0x2f4)==0x7000&&
     death_half(e+0x54a)==167&&word(e+0x17ac)==167&&word(e+0x17b4)==12&&
     word(e+0x16e8)==20&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  /* 20DA18 tests the saved HP after the clamp. The amplified
   * swing has already dropped the weapon before this second Take. */
  for(unsigned boundary=0;boundary<3;boundary++)for(unsigned refund=0;refund<2;refund++){
   /* Preserve baseline;20A7D0 adds20. Equality200 must not emit cues,
    * whereas201 does, even after28FB88 clamps10 to zero. */
   const unsigned points=boundary==0?0u:boundary==1?180u:181u;
   const uint16_t old_rank=death_half(b.entry.save.bytes+0x1c);
   uint8_t old_heat[sizeof(init->heat)];memcpy(old_heat,init->heat,sizeof(old_heat));
   memcpy(init->heat,&(float){100},4);memset(init->heat+4,0,8);
   memcpy(b.entry.save.bytes+0x1c,&(uint16_t){3048},2);
   *actual=idle_source;memcpy(e,saved_source,bytes);memcpy(body->bytes,published,sizeof(published));
   e[0x17c3]=0;
   gh_actor_motion_call issue={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,actual,&actual->b,
     word(resource.bytes+0x5e0),word(resource.bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&issue));
   memcpy(e+0x2f4,&(uint32_t){0x10701},4);
   memcpy(e+0x16d0,&(uint32_t){0x04201002},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(e+0x16e8,&points,4);memset(e+0x16ec,0,4);memset(e+0x17a4,0,8);memset(e+0x54c,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
   memcpy(e+0x54a,&(uint16_t){10},2);memcpy(e+0x17ac,&(uint32_t){34},4);memcpy(e+0x17b4,&(uint32_t){24},4);
   memcpy(e+0x430,&(float){2},4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&death_half(e+0x3ac)==4);
   gh_game_mt expected;
   for(unsigned seed=1;;seed++){
    CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if((!(draw&3u))==refund)break;
   }
   const gh_game_mt original=init->random;
   gh_enemy202_hit_call hit={0};
   for(unsigned bad=0;bad<4;bad++){
    if(!bad)actual->original_call.candidate_offset++;
    if(bad==1)enemy->timers.room_weapon_drop_stage=1;
    if(bad==2)e[0x560]^=1;
    if(bad==3)e[0x17ac]^=1;
    CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x20a178&&
      !hit.phase&&death_half(e+0x54a)==10&&!memcmp(&original,&init->random,sizeof(original)));
    if(!bad)actual->original_call.candidate_offset--;
    if(bad==1)enemy->timers.room_weapon_drop_stage=0;
    if(bad==2)e[0x560]^=1;
    if(bad==3)e[0x17ac]^=1;
   }
   exchange_rise_sound_probe cues={.pause=1};
   actual->b.sound=exchange_rise_record_sound;actual->b.sound_context=&cues;
   if(boundary==2){
    CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
      hit.phase==40&&cues.calls==1&&!cues.bank&&cues.program==0xf7&&
      !death_half(e+0x54a)&&word(e+0x17ac)==10&&word(e+0x17b4)==12&&
      word(e+0x17a4)==12&&word(e+0x17a8)==12&&word(e+0x16e8)==201&&!word(e+0x16ec)&&
      word(init->heat+4)==0x40000000u&&!memcmp(&original,&init->random,sizeof(original)));
    for(unsigned local=0;local<2;local++){
     const unsigned calls=cues.calls;memcpy(before,e,bytes);
     actual->original_call.candidate_offset++;
     CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x26ecd0&&
       hit.phase==(local?41:40)&&cues.calls==calls&&!memcmp(before,e,bytes)&&
       word(init->heat+4)==0x40000000u&&!memcmp(&original,&init->random,sizeof(original)));
     actual->original_call.candidate_offset--;
     CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
       hit.phase==(local?41:40)&&cues.calls==calls+1&&!memcmp(before,e,bytes)&&
       word(init->heat+4)==0x40000000u&&!memcmp(&original,&init->random,sizeof(original)));
     if(!local){
      CHECK(!cues.bank&&cues.program==0xf7);cues.pause=2;
      CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&pc==0x2cba48&&
        hit.phase==41&&cues.calls==4&&cues.bank==1&&
        cues.program==(int16_t)(uint16_t)(word(e+0x424)+0x14u)&&!memcmp(before,e,bytes)&&
        word(init->heat+4)==0x40000000u&&!memcmp(&original,&init->random,sizeof(original)));
     }else CHECK(cues.bank==1&&cues.program==(int16_t)(uint16_t)(word(e+0x424)+0x14u));
    }
   }
   cues.pause=0;status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
   fprintf(stderr,"released fall refund%u status%u pc%X phase%u hp%u state%X MT%u/%u\n",
     refund,status,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4),init->random.index,expected.index);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==!refund&&death_half(e+0x54a)==10*refund&&
     word(e+0x17ac)==10&&word(e+0x17b4)==12&&word(e+0x2f4)==(refund?0x901:0x10701)&&
     !memcmp(&expected,&init->random,sizeof(expected))&&cues.calls==(boundary==2?6u:0u)&&
     !hit.pressure_sound.model&&word(e+0x16e8)==(boundary==2?0u:points+20u)&&
     word(e+0x16ec)==(boundary==2?300u:0u)&&word(e+0x17a4)==12&&word(e+0x17a8)==12&&
     word(init->heat+4)==0x40000000u);
   memcpy(before,e,bytes);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&
     cues.calls==(boundary==2?6u:0u)&&!memcmp(before,e,bytes)&&word(init->heat+4)==0x40000000u&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(refund){
    memcpy(e+0x16d0,&(uint32_t){0x04200002},4);
    CHECK(gh_enemy_em27_fall_recovery_post(enemy,&player->view)&&gh_actor_motion_registered_card_air(&actual->b));
    e[0x560]^=1;
    CHECK(!gh_actor_motion_registered_card_air(&actual->b));
   }
   actual->b.sound=idle_source.b.sound;actual->b.sound_context=idle_source.b.sound_context;
   memcpy(init->heat,old_heat,sizeof(old_heat));memcpy(b.entry.save.bytes+0x1c,&old_rank,2);
  }
  /* 138 retains the refunded HP. On the early 50C grab the preceding
   * recoil still records 22 -> 10. Each Take clamps 10 to zero.
   * The room's direct 3C3 stays tied to this actor's death cursor. */
  for(unsigned grab=0;grab<2;grab++){
   const unsigned row=grab?0x50c:0x138;
   *actual=idle_source;memcpy(e,saved_source,bytes);memcpy(body->bytes,published,sizeof(published));
   memcpy(e+0x2f4,&(uint32_t){grab?0x14b00:0x11600},4);e[0x17c3]=0;
   memcpy(e+0x16d0,&(uint32_t){0x04200802},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);
   memcpy(e+0x16ec,&(uint32_t){120},4);memset(e+0x16e8,0,4);
   memset(e+0x54c,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
   memcpy(e+0x54a,&(uint16_t){10},2);memcpy(e+0x17ac,&(uint32_t){grab?22:10},4);
   memcpy(e+0x17b4,&(uint32_t){12},4);
   gh_actor_motion_call issue={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,actual,&actual->b,
     word(resource.bytes+row),word(resource.bytes+row+4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&issue));
   memcpy(e+0x430,&(float){grab?8:4},4);memcpy(e+0x444,&rate,4);memcpy(e+0x3a8,&rate,4);
   int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(actual,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
      !ended&&actual->sequence_time==(grab?8:4)&&death_half(e+0x3ac)==(grab?0:0x8c0));
   gh_enemy202_hit_call hit={0};
   const gh_game_mt expected=init->random;
   for(unsigned bad=0;bad<5;bad++){
    if(!bad)actual->original_call.candidate_offset++;
    if(bad==1)enemy->timers.room_weapon_drop_stage=1;
    if(bad==2)e[0x560]^=1;
    if(bad==3)e[0x17ac]^=1;
    if(bad==4)e[0x16ec]=0;
    status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
    if(!status||pc!=0x20a178||hit.phase)fprintf(stderr,"released lethal row%X bad%u status%u pc%X phase%u\n",row,bad,status,pc,hit.phase);
    CHECK(status&&pc==0x20a178&&!hit.phase&&death_half(e+0x54a)==10&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(!bad)actual->original_call.candidate_offset--;
    if(bad==1)enemy->timers.room_weapon_drop_stage=0;
    if(bad==2)e[0x560]^=1;
    if(bad==3)e[0x17ac]^=1;
    if(bad==4)e[0x16ec]=120;
   }
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&!death_half(e+0x54a)&&
      word(e+0x17ac)==10&&word(e+0x17b4)==12&&word(e+0x2f4)==0x701&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(before,e,bytes);
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,3,&pc)&&!memcmp(before,e,bytes)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x2f4,&(uint32_t){0x202},4);memcpy(e+0x16d4,&(uint32_t){0x08000002},4);
   /* A fabricated cursor cannot claim a registered producer. */
   gh_enemy202_move fade = {.enemy = enemy,
                            .runtime = {.entry = &enemy->entry},
                            .stage = 8,
                            .dispatch_pc = 0x25e600,
                            .pending_ai_pc = 0x25f1f0,
                            .death_fade_phase = 16,
                            .death_item = 0x3c3};
   CHECK(!gh_enemy202_move_has_selected_currency_drop(&fade, enemy, 0x3c3));
  }
  /* 20B630 tests the saved HP, even if 28FB88 just clamped 11 to
   * zero. 227 uses the low bit. Replaying either arm consumes one draw. */
  for(unsigned refund=0;refund<2;refund++){
   *actual=idle_source;memcpy(e,saved_source,bytes);
   memcpy(body->bytes,published,sizeof(published));
   memcpy(e+0x2f4,&(uint32_t){0x10d01},4);
   memcpy(e+0x16d0,&(uint32_t){0x04200802},4);
   memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(e+0x16ec,&(uint32_t){60},4);
   memset(e+0x54c,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
   memcpy(e+0x54a,&(uint16_t){11},2);memcpy(e+0x17ac,&(uint32_t){23},4);
   gh_game_mt expected;
   for(unsigned seed=1;;++seed){
    CHECK(seed<1024);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if((draw&1u)!=refund)break;
   }
   gh_enemy202_hit_call hit={0};
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,rank,&pc);
   fprintf(stderr,"released lethal refund%u status%u pc%X phase%u hp%u state%X MT%u/%u\n",
    refund,status,pc,hit.phase,death_half(e+0x54a),word(e+0x2f4),init->random.index,expected.index);
   CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==!refund&&death_half(e+0x54a)==11*refund&&
    word(e+0x17ac)==11&&word(e+0x17b4)==12&&word(e+0x2f4)==(refund?0x1401:0x701)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
  *actual=idle_source;memcpy(e,saved_source,bytes);free(saved_source);
 }else if(exchanged){
  CHECK(death_half(body->bytes+0x46)==7&&word(body->bytes+0x4c)==power&&death_half(body->bytes+0x44)==program);
  memcpy(e+0x54a,&(uint16_t){322},2);memcpy(e+0x2f4,&(uint32_t){0x51600},4);
  memcpy(e+0x3ac,&(uint16_t){0x900},2);memset(e+0x17ca,0,2);memset(e+0x54c,0,4);
  memcpy(e+0x16d0,&(uint32_t){0x04200102},4);memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
  memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);
  init->heat[0x10]=0;memset(init->heat+4,0,4);memset(init->enemies+0x514,0,4);
  const gh_game_mt rng=init->random;
  gh_enemy202_hit_call take={0};
  const uint32_t handle=enemy->timers.room_weapon_handle;
  memset(e+0x16e8,0,8);
  if(rank==1)CHECK(!check_exchanged_room363_counter(enemy,player,weapon));
  enemy->timers.room_weapon_handle++;
  status=gh_enemy202_hit_0020a178(&take,enemy,&player->view,rank,&pc);
  fprintf(stderr,"EM27 Square rejected status%u pc%08X phase%u state%08X HP%u\n",status,pc,take.phase,word(e+0x2f4),death_half(e+0x54a));
  CHECK(status&&pc==0x20a4e8&&take.phase==2&&death_half(e+0x54a)==322&&!word(e+0x16e8)&&!memcmp(&init->random,&rng,sizeof(rng)));
  enemy->timers.room_weapon_handle=handle;
  status=gh_enemy202_hit_0020a178(&take,enemy,&player->view,rank,&pc);
  fprintf(stderr,"EM27 Square Take status%u pc%08X phase%u state%08X HP%u\n",status,pc,take.phase,word(e+0x2f4),death_half(e+0x54a));
  CHECK(!status&&!pc&&take.phase==5&&take.reacted&&word(e+0x2f4)==0x101&&word(e+0x17ac)==322&&
   word(e+0x17b4)==2*power&&death_half(e+0x54a)==322-2*power&&word(e+0x16e8)==(rank==2?20u:0u)&&!memcmp(&init->random,&rng,sizeof(rng))&&
   gh_enemy_em27_room363_square_post(enemy,e,&player->view));
  for(unsigned bad=0;bad<6;bad++){
   const gh_actor_motion_invocation orig=actual->original_call;
   if(bad==0)actual->original_call.candidate_offset+=4;
   if(bad==1)actual->original_call.release_previous=0;
   if(bad==2)weapon->resource.source.generation++;
   if(bad==3)e[0x54a]++;
   if(bad==4)body->bytes[0x4c]++;
   if(bad==5)enemy->entry.published=0;
   CHECK(!gh_enemy_em27_room363_square_post(enemy,e,&player->view));
   actual->original_call=orig;
   if(bad==2)weapon->resource.source.generation--;
   if(bad==3)e[0x54a]--;
   if(bad==4)body->bytes[0x4c]--;
   enemy->entry.published=1;
  }
  /* 271518 takes one jitter draw on each axis before the critical impact. */
  gh_game_mt impact_rng=rng;uint32_t noise;
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&impact_rng,&noise));
  take.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&take,enemy,&player->view,&pc)&&take.phase==10&&
   take.impact.bank==0x58&&take.impact.index==0x12&&!memcmp(&init->random,&impact_rng,sizeof(impact_rng)));
  CHECK(!gh_enemy202_impact_00271810(&take,enemy,&player->view,&pc)&&
   !memcmp(&init->random,&impact_rng,sizeof(impact_rng)));
  CHECK(!gh_enemy_timers_drop_room_weapon_0026b1e8(&enemy->timers,&enemy->entry,&room_actors,&scroll,&pc));
 }else{
 CHECK(death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&death_half(body->bytes+0x44)==10);
 CHECK(!check_room363_swing_counter(enemy,player,weapon,elf,elf_size));
 uint8_t published[0x64];memcpy(published,body->bytes,sizeof(published));
 const gh_actor_motion_invocation certificate=actual->original_call;
 const gh_object_view weapon_resource=weapon->resource;const void *external_owner=weapon->initialization->model.external_owner;
 const uint32_t weapon_handle=enemy->timers.room_weapon_handle;
 /* Run the live Move last, since it replaces the 4CC motion. */
 for(unsigned trial=1;trial<=16;trial++){
  const unsigned test=trial%16;
  enemy->timers.room_weapon_stage=5;enemy->timers.room_weapon_handle=weapon_handle;actual->original_call=certificate;
  weapon->resource=weapon_resource;weapon->initialization->model.external_owner=external_owner;
  memcpy(e,base,bytes);memcpy(body->bytes,published,sizeof(published));enemy->entry.published=1;enemy->entry.resource=resource;enemy->motion.motion.b=motion;
  memcpy(init->heat,heat,sizeof(heat));memset(init->heat+4,0,4);init->heat[0x10]=0;memset(init->enemies+0x514,0,4);
  memcpy(e+0x54a,&(uint16_t){74},2);memcpy(e+0x2f4,&(uint32_t){0x00051600},4);memset(e+0x54c,0,4);memcpy(e+0x3ac,&(uint16_t){0x900},2);
  memcpy(e+0x16d0,&(uint32_t){0x04200102},4);memcpy(e+0x16d4,&(uint32_t){0x08000400},4);memcpy(e+0x16c4,&(uint32_t){1},4);
  memset(e+0x6ec,0,4);memset(e+0x770,0,4);memset(e+0x1734,0,4);memset(e+0x1740,0,4);memset(e+0x17cc,0,4);memset(e+0x17ca,0,2);
  memset(e+0x17a4,0,12);memset(e+0x5b4,0,8);memcpy(e+0x760,&(float){.25f},4);memcpy(e+0x5a8,&(float){1},4);
  e[0x17b9]=e[0x17ba]=e[0x17bc]=e[0x17bd]=1;e[0x17bb]=1;e[0x17bf]=e[0x17c1]=0;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt initial=init->random;
  if(test==1)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(test==2)memcpy(body->bytes+0x44,&(uint16_t){100},2);
  if(test==3)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(test==4)enemy->entry.published=0;
  if(test==5)enemy->entry.resource.source.generation++;
  if(test==6)enemy->motion.motion.b.resource=NULL;
  if(test==7)enemy->timers.room_weapon_stage=4;
  if(test==8)enemy->motion.motion.original_call.blend_frames=1;
  if(test==10)weapon->resource.source.generation++;
  if(test==11)weapon->initialization->model.external_owner=NULL;
  if(test==12)enemy->timers.room_weapon_handle++;
  if(test==13)actual->original_call.release_previous=0;
  if(test==14)actual->original_call.candidate_offset+=4;
  if(test==15)memcpy(e+0x6ec,&(uint32_t){1},4);
  gh_title_player_view counterfeit=player->view;const gh_title_player_view *consumer=test==9?&counterfeit:&player->view;

  memcpy(before,e,bytes);gh_enemy202_hit_call call={0};status=gh_enemy202_hit_0020a178(&call,enemy,consumer,1,&pc);
  fprintf(stderr,"EM00 room363 Give12 test%u status%u pc%08X phase%u HP%u state%08X MT%u->%u heat%08X\n",test,status,pc,call.phase,death_half(e+0x54a),word(e+0x2f4),initial.index,init->random.index,word(init->heat+4));
  if(test>0){CHECK(status&&!memcmp(before,e,bytes)&&!word(init->heat+4)&&!memcmp(&initial,&init->random,sizeof(initial)));continue;}
  gh_game_mt expected=initial;uint32_t draw=0;CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&((draw&31u)!=3));
  fprintf(stderr,"ROOM363 post saved%u power%u pressure%u reacted%u\n",word(e+0x17ac),word(e+0x17b4),e[0x17bf],call.reacted);
  CHECK(!status&&!pc&&call.phase==5&&call.reacted&&death_half(e+0x54a)==50&&word(e+0x17ac)==74&&word(e+0x17b4)==24&&
   word(e+0x2f4)==0x701&&e[0x17bf]==0&&word(init->heat+4)==0x40c00000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  const uint32_t heat_gain=word(init->heat+4);CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player->view,1,&pc)&&
   death_half(e+0x54a)==50&&word(init->heat+4)==heat_gain&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned stun=45u<<(draw&1u);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(e+0x5b4)==stun&&word(e+0x5b8)==0x42b40000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));call.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&call.phase==10&&call.impact.bank==0x58&&call.impact.index==0x12&&
   call.impact.scale==1&&call.impact.mode==-1&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player->view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_enemy202_move fall={.stage=8,.dispatch_pc=0x24c0f0};
  CHECK(gh_enemy_room363_attached(enemy)&&gh_enemy_room363_take_clip(actual->b.model));
  actual->original_call.release_previous=0;
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size)&&fall.frontier==0x24c0f0&&
   !fall.state1_phase&&!memcmp(&expected,&init->random,sizeof(expected)));
  actual->original_call=certificate;
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  status=gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"ROOM363 Move status%u pc%08X phase%u drop%u mt%u/%u state%08X\n",status,fall.frontier,
   fall.state1_phase,!(draw&3),init->random.index,expected.index,word(e+0x2f4));
  CHECK(status&&fall.frontier==0x2a8608&&fall.state1_phase==8&&fall.reaction_resource_offset==0x5e0&&
   actual->original_call.complete&&actual->original_call.release_previous&&actual->original_call.blend_frames==5&&
   actual->motion.offset==word(resource.bytes+0x5e0)&&actual->sequence_offset==word(resource.bytes+0x5e4)&&
   !memcmp(&expected,&init->random,sizeof(expected))&&gh_enemy_timers_room_weapon(&enemy->timers)==((draw&3)?weapon:NULL));
  CHECK(gh_enemy202_move_00208be0(&fall,enemy,&player->view,elf,elf_size)&&fall.frontier==0x2a8608&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  /* Resume the real retained 5E0 with the next published Take. */
  CHECK((draw&3)&&gh_enemy_room363_attached(enemy));
  memcpy(e+0x2f4,&(uint32_t){0x10701},4);memcpy(e+0x3ac,&(uint16_t){4},2);
  memcpy(e+0x16d4,&(uint32_t){0x08000000},4);memset(e+0x54c,0,4);
  memcpy(e+0x17cc,&(float){-0.5f},4);memcpy(body->bytes,published,sizeof(published));
  const gh_actor_motion_invocation fall_certificate=actual->original_call;
  gh_enemy202_hit_call next={0};
  actual->original_call.candidate_offset+=4;memcpy(before,e,bytes);
  CHECK(gh_enemy202_hit_0020a178(&next,enemy,&player->view,1,&pc)&&pc==0x20a178&&!next.phase&&
   !memcmp(e,before,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
  actual->original_call=fall_certificate;
  const unsigned selector=e[0x17b8];CHECK(selector<=2);
  if(selector)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const int counter=selector==1?!(draw%6u):selector==2?!(draw&3u):0;
  status=gh_enemy202_hit_0020a178(&next,enemy,&player->view,1,&pc);
  fprintf(stderr,"ROOM363 repeated Give12 status%u pc%08X selector%u counter%d mt%u/%u state%08X HP%u\n",
   status,pc,selector,counter,init->random.index,expected.index,word(e+0x2f4),death_half(e+0x54a));
  CHECK(!status&&!pc&&next.phase==5&&next.reacted==!counter&&word(e+0x17ac)==50&&word(e+0x17b4)==12&&
   word(e+0x2f4)==(counter?0x901:0x10701)&&death_half(e+0x54a)==(counter?50:38)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  /* Landing consumes a single manager wait, even when the last Take
   * only removes two HP. A forged overkill must not enter the old
   * empty-hand zero-HP path. Keep the 5E0 invocation and attachment. */
  memcpy(before,e,bytes);init->enemies[0x53e]=4;
  memcpy(e+0x2f4,&(uint32_t){0x10701},4);memset(e+0x54a,0,2);
  memcpy(e+0x17ac,&(uint32_t){13},4);memset(e+0x1644,0,4);
  gh_enemy202_move stale={.stage=8};
  CHECK(gh_enemy202_move_00208be0(&stale,enemy,&player->view,elf,elf_size)&&stale.frontier==0x24c0f0&&
   init->enemies[0x53e]==4&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* A second impact during a lethal fall has already refreshed
   * saved HP to zero. It cannot manufacture a new entry or use a
   * stale binding to decrement the remaining wait. */
  memset(e+0x17ac,0,4);actual->original_call.candidate_offset+=4;
  stale=(gh_enemy202_move){.stage=8};
  CHECK(gh_enemy202_move_00208be0(&stale,enemy,&player->view,elf,elf_size)&&stale.frontier==0x24c0f0&&
   init->enemies[0x53e]==4&&!memcmp(&expected,&init->random,sizeof(expected)));
  actual->original_call=fall_certificate;
  for(unsigned repeat=0;repeat<2;repeat++){
  memcpy(e+0x17ac,&(uint32_t){repeat?2:0},4);
  gh_enemy202_move lethal={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x253de8,
   .state1_phase=13,.wait_resource=resource.source};
  status=gh_enemy202_move_00208be0(&lethal,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"ROOM363 lethal status%u pc%08X wait%u state%08X\n",status,lethal.frontier,init->enemies[0x53e],word(e+0x2f4));
  CHECK(status&&lethal.frontier==0x26ef60&&lethal.state1_phase==14&&
   word(e+0x2f4)==0x102&&init->enemies[0x53e]==3&&
   gh_enemy_room363_attached(enemy)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(!repeat){memcpy(e+0x2f4,&(uint32_t){0x10701},4);init->enemies[0x53e]=4;}
  }
  memcpy(e,before,bytes);init->enemies[0x53e]=manager[0x53e];
  /* At the landing, +6EC overrides both ordinary get-up rows. */
  enemy->b.canonical_rate=NULL;
  for(unsigned side=0;side<2;side++){
   const unsigned row=side?0x7a4:0x7ac;
   memcpy(e+0x2f4,&(uint32_t){0xd01},4);memcpy(e+0x3ac,&(uint16_t){side?0x218:8},2);
   memset(e+0x5b4,0,4);
   enemy->timers.room_weapon_handle++;
   gh_enemy202_move stale={.stage=8};
   CHECK(gh_enemy202_move_00208be0(&stale,enemy,&player->view,elf,elf_size)&&stale.frontier==0x257d34&&
    !stale.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
   enemy->timers.room_weapon_handle=weapon_handle;
   gh_enemy202_move wake={.stage=8};
   status=gh_enemy202_move_00208be0(&wake,enemy,&player->view,elf,elf_size);
   fprintf(stderr,"ROOM363 getup row%X status%u pc%08X state%08X\n",row,status,wake.frontier,word(e+0x2f4));
   CHECK(status&&wake.frontier==0x157c18&&word(e+0x2f4)==0x10d01&&
    actual->original_call.complete&&actual->original_call.release_previous&&actual->original_call.blend_frames==10&&
    actual->motion.offset==word(resource.bytes+row)&&actual->sequence_offset==word(resource.bytes+row+4)&&
    gh_enemy_room363_attached(enemy)&&!memcmp(&expected,&init->random,sizeof(expected)));
   gh_enemy202_move resume={.stage=8};
   CHECK(gh_enemy202_move_00208be0(&resume,enemy,&player->view,elf,elf_size)&&resume.frontier==0x157c18&&
    !resume.substate67_motion.active&&!memcmp(&expected,&init->random,sizeof(expected)));
   memcpy(e+0x3ac,&(uint16_t){side?0x208:8},2);memset(e+0x54c,0,4);
   memcpy(e+0x54a,&(uint16_t){38},2);memcpy(e+0x17ac,&(uint32_t){50},4);
   memcpy(body->bytes,published,sizeof(published));memset(e+0x17cc,0,4);
   gh_enemy202_hit_call ground={0};
   const gh_actor_motion_invocation issued=actual->original_call;
   actual->original_call.blend_frames=5;memcpy(before,e,bytes);
   CHECK(gh_enemy202_hit_0020a178(&ground,enemy,&player->view,1,&pc)&&pc==0x20a178&&!ground.phase&&
    !memcmp(e,before,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
   actual->original_call=issued;
   /* Exercise both the 1/8 recovery and the ordinary renewed fall. */
   gh_game_mt_seed_0030f2b0(&init->random,side?7:2);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   const int recovered=!(draw&7u);CHECK(recovered==!side);
   status=gh_enemy202_hit_0020a178(&ground,enemy,&player->view,1,&pc);
   fprintf(stderr,"ROOM363 ground row%X status%u pc%08X state%08X HP%u MT%u/%u\n",row,status,pc,
    word(e+0x2f4),death_half(e+0x54a),init->random.index,expected.index);
   CHECK(!status&&!pc&&ground.phase==5&&ground.reacted==!recovered&&word(e+0x17ac)==38&&word(e+0x17b4)==12&&
    death_half(e+0x54a)==(recovered?38:26)&&word(e+0x2f4)==(recovered?0x1401:0x701)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   if(!recovered)CHECK(gh_enemy_room363_triangle_take(enemy,e));
  }
 }
 /* Stop immediately beyond 26B1E8 to isolate its retry and MT count. */
 enemy->b.canonical_rate=&rate;memcpy(e+0x2f4,&(uint32_t){0x102},4);
 memset(e+0x54a,0,2);memcpy(e+0x70c,&(uint32_t){1},4);
 const gh_game_mt death_mt=init->random;
 gh_enemy202_move dying={.stage=8};
 room_actors.actors_ready=0;
 status=gh_enemy202_move_00208be0(&dying,enemy,&player->view,elf,elf_size);
 fprintf(stderr,"ROOM363 death drop status%u pc%08X stage%u\n",status,dying.frontier,enemy->timers.room_weapon_drop_stage);
 CHECK(status&&dying.frontier==0x131e10&&enemy->timers.room_weapon_drop_stage==1&&
  enemy->timers.room_weapon_handle==weapon_handle&&!memcmp(&death_mt,&init->random,sizeof(death_mt)));
 room_actors.actors_ready=1;
 CHECK(gh_enemy202_move_00208be0(&dying,enemy,&player->view,elf,elf_size)&&dying.frontier==0x1c2318&&
  !enemy->timers.room_weapon_drop_stage&&!enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_factory&&
  !weapon->initialization->model.external_parent&&!memcmp(&death_mt,&init->random,sizeof(death_mt)));
 const uint32_t queries=room_actors.ray.native_queries;
 CHECK(gh_enemy202_move_00208be0(&dying,enemy,&player->view,elf,elf_size)&&dying.frontier==0x1c2318&&
  queries==room_actors.ray.native_queries&&!memcmp(&death_mt,&init->random,sizeof(death_mt)));
 }
 enemy->entry.published=1;enemy->entry.resource=resource;enemy->motion.motion.b=motion;memcpy(e,base,bytes);
 CHECK(!gh_enemy_actor_shutdown_native(enemy));CHECK(!gh_om_factory_release(&factory));gh_game_objects_destroy(objects);free(weapon_data);free(enemy);free(base);free(before);free(room_data);
 b.entry.work->room=old_room;memcpy(init->heat,heat,sizeof(heat));memcpy(init->enemies,manager,sizeof(manager));init->random=saved_rng;
 memcpy(player->view.bytes,saved_player,sizeof(saved_player));for(unsigned i=0;i<5;i++)memcpy(give[i].bytes,saved_give[i],0x50);
 return 0;
}
static int check_registered_room363_triangle(const gh_enemy_actor_bindings *bindings,
 gh_game_title_player *player,const gh_hitarea_object give[5],gh_hitarea_frame *ledger,
 const gh_hitarea_frame_bindings *lb,const uint8_t *elf,size_t elf_size,gh_disc *disc)
{
 for(unsigned profile=0;profile<=3;profile++)
  CHECK(!check_registered_room363_contact(profile,bindings,player,give,ledger,lb,elf,elf_size,disc));
 const int drop_old_round=fegetround();const int drop_modes[]={FE_TONEAREST,FE_TOWARDZERO,FE_UPWARD,FE_DOWNWARD};
 for(unsigned mode=0;mode<4;mode++){CHECK(!fesetround(drop_modes[mode]));
  CHECK(!check_registered_room363_drop(bindings,player,give,ledger,lb,elf,elf_size,disc)&&fegetround()==drop_modes[mode]);}
 CHECK(!fesetround(drop_old_round));
 puts("PASS actual R102 stamp3 room OM363 pickup and skill29 collision: HP74to50, 0701, exact1+1+3MT, amplified stun/58:12, completed retry and15 ledger/source/attachment refusals");return 0;
}
