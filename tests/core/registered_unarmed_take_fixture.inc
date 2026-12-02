typedef struct {
  unsigned sounds, split, successful_sounds;
  uint16_t program;
} em00_take_probe;
static gh_actor_motion_status
em00_take_sound(void *context, const gh_motion_sound_request *request,
                uint32_t *handle, uint32_t *pc) {
  em00_take_probe *probe = context;
  CHECK(request->bank == 0 && request->program == probe->program);
  ++probe->sounds;
  if(probe->split&&probe->sounds>1){++probe->successful_sounds;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;}
  *handle = 0;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

/* Isolated 109928 caller fixture: real entered EMS actor, real Give builder,
 * pair dispatch and Take publication. Only the sound seam is unavailable. */
static int verify_registered_unarmed_take(gh_enemy_ems *owner,
                                    const gh_enemy_actor_bindings *bindings,
                                    const uint8_t *elf, size_t elf_size, unsigned stamp, unsigned profile,
                                    unsigned give_power, unsigned kind, uint32_t bank, uint16_t cue, uint32_t scale,
                                    unsigned take_power, unsigned expected_hp) {
  const unsigned split=kind==0x3e||kind==0x42;
  const unsigned deflect=kind==0x49;
  const unsigned resume_sound=split||bank==0;
  const unsigned retained=split?take_power/4u:0u;
  gh_game_init_state *init = bindings->entry.init;
  uint32_t saved_cooldown[64]={0};for(unsigned i=0;i<64;++i)if(init->enemy_actors[i])
    saved_cooldown[i]=word(((gh_game_title_player *)init->enemy_actors[i])->view.bytes+0x54c);
  const uint32_t saved_ac=word((uint8_t*)bindings->entry.work+0xac),saved_b0=word((uint8_t*)bindings->entry.work+0xb0),saved_clock=word((uint8_t*)bindings->entry.work+0x210);
  gh_game_title_player *actor = NULL;
  uint32_t handle = 0, pc = 0;
  CHECK(!gh_enemy_manager_get_00290868(init, stamp, &actor) && actor);
  CHECK(!gh_enemy_ems_handle_for_actor(owner, actor, &handle));
  gh_enemy_ems_live live = {0};
  CHECK(!gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  gh_enemy_actor *enemy = live.enemy202;
  uint8_t *p = actor->view.bytes;
  CHECK(gh_enemy_ems_unarmed_take_model(owner, &actor->view) ==
        live.model);
  gh_title_player_view copied = actor->view;
  CHECK(!gh_enemy_ems_unarmed_take_model(owner, &copied));
  gh_actor_motion saved_motion=enemy->motion.motion;
  uint8_t *saved = malloc(actor->view.size);
  CHECK(saved);
  memcpy(saved, p, actor->view.size);
  for (unsigned i = 0; i < 64; ++i) {
    gh_game_title_player *other = init->enemy_actors[i];
    uint32_t other_handle;
    gh_enemy_ems_live other_live = {0};
    if (!other || gh_enemy_ems_handle_for_actor(owner, other, &other_handle) ||
        gh_enemy_ems_live_at(owner, other_handle, &other_live) ||
        !other_live.enemy202)
      continue;
    for (unsigned unit = 1; unit < 5; ++unit)
      if (other_live.enemy202->hitareas.created[unit])
        CHECK(!gh_hitarea_object_set_active_001fd668(
            &other_live.enemy202->hitareas.units[unit], 0, &pc));
  }
  gh_game_title_player player = {0};
  uint8_t raw[GH_TITLE_PLAYER_BYTES];
  CHECK(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memcpy(raw + 0x548, &(uint32_t){0x00640064}, 4);
  memcpy(raw + 0x54c, &(uint32_t){0}, 4);
  memcpy(player.view.alias_f0, actor->view.alias_f0, 16);
  memcpy(p + 0x2f4, &(uint32_t){deflect?0x00006f00:kind==0x42?0x00014500:0x00011500}, 4);
  memcpy(p + 0x76c, &scale, 4);
  memcpy(p + 0x3ac, &(uint16_t){1}, 2);
  const uint32_t give[5] = {profile, give_power, kind, bank, cue};
  memcpy(p + 0x1870, give, 18);
  memcpy(p + 0x1884, give, 18);
  gh_enemy202_move move = {.enemy = enemy,
                           .runtime = {&enemy->entry, &enemy->b, &enemy->nodes,
                                       &enemy->hitareas, &enemy->motion.motion,
                                       &enemy->timers},
                           .pending_ai_pc = kind==0x42?0x232500:0x21a538};
  if(deflect){
    /* Resume the real default23D7D0 at GIVE after its separately verified
     * motion/effect/F6 prefix. Do not fabricate the published ledger. */
    move=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=104};
    gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
    fprintf(stderr,"default deflect Give publication status%u pc%08X state%08X\n",status,move.frontier,word(p+0x2f4));
    CHECK(word(p+0x2f4)==0x00016f00&&enemy->hitareas.units[3].bytes[0x46]==0x49&&
      !word(enemy->hitareas.units[3].bytes+0x4c));
  }else{
    CHECK(!gh_enemy_attack_area_00260b30(&move));
    CHECK(word(enemy->hitareas.units[4].bytes + 0x4c) == take_power);
  }

  gh_hitarea_object take;
  int present, index;
  CHECK(!gh_hitarea_object_create_001fe218(init, &player.view, 0, &take,
                                           &present, &pc) &&
        present);
  float matrix[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
  memcpy(matrix + 12, actor->view.alias_f0, 12);
  uint32_t offset[3] = {0};
  CHECK(!gh_hitarea_add_sphere_001fdaf0(&take, &bindings->shapes,
                                        (const uint8_t *)matrix, offset,
                                        0x41200000, &index, &pc));
  CHECK(!gh_hitarea_object_set_active_001fd668(&take, 1, &pc));
  CHECK(!gh_collision_pairs_step_002b9d58(bindings->shapes.pairs,
                                          GH_STATIC_BINARY32_REFERENCE, &pc));
  uint32_t pause[2];
  CHECK(!gh_hitarea_pause_words_from_elf(elf, elf_size, pause));
  gh_hitarea_frame ledger = {0};
  gh_hitarea_frame_bindings lb = {.tables = bindings->actors,
                                  .boot_elf = elf,
                                  .boot_elf_size = elf_size,
                                  .current_player = &player.view,
                                  .player_pause_words = pause};
  /* Explicit caller-fixture clock boundary; publication itself is never forged.
   */
  memcpy((uint8_t *)bindings->entry.work + 0xac, &(uint32_t){0}, 4);
  memcpy((uint8_t *)bindings->entry.work + 0xb0, &(uint32_t){0}, 4);
  CHECK(!gh_frame_counter_advance(bindings->entry.work));
  gh_hitarea_status published_status=gh_hitarea_frame_resume_bound_001fdfd8(init, bindings->entry.work, 1,
                                                GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc);
  if(published_status)fprintf(stderr,"registered Take ledger status%u pc%08X phase%u slot%u\n",published_status,pc,ledger.phase,ledger.slot);
  CHECK(!published_status);
  const gh_title_player_view *source = NULL;
  CHECK(!gh_hitarea_object_last_hit_actor(&take, &source) &&
        source == &actor->view && word(take.bytes + 0x4c) == take_power &&
        word(take.bytes + 0x44) == (kind<<16|cue) &&
        word(take.bytes + 0x40) == bank && (word(take.bytes + 0x60) & 1));
  /* The committed ledger remains valid after the producer changes AI rows. */
  if(!deflect)memcpy(p + 0x2f4, &(uint32_t){0}, 4);
  uint8_t old_heat[sizeof(init->heat)];
  memcpy(old_heat, init->heat, sizeof(old_heat));
  uint8_t old_save[GH_CORE_SAVE_BYTES];
  memcpy(old_save, bindings->entry.save.bytes, sizeof(old_save));
  int old_continue = init->continue_count;
  init->continue_count = 0;
  memset(init->heat, 0, sizeof(init->heat));
  memcpy(init->heat, &(float){100}, 4);
  memcpy(bindings->entry.save.bytes + 0x1c, &(uint16_t){resume_sound?900:0}, 2);
  bindings->entry.save.bytes[0x1f] = 1;
  em00_take_probe probe = {.split=resume_sound,.program=bank==UINT32_MAX?0x6e:cue};
  if(resume_sound)memcpy(raw+0x1620,&(uint32_t){1},4);
  gh_player_frame_bindings pb = {.player = &player,
                                 .work = bindings->entry.work,
                                 .init = init,
                                 .save = bindings->entry.save,
                                 .elf = elf,
                                 .elf_bytes = elf_size,
                                 .take_binding_known = 1,
                                 .take_object = &take,
                                 .enemies = owner,
                                 .model = live.model,
                                 .damage_sound = em00_take_sound,
                                 .damage_sound_context = &probe};
  /* Borrowed model is observed only by the unavailable sound callback seam;
   * this fixture makes no claim about a complete player motion/voice owner. */
  gh_game_player_frame frame = {
      .bound = 1, .stage = 10, .damage_stage = 3, .b = pb};
  const gh_game_mt random_before_damage=init->random;
  int slot = enemy->entry.slot;
  gh_game_title_player *published = init->enemy_actors[slot];
  init->enemy_actors[slot] = NULL;
  for (unsigned retry = 0; retry < 2; ++retry) {
    CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
              GH_PLAYER_FRAME_UNSUPPORTED &&
          frame.frontier == 0x12c0f8 && frame.damage_stage == 4 &&
          word(raw + 0x548) == 0x00640064 && !probe.sounds &&
          !word(init->heat + 4));
  }
  init->enemy_actors[slot] = published;
  gh_actor_model *identity = live.model->native_identity;
  live.model->native_identity = NULL;
  CHECK(!gh_enemy_ems_unarmed_take_model(owner, &actor->view));
  live.model->native_identity = identity;
  const uint8_t *resource = enemy->entry.initialize.model.resource;
  size_t registry = 0;
  while (registry < enemy->entry.b.pools->object_slots &&
         enemy->entry.b.pools->objects[registry].handle != enemy->entry.handle)
    ++registry;
  CHECK(registry < enemy->entry.b.pools->object_slots);
  const void *registry_owner = enemy->entry.b.pools->objects[registry].owner;
  const uint32_t take_flags = word(take.bytes + 0x60);
  for (unsigned wrong = 0; wrong < (deflect?18u:split?14u:12u); ++wrong) {
    if (wrong == 0)
      memcpy(take.bytes + 0x44, &(uint16_t){1}, 2);
    if (wrong == 1)
      memcpy(take.bytes + 0x40, &(uint32_t){bank==UINT32_MAX?0:1}, 4);
    if (wrong == 2)
      memcpy(p + 0x6ec, &(uint32_t){1}, 4);
    if (wrong == 3)
      enemy->timers.room_weapon_stage = 1;
    if (wrong == 4)
      enemy->entry.initialize.model.resource = NULL;
    if (wrong == 5)
      live.model->native_identity = NULL;
    if (wrong == 6)
      enemy->entry.published = 0;
    if (wrong == 7)
      enemy->entry.b.pools->objects[registry].owner = NULL;
    if (wrong == 8)
      memcpy(take.bytes + 0x60, &(uint32_t){0}, 4);
    if (wrong == 9)
      memcpy(take.bytes + 0x46, &(uint16_t){split?0x37:0x3e}, 2);
    if (wrong == 10)
      frame.pending_damage = (int32_t)take_power + 1;
    if (wrong == 11)
      memcpy(raw + 0x160c, &(uint32_t){retained+1}, 4);
    if(wrong==12)memcpy(take.bytes+0x60,&(uint32_t){1},4);
    if(wrong==13)memcpy(take.bytes+0x60,&(uint32_t){2},4);
    if(wrong==14)memcpy(take.bytes+0x4c,&(uint32_t){1},4);
    if(wrong==15)memcpy(p+0x2f4,&(uint32_t){0x00026f00},4);
    if(wrong==16)memcpy(p+0x2f4,&(uint32_t){0x01016f00},4);
    if(wrong==17)memcpy(p+0x2f4,&(uint32_t){0x00016900},4);
    for (unsigned retry = 0; retry < 2; ++retry)
      CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
                GH_PLAYER_FRAME_UNSUPPORTED &&
            frame.frontier == 0x12c0f8 && word(raw + 0x548) == 0x00640064 &&
            !word(init->heat + 4) && !probe.sounds);
    memcpy(take.bytes + 0x44, &cue, 2);
    memcpy(take.bytes + 0x40, &bank, 4);
    memcpy(p + 0x6ec, &(uint32_t){0}, 4);
    enemy->timers.room_weapon_stage = 0;
    enemy->entry.initialize.model.resource = resource;
    live.model->native_identity = identity;
    enemy->entry.published = 1;
    enemy->entry.b.pools->objects[registry].owner = registry_owner;
    memcpy(take.bytes + 0x60, &take_flags, 4);
    memcpy(take.bytes + 0x46, &(uint16_t){kind}, 2);
    if(deflect){memcpy(take.bytes+0x4c,&take_power,4);memcpy(p+0x2f4,&(uint32_t){0x00016f00},4);}
    frame.pending_damage = (int32_t)(take_power-retained);
    memcpy(raw + 0x160c, &retained, 4);
  }
  if(resume_sound)CHECK((uint16_t)word(bindings->entry.save.bytes+0x1c)==900);
  CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
            GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x2cba48 && frame.damage_stage == 6 &&
        word(raw + 0x548) == (expected_hp<<16|100u) && probe.sounds == 1 &&
        word(raw + 0x160c)==retained);
  uint32_t heat_after = word(init->heat + 4);
  const uint16_t score_after=(uint16_t)word(bindings->entry.save.bytes+0x1c);
  if(deflect)CHECK(score_after==0&&!heat_after&&!memcmp(&random_before_damage,&init->random,sizeof(random_before_damage)));
  if(resume_sound){
   CHECK(score_after==(kind==0x37?740:580)&&probe.successful_sounds==0);
   for(unsigned retry=0;retry<2;++retry){
    CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x2cbba0&&frame.damage_stage==8&&
      word(raw+0x548)==(expected_hp<<16|100u)&&word(raw+0x160c)==retained&&
      word(init->heat+4)==heat_after&&(uint16_t)word(bindings->entry.save.bytes+0x1c)==score_after&&
      probe.sounds==2&&probe.successful_sounds==1);
   }
  }else{
  CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
            GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x2cba48 && word(raw + 0x548) == (expected_hp<<16|100u) &&
        word(init->heat + 4) == heat_after && probe.sounds == 2);
  }
  if(deflect){
    /* Bounded PL00 suffix: real ELF dispatch, then CORECF must precede the
     * still-unavailable player-motion binding. No full animation is claimed. */
    const gh_game_mt before_reaction=init->random;const uint32_t original_room=bindings->entry.work->room;
    static const uint32_t rooms[]={0x100,0x103,0x200};
    pb.auxiliary_bindings_known=1;memset(raw+0x6a0,0,4);
    for(unsigned r=0;r<3;++r){
      bindings->entry.work->room=rooms[r];memcpy(raw+0x2f4,&(uint32_t){0x201},4);memset(raw+0x54c,0,4);
      probe=(em00_take_probe){.program=0xcf};
      frame=(gh_game_player_frame){.bound=1,.stage=14,.state_entry=0x11a820,.b=pb};
      CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x2cba48&&frame.state_entry==0x11ac80&&frame.hurt_phase==1&&probe.sounds==1&&
        word(raw+0x548)==0x00640064&&!word(raw+0x54c));
      CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x2cba48&&probe.sounds==2);
      probe.split=1;
      for(unsigned retry=0;retry<2;++retry)CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x2a8578&&frame.hurt_phase==2&&probe.sounds==3&&
        word(raw+0x54c)==0x41200000&&word(raw+0x548)==0x00640064&&
        !word(init->heat+4)&&!memcmp(&init->random,&before_reaction,sizeof(before_reaction)));
    }
    bindings->entry.work->room=original_room;
    puts("PASS live EM03 default Give49/0->typed Take, HP/Heat/score/MT unchanged,18 admission rejects; PL00 ELF01/02->CORECF->motion binding in3 rooms with no repeated sound on retry");
  }
  CHECK(!gh_hitarea_object_clear_shapes_001fd580(&take, &present, &pc));
  CHECK(!gh_hitarea_object_release_empty_001fe278(&take, &pc));
  CHECK(!gh_hitarea_forget_actor_native(init, &player.view));
  if(deflect)enemy->motion.motion=saved_motion;
  memcpy(p, saved, actor->view.size);
  free(saved);
  memcpy(init->heat, old_heat, sizeof(old_heat));
  memcpy(bindings->entry.save.bytes, old_save, sizeof(old_save));
  init->continue_count = old_continue;
  if(deflect){
    for(unsigned i=0;i<64;++i)if(init->enemy_actors[i])memcpy(((gh_game_title_player *)init->enemy_actors[i])->view.bytes+0x54c,&saved_cooldown[i],4);
    memcpy((uint8_t*)bindings->entry.work+0xac,&saved_ac,4);memcpy((uint8_t*)bindings->entry.work+0xb0,&saved_b0,4);memcpy((uint8_t*)bindings->entry.work+0x210,&saved_clock,4);
  }
  printf("PASS registered unarmed stamp%u kind%02X real Give%u -> Take%u HP100->%u once; retained source and rejection/retry checks\n",stamp,kind,give_power,take_power,expected_hp);
  if(split)printf("SPLIT_TAKE kind%X immediate%u retained%u CORE%X score900->580 single-successful-sound\n",kind,take_power-retained,retained,probe.program);
  return 0;
}

/* Real entered EM0A owner: authored candidates and typed service boundaries. */
static int verify_registered_em0a_recoil(gh_enemy_ems *owner,const gh_enemy_actor_bindings *b)
{
 gh_game_title_player *actor=NULL;uint32_t handle;gh_enemy_ems_live live={0};
 CHECK(!gh_enemy_manager_get_00290868(b->entry.init,0,&actor)&&actor&&
   !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_actor_motion *motion=&live.enemy202->motion.motion;
 uint8_t *saved=malloc(actor->view.size);CHECK(saved);memcpy(saved,actor->view.bytes,actor->view.size);
 uint8_t *p=actor->view.bytes;const gh_game_mt initial=b->entry.init->random;
 const gh_object_view resource=live.enemy202->entry.resource;
 memcpy(p+0x2f4,&(uint32_t){0x0301},4);memcpy(p+0x17b4,&(uint32_t){80},4);
 for(unsigned at=0x6e4;at<=0x6ec;at+=4)memset(p+at,0,4);
 memset(p+0x70c,0,4);memset(p+0x730,0,4);memset(p+0x738,0,4);
 for(unsigned mirror=0;mirror<2;mirror++){
  p[0x17c3]=(uint8_t)mirror;
  CHECK(gh_actor_motion_registered_em0a_recoil(&motion->b)&&
    gh_actor_motion_begin_flags(&motion->b)==(mirror?0x42u:0x40u));
  for(size_t row=0x9f8;row<=0xa20;row+=8){
   gh_motion_view clip;const size_t mt=word(resource.bytes+row),seq=word(resource.bytes+row+4);
   CHECK(!gh_motion_open_mtb3(resource.bytes,resource.file_extent,mt,&clip)&&
     !memcmp(resource.bytes+seq,"SEQ\0",4)&&
     gh_actor_motion_parameters_supported(&motion->b,mt,seq,0,row<0xa10?2:5,mirror?2:0));
  }
  for(unsigned id=4;id<=8;id+=4){gh_effect_create_call create={0};
   CHECK(gh_effect_create_enemy_knockdown_002a8608(&create,&actor->view,id)==GH_EFFECT_UNSUPPORTED);
   CHECK(!gh_effect_create_enemy_knockdown_model_002a8608(&create,&actor->view,id,live.model));}
 }
 for(unsigned bad=0;bad<9;bad++){
  const gh_actor_motion_bindings good=motion->b;const uint8_t published=live.enemy202->entry.published;
  if(bad==0)live.enemy202->entry.published=0;
  if(bad==1)motion->b.resource++;
  if(bad==2)motion->b.resource_bytes--;
  if(bad==3)live.enemy202->entry.resource.file_extent_known=0;
  if(bad==4)memcpy(p+0x6ec,&(uint32_t){1},4);
  if(bad==5)p[0x2f6]=4;
  if(bad==6)p[0x2f7]=1;
  if(bad==7)memcpy(p+0x17b4,&(uint32_t){79},4);
  if(bad==8)p[0x17c3]=2;
  CHECK(!gh_actor_motion_registered_em0a_recoil(&motion->b));
  motion->b=good;live.enemy202->entry.published=published;live.enemy202->entry.resource=resource;
  memset(p+0x6ec,0,4);p[0x2f6]=p[0x2f7]=p[0x17c3]=0;memcpy(p+0x17b4,&(uint32_t){80},4);
 }
 CHECK(!memcmp(&initial,&b->entry.init->random,sizeof(initial)));
 memcpy(p,saved,actor->view.size);free(saved);
 puts("PASS registered EM0A recoil:6 real MTB3/SEQ rows, mirror0/2 and blends2/5,typed dust/trail constructor,9 ownership/phase/resource rejects, unchanged MT");
 return 0;
}
