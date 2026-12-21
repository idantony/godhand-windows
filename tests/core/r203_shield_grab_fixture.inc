#include "registered_em27_room363.h"
#include "r203_shield_idle_grab_fixture.inc"
/* Real registered R203 EMS2/EM06 occurrence0 and its own attached366.
 * This component seeds the witnessed4B decision after issuing its actual
 * preceding10C0/10C4 through nativeC1; it does not claim a full AI battle. */
typedef struct {
  unsigned count;
  gh_effect_create_bindings bindings;
} r203_shield_strike_real_effect;
static gh_object_step_status r203_shield_strike_component_effect(void *opaque, gh_effect_create_call *c,
                                                                 const gh_actor_model *m, uint32_t *pc)
{
  r203_shield_strike_real_effect *probe = opaque;
  *pc = 0;
  C(c->active && c->request.bank == 0x58 && c->request.index == (m->root.bytes[0x2f7] ? 0x63u : 0x62u) &&
    c->request.actor && c->request.actor->bytes == m->root.bytes && !c->request.mode &&
    c->request.selector == -1 && c->configuration_model == m &&
    c->configuration_nested_scale == word(m->root.bytes + 0x114));
  probe->bindings.model = m;
  const gh_effect_status status = gh_game_effect_create_00306528(c, &probe->bindings);
  if (status || !c->complete) {
    *pc = c->frontier;
    fprintf(stderr, "shield58:%X realbatch e%d pc%X row%u stage%u\n", c->request.index, status, *pc, c->row,
            c->stage);
    return GH_OBJSTEP_UNSUPPORTED;
  }
  C(c->count == 16 && c->row == 16);
  probe->count++;
  return GH_OBJSTEP_OK;
}
static void verify_r203_shield_grab_prefix(gh_enemy_ems_live live[2],const gh_enemy_actor_bindings*b,
 const gh_bundle*room,gh_scene_nearcheck*nav,gh_scene_at_manager*areas,
 const gh_object_opacity_environment*opacity,gh_title_player_view*player,const void*elf,size_t elf_size,
 const gh_cloth_step_bindings*cloth,gh_player_shared_vector*pivot)
{
 gh_enemy_actor*enemy=live[1].enemy202;gh_actor_motion*m=&enemy->motion.motion;
 uint8_t*p=enemy->entry.object.view.bytes;gh_game_init_state*init=b->entry.init;
 const gh_enemy_weapon_init*left=gh_enemy_timers_held_weapon(&enemy->timers);
 C(left&&left->weapon&&left->weapon->kind==0x366&&left->parent_model==m->b.model&&
   gh_registered_equipment_owner(&enemy->entry,left,0x366)&&gh_actor_motion_r203_em1c_binding(&m->b));
 uint8_t*saved=malloc(enemy->entry.object.view.size);C(saved);memcpy(saved,p,enemy->entry.object.view.size);
 const uint32_t saved_shield=word(left->weapon->object.view.bytes+0x2f4),saved_work=word((uint8_t*)b->entry.work+0x5e4);
 const gh_motion_effect_consumer old_effect=m->b.effect;void*old_effect_context=m->b.context;
 gh_game_effects *effects = b->entry.effects;
 gh_effect_release_bindings release = {.effects = effects,
                                       .esp = effects->esp_storage,
                                       .esp_bytes = effects->esp_storage_bytes,
                                       .emitters = effects->emitter_storage,
                                       .emitter_bytes = effects->emitter_storage_bytes,
                                       .actor_match = gh_effect_create_actor_match,
                                       .context = effects};
 m->b.effect = stage2_release_weapon_effect;
 m->b.context = &release;
 const uint16_t saved_heat=(uint16_t)word(b->entry.save.bytes+0x1c);const gh_game_mt saved_mt=init->random;
 /* Real root path; the fixture never uses NoSE's root-motion bypass. */
 put((uint8_t*)b->entry.work+0x5e4,saved_work&~0x20000000u);
 gh_enemy_other_move initial_shield={0};C(!gh_enemy363_move_001c9860(&initial_shield,(gh_enemy_weapon_init*)left,NULL,NULL)&&initial_shield.original_returned&&left->weapon->object.view.bytes[0x2f6]==1&&!memcmp(&saved_mt,&init->random,sizeof(saved_mt)));
 verify_r203_shield_idle_grab(live,b,room,nav,areas,opacity,player,elf,elf_size,cloth,pivot);
 for(unsigned hot=0;hot<2;hot++)for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,saved,enemy->entry.object.view.size);p[0x17c3]=0;put(p+0x2f4,0x600);
  const unsigned heat=hot?4000:0;b->entry.save.bytes[0x1c]=(uint8_t)heat;b->entry.save.bytes[0x1d]=(uint8_t)(heat>>8);
  gh_actor_motion_call prior={0};C(!gh_actor_motion_call_open_parameters_002a8578(&prior,m,&m->b,
    word(m->b.resource+0x10c0),word(m->b.resource+0x10c4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&prior));
  if (!mirror) {
    /* Actual EMS2/EM06 occurrence0, attached366 and native10C0 C1.
    * Resume the original213C74 near-choice seam, then force the real
    * manager5B5 branch at213E48. No fabricated C1/publication receipt. */
    /*213C74 follows the real157C18 sample, not just a C1 bind.
    * Binding replaces the clip but does not publish its SEQ ledger. */
    uint32_t sampled_pc = 0;
    int sampled_end = 0;
    C(enemy->b.canonical_rate &&
      !gh_actor_motion_step_00157c18(m, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE,
                                     &sampled_end, &sampled_pc) &&
      !sampled_end && m->sequence_time == 0.0f && m->sequence_window > 0 &&
      !memcmp(p + 0x41c, &m->sequence_time, 4) && !(word(p + 0x3ac) & 0xffffu) && !m->step_stage &&
      !m->sequence_stage && !m->sequence_pending);
    uint8_t *caller = malloc(enemy->entry.object.view.size);
    C(caller);
    memcpy(caller, p, enemy->entry.object.view.size);
    const gh_game_mt caller_mt = init->random;
    const uint8_t old_inhibit = init->enemies[0x5b5];
    put(p + 0x2f4, 0x10600);
    put(p + 0x618, 0x40000000);
    put(p + 0x16c0, 0);
    put(p + 0x1734, 0);
    p[0x1864] = 0;
    init->enemies[0x5b5] = 1;
    C(m->motion.offset == 0x1b4c40 && m->sequence_offset == 0x1b6140 &&
      word(m->b.resource + m->sequence_offset + 0x10) == 0x50); /* authored zero flag intervals */
    for (unsigned mutation = 0; mutation < 3; mutation++) {
      const size_t candidate = m->original_call.candidate_offset;
      if (!mutation)
        m->original_call.release_previous = 0;
      if (mutation == 1)
        m->original_call.candidate_offset += 4;
      if (mutation == 2)
        enemy->entry.resource.source.generation++;
      const gh_game_mt same_mt = init->random;
      uint8_t *same = malloc(enemy->entry.object.view.size);
      C(same);
      memcpy(same, p, enemy->entry.object.view.size);
      gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x213710, .substate67_stage = 78};
      C(gh_enemy202_move_00208be0(&denied, enemy, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
        (denied.frontier == 0x213710 || denied.frontier == 0x2705d8) && !denied.original_returned &&
        !memcmp(same, p, enemy->entry.object.view.size) &&
        !memcmp(&same_mt, &init->random, sizeof(same_mt)));
      free(same);
      if (!mutation)
        m->original_call.release_previous = 1;
      m->original_call.candidate_offset = candidate;
      if (mutation == 2)
        enemy->entry.resource.source.generation--;
    }
    gh_enemy202_move approach = {.stage = 10, .pending_ai_pc = 0x213710, .substate67_stage = 78};
    C(!gh_enemy202_move_bind_navigation(&approach, nav) &&
      !gh_enemy202_move_bind_scene_jump(&approach, areas, room) &&
      !gh_enemy202_move_bind_opacity(&approach, opacity) &&
      !gh_enemy204_move_bind_springs(&approach, cloth, pivot));
    gh_game_mt expected = init->random;
    uint32_t spring_draw;
    C(!gh_game_mt_next_0030f348(&expected, &spring_draw));
    const gh_actor_motion_status moved = gh_enemy202_move_00208be0(&approach, enemy, player, elf, elf_size);
    if (moved)
      fprintf(stderr, "R203 shield approach near hot%u pc%X stage%u sub%u state%X\n", hot,
              approach.frontier, approach.stage, approach.substate67_stage, word(p + 0x2f4));
    C(!moved && approach.original_returned && (word(p + 0x2f4) == 0 || word(p + 0x2f4) == 0x800) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    /* Undo this isolated selector caller before the existing4B/full366 test. */
    memcpy(p, caller, enemy->entry.object.view.size);
    free(caller);
    init->enemies[0x5b5] = old_inhibit;
    init->random = caller_mt;
  }
  p[0x17c3]=(uint8_t)mirror;put(p+0x2f4,0x4b00);const size_t mot=word(m->b.resource+0x1544),seq=word(m->b.resource+(hot?0x154c:0x1548));
  C(gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2*mirror));
  C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2*(1-mirror))&&
    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,9,2*mirror)&&
    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0x3f800000,10,2*mirror));
  C(!gh_actor_motion_parameters_supported(&m->b,mot,word(m->b.resource+(hot?0x1548:0x154c)),0,10,2*mirror));
  const uint32_t request=enemy->entry.request.flags;enemy->entry.request.flags^=8;
  C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2*mirror));enemy->entry.request.flags=request;
  enemy->entry.resource.source.generation++;C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2*mirror));enemy->entry.resource.source.generation--;
  put(p+0x6ec,1);C(!gh_actor_motion_parameters_supported(&m->b,mot,seq,0,10,2*mirror));put(p+0x6ec,0);
  C(!word(p+0x6f0)&&gh_registered_equipment_owner(&enemy->entry,left,0x366));
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,nav)&&!gh_enemy202_move_bind_scene_jump(&move,areas,room)&&
    !gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot));
  gh_game_mt before=init->random;const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  uint32_t spring_draw;C(!gh_game_mt_next_0030f348(&before,&spring_draw)); /* trueEM1C SPR tail draws once. */
  if(status)fprintf(stderr,"R203 shield4B heat%u mirror%u pc%X sub%u state%X\n",hot,mirror,move.frontier,move.substate67_stage,word(p+0x2f4));
  fprintf(stderr,"R203 shieldprefix hot%u mirror%u state%X returned%u C1%u/%u start%X blend%u flags%X mot%zX/%zX seq%zX/%zX timers%u,%u,%u shield%X mt%d\n",hot,mirror,word(p+0x2f4),move.original_returned,m->original_call.complete,m->original_call.release_previous,m->original_call.start_frame_bits,m->original_call.blend_frames,m->original_call.flags,m->original_call.motion_offset,mot,m->original_call.candidate_offset,seq,word(p+0x5f0),word(p+0x5f4),word(p+0x5f8),word(left->weapon->object.view.bytes+0x2f4),memcmp(&before,&init->random,sizeof(before)));
  C(!status&&move.original_returned&&word(p+0x2f4)==0x14b00&&m->original_call.complete&&m->original_call.release_previous&&
    !m->original_call.start_frame_bits&&m->original_call.blend_frames==10&&m->original_call.flags==2*mirror&&
    m->original_call.motion_offset==mot&&m->original_call.candidate_offset==seq&&
    word(p+0x5f0)==(hot?19u:14u)&&!word(p+0x5f4)&&!word(p+0x5f8)&&
    word(left->weapon->object.view.bytes+0x2f4)==(hot?0x01080600u:0x00080600u)&&!memcmp(&before,&init->random,sizeof(before)));
  gh_enemy_weapon_init *shield=(gh_enemy_weapon_init*)left;
  gh_enemy_other_move bad={0};uint8_t*wp=left->weapon->object.view.bytes;
  wp[0x2f7]=2;C(gh_enemy363_move_001c9860(&bad,shield,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&bad.frontier==0x1cb24c);
  const gh_game_mt paused_mt=init->random;uint8_t paused_weapon[GH_ENEMY_WEAPON_363_BYTES];memcpy(paused_weapon,wp,sizeof(paused_weapon));
  C(gh_enemy363_move_001c9860(&bad,shield,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&bad.frontier==0x1cb24c&&
    !memcmp(paused_weapon,wp,sizeof(paused_weapon))&&!memcmp(&paused_mt,&init->random,sizeof(paused_mt)));
  wp[0x2f7]=(uint8_t)hot;shield->weapon->resource.source.generation++;
  C(gh_enemy363_move_001c9860(&bad,shield,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&bad.frontier==0x1cb24c);
  shield->weapon->resource.source.generation--;
  unsigned shield_frames=0;int idle_returned=0;
  for(;shield_frames<100;shield_frames++){
   gh_enemy_other_move step={0};gh_actor_motion_status moved=gh_enemy363_move_001c9860(&step,shield,NULL,NULL);
   if(moved)fprintf(stderr,"R203 shield phase8 frame%u hot%u mirror%u pc%X phase%u\n",shield_frames,hot,mirror,step.frontier,wp[0x2f6]);
   C(!moved&&step.original_returned&&!memcmp(&before,&init->random,sizeof(before)));
   if(!shield_frames)C(wp[0x2f6]==9&&shield->shield_motion.original_call.complete&&shield->shield_motion.original_call.release_previous&&
    !shield->shield_motion.original_call.start_frame_bits&&!shield->shield_motion.original_call.blend_frames&&!shield->shield_motion.original_call.flags&&
    shield->shield_motion.motion.offset==word(shield->weapon->resource.bytes+0x34)&&
    shield->shield_motion.sequence_offset==(hot?word(shield->weapon->resource.bytes+0x38):SIZE_MAX));
   if(!shield_frames){
    for(unsigned mutation=0;mutation<3;mutation++){
     gh_actor_motion*active=&shield->shield_motion;const size_t sequence=active->sequence_offset;
     if(!mutation)active->original_call.release_previous=0;
     if(mutation==1)shield->weapon->resource.source.generation++;
     if(mutation==2)active->sequence_offset+=4;
     gh_enemy_other_move paused={0};C(gh_enemy363_move_001c9860(&paused,shield,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&paused.frontier==0x1cb3dc);
     uint8_t same[GH_ENEMY_WEAPON_363_BYTES];memcpy(same,wp,sizeof(same));const gh_game_mt same_mt=init->random;
     C(gh_enemy363_move_001c9860(&paused,shield,NULL,NULL)==GH_ACTOR_MOTION_UNSUPPORTED&&paused.frontier==0x1cb3dc&&
       !memcmp(same,wp,sizeof(same))&&!memcmp(&same_mt,&init->random,sizeof(same_mt)));
     if(!mutation)active->original_call.release_previous=1;
     if(mutation==1)shield->weapon->resource.source.generation--;
     active->sequence_offset=sequence;
    }
   }
   if(wp[0x2f6]==0){
    gh_enemy_other_move idle={0};C(!gh_enemy363_move_001c9860(&idle,shield,NULL,NULL)&&idle.original_returned&&wp[0x2f6]==1&&wp[0x2f7]==hot&&
     shield->shield_motion.motion.offset==word(shield->weapon->resource.bytes+0xc)&&shield->shield_motion.sequence_offset==SIZE_MAX);
    idle_returned=1;break;
   }
  }
  C(idle_returned&&shield_frames+1==(hot?44u:66u)&&!memcmp(&before,&init->random,sizeof(before)));
  memcpy(wp+0x2f4,(const uint8_t[4]){0,6,10,0},4);
  unsigned caught_frames=0;int caught_returned=0;
  for(;caught_frames<80;caught_frames++){
   gh_enemy_other_move caught={0};const gh_actor_motion_status next=gh_enemy363_move_001c9860(&caught,shield,NULL,NULL);
   if(next)fprintf(stderr,"R203 shield10 tick%u e%d pc%X\n",caught_frames,next,caught.frontier);
   C(!next&&caught.original_returned&&!memcmp(&before,&init->random,sizeof(before)));
   if(!caught_frames)C(wp[0x2f6]==11&&!wp[0x2f7]&&shield->shield_motion.original_call.complete&&
     shield->shield_motion.original_call.release_previous&&!shield->shield_motion.original_call.flags&&
     !shield->shield_motion.original_call.start_frame_bits&&!shield->shield_motion.original_call.blend_frames&&
     shield->shield_motion.motion.offset==word(shield->weapon->resource.bytes+0x3c)&&
     shield->shield_motion.motion.frames==71&&shield->shield_motion.sequence_offset==SIZE_MAX);
   if(!wp[0x2f6]){caught_returned=1;break;}
  }
  C(caught_returned&&caught_frames+1==71&&!memcmp(&before,&init->random,sizeof(before)));
  put(p + 0x2f4, 0x1600);
  p[0x17c3] = (uint8_t)mirror;
  gh_actor_motion_call shield_actor = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&shield_actor, m, &m->b, word(m->b.resource + 0x117c),
                                                   word(m->b.resource + (hot ? 0x1184 : 0x1180)), 0, 10,
                                                   2u * mirror, 1) &&
    !gh_actor_motion_call_step_002a8578(&shield_actor));
  p[0x2f6] = 1;
  memcpy(wp + 0x2f4, (const uint8_t[4]){0, 6, 4, (uint8_t)hot}, 4);
  unsigned strike_frames = 0;
  int strike_returned = 0;
  gh_game_mt strike_birth;
  r203_shield_strike_real_effect strike_fx = {
      .bindings = {
          .storage = release, .work = b->entry.work, .random = &init->random, .atan_coeff = b->atan_coeff}};
  for (; strike_frames < 100; strike_frames++) {
    gh_enemy_other_move strike = {.create_effect = r203_shield_strike_component_effect,
                                  .create_effect_context = &strike_fx};
    const gh_actor_motion_status next = gh_enemy363_move_001c9860(&strike, shield, NULL, NULL);
    if (next)
      fprintf(stderr, "R203 shield4 tick%u hot%u e%d pc%X\n", strike_frames, hot, next, strike.frontier);
    C(!next && strike.original_returned);
    if (strike_frames)
      C(!memcmp(&strike_birth, &init->random, sizeof(strike_birth)));
    else {
      strike_birth = init->random;
      C(memcmp(&before, &strike_birth, sizeof(before)));
    }
    if (!strike_frames) {
      C(wp[0x2f6] == 5 && wp[0x2f7] == hot && strike_fx.count == 1 &&
        shield->shield_motion.motion.frames == 86 &&
        shield->shield_motion.motion.offset == word(shield->weapon->resource.bytes + 0x1c) &&
        shield->shield_motion.sequence_offset ==
            (hot ? word(shield->weapon->resource.bytes + 0x20) : SIZE_MAX));
      wp[0x2f6] = 4;
      shield->shield_motion.original_call.release_previous = 0;
      gh_effect_create_call denied = {0};
      C(gh_effect_create_r203_shield_002a8608(&denied, &shield->model, hot ? 0x63 : 0x62) ==
            GH_EFFECT_UNSUPPORTED &&
        !denied.active);
      shield->shield_motion.original_call.release_previous = 1;
      wp[0x2f6] = 5;
    }
    if (!wp[0x2f6]) {
      strike_returned = 1;
      break;
    }
  }
  C(strike_returned && strike_frames + 1 == (hot ? 69u : 86u) && strike_fx.count == 1 &&
    !memcmp(&strike_birth, &init->random, sizeof(strike_birth)));
  gh_enemy_other_move after_strike = {0};
  const gh_actor_motion_status after_status =
      gh_enemy363_move_001c9860(&after_strike, shield, stage2_release_weapon_effect, &release);
  fprintf(stderr, "SHIELD_AFTER status%d pc%X returned%u phase%u mark%X liveC1%u\n", after_status,
          after_strike.frontier, after_strike.original_returned, wp[0x2f6], word(wp + 0x570),
          shield->shield_motion.original_call.complete);
  C(!after_status && after_strike.original_returned && wp[0x2f6] == 1 &&
    (word(wp + 0x570) & 0xffffu) == 0xffffu);
  fprintf(stderr,"R203 real shield8 hot%u mirror%u frames%u ->idle1 sourceGen%llu\n",hot,mirror,shield_frames+1,(unsigned long long)shield->weapon->resource.source.generation);
 }
 m->b.effect=old_effect;m->b.context=old_effect_context; memcpy(p,saved,enemy->entry.object.view.size);free(saved);put(left->weapon->object.view.bytes+0x2f4,saved_shield);
 put((uint8_t*)b->entry.work+0x5e4,saved_work);b->entry.save.bytes[0x1c]=(uint8_t)saved_heat;b->entry.save.bytes[0x1d]=(uint8_t)(saved_heat>>8);init->random=saved_mt;
 puts("PASS real R203 EM1C/attached366 4B nativeC1 preparation, exactrank1/5+mirror, left6F0vsright6EC, parameter/source refusals; real shieldphase8/9-to-idle1/noMT/fullnativeweaponMove");
}
