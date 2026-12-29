/* Component only: real registered MD2/ABC resource with explicit 010D and
 * retained power12 inputs. No claim that a gameplay frame was sampled. */
typedef struct {
 const gh_title_player_view *actor;
 unsigned attempts,accepted;
 int reject;
 int32_t first_kind;
 uint32_t first_mode;
} registered_md2_getup_release;

static gh_actor_motion_status registered_md2_getup_release_probe(void *context,
 const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *frontier)
{
 registered_md2_getup_release *probe=context;
 if(!probe||!actor||actor->bytes!=probe->actor->bytes||!frontier)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(!probe->attempts){probe->first_kind=kind;probe->first_mode=mode;}
 if(probe->reject&&probe->attempts&&
    (kind!=probe->first_kind||mode!=probe->first_mode))
  return GH_ACTOR_MOTION_ARGUMENT;
 ++probe->attempts;
 if(probe->reject){*frontier=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++probe->accepted;*frontier=0;return GH_ACTOR_MOTION_OK;
}

static int check_registered_md2_getup(gh_enemy_actor *enemy,
 gh_game_title_player *player,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_model *model=&entry->initialize.model.model;
 gh_actor_motion *motion=&enemy->motion.motion;
 gh_boot_work *work=entry->b.work;gh_game_init_state *init=entry->b.init;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *actor=entry->object.view.bytes;
 const size_t actor_bytes=entry->object.view.size,player_bytes=player->view.size;
 CHECK(actor&&actor_bytes>=0x1944&&player->view.bytes&&init&&work&&
   body->bytes&&body->size>=0x64&&model->root.bytes==actor&&
   model->motion_owner==motion&&gh_actor_motion_registered_em0a_resource(&motion->b)&&
   motion->bound&&motion->complete&&motion->sequence_valid&&
   motion->motion.bytes==entry->resource.bytes&&
   motion->motion.offset==word(entry->resource.bytes+0xabc)&&
   motion->sequence_offset==word(entry->resource.bytes+0xac0));
 const gh_actor_model saved_model=*model;
 const gh_actor_motion saved_motion=*motion;
 const gh_enemy_actor_bindings saved_bindings=enemy->b;
 const gh_object_view saved_resource=entry->resource;
 const gh_boot_work saved_work=*work;
 const gh_game_mt saved_random=init->random;
 const gh_hitarea_object saved_body_view=*body;
 uint8_t saved_heat[sizeof(init->heat)];memcpy(saved_heat,init->heat,sizeof(saved_heat));
 uint8_t *saved_actor=malloc(actor_bytes),*saved_player=malloc(player_bytes);
 uint8_t *saved_body=malloc(body->size),*expected_actor=malloc(actor_bytes);
 const size_t parts_bytes=(size_t)model->parts_allocated*0x220u;
 uint8_t *saved_parts=malloc(parts_bytes?parts_bytes:1);
 CHECK(saved_actor&&saved_player&&saved_body&&expected_actor&&saved_parts&&
   model->parts_allocated<=255);
 memcpy(saved_actor,actor,actor_bytes);memcpy(saved_player,player->view.bytes,player_bytes);
 memcpy(saved_body,body->bytes,body->size);
 for(unsigned part=0;part<model->parts_allocated;++part){
  CHECK(model->parts[part].bytes);
  memcpy(saved_parts+(size_t)part*0x220u,model->parts[part].bytes,0x220);
 }
#define RESTORE_REGISTERED_MD2_GETUP() do { \
 *model=saved_model;*motion=saved_motion;enemy->b=saved_bindings; \
 entry->resource=saved_resource;*work=saved_work;*body=saved_body_view; \
 memcpy(actor,saved_actor,actor_bytes);memcpy(player->view.bytes,saved_player,player_bytes); \
 memcpy(body->bytes,saved_body,body->size);init->random=saved_random; \
 memcpy(init->heat,saved_heat,sizeof(saved_heat)); \
 for(unsigned restore_part=0;restore_part<model->parts_allocated;++restore_part) \
  memcpy(model->parts[restore_part].bytes,saved_parts+(size_t)restore_part*0x220u,0x220); \
} while(0)

 /* The old R102 Move fallback predates this registered certificate. Check
  * the helper's rejection in both genuine factory profiles, and require
  * the new Move entry guard only on the actual R100 entry0/app3 profile.
  * Never mutate the room to borrow another profile's rejection behavior. */
 const int r100_profile=entry->request.entry_number==0&&entry->request.appearance==3;
 CHECK(!r100_profile||saved_work.room==0x100);
 /* The air counter restores HP before 2557F8 replaces ABC. A valid
  * owner alone cannot authenticate a lift or landing clip. */
 if (r100_profile) {
   for (unsigned phase = 0; phase <= 3; ++phase) {
     RESTORE_REGISTERED_MD2_GETUP();
     memcpy(actor + 0x2f4, &(uint32_t){0x901u | (phase << 16)}, 4);
     memcpy(actor + 0x17ac, &(uint32_t){word(actor + 0x548) >> 16}, 4);
     memcpy(actor + 0x17b4, &(uint32_t){12}, 4);
     CHECK(gh_actor_motion_opening_md2_air(&motion->b));
     CHECK(!gh_actor_motion_bound_em00_air_recovery(motion));
     memcpy(expected_actor, actor, actor_bytes);
     const gh_actor_motion expected_motion = *motion;
     for (unsigned invalid = 0; invalid < 10; ++invalid) {
       memcpy(actor, expected_actor, actor_bytes);
       *motion = expected_motion;
       switch (invalid) {
       case 0:
         actor[0x2f6] = 4;
         break;
       case 1:
         actor[0x2f7] = 1;
         break;
       case 2:
         actor[0x17c3] = 2;
         break;
       case 3:
         actor[0x17ac] ^= 1;
         break;
       case 4:
         actor[0x17b4] = 24;
         break;
       case 5:
         actor[0x640] = 1;
         break;
       case 6:
         actor[0x1650] = 5;
         break;
       case 7:
         actor[0x6ec] = 1;
         break;
       case 8:
         memset(actor + 0x54a, 0, 2);
         break;
       case 9:
         --motion->b.resource_bytes;
         break;
       }
       CHECK(!gh_actor_motion_opening_md2_air(&motion->b));
     }
   }
   RESTORE_REGISTERED_MD2_GETUP();
   puts("PASS R100 MD2 air counter owner and stale ABC rejection across all four phases");
 }
 for(unsigned bad=0;bad<10;++bad){
  RESTORE_REGISTERED_MD2_GETUP();
  memcpy(actor+0x2f4,&(uint32_t){0x0d01},4);
  memcpy(actor+0x17b4,&(uint32_t){12},4);memset(actor+0x3ac,0,2);
  registered_md2_getup_release probe={.actor=&model->root,.reject=1};
  motion->b.effect=registered_md2_getup_release_probe;motion->b.context=&probe;
  enemy->b.canonical_rate=NULL;
  CHECK(gh_actor_motion_registered_em0a_recover(&motion->b));
  if(bad==0)motion->b.resource_bytes--;
  if(bad==1)model->native_identity=NULL;
  if(bad==2)motion->motion.offset+=4;
  if(bad==3)motion->sequence_offset+=4;
  if(bad==4)memset(actor+0x54a,0,2);
  if(bad==5)memcpy(actor+0x54a,&(uint16_t){0x8000},2);
  if(bad==6)memcpy(actor+0x6ec,&(uint32_t){1},4);
  /* Power12 uses the new invocation proof, unlike the old10/80 domain. */
  if(bad==7)motion->original_call=(gh_actor_motion_invocation){.model=model};
  if(bad==8){CHECK(motion->original_call.complete);motion->original_call.model=&saved_model;}
  if(bad==9){CHECK(motion->original_call.complete);motion->original_call.blend_frames=motion->blend_frames+1;}
  memcpy(expected_actor,actor,actor_bytes);
  const gh_actor_motion expected_motion=*motion;
  CHECK(!gh_actor_motion_registered_em0a_recover(&motion->b));
  if(r100_profile||bad==6){
   gh_enemy202_move denied={.stage=8};
   for(unsigned retry=0;retry<2;++retry){
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size);
    fprintf(stderr,"MD2_GETUP_DENIED entry%u/app%u case%u retry%u status%u pc%08X\n",
      entry->request.entry_number,entry->request.appearance,bad,retry,status,denied.frontier);
    CHECK(status&&!probe.attempts&&
      (r100_profile?(denied.frontier==0x24c0f0||denied.frontier==0x257948||
        (bad==6&&denied.frontier==0x257d34)):denied.frontier==0x257d34));
   }
  }
  CHECK(!probe.attempts&&!memcmp(actor,expected_actor,actor_bytes)&&
    !memcmp(motion,&expected_motion,sizeof(expected_motion))&&
    !memcmp(player->view.bytes,saved_player,player_bytes)&&
    !memcmp(body->bytes,saved_body,body->size)&&
    !memcmp(work,&saved_work,sizeof(saved_work))&&
    !memcmp(init->heat,saved_heat,sizeof(saved_heat))&&
    !memcmp(&init->random,&saved_random,sizeof(saved_random)));
 }

 uint32_t seeds[2]={0};int found[2]={0};
 for(uint32_t seed=0;seed<1024&&(!found[0]||!found[1]);++seed){
  gh_game_mt candidate;uint32_t draw;gh_game_mt_seed_0030f2b0(&candidate,seed);
  CHECK(!gh_game_mt_next_0030f348(&candidate,&draw));
  const unsigned bit=draw&1u;
  if(!found[bit]){seeds[bit]=seed;found[bit]=1;}
 }
 CHECK(found[0]&&found[1]);
 /* When the stun timer clears late, 254344 can still consume +5F0
  * on the sampled 218 interval. No new hit ledger survives. */
 if(saved_work.room==0x102&&entry->request.entry_number==2){
  uint8_t *rank=entry->b.save.bytes+0x1c;
  const uint16_t saved_rank=death_half(rank);
  for(unsigned side=0;side<2;++side){
   RESTORE_REGISTERED_MD2_GETUP();
   memcpy(rank,&(uint16_t){3032},2);
   memcpy(actor+0x548,&(uint32_t){(16u<<16)|148u},4);
   memcpy(actor+0x17ac,&(uint32_t){28},4);memcpy(actor+0x17b4,&(uint32_t){12},4);
   memcpy(actor+0x16d0,&(uint32_t){0x04200002},4);memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
   memset(actor+0x17cc,0,4);memset(actor+0x5f0,0,4);memset(body->bytes+0x4c,0,4);
   actor[0x17b8]=1;actor[0x17c3]=0;
   memcpy(actor+0x430,&(float){49},4);memcpy(actor+0x3a8,&(float){1},4);
   int ended=0;uint32_t pc=0;
   CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&motion->sequence_time==49&&death_half(actor+0x3ac)==0x218);
   memcpy(actor+0x2f4,&(uint32_t){0x1401},4);memcpy(actor+0x54c,&(float){4},4);
   memset(actor+0x570,0,8);
   registered_md2_getup_release probe={.actor=&model->root,.reject=1};
   motion->b.effect=registered_md2_getup_release_probe;motion->b.context=&probe;
   enemy->b.canonical_rate=NULL;
   gh_game_mt_seed_0030f2b0(&init->random,seeds[side]);
   gh_game_mt expected=init->random;uint32_t draw;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u)==side);
   memcpy(expected_actor,actor,actor_bytes);
   for(unsigned bad=0;bad<7;++bad){
    if(bad==0)actor[0x17ac]--;
    if(bad==1)actor[0x5f0]=1;
    if(bad==2)actor[0x17b8]=0;
    if(bad==3)memcpy(actor+0x17cc,&(float){1},4);
    if(bad==4)memset(actor+0x54c,0,4);
    if(bad==5)motion->original_call.candidate_offset+=4;
    if(bad==6)actor[0x3ac]^=1;
    gh_enemy202_move blocked={.stage=8};
    const gh_game_mt before=init->random;
    CHECK(gh_enemy202_move_00208be0(&blocked,enemy,&player->view,elf,elf_size)&&
      blocked.frontier==0x24c0f0&&!probe.attempts&&!memcmp(&before,&init->random,sizeof(before)));
    memcpy(actor,expected_actor,actor_bytes);motion->original_call.candidate_offset=motion->sequence_offset;
   }
   gh_enemy202_move flip={.stage=8};gh_actor_motion_call *call=&flip.substate67_motion;
   for(unsigned retry=0;retry<2;++retry){
    const gh_actor_motion_status status=gh_enemy202_move_00208be0(&flip,enemy,&player->view,elf,elf_size);
    if(flip.frontier!=0x306200)fprintf(stderr,"MD2 landing side%u retry%u pc%X status%u stage%u\n",
      side,retry,flip.frontier,status,flip.substate67_stage);
    CHECK(status&&flip.frontier==0x306200&&probe.attempts==retry+1&&
      call->active&&!call->complete&&call->release_previous&&call->blend_frames==3&&
      call->flags==2u*side&&call->motion_offset==word(saved_resource.bytes+0xb2c)&&
      call->candidate_offset==word(saved_resource.bytes+0xb30)&&
      !memcmp(&expected,&init->random,sizeof(expected)));
   }
   probe.reject=0;
   CHECK(gh_enemy202_move_00208be0(&flip,enemy,&player->view,elf,elf_size)&&
     flip.frontier==0x157c18&&call->complete&&probe.accepted==1&&probe.attempts==3&&
     word(actor+0x2f4)==0x11401&&death_half(actor+0x54a)==16&&word(actor+0x17ac)==28&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  }
  memcpy(rank,&saved_rank,2);
  puts("PASS R102 rank3 late ABC landing, retained debit, both B2C mirrors and release retries");
 }
 for(unsigned profile=0;profile<3;++profile)for(unsigned mirror=0;mirror<2;++mirror){
  RESTORE_REGISTERED_MD2_GETUP();
  memcpy(actor+0x2f4,&(uint32_t){0x0d01},4);
  memcpy(actor+0x17b4,&(uint32_t){12},4);
  memcpy(actor+0x3ac,&(uint16_t){profile?0x200:0},2);
  memset(actor+0x5b4,0,4);memset(actor+0x17cc,0,4);
  actor[0x17c3]=(uint8_t)mirror;
  /* Explicit test effect0 ensures the real old-SEQ/570 release can pause. */
  memset(actor+0x570,0,8);
  registered_md2_getup_release probe={.actor=&model->root,.reject=1};
  motion->b.effect=registered_md2_getup_release_probe;motion->b.context=&probe;
  enemy->b.canonical_rate=NULL;
  size_t row=0xb0c;gh_game_mt expected_random=saved_random;
  if(profile){
   const unsigned bit=profile-1;uint32_t draw;
   gh_game_mt_seed_0030f2b0(&init->random,seeds[bit]);expected_random=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected_random,&draw)&&(draw&1u)==bit);
   row=bit?0xb04:0xb14;
  }
  const uint32_t hp=death_half(actor+0x54a);
  memcpy(expected_actor,actor,actor_bytes);
  gh_enemy202_move move={.stage=8};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  gh_actor_motion_call *call=&move.substate67_motion;
  fprintf(stderr,"MD2_GETUP_RELEASE row%zX mirror%u status%u pc%08X stage%u\n",
    row,mirror,status,move.frontier,move.substate67_stage);
  CHECK(status&&move.frontier==0x306200&&call->active&&!call->complete&&
    call->release_previous&&call->motion_offset==word(saved_resource.bytes+row)&&
    call->candidate_offset==word(saved_resource.bytes+row+4)&&
    !call->start_frame_bits&&call->blend_frames==10&&call->flags==mirror*2&&
    probe.attempts==1&&!actor[0x2f6]&&
    !memcmp(actor,expected_actor,actor_bytes)&&
    !memcmp(&init->random,&expected_random,sizeof(expected_random)));
  if(r100_profile){
   /* A valid old ABC row must not bypass a corrupted suspended get-up
    * invocation. Restore the exact pending call before normal retries. */
   const gh_actor_motion_call pending=*call;
   const gh_actor_motion pending_motion=*motion;
   const unsigned attempts=probe.attempts;
   call->next.model=NULL;
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   CHECK(status&&(move.frontier==0x24c0f0||move.frontier==0x257948)&&
     probe.attempts==attempts&&!memcmp(actor,expected_actor,actor_bytes)&&
     !memcmp(motion,&pending_motion,sizeof(pending_motion))&&
     !memcmp(&init->random,&expected_random,sizeof(expected_random)));
   *call=pending;
  }
  for(unsigned retry=0;retry<2;++retry)
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x306200&&probe.attempts==retry+2&&!actor[0x2f6]&&
     !memcmp(actor,expected_actor,actor_bytes)&&
     !memcmp(&init->random,&expected_random,sizeof(expected_random)));
  probe.reject=0;
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  fprintf(stderr,"MD2_GETUP_BOUND row%zX mirror%u status%u pc%08X stage%u\n",
    row,mirror,status,move.frontier,move.substate67_stage);
  CHECK(status&&move.frontier==0x157c18&&call->complete&&probe.accepted&&
    motion->bound&&motion->complete&&motion->sequence_valid&&
    motion->motion.bytes==saved_resource.bytes&&
    motion->motion.offset==word(saved_resource.bytes+row)&&
    motion->sequence_offset==word(saved_resource.bytes+row+4)&&
    motion->original_call.complete&&motion->original_call.release_previous&&
    motion->original_call.motion_offset==call->motion_offset&&
    motion->original_call.candidate_offset==call->candidate_offset&&
    !motion->original_call.start_frame_bits&&motion->original_call.blend_frames==10&&
    motion->original_call.flags==mirror*2&&actor[0x2f6]==1&&
    death_half(actor+0x54a)==hp&&word(actor+0x17b4)==12&&
    !memcmp(&init->random,&expected_random,sizeof(expected_random))&&
    !memcmp(init->heat,saved_heat,sizeof(saved_heat)));
  const unsigned released=probe.attempts;
  /* Both following ground contacts start on the first completed
   * get-up sample. Never inherit +41C from the interrupted strike. */
  memcpy(actor + 0x41c, &motion->sequence_time, 4);
  memcpy(expected_actor,actor,actor_bytes);
  const gh_actor_motion bound_motion=*motion;
  for(unsigned retry=0;retry<2;++retry)
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&
     move.frontier==0x157c18&&probe.attempts==released&&
     !memcmp(actor,expected_actor,actor_bytes)&&
     !memcmp(motion,&bound_motion,sizeof(bound_motion))&&
     !memcmp(&init->random,&expected_random,sizeof(expected_random)));
  gh_enemy202_move next={.stage=8};
  CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&
    next.frontier==0x157c18&&probe.attempts==released&&
    !memcmp(&init->random,&expected_random,sizeof(expected_random)));

  /* Keep the real published Give12 and the live get-up call. Explicit
   * SEQ8 and saved HP inputs exercise both sides of 20B698 and 26F1D8. */
  const gh_title_player_view *source=NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&player->view&&
    death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12);
  /* Reuse the registered body and the original sequence data. The
   * poses are test inputs. A stale candidate must not spend the hit. */
  if (!profile) {
    static const struct {
      uint32_t action, behavior;
      unsigned offset, blend, flags, sequence, lock, power;
      float time;
    } impacts[] = {{0x30101, 0x04200002, 0x9f0, 2, 0x40, 0, 0, 10, 3},
                   {0x14b00, 0x04a00002, 0xc5c, 10, 0, 0x800, 0, 10, 14},
                   {0x14b00, 0x04a00002, 0xc5c, 10, 0, 0x900, 3, 10, 26},
                   {0x11500, 0x04200002, 0x918, 10, 0, 0x900, 0, 20, 21},
                   {0x14b00, 0x04a00002, 0xc5c, 10, 0, 0x800, 7, 10, 14},
                   {0x10f01, 0x04200082, 0xadc, 3, 0, 0, 0, 10, 29},
                   {0x50401, 0x04201002, 0xa38, 3, 0, 0x18, 0, 10, 20},
                   {0x11301, 0x04200002, 0xb1c, 3, 0, 0x208, 0, 10, 2}};
    for (unsigned i = 0; i < sizeof(impacts) / sizeof(*impacts); ++i) {
      memcpy(actor, expected_actor, actor_bytes);
      *motion = bound_motion;
      const uint8_t *pair = saved_resource.bytes + impacts[i].offset;
      CHECK(!gh_motion_open_mtb3(saved_resource.bytes, saved_resource.file_extent, word(pair),
                                 &motion->motion));
      motion->original_call.motion_offset = motion->motion.offset;
      motion->sequence_offset = word(pair + 4);
      motion->original_call.candidate_offset = motion->sequence_offset;
      motion->original_call.blend_frames = motion->blend_frames = impacts[i].blend;
      motion->original_call.flags = motion->flags = (uint16_t)(impacts[i].flags | (mirror * 2));
      motion->sequence_time = impacts[i].time;
      motion->sequence_window = 1;
      const int lethal = i == 4;
      const int stunned = impacts[i].action == 0x10f01;
      const int wall = impacts[i].action == 0x50401;
      const int grounded = wall || impacts[i].action == 0x11301;
      const uint16_t previous = grounded ? 0 : lethal ? 8 : death_half(actor + 0x548);
      const unsigned after = previous > impacts[i].power ? previous - impacts[i].power : 0;
      memcpy(actor + 0x54a, &previous, 2);
      memcpy(actor + 0x2f4, &impacts[i].action, 4);
      memcpy(actor + 0x41c, &motion->sequence_time, 4);
      memcpy(actor + 0x16d0, &impacts[i].behavior, 4);
      memcpy(actor + 0x16d4, &(uint32_t){impacts[i].blend == 10 ? 0x08000400 : 0x08000000}, 4);
      memcpy(actor + 0x3ac, &(uint16_t){(uint16_t)impacts[i].sequence}, 2);
      memcpy(actor + 0x17ca, &(uint16_t){(uint16_t)impacts[i].lock}, 2);
      memset(actor + 0x17a4, 0, 0x14);
      if (lethal) {
        memcpy(actor + 0x17ac, &(uint32_t){18}, 4);
        memcpy(actor + 0x17b4, &(uint32_t){10}, 4);
      }
      memset(actor + 0x54c, 0, 4);
      memset(actor + 0x770, 0, 4);
      memset(actor + 0x1740, 0, 4);
      memset(actor + 0x1734, 0, 4);
      memset(actor + 0x17cc, 0, 4);
      memset(init->heat + 4, 0, 4);
      init->heat[0x10] = 0;
      memcpy(body->bytes + 0x44, &(uint32_t){0x19000a}, 4);
      memcpy(body->bytes + 0x4c, &(uint32_t){10}, 4);
      gh_enemy202_hit_call hit = {0};
      uint32_t pc = 0;
      const gh_game_mt before = init->random;
      if (stunned)
        memcpy(actor + 0x17cc, &(float){106.0f}, 4);
      uint8_t original_wall[sizeof(enemy->wall_hit)];
      memcpy(original_wall, &enemy->wall_hit, sizeof(original_wall));
      if (grounded && !wall)
        memcpy(actor + 0x17b4, &(uint32_t){10}, 4);
      if (wall) {
        memcpy(actor + 0x17ac, &(uint32_t){8}, 4);
        memcpy(actor + 0x17b4, &(uint32_t){10}, 4);
        enemy->wall_hit.valid = 0;
        CHECK(gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) && !hit.phase &&
              word(actor + 0x17ac) == 8 && !memcmp(&before, &init->random, sizeof(before)));
        enemy->wall_hit.before = enemy->wall_hit.after = 0;
        enemy->wall_hit.stage = 0;
        enemy->wall_hit.debit = 10;
        enemy->wall_hit.valid = 1;
      }
      ++motion->original_call.candidate_offset;
      CHECK(gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) && !hit.phase &&
            death_half(actor + 0x54a) == previous && !memcmp(&before, &init->random, sizeof(before)));
      --motion->original_call.candidate_offset;
      status = gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc);
      if (status)
        fprintf(stderr, "MD2 impact %u side%u pc%X phase%u hp%u\n", i, mirror, pc, hit.phase,
                death_half(actor + 0x54a));
      CHECK(!status && hit.phase == 5 && word(actor + 0x17ac) == previous &&
            word(actor + 0x17b4) == impacts[i].power && death_half(actor + 0x54a) == after);
      const int launched = lethal || stunned || impacts[i].power == 20;
      CHECK(word(actor + 0x2f4) == (grounded                       ? 0x1301u
                                    : launched                     ? 0x301u
                                    : impacts[i].action == 0x14b00 ? 0x14b00u
                                                                   : 0x101u));
      if (grounded) {
        gh_game_mt expected = before;
        uint32_t roll;
        CHECK(!gh_game_mt_next_0030f348(&expected, &roll));
        CHECK(!enemy->wall_hit.valid && !memcmp(&expected, &init->random, sizeof(expected)));
        CHECK(gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x1301));
        ++motion->original_call.candidate_offset;
        CHECK(!gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x1301));
        --motion->original_call.candidate_offset;
        memcpy(&enemy->wall_hit, original_wall, sizeof(original_wall));
      }
      CHECK(!gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) &&
            death_half(actor + 0x54a) == after);
      if (impacts[i].power == 20) {
        CHECK(!gh_enemy202_hit_stun_0028ed28(enemy, &pc) && death_half(actor + 0x54a) == after);
        gh_game_mt impact_random = init->random;
        uint32_t impact_draw;
        for (unsigned j = 0; j < 3; ++j)
          CHECK(!gh_game_mt_next_0030f348(&impact_random, &impact_draw));
        hit.phase = 9;
        uint8_t *control = (uint8_t *)work + 0x591;
        const uint8_t prior = *control;
        const gh_game_mt pending = init->random;
        *control |= 8;
        CHECK(gh_enemy202_impact_00271810(&hit, enemy, &player->view, &pc) && hit.phase == 9 &&
              pc == 0x271d7c && !memcmp(&pending, &init->random, sizeof(pending)));
        *control &= 0xf7u;
        status = gh_enemy202_impact_00271810(&hit, enemy, &player->view, &pc);
        *control = prior;
        CHECK(!status && hit.phase == 10 && hit.impact.bank == 0x58 &&
              hit.impact.index == (init->enemies[0x538] ? 0 : 0x12) &&
              !memcmp(&impact_random, &init->random, sizeof(impact_random)));
        CHECK(!gh_enemy202_impact_00271810(&hit, enemy, &player->view, &pc) &&
              !memcmp(&impact_random, &init->random, sizeof(impact_random)));
      }
      if (launched) {
        CHECK(gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x301));
        CHECK(!gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x101));
        actor[0x16d2] &= 0x7fu;
        CHECK(gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x301));
        ++motion->original_call.candidate_offset;
        CHECK(!gh_enemy_unarmed_skill_entry(enemy, &player->view, 0x19, 0x301));
        --motion->original_call.candidate_offset;
      }
    }
  }
  /* Keep the published source, target and issued get-up. Substitute
   * the Give19 fields to exercise both exits of 20B630. The back-facing
   * case is intentional. 20B05C only checks angles for a guard. */
  uint8_t saved_wall[sizeof(enemy->wall_hit)];
  memcpy(saved_wall, &enemy->wall_hit, sizeof(saved_wall));
  for (unsigned success = 0; success < 2; ++success)
    for (unsigned bad = 0; bad < (success ? 6u : 11u); ++bad) {
      memcpy(&enemy->wall_hit, saved_wall, sizeof(saved_wall));
      memcpy(actor, expected_actor, actor_bytes);
      *motion = bound_motion;
      memcpy(body->bytes + 0x44, &(uint32_t){0x19000a}, 4);
      memcpy(body->bytes + 0x4c, &(uint32_t){10}, 4);
      const unsigned maximum = death_half(actor + 0x548);
      CHECK(maximum > 22);
      const unsigned balance = maximum - 12 - (bad >= 6 ? 10 : 0);
      if (bad >= 6) {
        /* A completed wall impact leaves the original power intact.
         * Matching arithmetic alone must not authorize the next strike. */
        enemy->wall_hit.before = maximum - 12 + (bad == 7);
        enemy->wall_hit.after = balance + (bad == 8);
        enemy->wall_hit.stage = bad == 9 ? 2 : 0;
        enemy->wall_hit.debit = 10;
        enemy->wall_hit.valid = bad != 6;
      }
      memcpy(actor + 0x54a, &(uint16_t){(uint16_t)balance}, 2);
      memcpy(actor + 0x17ac, &(uint32_t){maximum}, 4);
      memcpy(actor + 0x16d0, &(uint32_t){0x04200002}, 4);
      memcpy(actor + 0x16d4, &(uint32_t){0x08000000}, 4);
      memcpy(actor + 0x3ac, &(uint16_t){profile ? 0x208 : 8}, 2);
      memcpy(actor + 0x760, &(float){1.8f}, 4);
      memset(actor + 0x54c, 0, 4);
      memset(actor + 0x770, 0, 4);
      memset(actor + 0x1740, 0, 4);
      memset(actor + 0x1734, 0, 4);
      memset(actor + 0x17cc, 0, 4);
      memset(actor + 0x17ca, 0, 2);
      memset(actor + 0x17a4, 0, 8);
      actor[0x1866] = 7;
      memset(init->heat + 4, 0, 4);
      init->heat[0x10] = 0;
      gh_game_mt expected;
      uint32_t draw;
      for (unsigned seed = 0;; ++seed) {
        CHECK(seed < 512);
        gh_game_mt_seed_0030f2b0(&init->random, seed);
        expected = init->random;
        CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
        if (((draw & 7u) == 0) == success)
          break;
      }
      const gh_game_mt before = init->random;
      if (bad == 1)
        ++motion->original_call.candidate_offset;
      if (bad == 2)
        motion->original_call.release_previous = 0;
      if (bad == 3)
        actor[0x17ac]--;
      if (bad == 4)
        body->bytes[0x4c]++;
      if (bad == 5)
        actor[0x3ac] ^= 0x10;
      gh_enemy202_hit_call hit = {0};
      uint32_t pc = 0;
      status = gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc);
      if (bad && bad != 10) {
        CHECK(status && !hit.phase && death_half(actor + 0x54a) == balance && !word(init->heat + 4) &&
              !memcmp(&before, &init->random, sizeof(before)));
        continue;
      }
      if (status)
        fprintf(stderr, "MD2 ground strike row%zX flags%X side%u pc%X phase%u\n", row,
                death_half(actor + 0x3ac), mirror, pc, hit.phase);
      CHECK(!status && !enemy->wall_hit.valid && hit.phase == 5 && hit.reacted == !success &&
            word(actor + 0x17ac) == balance &&
            word(actor + 0x17b4) == 10 && word(actor + 0x17a4) == 10 && word(actor + 0x17a8) == 10 &&
            word(actor + 0x2f4) == (success ? 0x1401u : 0x10d01u) &&
            death_half(actor + 0x54a) == (success ? balance : balance - 10) &&
            word(actor + 0x54c) == (success ? 0x40a00000u : 0x40400000u) &&
            actor[0x1866] == (success ? 0 : 7) && !memcmp(&expected, &init->random, sizeof(expected)) &&
            !memcmp(motion, &bound_motion, sizeof(bound_motion)));
      CHECK(!gh_enemy202_hit_0020a178(&hit, enemy, &player->view, 1, &pc) && word(actor + 0x17a4) == 10 &&
            !memcmp(&expected, &init->random, sizeof(expected)));
      if (success && !mirror) {
        /* The retained get-up issues a new flip exactly once. Select from
     * the old SEQ200, then keep the pair even if release is suspended. */
        const size_t flip_row = profile ? 0xb2c : 0xb34;
        CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
        gh_enemy202_move flip = {.stage = 8, .damage = hit};
        const unsigned attempts = probe.attempts;
        memset(actor + 0x570, 0, 8);
        probe.reject = 1;
        for (unsigned retry = 0; retry < 2; retry++) {
          status = gh_enemy202_move_00208be0(&flip, enemy, &player->view, elf, elf_size);
          if (flip.frontier != 0x306200)
            fprintf(stderr, "Ground flip row%zX retry%u pc%X phase%u stage%u\n", row, retry, flip.frontier,
                    flip.state1_phase, flip.substate67_stage);
          CHECK(status && flip.frontier == 0x306200 && probe.attempts == attempts + 1 + retry &&
                flip.substate67_motion.active && !flip.substate67_motion.complete &&
                flip.substate67_motion.motion_offset == word(saved_resource.bytes + flip_row) &&
                flip.substate67_motion.candidate_offset == word(saved_resource.bytes + flip_row + 4) &&
                flip.substate67_motion.flags == 2u * (draw & 1u) &&
                !memcmp(&expected, &init->random, sizeof(expected)));
        }
        probe.reject = 0;
        CHECK(gh_enemy202_move_00208be0(&flip, enemy, &player->view, elf, elf_size) &&
              flip.frontier == 0x157c18 && flip.substate67_motion.complete &&
              word(actor + 0x2f4) == 0x11401 &&
              motion->motion.offset == word(saved_resource.bytes + flip_row) &&
              death_half(actor + 0x54a) == balance && !memcmp(&expected, &init->random, sizeof(expected)));
      }
      if (!success) {
        CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
        CHECK(!gh_enemy202_hit_stun_0028ed28(enemy, &pc) && word(actor + 0x5b4) == (15u << (draw & 1u)) &&
              !memcmp(&expected, &init->random, sizeof(expected)));
      }
    }
  memcpy(&enemy->wall_hit, saved_wall, sizeof(saved_wall));
  memcpy(body->bytes, saved_body, body->size);
  for(unsigned arm=0;arm<4;++arm)for(unsigned bad=0;bad<8;++bad){
   memcpy(actor,expected_actor,actor_bytes);*motion=bound_motion;
   const unsigned initial=arm==3?17:5;
   memcpy(actor+0x54a,&(uint16_t){initial},2);memset(actor+0x54c,0,4);
   memcpy(actor+0x3ac,&(uint16_t){profile?0x208:8},2);
   memcpy(actor+0x16d0,&(uint32_t){0x04200182},4);
   memcpy(actor+0x16d4,&(uint32_t){0x08000000},4);
   memset(actor+0x770,0,4);memset(actor+0x1740,0,4);memset(actor+0x1734,0,4);
   memcpy(actor+0x17cc,&(float){arm==2?2.f:0.f},4);memset(actor+0x17ca,0,2);
   memset(actor+0x17a4,0,8);actor[0x1866]=7;
   memset(init->heat+4,0,4);init->heat[0x10]=0;
   gh_game_mt expected;uint32_t draw;
   for(unsigned seed=0;;++seed){
    CHECK(seed<512);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    if(((draw&7u)==0)==(arm==1||arm==2))break;
   }
   const gh_game_mt before=init->random;
   if(bad==1)motion->original_call.release_previous=0;
   if(bad==2)motion->original_call.blend_frames=5;
   if(bad==3)++motion->original_call.candidate_offset;
   if(bad==4)motion->b.borrowed_resource_handle=1;
   if(bad==5)actor[0x2f7]=1;
   if(bad==6)memcpy(actor+0x17cc,&(uint32_t){0x7fc00000},4);
   if(bad==7)motion->original_call.resource_bytes--;
   gh_enemy202_hit_call hit={0};uint32_t pc=0;
   status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
   if(bad){
    CHECK(status&&!hit.phase&&death_half(actor+0x54a)==initial&&!word(init->heat+4)&&
     !memcmp(&before,&init->random,sizeof(before)));
    continue;
   }
   const int recovered=arm==1;
   if(status)fprintf(stderr,"MD2 getup contact row%zX mirror%u arm%u pc%X phase%u\n",row,mirror,arm,pc,hit.phase);
   CHECK(!status&&hit.phase==5&&hit.reacted==!recovered&&word(actor+0x17ac)==initial&&
    word(actor+0x17b4)==12&&word(actor+0x17a4)==12&&word(actor+0x17a8)==12&&
    word(actor+0x2f4)==(recovered?0x1401u:0x701u)&&death_half(actor+0x54a)==(recovered||arm==3?5:0)&&
    word(actor+0x54c)==(recovered?0x40a00000u:0x40400000u)&&actor[0x1866]==(recovered?0:7)&&
    word(actor+0x17c4)==(recovered?UINT32_MAX:1)&&death_half(actor+0x17c8)==(recovered?0:0x2a)&&
    word(init->heat+4)==0x40000000u&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&word(actor+0x17a4)==12&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 RESTORE_REGISTERED_MD2_GETUP();
#undef RESTORE_REGISTERED_MD2_GETUP
 CHECK(!memcmp(actor,saved_actor,actor_bytes)&&
   !memcmp(player->view.bytes,saved_player,player_bytes)&&
   !memcmp(body->bytes,saved_body,body->size)&&
   !memcmp(model,&saved_model,sizeof(saved_model))&&
   !memcmp(motion,&saved_motion,sizeof(saved_motion))&&
   !memcmp(work,&saved_work,sizeof(saved_work))&&
   !memcmp(&init->random,&saved_random,sizeof(saved_random)));
 for(unsigned part=0;part<model->parts_allocated;++part)
  CHECK(!memcmp(model->parts[part].bytes,saved_parts+(size_t)part*0x220u,0x220));
 free(saved_parts);free(expected_actor);free(saved_body);free(saved_player);free(saved_actor);
 puts("PASS registered MD2 ABC-to-getup: ten helper refusals and actual-profile Move guards, B0C no-draw/B04-B14 one-draw, mirrors0/2 blend10/C1, real release and sampler retry boundaries with complete state restoration");
 return 0;
}
