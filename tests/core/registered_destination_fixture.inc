#include "approach_sample_fixture.h"
#include "game_actor_motion_arena_boss.h"
/* A stage46 injection still needs the original157C18 result and exact
 * published interval flags. Reuse the real sampler, never set time by hand. */
static void sample_destination_idle(gh_actor_motion *m)
{
  C(sample_approach_before_choice(m));
  uint16_t count = 0, observed = 0;
  const uint8_t *track = gh_twin_sample_intervals(m, m->b.model->root.bytes, 1, &count, &observed);
  C(track && isfinite(m->sequence_window) && m->sequence_window >= 0 &&
    gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) == observed);
}
/* Same completed original C1 as the live REL2288 destination actor's idle.
 * Existing MD0 vectors cover the common arithmetic; here exercise its MD1
 * owner, far/clock paths, full MT and strict resource/call negatives. */
static void registered_md1_destination_idle(const uint8_t *elf,size_t elf_bytes,
 gh_enemy_actor *enemy,const gh_title_player_view *player,const gh_motion_ik_globals *ik,
 const uint8_t *baseline,const gh_enemy_request *request,const gh_object_view *resource)
{
 gh_actor_model *model=&enemy->entry.initialize.model.model;
 gh_boot_work *work=enemy->entry.b.work;
 const unsigned occurrence=enemy->entry.initialize.model.occurrence;
 C(occurrence==1&&request->dependency_kind==0x203);
 const uint32_t player_hp=read_word(player->bytes+0x548);
 uint8_t saved_player_pose[24];memcpy(saved_player_pose,player->bytes+0xf0,sizeof(saved_player_pose));
 word_at(player->bytes+0x548,0x00640002); /* Live two-HP caller, as in the replay. */
 for(unsigned variant=0;variant<3;++variant)for(unsigned trial=0;trial<11;++trial){
  const unsigned mode=variant==2?6:variant;
  if(mode==6&&trial>8)break;
  uint8_t *raw=model->root.bytes;memcpy(raw,baseline,GH_EM202_BYTES);
  enemy->entry.request=*request;enemy->entry.resource=*resource;enemy->entry.published=1;
  enemy->entry.initialize.model.occurrence=occurrence;model->native_identity=model;
  work->room=mode==6?0x101:0x100;word_at((uint8_t *)work+0x210,1);
  /* Supply the full actor-entry spawn metadata before deliberate corruption. */
  enemy->entry.actor_owner = enemy;
  enemy->entry.entry_room = (uint16_t)work->room;
  enemy->stage = 13;
  enemy->entry.b.boot_elf = elf;
  enemy->entry.b.boot_elf_bytes = elf_bytes;
  enemy->b.entry = enemy->entry.b;
  C(enemy->entry.initialize.root == &enemy->entry.object.view);
  C(gh_enemy_request_equal(&enemy->entry.request, &enemy->entry.initialize.request));
  landing_release_probe release={.actor=&model->root};
  enemy->motion.motion=(gh_actor_motion){.b={.model=model,.work=work,
   .resource=resource->bytes,.resource_bytes=resource->file_extent,.ik_globals=ik,
   .effect=landing_release,.context=&release},.bound=1,.complete=1};
  model->motion_owner=&enemy->motion.motion;
  word_at(raw+0x570,7);word_at(raw+0x574,2);
  gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&enemy->motion.motion,
   &enemy->motion.motion.b,read_word(resource->bytes+(mode==6&&((trial&1u)||trial==6)?0x650:0x648)),
   read_word(resource->bytes+(mode==6&&((trial&1u)||trial==6)?0x654:0x64c)),0,10,0,1));
  C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  word_at(raw+0x2f4,mode==6&&((trial&1u)||trial==6)?0x30000:0x10000);word_at(raw+0x548,0x004a004a);word_at(raw+0x16c4,mode);
  word_at(raw+0x16c0,0);word_at(raw+0x1734,0);word_at(raw+0x770,0);word_at(raw+0x17cc,0);
  word_at(raw+0x16d0,mode?0x04000402:0x24200402);word_at(raw+0x16d4,mode?0x08000000:0);word_at(raw+0x16d8,trial==1?4:0);
  word_at(raw+0x1644,mode?0x40000000:0x04000000);word_at(raw+0x768,0);word_at(raw+0x760,0);
  word_at(raw+0x104,0);word_at(raw+0x618,0x43800000);word_at(raw+0x5f4,trial==1?2:0);
  float target[3];memcpy(target,model->root.alias_f0,12);target[2]+=16;
  memcpy(raw+0x16a0,target,12);
  memcpy(player->bytes+0xf0,saved_player_pose,sizeof(saved_player_pose));
  if(!mode){
   /* Face each other at the specified distance for the 26367C clock. */
   memcpy(player->bytes+0xf0,target,12);word_at(player->bytes+0x104,0x40490fdb);
   /* A zero-radius home would send 26E588 straight back to 1300. */
   memcpy(raw+0x1660,player->alias_f0,12);word_at(raw+0x16c8,0x42000000);
   memcpy(raw+0x1690,target,12);
  }
  word_at(raw+0x6ec,0);word_at(raw+0x16ec,0);word_at(raw+0x17d0,0);raw[0x17c3]=0;
  if (!mode && !trial) {
    /* A ready C1 without any completed sample must not enter the chooser. */
    int ended = 0;
    C(!gh_actor_motion_completed_sample(&enemy->motion.motion, &ended));
    uint8_t unsampled[GH_EM202_BYTES];
    memcpy(unsampled, raw, sizeof(unsampled));
    gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random, 91);
    const unsigned unsampled_releases = release.attempts;
    const gh_game_mt unsampled_mt = enemy->entry.b.init->random;
    gh_enemy202_move denied = {
        .stage = 10, .pending_ai_pc = 0x211c08, .substate67_stage = 46, .player_aux_698_known = 1};
    C(gh_enemy202_move_00208be0(&denied, enemy, player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
      denied.frontier == 0x262aa8 && release.attempts == unsampled_releases &&
      !memcmp(unsampled, raw, sizeof(unsampled)) &&
      !memcmp(&unsampled_mt, &enemy->entry.b.init->random, sizeof(unsampled_mt)));
  }
  /* Sample every original positive/negative setup before corrupting its
   * owner or call: the negatives must still reach their intended checks. */
  sample_destination_idle(&enemy->motion.motion);
  if(mode!=6)switch(trial){
   case 2:model->native_identity=NULL;break;
   case 3:enemy->entry.published=0;break;
   case 4:enemy->motion.motion.original_call.blend_frames=3;break;
   case 5:word_at(raw+0x16c4,5);break;
   case 6:enemy->entry.request.dependency_flags=1;break;
   case 7:enemy->entry.resource.file_extent_known=0;break;
   case 8:enemy->entry.initialize.model.occurrence=0;break;
   case 9:enemy->entry.request.entry_number++;break;
   case 10:enemy->motion.motion.original_call.resource_bytes--;break;
  }
  uint8_t before[GH_EM202_BYTES];memcpy(before,raw,sizeof(before));
  gh_game_mt_seed_0030f2b0(&enemy->entry.b.init->random,91);
  gh_game_mt expected=enemy->entry.b.init->random;
  if(mode==6){
   const uint32_t saved_lock=read_word(enemy->entry.b.init->enemies+0x510);
   const gh_enemy_hitareas saved_hits=enemy->hitareas;
   /* A close player meets the unarmed guard as its return expires. Both
    * idle rows keep their original C1 until the first attack releases it. */
   gh_actor_motion *m=&enemy->motion.motion;
   release=(landing_release_probe){.actor=&model->root};
   target[2]-=15;memcpy(raw+0x16a0,target,12);memcpy(raw+0x1690,target,12);
   memcpy(player->bytes+0xf0,target,12);word_at(player->bytes+0x104,0x40490fdb);
   memcpy(raw+0x1660,target,12);word_at(raw+0x16c8,0x42000000);
   word_at(raw+0x618,0x3f800000);word_at(raw+0x16d0,0x04200502);
   word_at(raw+0x1644,request->flags);word_at(raw+0x16d8,0);word_at(raw+0x5f4,0);
   if(trial>=2){
    gh_enemy202_move idle={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1};
    /* At distance 16 enter approach. A running home timer wins even
     * at melee range. Neither decision should use the attack roll. */
    if(trial!=3){
     /* Turning starts with phase two on 648, advances to three
      * on 650 and can clear the phase at 2125F4. */
     static const uint32_t turns[]={0x20000u,0x30000u,0,0x40000u,0x1010000u};
     if(trial>=4)word_at(raw+0x2f4,turns[trial-4]);
     target[2]+=15;memcpy(raw+0x16a0,target,12);memcpy(raw+0x1690,target,12);
     memcpy(player->bytes+0xf0,target,12);word_at(raw+0x618,0x43800000);
    }else word_at(raw+0x16c0,0x3f800000);
    (void)gh_enemy202_move_00208be0(&idle,enemy,player,elf,elf_bytes);
    if(trial>=7){
     C(idle.frontier==0x262aa8&&read_word(raw+0x2f4)==(trial==7?0x40000u:0x1010000u)&&
       !memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
     continue;
    }
    if(read_word(raw+0x2f4)!=(trial!=3?0x600u:0x1300u))
     fprintf(stderr,"MD1 return trial%u pc%X state%X\n",trial,idle.frontier,read_word(raw+0x2f4));
    C(read_word(raw+0x2f4)==(trial!=3?0x600u:0x1300u)&&
      !memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
    if(trial==4||trial==5){
     /* Both 648 and 650 release their C1 before the approach timer.
      * A suspended release may retry without drawing another delay. */
     /* The factory prefix publishes the model. Supply actor entry's
      * back pointer and placement only for the approach invocation. */
     gh_enemy_actor *saved_owner = enemy->entry.actor_owner;
     const uint16_t saved_room = enemy->entry.entry_room;
     enemy->entry.actor_owner = enemy;
     enemy->entry.entry_room = (uint16_t)work->room;
     /* The idle probe above deliberately cleared placement flags.
      * Restore the real request before testing the next method. */
     word_at(raw + 0x1644, request->flags);
     gh_enemy202_move approach={.stage=10,.pending_ai_pc=0x213710};
     const float *rate=enemy->b.canonical_rate;enemy->b.canonical_rate=NULL;
     word_at(raw+0x570,7);word_at(raw+0x574,2);
     release=(landing_release_probe){.actor=&model->root,.reject=1};
     (void)gh_enemy202_move_00208be0(&approach,enemy,player,elf,elf_bytes);
     C(approach.frontier==0x306200&&release.attempts==1&&approach.substate67_stage==72&&
       !memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
     approach.substate67_motion.candidate_offset++;
     C(gh_enemy202_move_00208be0(&approach,enemy,player,elf,elf_bytes)&&approach.frontier==0x213710&&release.attempts==1);
     approach.substate67_motion.candidate_offset--;release.reject=0;
     gh_game_mt next=expected;uint32_t draw;C(!gh_game_mt_next_0030f348(&next,&draw));
     for(unsigned retry=0;retry<2;retry++){
      (void)gh_enemy202_move_00208be0(&approach,enemy,player,elf,elf_bytes);
      C(approach.frontier==0x157c18&&release.attempts==2&&read_word(raw+0x2f4)==0x10600&&
        m->motion.offset==read_word(resource->bytes+0x660)&&m->sequence_offset==read_word(resource->bytes+0x664)&&
        read_word(raw+0x5f4)==120+draw%60&&!memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
     }
     enemy->entry.actor_owner = saved_owner;
     enemy->entry.entry_room = saved_room;
     enemy->b.canonical_rate=rate;
    }
    continue;
   }
   for(unsigned action=0;action<2;action++){
    const uint32_t pc=action?0x21a538:0x211c08;
    gh_enemy202_move entry={.stage=10,.pending_ai_pc=pc,.substate67_stage=action?0:46,.player_aux_698_known=1};
    /* 262AF8 accepts a positive timer and selects 1300. It is
     * only invalid here once a melee call is requested. */
    for(unsigned bad=action?0:1;bad<3;bad++){
     word_at(raw+0x16c0,bad==0?0x3f800000:0);
     m->original_call.candidate_offset=m->sequence_offset+(bad==1?4:0);
     enemy->entry.initialize.model.occurrence=bad==2?0:occurrence;
     memcpy(before,raw,sizeof(before));
     gh_enemy202_move denied=entry;
     (void)gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes);
     if(denied.frontier!=(action?0x21a538:0x262aa8)||release.attempts||memcmp(before,raw,sizeof(before))||
        memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)))
      fprintf(stderr,"MD1 return row%u action%u bad%u pc%X release%u raw%d rng%u/%u\n",trial,action,bad,denied.frontier,
        release.attempts,memcmp(before,raw,sizeof(before)),enemy->entry.b.init->random.index,expected.index);
     C(denied.frontier==(action?0x21a538:0x262aa8)&&!release.attempts&&
       !memcmp(before,raw,sizeof(before))&&!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
    }
    enemy->entry.initialize.model.occurrence=occurrence;
    if(!action){
     uint32_t choice;
     C(!gh_game_mt_next_0030f348(&expected,&choice));
     (void)gh_enemy202_move_00208be0(&entry,enemy,player,elf,elf_bytes);
     if(read_word(raw+0x2f4)!=0x1500||memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)))
      fprintf(stderr,"MD1 return row%u pc%X state%X rng%u/%u\n",trial,entry.frontier,read_word(raw+0x2f4),enemy->entry.b.init->random.index,expected.index);
     C(read_word(raw+0x2f4)==0x1500&&!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected)));
    }else{
     gh_game_mt next=expected;uint32_t draw;
     C(!gh_game_mt_next_0030f348(&next,&draw));
     word_at(raw+0x570,7);word_at(raw+0x574,2);
     for(unsigned i=1;i<5;i++){enemy->hitareas.created[i]=1;enemy->hitareas.units[i].fallback=1;}
     release=(landing_release_probe){.actor=&model->root,.reject=1};
     for(unsigned attempt=1;attempt<=2;attempt++){
      (void)gh_enemy202_move_00208be0(&entry,enemy,player,elf,elf_bytes);
      if(entry.frontier!=0x306200||release.attempts!=attempt||memcmp(&next,&enemy->entry.b.init->random,sizeof(next)))
       fprintf(stderr,"MD1 return melee row%u pc%X rng%u/%u release%u stage%u\n",trial,entry.frontier,
         enemy->entry.b.init->random.index,next.index,release.attempts,entry.substate67_stage);
      C(entry.frontier==0x306200&&release.attempts==attempt&&entry.substate67_motion.pending&&
        !memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
     }
    }
   }
   enemy->hitareas=saved_hits;
   word_at(enemy->entry.b.init->enemies+0x510,saved_lock);
   continue;
  }
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1};
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
  if(trial<2||trial==5){
   if(move.frontier==0x212670||move.frontier==0x262aa8)
    fprintf(stderr,"MD1 idle trial%u pc%X state%X\n",trial,move.frontier,read_word(raw+0x2f4));
   C(move.frontier!=0x212670&&move.frontier!=0x262aa8);
   if(read_word(raw+0x2f4)!=(trial==1?0x10000u:0x600u))
    fprintf(stderr,"MD1 idle state trial%u actual%X pc%X stage%u clock%u\n",trial,read_word(raw+0x2f4),move.frontier,move.substate67_stage,read_word(raw+0x5f4));
   C(read_word(raw+0x2f4)==(trial==1?0x10000u:0x600u));
   C(read_word(raw+0x5f4)==(trial==1?1u:0u));
   const unsigned stage=move.substate67_stage;
   (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
   C(move.substate67_stage==stage);
  }else{
   /* At Heat 1 the completed facing branch 26367C..263688 writes 600
    * before returning zero. A later 212670 rejection retains this write;
    * an earlier owner rejection must leave the entire actor untouched. */
   if(!mode&&move.frontier==0x212670)word_at(before+0x171c,0x44160000);
   if(status==GH_ACTOR_MOTION_OK||memcmp(before,raw,sizeof(before))){
    size_t changed=0;
    while(changed<sizeof(before)&&raw[changed]==before[changed])++changed;
    fprintf(stderr,"MD1 idle negative mode%u trial%u pc%X status%d first +%zX\n",
      mode,trial,move.frontier,(int)status,changed);
   }
   C(status!=GH_ACTOR_MOTION_OK&&!memcmp(before,raw,sizeof(before)));
  }
  C(!memcmp(&expected,&enemy->entry.b.init->random,sizeof(expected))&&
    read_word(raw+0x548)==0x004a004a);
  if(!mode&&!trial){
   gh_game_mt next=expected;uint32_t draw;
   C(!gh_game_mt_next_0030f348(&next,&draw));
   /* The factory prefix publishes the model. Supply actor entry's
    * back pointer and placement only for the approach invocation. */
   gh_enemy_actor *saved_owner = enemy->entry.actor_owner;
   const uint16_t saved_room = enemy->entry.entry_room;
   enemy->entry.actor_owner = enemy;
   enemy->entry.entry_room = (uint16_t)work->room;
   move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x213710};
   enemy->b.canonical_rate=NULL;
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&move.substate67_stage==75);
    C(move.substate67_motion.complete&&move.substate67_motion.motion_offset==read_word(resource->bytes+0x660)&&
      move.substate67_motion.candidate_offset==read_word(resource->bytes+0x664));
    C(read_word(raw+0x5f4)==120+draw%60&&read_word(raw+0x2f4)==0x10600&&
      !memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
   }
   /* Exactly at 12 units use the common choice, not the >144 far helper.
    * A positive destination timer must select 1300 with no further draw. */
   word_at(raw+0x618,0x43100000);word_at(raw+0x16c0,0x3f800000);
   /* A bind alone cannot stand in for the step at 213B48. */
   move.substate67_stage=79;
   C(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_bytes) && move.frontier == 0x157c18 &&
     read_word(raw + 0x2f4) == 0x10600 && !memcmp(&next, &enemy->entry.b.init->random, sizeof(next)));
   C(sample_approach_before_choice(&enemy->motion.motion));
   (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
   C(move.frontier!=0x262aa8&&read_word(raw+0x2f4)==0x1300&&
     !memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
   enemy->entry.actor_owner = saved_owner;
   enemy->entry.entry_room = saved_room;
   /* Turns and sidesteps call the same selector at motion end or after
    * the rank test. Exercise both pairs for each and retry a denied owner
    * without restarting the call or consuming another draw. */
   for(unsigned step=0;step<2;step++)for(unsigned side=0;side<2;side++){
    const size_t row=(step?0x66c:0x67c)+8*side;
    const unsigned blend=step?10:5;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_actor_motion_call turn={0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&turn,motion,&motion->b,
      read_word(resource->bytes+row),read_word(resource->bytes+row+4),0,blend,0,1));
    C(!gh_actor_motion_call_step_002a8578(&turn)&&turn.complete);
    word_at(raw+0x2f4,step?(0x10900u|(side<<24)):0x10800u);
    word_at(raw+0x16d4,step?0x08000000:0x08000001);
    word_at(raw+0x16d8,0);word_at(raw+0x16c0,0x3f800000);
    word_at(raw+0x618,0x41800000);
    move=(gh_enemy202_move){.stage=10,.pending_ai_pc=step?0x2147d0:0x214298,
      .substate67_stage=step?109:side?56:59};
    memcpy(before,raw,sizeof(before));
    for(unsigned bad=0;bad<3;bad++){
     motion->original_call.blend_frames=bad==0?(step?5:10):blend;
     motion->original_call.candidate_offset=motion->sequence_offset+(bad==1?4:0);
     enemy->entry.initialize.model.occurrence=bad==2?0:occurrence;
     C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
       move.frontier==0x262aa8&&!memcmp(raw,before,sizeof(before))&&
       !memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
    }
    enemy->entry.initialize.model.occurrence=occurrence;
    (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
    C(move.frontier!=0x262aa8&&read_word(raw+0x2f4)==0x1300&&
      read_word(raw+0x548)==0x004a004a&&!memcmp(&next,&enemy->entry.b.init->random,sizeof(next)));
   }
  }
 }
 enemy->entry.request=*request;enemy->entry.resource=*resource;enemy->entry.published=1;
 enemy->entry.initialize.model.occurrence=occurrence;model->native_identity=model;
 memcpy(player->bytes+0xf0,saved_player_pose,sizeof(saved_player_pose));
 word_at(player->bytes+0x548,player_hp);
 work->room=0x100;
 puts("PASS MD1 expired return 648/650 to close melee, one draw per selector, release retry and stale owner, pair or timer rejection");
 puts("PASS canonical MD1 modes 0/1 idle212670: real C1, far approach and wait-clock tail, fullMT/HP/retry and 18 owner/unsupported-call negatives");
}

/* Real factory/resource ownership; original mode1 rows, no room/stamp gate. */
/* The mode-zero 213710 starts with a real unarmed MD4 idle. It can
 * yield while releasing the old call before the one duration draw. */
static void check_md4_approach(const uint8_t *elf,size_t size,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,const uint8_t *baseline)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_actor_model *model=&e->initialize.model.model;
 gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *r=e->resource.bytes;
 uint8_t *p=model->root.bytes;
 C(e->initialize.model.occurrence==4&&e->request.dependency_kind==0x202);
 memcpy(p,baseline,GH_EM202_BYTES);
 landing_release_probe release={.actor=&model->root};
 *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=e->b.work,
   .resource=r,.resource_bytes=e->resource.file_extent,.ik_globals=ik,.effect=landing_release,.context=&release}};
 model->motion_owner=m;
 word_at(p+0x570,7);word_at(p+0x574,2);
 gh_actor_motion_call idle={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&m->b,read_word(r+0x648),
   read_word(r+0x64c),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle));
 word_at(p+0x548,0x004a004a);word_at(p+0x618,0x4315eade);
 word_at(p+0x16c4,0);word_at(p+0x16d0,0x24200102);word_at(p+0x16d4,0x08000000);
 word_at(p+0x2f4,0x600);word_at(p+0x570,7);word_at(p+0x574,2);
 word_at(p+0x6e4,0);word_at(p+0x6e8,0);word_at(p+0x6ec,0);p[0x17c3]=0;
 word_at(p+0x5a8,0x3f800000);word_at((uint8_t *)e->b.work+0x55c,0x3f800000);
 enemy->b.canonical_rate=NULL;
 gh_game_mt_seed_0030f2b0(&e->b.init->random,11);
 gh_game_mt expected=e->b.init->random;
 release=(landing_release_probe){.actor=&model->root,.reject=1};
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)m->original_call.candidate_offset++;
  if(bad==1)enemy->timers.room_weapon_handle=7;
  if(bad==2)m->b.borrowed_resource_handle=1;
  if(bad==3)e->initialize.model.occurrence=1;
  if(bad==4)p[0x2f6]=1;
  gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x213710};
  (void)gh_enemy202_move_00208be0(&denied,enemy,player,elf,size);
  C(denied.frontier==0x213710&&!denied.substate67_motion.active&&!release.attempts&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  m->original_call.candidate_offset=m->sequence_offset;enemy->timers.room_weapon_handle=0;
  m->b.borrowed_resource_handle=0;e->initialize.model.occurrence=4;p[0x2f6]=0;
 }
 /* The factory prefix publishes the model. Supply actor entry's
  * back pointer and placement only for the approach invocation. */
 gh_enemy_actor *saved_owner = enemy->entry.actor_owner;
 const uint16_t saved_room = enemy->entry.entry_room;
 enemy->entry.actor_owner = enemy;
 enemy->entry.entry_room = (uint16_t)e->b.work->room;
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x213710};
 (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,size);
 if(move.frontier!=0x306200)fprintf(stderr,"MD4 approach pc%X stage%u\n",move.frontier,move.substate67_stage);
 C(move.frontier==0x306200&&move.substate67_motion.pending&&release.attempts==1&&
   move.substate67_motion.motion_offset==read_word(r+0x660)&&move.substate67_motion.candidate_offset==read_word(r+0x664));
 move.substate67_motion.candidate_offset++;
 (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,size);
 C(move.frontier==0x213710&&release.attempts==1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 move.substate67_motion.candidate_offset--;
 release.reject=0;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
 (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,size);
 if(move.frontier!=0x157c18)fprintf(stderr,"MD4 retry pc%X stage%u\n",move.frontier,move.substate67_stage);
 C(move.frontier==0x157c18&&move.substate67_motion.complete&&release.accepted==1&&
   read_word(p+0x5f0)==90&&read_word(p+0x5f4)==120+draw%60&&p[0x2f6]==1&&
   !memcmp(&expected,&e->b.init->random,sizeof(expected)));
 m->original_call.motion_offset++;
 (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,size);
 C(move.frontier==0x213710&&release.accepted==1);
 m->original_call.motion_offset--;
 (void)gh_enemy202_move_00208be0(&move,enemy,player,elf,size);
 C(move.frontier==0x157c18&&release.accepted==1&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 enemy->entry.actor_owner = saved_owner;
 enemy->entry.entry_room = saved_room;
 e->b.work->room=0x105;
 /* 21A538 takes the same release path from pursuit and both sidesteps.
  * A stale candidate cannot pay the attack draw or release the clip. */
 m->original_call.motion_offset--;
 const gh_actor_motion approach=*m;
 static const size_t prior[]={0x66c,0x674,0x650,0x660,0x658,0x648};
 for(unsigned side=0;side<sizeof(prior)/sizeof(*prior);side++){
  const size_t row=prior[side];
  /* Each case releases the same approach before its own movement.
   * A preceding attack can carry unrelated SEQ effect records. */
  *m=approach;
  gh_actor_motion_call step={0};
  release.reject=0;
  C(!gh_actor_motion_call_open_parameters_002a8578(&step,m,&m->b,read_word(r+row),read_word(r+row+4),
    0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&step));
  word_at(p+0x570,7);word_at(p+0x574,2);
  word_at(p+0x2f4,0x1500);word_at(p+0x16c4,2);word_at(p+0x16d0,0x24200002);
  word_at(p+0x16d4,0x08000000);word_at(p+0x618,0x3f36836c);p[0x17c3]=0;
  for(unsigned i=1;i<5;i++){enemy->hitareas.created[i]=1;enemy->hitareas.units[i].fallback=1;}
  release=(landing_release_probe){.actor=&model->root,.reject=1};
  for(unsigned bad=0;bad<3;bad++){
   if(!bad)m->original_call.candidate_offset++;
   if(bad==1)m->b.borrowed_resource_handle=1;
   if(bad==2)e->initialize.model.occurrence=1;
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x21a538};
   (void)gh_enemy202_move_00208be0(&denied,enemy,player,elf,size);
   if(denied.frontier!=0x21a538||release.attempts||memcmp(&expected,&e->b.init->random,sizeof(expected)))
    fprintf(stderr,"MD4 bad%u side%u pc%X release%u rng%u/%u\n",bad,side,denied.frontier,release.attempts,e->b.init->random.index,expected.index);
   C(denied.frontier==0x21a538&&!release.attempts&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   m->original_call.candidate_offset=m->sequence_offset;m->b.borrowed_resource_handle=0;e->initialize.model.occurrence=4;
  }
  gh_enemy202_move melee={.stage=10,.pending_ai_pc=0x21a538};
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  for(unsigned attempt=1;attempt<=2;attempt++){
   (void)gh_enemy202_move_00208be0(&melee,enemy,player,elf,size);
   if(melee.frontier!=0x306200)fprintf(stderr,"MD4 pursuit pc%X stage%u row%X\n",
     melee.frontier,melee.substate67_stage,melee.reaction_resource_offset);
   C(melee.frontier==0x306200&&release.attempts==attempt&&melee.substate67_motion.pending&&
     !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  }
  release.reject=0;
  (void)gh_enemy202_move_00208be0(&melee,enemy,player,elf,size);
  C(melee.frontier==0x157c18&&release.accepted==1&&melee.substate67_motion.complete&&
    m->original_call.release_previous&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 puts("PASS MD4 unarmed 648 to 660 approach, release retry, one MT and stale issued call rejection");
}

/* 2147D0 can choose capture as well as melee. Keep the old sidestep
 * until the first successful 223470 release, with no random draw. */
static void check_gate_capture(const uint8_t *elf,size_t size,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,const uint8_t *baseline)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_actor_model *model=&e->initialize.model.model;
 gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *r=e->resource.bytes;
 uint8_t *p=model->root.bytes;
 C(e->initialize.model.occurrence==(e->request.dependency_kind==0x203?1u:4u));
 gh_game_mt_seed_0030f2b0(&e->b.init->random,11);
 const gh_game_mt expected=e->b.init->random;
 /* Check the retained C1 from both skeletons, including an idle
  * or turn where the capture chooser has already changed the side. */
 static const struct {unsigned row,mode,side;} cases[]={
  {0x66c,2,0},{0x674,2,1},{0x66c,0,0},{0x66c,1,0},
  {0x7c4,0,0},{0x7c4,1,1},{0x648,0,0},{0x650,0,1},
  {0x660,0,0},{0x660,1,1},{0x660,2,1}};
 const unsigned trials=sizeof(cases)/sizeof(*cases);
 for(unsigned trial=0;trial<trials;trial++){
  const unsigned row=cases[trial].row,mode=cases[trial].mode,side=cases[trial].side;
  const int guard=row==0x7c4;
  memcpy(p,baseline,GH_EM202_BYTES);
  landing_release_probe release={.actor=&model->root};
  *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=e->b.work,
    .resource=r,.resource_bytes=e->resource.file_extent,.ik_globals=ik,.effect=landing_release,.context=&release}};
  model->motion_owner=m;
  gh_actor_motion_call step={0};
  word_at(p+0x570,7);word_at(p+0x574,2);
  C(!gh_actor_motion_call_open_parameters_002a8578(&step,m,&m->b,read_word(r+row),read_word(r+row+4),
    0,guard?3:10,0,1)&&!gh_actor_motion_call_step_002a8578(&step));
  if(guard){
   m->sequence_time=15;
   word_at(p+0x41c,0x41700000);word_at(p+0x430,0x41800000);
   word_at(p+0x600,0);word_at(p+0x173c,0);word_at(p+0x3ac,0);
  }
  word_at(p+0x2f4,0x1800);word_at(p+0x16c4,mode);word_at(p+0x548,0x004a004a);
  word_at(p+0x16d0,0x04200002);word_at(p+0x16d4,0x08000000);p[0x17c3]=(uint8_t)side;
  word_at(p+0x570,7);word_at(p+0x574,2);
  release=(landing_release_probe){.actor=&model->root,.reject=1};
  const int idle=row==0x648||row==0x650;
  for(unsigned bad=0;bad<(guard?6u:idle?4u:3u);bad++){
   if(bad==3&&idle)m->original_call.blend_frames++;
   if(bad==3&&guard)word_at(p+0x600,0x3f800000);
   if(bad==4)word_at(p+0x173c,0x3f800000);
   if(bad==5)word_at(p+0x41c,0x41800000);
   if(!bad)m->original_call.candidate_offset++;
   if(bad==1)m->b.borrowed_resource_handle=1;
   if(bad==2)enemy->timers.room_weapon_handle=7;
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x223470};
   (void)gh_enemy202_move_00208be0(&denied,enemy,player,elf,size);
   C(denied.frontier==0x223470&&!release.attempts&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   m->original_call.candidate_offset=m->sequence_offset;m->b.borrowed_resource_handle=0;
   enemy->timers.room_weapon_handle=0;
   if(idle)m->original_call.blend_frames=m->blend_frames;
   if(guard){word_at(p+0x600,0);word_at(p+0x173c,0);word_at(p+0x41c,0x41700000);}
  }
  if(side){
   word_at(p+0x16c4,6);
   C(gh_actor_motion_parameters_supported(&m->b,read_word(r+0x6e8),read_word(r+0x6ec),0,3,2));
   p[0x17c3]=0;
   C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0x6e8),read_word(r+0x6ec),0,3,2));
   p[0x17c3]=1;
   word_at(p+0x16c4,mode);
   if(mode<=1){
    word_at(p+0x6ec,1);
    C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0x6e8),read_word(r+0x6ec),0,3,2));
    word_at(p+0x6ec,0);
   }
   C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0x6e8),read_word(r+0x648),0,3,2));
   C(!gh_actor_motion_parameters_supported(&m->b,read_word(r+0x6e8),read_word(r+0x6ec),0,10,2));
  }
  gh_enemy202_move grab={.stage=10,.pending_ai_pc=0x223470};
  for(unsigned retry=1;retry<=2;retry++){
   (void)gh_enemy202_move_00208be0(&grab,enemy,player,elf,size);
   gh_actor_motion_call *call=&grab.substate67_motion;
   if(grab.frontier!=0x306200)fprintf(stderr,"gate capture %X row%X pc%X\n",e->request.dependency_kind,row,grab.frontier);
   C(grab.frontier==0x306200&&release.attempts==retry&&call->active&&call->pending&&
     call->motion_offset==read_word(r+0x6e8)&&call->candidate_offset==read_word(r+0x6ec)&&
     call->blend_frames==3&&call->flags==side*2&&!p[0x2f6]&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  }
  grab.substate67_motion.candidate_offset++;
  (void)gh_enemy202_move_00208be0(&grab, enemy, player, elf, size);
  C(grab.frontier == 0x223470 && release.attempts == 2 &&
    !memcmp(&expected, &e->b.init->random, sizeof(expected)));
  grab.substate67_motion.candidate_offset--;
  release.reject=0;
  (void)gh_enemy202_move_00208be0(&grab,enemy,player,elf,size);
  if(!release.accepted||!grab.substate67_motion.complete)
   fprintf(stderr,"gate capture resume %X row%X pc%X\n",e->request.dependency_kind,row,grab.frontier);
  C(release.accepted==1&&grab.substate67_motion.complete&&m->original_call.release_previous&&
    m->motion.offset==read_word(r+0x6e8)&&m->sequence_offset==read_word(r+0x6ec)&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
}

/* 271D5C sees the high-rank sequence before 2090C4 clears the outgoing
 * attack latch. Both actors still have their EMS appearance-six placement. */
static void r101_interrupted_swing(gh_enemy_actor *enemy,const gh_motion_ik_globals *ik)
{
 gh_enemy_entry *e=&enemy->entry;
 gh_actor_model *model=&e->initialize.model.model;
 uint8_t *p=model->root.bytes;
 const unsigned md1=e->initialize.model.occurrence,row=md1?0x6dc:0x144;
 const uint8_t *r=e->resource.bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 int (*critical)(const gh_actor_model *)=md1?gh_enemy_em03_swing_critical_post:gh_enemy_em00_critical_post;
 C(md1<=1&&e->request.entry_number==(md1?32:23)&&gh_enemy_entry_model_has_registered_resource(model));
 landing_release_probe release={.actor=&model->root};
 partner_release_probe effects={.sentinel=&release};
 *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=e->b.work,
   .resource=r,.resource_bytes=e->resource.file_extent,.ik_globals=ik,
   .effect=partner_release,.context=&effects}};
 model->motion_owner=m;word_at(p+0x570,0xffff);
 word_at(p+0x2f4,0x11500);word_at(p+0x16d0,md1?0x24200202:0x24200002);
 word_at(p+0x16d4,0x08000400);p[0x17c3]=0;
 gh_actor_motion_call call={0};uint32_t pc=0;
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,read_word(r+row),
   read_word(r+row+8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 const float sample=md1?22.499996f:18.749990f;
 memcpy(p+0x430,&sample,4);
 C(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
   (read_word(p+0x3ac)&0xffff)==(md1?0x900:0x940));
 word_at(p+0x2f4,0x701);word_at(p+0x548,((md1?50u:14u)<<16)|74u);
 word_at(p+0x17ac,md1?74:38);word_at(p+0x17b4,24);p[0x17b0]=15;p[0x17ca]=10;p[0x17cb]=0;
 C(critical(model));
 ++p[0x17ac];C(!critical(model));--p[0x17ac];
 p[0x17c3]=1;C(!critical(model));p[0x17c3]=0;
 m->original_call.candidate_offset+=4;C(!critical(model));m->original_call.candidate_offset-=4;
 p[0x3ac]^=1;C(!critical(model));p[0x3ac]^=1;
 p[0x1650]=0;C(!critical(model));p[0x1650]=6;
 C(critical(model));
}

/* Both 5E0/5E8 clips queue the floor effect at sample 13.
 * Its stored handle is -1. Only +570 participates in C1 release. */
static gh_actor_motion_status md0_air7_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *count=opaque;(void)frontier;
 C(*count<2&&request->bank==0&&request->program==(*count?141:180));
 ++*count;*handle=1;return GH_ACTOR_MOTION_OK;
}
static void registered_md0_landing_flip(const uint8_t *elf,size_t elf_bytes,gh_enemy_actor *enemy,
 const gh_title_player_view *player,const gh_motion_ik_globals *ik,const uint8_t *baseline)
{
 gh_enemy_entry *e=&enemy->entry;gh_boot_work *work=e->b.work;
 gh_actor_model *model=&e->initialize.model.model;uint8_t *p=model->root.bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion saved_motion=*m,*saved_owner=model->motion_owner;
 const gh_boot_work saved_work=*work;const gh_game_mt saved_mt=e->b.init->random;
 const float *saved_rate=enemy->b.canonical_rate;
 const uint32_t heat=read_word(e->b.save.bytes+0x1c);
 const gh_object_view resource=e->resource;const uint8_t *r=resource.bytes;
 const int east=e->request.entry_number==3,exchanged=e->request.dependency_flags==1;
 const unsigned max_hp=exchanged?322:74,hp=east?14:exchanged?298:50;
 const unsigned prior=east?26:exchanged?322:74,power=east?12:24;
 const unsigned home=exchanged?8:east?0:2;
 /* The published factory prefix ends before 207D90 chooses the drop. */
 C(!exchanged||(read_word(p+0x564)==0x227&&!e->exchange_item&&
   !enemy->timers.held&&!enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_factory&&
   !enemy->timers.room_weapon_stage&&!enemy->timers.room_weapon_drop_stage));
 work->canonical_rate574=1;enemy->b.canonical_rate=&work->canonical_rate574;
 word_at((uint8_t*)work+0x55c,0x3f800000);word_at(e->b.save.bytes+0x1c,1000);
 for(unsigned old_side=0;old_side<2;old_side++)for(unsigned new_side=0;new_side<2;new_side++){
  memcpy(p,baseline,GH_EM202_BYTES);
  landing_release_probe release={.actor=&model->root};unsigned cues=0;
  *m=(gh_actor_motion){.bound=1,.complete=1,.b={.model=model,.work=work,.resource=r,
   .resource_bytes=resource.file_extent,.ik_globals=ik,.effect=landing_release,.context=&release,
   .sound=md0_air7_cue,.sound_context=&cues}};
  model->motion_owner=m;
  word_at(p+0x570,0xffff);word_at(p+0x5a8,0x3f800000);
  word_at(p+0x548,(hp<<16)|max_hp);word_at(p+0x17ac,prior);word_at(p+0x17b4,power);
  p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=exchanged?2:1;
  p[0x17bb]=1;
  p[0x17c3]=(uint8_t)old_side;
  word_at(p+0x16d0,home==2?0x24200002:0x04200002);word_at(p+0x16d4,0x08000000);
  word_at(p+0x16c4,home);word_at(p+0x2f4,0x701);word_at(p+0x17cc,0);
  gh_actor_motion_call fall={0};const unsigned row=old_side?0x5e8:0x5e0;
  C(!gh_actor_motion_call_open_parameters_002a8578(&fall,m,&m->b,read_word(r+row),
    read_word(r+row+4),0,5,2*old_side,1)&&!gh_actor_motion_call_step_002a8578(&fall));
  /* Sample the frame-13 cue with the preceding unit time step. */
  word_at(p+0x3a8,0x3f800000);word_at(p+0x41c,0x41400000);
  word_at(p+0x430,0x41500000);int ended;uint32_t pc=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&cues==1);
  C((read_word(p+0x3ac)>>16)==1&&read_word(p+0x3b4)==UINT32_MAX);
  C((read_word(p+0x3ac)&0xffffu)==0x20c&&m->sequence_time==13);
  word_at(p+0x2f4,0x1401);word_at(p+0x54c,0x40800000);word_at(p+0x5f0,0);
  word_at(p+0x570,7);word_at(p+0x574,2);
  gh_game_mt before,expected;uint32_t draw;
  for(unsigned seed=1;;seed++){
   C(seed<1024);gh_game_mt_seed_0030f2b0(&before,seed);expected=before;
   C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==new_side)break;
  }
  e->b.init->random=before;
  uint8_t raw[GH_EM202_BYTES];memcpy(raw,p,sizeof(raw));const gh_actor_motion old=*m;
  for(unsigned bad=0;bad<(exchanged?12u:10u);bad++){
   if(bad==0)word_at(p+0x17ac,prior-1);
   if(bad==1)m->original_call.release_previous=0;
   if(bad==2)p[0x2f7]=1;
   if(bad==3)e->resource.source.generation++;
   if(bad==4)m->b.borrowed_resource_handle=1;
   if(bad==5)p[0x17b8]=0;
   if(bad==6)m->original_call.flags^=2;
   if(bad==7)m->sequence_offset+=4;
   if(bad==8)word_at(e->b.save.bytes+0x1c,0);
   if(bad==9)word_at(p+0x5f0,1);
   if(bad==10)enemy->timers.room_weapon_drop_stage=1;
   if(bad==11)enemy->timers.room_weapon_stage=1;
   gh_enemy202_move denied={.stage=8};
   C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)&&
     denied.frontier==0x24c0f0&&!denied.state1_phase&&!release.attempts&&
     !memcmp(&before,&e->b.init->random,sizeof(before)));
   *m=old;e->resource=resource;memcpy(p,raw,sizeof(raw));word_at(e->b.save.bytes+0x1c,1000);
   enemy->timers.room_weapon_drop_stage=enemy->timers.room_weapon_stage=0;
  }
  release.reject=1;gh_enemy202_move move={.stage=8};
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x306200);
  gh_actor_motion_call *call=&move.substate67_motion;
  C(call->active&&!call->complete&&call->release_previous&&!call->start_frame_bits&&
    call->blend_frames==3&&call->flags==2*new_side&&call->motion_offset==read_word(r+0x618)&&
    call->candidate_offset==read_word(r+0x61c)&&release.attempts==1&&!release.accepted&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x306200&&
    release.attempts==2&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  release.reject=0;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2db6b0&&
    call->complete&&m->original_call.complete&&m->original_call.release_previous&&
    m->flags==2*new_side&&m->blend_frames==3&&m->sequence_time==0&&
    read_word(p+0x2f4)==0x11401&&read_word(p+0x548)==((hp<<16)|max_hp)&&
    read_word(p+0x54c)==0x40000000&&release.accepted==1&&release.attempts==3&&cues==1&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x2db6b0&&
    m->sequence_time==0&&release.attempts==3&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
  /* The next original invocation owns the issued618, including EM27
   * after its typed weapon/drop slots have cleared. */
  gh_enemy202_move next={.stage=8};
  const uint32_t expected_sample=read_word(p+0x430);
  C(gh_enemy202_move_00208be0(&next,enemy,player,elf,elf_bytes)&&next.frontier==0x2db6b0&&
    m->sequence_time>1.49f&&m->sequence_time<=1.5f&&
    !memcmp(&m->sequence_time,&expected_sample,4)&&read_word(p+0x548)==((hp<<16)|max_hp)&&cues==2&&
    release.attempts==3&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 memcpy(p,baseline,GH_EM202_BYTES);*work=saved_work;e->b.init->random=saved_mt;
 word_at(e->b.save.bytes+0x1c,heat);enemy->b.canonical_rate=saved_rate;
 *m=saved_motion;model->motion_owner=saved_owner;
 printf("PASS R102 factory stamp%u runtime%X power%u landing flip: four mirror pairs, predecessor/drop refusals, one MT, C1 retry, sampled618 continuation and HP%u\n",
   e->request.entry_number,read_word(p+0x564),power,hp);
}

/* R100 stamp18 is a real MD4 factory actor, outside the old R101 arena
 * slow-walk admission. Exercise the actual Move binder, not the plan alone. */
static void registered_plain_slow_stride(const uint8_t *elf, size_t elf_bytes, gh_enemy_actor *enemy,
                                         const gh_title_player_view *player, const gh_motion_ik_globals *ik,
                                         const uint8_t *baseline)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_model *model = &e->initialize.model.model;
  gh_actor_motion *m = &enemy->motion.motion;
  uint8_t *p = model->root.bytes;
  const gh_boot_work saved_work = *e->b.work;
  const gh_enemy_entry_bindings saved_entry = e->b, saved_actor = enemy->b.entry;
  const gh_actor_motion saved_motion = *m;
  const gh_actor_motion *saved_owner = model->motion_owner;
  gh_enemy_actor *saved_actor_owner = e->actor_owner;
  const uint16_t saved_room = e->entry_room;
  const gh_enemy_timers saved_timers = enemy->timers;
  const gh_game_mt saved_random = e->b.init->random;
  const float *saved_rate = enemy->b.canonical_rate;
  const uint32_t player_hp = read_word(player->bytes + 0x548);
  C(e->b.work->room == 0x100 && e->request.dependency_kind == 0x202 && e->request.appearance == 9 &&
    e->request.entry_number == 18 && e->initialize.model.occurrence == 4);
  memcpy(p, baseline, GH_EM202_BYTES);
  e->actor_owner = enemy;
  e->entry_room = (uint16_t)e->b.work->room;
  e->b.boot_elf = elf;
  e->b.boot_elf_bytes = elf_bytes;
  enemy->b.entry = e->b;
  word_at(player->bytes + 0x548, 0x00640064);
  landing_release_probe release = {.actor = &model->root};
  *m = (gh_actor_motion){.bound = 1,
                         .complete = 1,
                         .b = {.model = model,
                               .work = e->b.work,
                               .resource = e->resource.bytes,
                               .resource_bytes = e->resource.file_extent,
                               .ik_globals = ik,
                               .effect = landing_release,
                               .context = &release}};
  model->motion_owner = m;
  word_at(p + 0x570, 7);
  word_at(p + 0x574, 2);
  word_at(p + 0x548, 0x004a004a);
  word_at(p + 0x5a8, 0x3f800000);
  p[0x17c3] = 0;
  gh_actor_motion_call idle = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle, m, &m->b, read_word(e->resource.bytes + 0x648),
                                                   read_word(e->resource.bytes + 0x64c), 0, 10, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&idle) && idle.complete);
  word_at(p + 0x2f4, 0x500);
  word_at(p + 0x16c4, 0);
  word_at(p + 0x16c0, 0);
  word_at(p + 0x570, 7);
  word_at(p + 0x574, 2);
  word_at(p + 0x618, 0x42200000);
  word_at(p + 0x6ec, 0);
  word_at(p + 0x6f0, 0);
  word_at(p + 0x1644, e->request.flags);
  word_at(p + 0x1648, e->request.dependency_kind);
  word_at(p + 0x164c, e->request.dependency_flags);
  p[0x1650] = e->request.appearance;
  /* Phase zero may issue either facing. A stale sequence or the
   * opposite facing must fail even on the zero-flag path. */
  const uint32_t walk_mot = read_word(e->resource.bytes + 0x650);
  const uint32_t walk_seq = read_word(e->resource.bytes + 0x654);
  const uint32_t idle_seq = read_word(e->resource.bytes + 0x64c);
  C(walk_seq != idle_seq);
  for (unsigned mirror = 0; mirror < 2; mirror++) {
    p[0x17c3] = (uint8_t)mirror;
    const uint16_t flags = (uint16_t)(2 * mirror);
    C(gh_actor_motion_parameters_supported(&m->b, walk_mot, walk_seq, 0, 10, flags));
    C(!gh_actor_motion_parameters_supported(&m->b, walk_mot, idle_seq, 0, 10, flags));
    C(!gh_actor_motion_parameters_supported(&m->b, walk_mot, walk_seq, 0, 10, flags ^ 2u));
    C(!gh_actor_motion_parameters_supported(&m->b, walk_mot, walk_seq, 0, 5, flags));
  }
  p[0x17c3] = 0;
  release = (landing_release_probe){.actor = &model->root, .reject = 1};
  gh_game_mt_seed_0030f2b0(&e->b.init->random, 123);
  const gh_game_mt before = e->b.init->random;
  gh_enemy202_move move = {.stage = 10, .pending_ai_pc = 0x2130c8};
  C(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
    move.frontier == 0x306200 && move.substate67_stage == 180 && release.attempts == 1 &&
    !memcmp(&before, &e->b.init->random, sizeof(before)));
  C(move.substate67_motion.active && move.substate67_motion.pending &&
    move.substate67_motion.motion_offset == read_word(e->resource.bytes + 0x650) &&
    move.substate67_motion.candidate_offset == read_word(e->resource.bytes + 0x654) &&
    move.substate67_motion.release_previous && !move.substate67_motion.start_frame_bits &&
    move.substate67_motion.blend_frames == 10 && !move.substate67_motion.flags);
  const gh_enemy202_move paused = move;
  uint8_t raw[GH_EM202_BYTES];
  memcpy(raw, p, sizeof(raw));
  for (unsigned bad = 0; bad < 3; bad++) {
    move = paused;
    if (bad == 0)
      p[0x17c3] = 1;
    if (bad == 1)
      move.substate67_motion.candidate_offset += 4;
    if (bad == 2)
      enemy->timers.room_weapon_handle = 7;
    uint8_t denied_raw[GH_EM202_BYTES];
    memcpy(denied_raw, p, sizeof(denied_raw));
    C(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
      move.frontier != 0x306200 && release.attempts == 1 && !memcmp(denied_raw, p, sizeof(denied_raw)) &&
      !memcmp(&before, &e->b.init->random, sizeof(before)));
    memcpy(p, raw, sizeof(raw));
    enemy->timers = saved_timers;
  }
  move = paused;
  release.reject = 0;
  enemy->b.canonical_rate = NULL;
  gh_game_mt after = before;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&after, &draw));
  for (unsigned retry = 0; retry < 2; retry++) {
    C(gh_enemy202_move_00208be0(&move, enemy, player, elf, elf_bytes) != GH_ACTOR_MOTION_OK &&
      move.frontier == 0x157c18 && move.substate67_motion.complete && release.attempts == 2 &&
      m->motion.offset == read_word(e->resource.bytes + 0x650) &&
      m->sequence_offset == read_word(e->resource.bytes + 0x654) && m->original_call.release_previous &&
      m->original_call.blend_frames == 10 && !m->original_call.flags &&
      read_word(p + 0x5f4) == 120 + draw % 60 && !memcmp(&after, &e->b.init->random, sizeof(after)));
  }
  memcpy(p, baseline, GH_EM202_BYTES);
  *e->b.work = saved_work;
  e->b = saved_entry;
  enemy->b.entry = saved_actor;
  e->actor_owner = saved_actor_owner;
  e->entry_room = saved_room;
  enemy->timers = saved_timers;
  e->b.init->random = saved_random;
  enemy->b.canonical_rate = saved_rate;
  *m = saved_motion;
  model->motion_owner = saved_owner;
  word_at(player->bytes + 0x548, player_hp);
  puts(
      "PASS real R100 MD4 slow Move: table650/654, retained release, mirror/SEQ/stale hand refusals, one timer MT across retry");
}

static void registered_destination_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t resource_bytes,const gh_bundle *room)
{
 static const struct {uint16_t room,dependency;uint8_t appearance,stamp;uint32_t flags;} cases[]={
  {0x100,0x200,5,10,0x04000000u},{0x100,0x202,9,18,0x14000004u},
  {0x100,0x203,5,11,0x04000000u},{0x101,0x203,1,0,0},{0x101,0x203,0,13,1},
  {0x101,0x200,4,12,0},{0x100,0x200,5,8,0x48800000u},
  {0x100,0x202,0,32,0x04000000u},
  {0x102,0x202,0,25,0},{0x102,0x203,0,26,0},{0x101,0x200,6,22,0},
  {0x101,0x200,6,23,0},{0x101,0x203,6,32,0},{0x101,0x200,6,25,0},
  {0x102,0x200,0,16,0x10000000u},{0x102,0x200,0,7,0},
  {0x102,0x200,1,3,0},{0x102,0x200,0,4,0},
  {0x100,0x203,0,19,0x04000000u}
 };
 for(unsigned d=0;d<sizeof(cases)/sizeof(*cases);++d){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap));
  C(!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_init_state *init=calloc(1,sizeof(*init));C(enemy&&init);
  gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
  gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global,*objects;
  C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&objects)&&
    !gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
  int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x202,resource,resource_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x202,resource,resource_bytes));
  gh_boot_work work={.room=cases[d].room};uint32_t fog=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0;
  const gh_enemy_request request={.object_kind=0x202,.dependency_kind=cases[d].dependency,
    .appearance=cases[d].appearance,.entry_number=cases[d].stamp,.flags=cases[d].flags,
    .dependency_flags=d==17};
  const gh_enemy_entry_bindings factory={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
    .boot_elf=elf,.boot_elf_bytes=elf_bytes,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={save,sizeof(save)},
    .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
  word_at((uint8_t *)&work+0x5e4,0x20000000);int original=0;
  const gh_actor_model_status prefix=gh_enemy_entry_002905d0(&enemy->entry,&factory,&request,0,0,&original);
  if(prefix!=GH_ACTOR_MODEL_UNSUPPORTED||enemy->entry.frontier!=0x28ebf0)
   fprintf(stderr,"destination factory dep%X status%u pc%X published%u handle%u\n",request.dependency_kind,prefix,enemy->entry.frontier,enemy->entry.published,enemy->entry.handle);
  C(prefix==GH_ACTOR_MODEL_UNSUPPORTED&&
    enemy->entry.frontier==0x28ebf0&&enemy->entry.published&&enemy->entry.handle);
  word_at((uint8_t *)&work+0x5e4,0);enemy->stage=13;enemy->b.entry=enemy->entry.b;
  gh_actor_model *model=&enemy->entry.initialize.model.model;
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
  uint8_t player_raw[0x69c]={0};
  const gh_title_player_view player={.bytes=player_raw,.size=sizeof(player_raw),.alias_f0=player_raw+0xf0};
  uint8_t baseline[GH_EM202_BYTES];memcpy(baseline,model->root.bytes,sizeof(baseline));
  const gh_object_view original_resource=enemy->entry.resource;
  if(d==1)registered_plain_slow_stride(elf,elf_bytes,enemy,&player,&ik,baseline);
  if (request.dependency_kind == 0x203 && request.entry_number == 19) {
    /* A different room alone used to reject the fall and the emitter.
     * Keep registry corruption as an independent negative in both. */
    for (unsigned context = 0; context < 2; ++context) {
      work.room = context ? 0x101 : 0x100;
      registered_om307_fall_entry(elf, elf_bytes, enemy, &work, &ik, baseline);
      registered_om307_fall_root_queue(elf, elf_bytes, enemy, &work, baseline);
    }
    work.room = 0x100;
    registered_om307_hp0_landing(elf, elf_bytes, enemy, &work, baseline);
    goto cleanup;
  }
  if(request.appearance==6){
   if(request.entry_number==25){
    r101_linked_partner_row(elf,elf_bytes,enemy,&player,&ik,0xb0,4);
    r101_linked_partner_row(elf,elf_bytes,enemy,&player,&ik,0x50c,8);
    r101_linked_partner_row(elf,elf_bytes,enemy,&player,&ik,0x138,8);
    goto cleanup;
   }
   if(request.entry_number!=22){r101_interrupted_swing(enemy,&ik);goto cleanup;}
   r101_linked_partner_row(elf,elf_bytes,enemy,&player,&ik,0xc0,4);
   puts("PASS R101 arena 2311A8 interrupts an MD0 chase, retains one release and one voice");
   goto cleanup;
  }
  if(request.entry_number==25||request.entry_number==26){
   check_gate_capture(elf,elf_bytes,enemy,&player,&ik,baseline);
   goto cleanup;
  }
  if(d==7){
   check_md4_approach(elf,elf_bytes,enemy,&player,&ik,baseline);
   goto cleanup;
  }
  if(d==3||d==5||d==6||d==14)registered_rear_evade(elf,elf_bytes,enemy,&player,&ik,baseline);
  if(d==14)goto cleanup;
  if(d==15||d==16||d==17){
   registered_md0_landing_flip(elf,elf_bytes,enemy,&player,&ik,baseline);
   goto cleanup;
  }
  if(d==6){
   registered_deflect_combo(elf,elf_bytes,enemy,&player,&ik,heap);
   goto cleanup;
  }
  if(d==4||d==5){
   r101_linked_partner(elf,elf_bytes,enemy,&player,&ik);
   goto cleanup;
  }
  if(d==1||d==3)registered_em02_grab_rows(elf,elf_bytes,resource,resource_bytes,enemy,&player,&ik,baseline,&request,&original_resource);
  const unsigned original_trials=d?16u:30u;
  for(unsigned test=0;test<original_trials+(d?15:45);++test){
   const int walk=test>=original_trials,pickup=test>=original_trials+15,grab=test>=original_trials+30;
   const unsigned trial=walk?(test-original_trials)%15:d?test:test%15;
   const unsigned mode=pickup?8:walk?0:test>=15?3:1;
   const unsigned row=grab?0x488:walk?(d?0x660:0xc0):(d?0x650:0xb0);
   C(read_word(resource+row)&&read_word(resource+row+4));
   uint8_t *raw=model->root.bytes;memcpy(raw,baseline,sizeof(baseline));
   work.room=trial==1?0x101:0x100;enemy->entry.request=request;enemy->entry.resource=original_resource;
   enemy->entry.published=1;model->native_identity=model;init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
   word_at(raw+0x2f4,grab?0x7300:0x1300);word_at(raw+0x548,0x004a004a);word_at(raw+0x16c4,mode);
   word_at(raw+0x570,7);word_at(raw+0x574,2);word_at(raw+0x6ec,0);
   landing_release_probe release={.actor=&model->root,.reject=1};
   const gh_actor_motion_bindings bindings={.model=model,.work=&work,.resource=resource,
     .resource_bytes=resource_bytes,.ik_globals=&ik,.effect=landing_release,.context=&release};
   enemy->motion.motion=(gh_actor_motion){.b=bindings,.bound=1,.complete=1};enemy->b.canonical_rate=NULL;
   if(pickup)model->motion_owner=&enemy->motion.motion;
   switch(trial){
    case 2:enemy->entry.request.dependency_flags=1;break;
    case 3:model->native_identity=NULL;break;
    case 4:enemy->entry.published=0;break;
    case 5:enemy->entry.request.entry_number++;break;
    case 6:enemy->entry.resource.file_extent_known=0;break;
    case 7:enemy->motion.motion.b.resource_bytes--;break;
    case 8:word_at(raw+0x6ec,1);break;
    case 9:raw[0x2f7]=1;break;
    case 10:raw[0x2f6]=2;break;
    case 11:enemy->entry.request.object_kind=0x203;break;
    case 12:word_at(raw+0x16c4,5);break;
    case 13:enemy->entry.resource.kind=0x203;break;
    case 14:init->enemy_actors[enemy->entry.slot]=NULL;break;
    case 15:word_at(raw+0x16c4,3);break;
   }
   gh_game_mt_seed_0030f2b0(&init->random,91);const gh_game_mt random=init->random;
   gh_enemy202_move move={.stage=8,.pending_ai_pc=grab?0x23f970:0x218c48};
   C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK);
   if(trial>=2){
    if(move.substate67_motion.active)fprintf(stderr,"destination negative dep%X trial%u pc%X\n",request.dependency_kind,trial,move.frontier);
    C(!move.substate67_motion.active&&!release.attempts);
   }else{
    gh_actor_motion_call *call=&move.substate67_motion;
    C(move.frontier==0x306200&&call->active&&call->pending&&call->release_previous&&
      call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4)&&
      !call->start_frame_bits&&call->blend_frames==(grab?3u:10u)&&release.attempts==1);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x306200&&release.attempts==2&&!release.accepted);
    release.reject=0;
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&call->complete&&release.accepted==1);
    const unsigned attempts=release.attempts;
    /* 219434 can commit a turn before its pose sample. A retry must retain
     * this completed original call despite the new state/variant. */
    if(!grab)word_at(raw+0x2f4,0x01000800);
    C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes)!=GH_ACTOR_MOTION_OK&&
      move.frontier==0x157c18&&release.attempts==attempts);
    if(!grab)C(read_word(raw+0x5f0)==90);
   }
   if(trial<2&&!walk){
    /* The completed original turn calls 262AA8. Mode1 retains its actual
     * near-range path and positive destination timer; no replacement draw. */
    word_at(raw+0x618,0x42c80000);word_at(raw+0x760,0);word_at(raw+0x16c0,0x43fa0000);
    move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x214298,.substate67_stage=52};
    (void)gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_bytes);
    C(move.frontier!=0x262aa8&&read_word(raw+0x2f4)==0x1300&&!move.substate67_motion.active);
   }
   C(!memcmp(&random,&init->random,sizeof(random))&&read_word(raw+0x548)==0x004a004a);
  }
  /* Trial 14 unregistered the actor. Do not leak its negative fixture into
   * the independent idle trials, regardless of the order of the mode tests. */
  init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;
  if(d==2)registered_md1_destination_idle(elf,elf_bytes,enemy,&player,&ik,baseline,&request,&original_resource);
  if(d==3){
   /* The destination trials above change rooms. Restore the factory
    * room before exercising the partner selected by the upstairs group. */
   work.room=cases[d].room;model->native_identity=model;
   memcpy(model->root.bytes,baseline,sizeof(baseline));
   enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
   r101_linked_partner_row(elf,elf_bytes,enemy,&player,&ik,0x6dc,8);
  }
 cleanup:
  init->enemy_actors[enemy->entry.slot]=&enemy->entry.object;model->native_identity=model;
  enemy->entry.request=request;enemy->entry.resource=original_resource;enemy->entry.published=1;
  C(!gh_enemy_entry_abort_prefix(&enemy->entry));
  gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(enemy);free(init);
  C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 }
 puts("PASS registered mode1 destination EM00/02/03 and mode3/8 EM00 original B0/650, C0/C4 and 488/48C rows, two rooms, effect-release/constructor retry, no HP/MT changes and13 owner/unsupported-mode guards");
}
