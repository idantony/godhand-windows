#include "game_enemy_row2.h"
#include "attack_interval_fixture.h"
#include "game_player_abort.h"
#include "game_player_r700_projectile_sound.h"
#include "game_hitarea_internal.h"
#include "registered_om361_deflect_fixture.inc"

typedef struct {
  gh_sound_control *sound;
  gh_actor_model *model;
  unsigned effects;
} em00_damage_probe;

static gh_player_frame_status em00_damage_effect(void *context, const uint32_t position[3], uint32_t *pc)
{
  em00_damage_probe *probe = context;
  const gh_actor_part *part = NULL;
  (void)pc;
  CHECK(!probe->effects && probe->model && !gh_actor_model_part_at(probe->model, 4, &part) &&
        part->alias_f0 && !memcmp(part->alias_f0, position, 12));
  ++probe->effects;
  return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status arena_take_abort(void *context,const gh_player_frame_bindings *b,uint32_t *pc)
{
  gh_game_player_abort call={0};
  const gh_player_abort_bindings bindings={.player=b->player,.sound=context};
  if(gh_game_player_abort_00126770(&call,&bindings)){
    *pc=call.frontier;return GH_PLAYER_FRAME_UNSUPPORTED;
  }
  return GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status em00_damage_abort(void *context, const gh_player_frame_bindings *b,
                                                uint32_t *pc)
{
  return arena_take_abort(((em00_damage_probe *)context)->sound, b, pc);
}

typedef struct {
  unsigned sounds, split, successful_sounds;
  uint16_t program;
  gh_game_player_frame *frame;
  gh_actor_model *receiver_model;
  gh_enemy_actor *sender;
  gh_enemy_weapon_init *weapon;
  unsigned authenticated, secondary_rejected;
} em00_take_probe;
static gh_actor_motion_status
em00_take_sound(void *context, const gh_motion_sound_request *request,
                uint32_t *handle, uint32_t *pc) {
  em00_take_probe *probe = context;
  const int blade=probe->program==0x11d&&probe->sounds>=2;
  CHECK(request->bank==0&&request->program==(blade?0x137:probe->program));
  if (probe->receiver_model) {
    gh_game_player_frame *frame = probe->frame;
    CHECK(frame && request->model == probe->receiver_model && request->actor == &frame->b.player->view &&
          probe->receiver_model->root.bytes == request->actor->bytes);
    CHECK(gh_player_blade_followup_sound_request(request->model, request) == blade);
    if (blade) {
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      ++probe->secondary_rejected;
    } else {
      CHECK(frame->damage_stage == 6 && gh_player_held_hit_sound_request(request->model, request));
      ++probe->authenticated;
      const gh_game_mt before = frame->b.init->random;
      const uint32_t hp = word(frame->b.player->view.bytes + 0x548);
      gh_motion_sound_request copied = *request;
      CHECK(!gh_player_held_hit_sound_request(request->model, &copied));
      CHECK(!gh_player_held_hit_sound_request(&probe->sender->entry.initialize.model.model, request));
      const unsigned stage = frame->damage_stage;
      frame->damage_stage = 5;
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      frame->damage_stage = stage;
      uint8_t *take = frame->b.take_object->bytes;
      const uint32_t power = word(take + 0x4c);
      memcpy(take + 0x4c, &(uint32_t){power + 1}, 4);
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      memcpy(take + 0x4c, &power, 4);
      gh_actor_motion *source = &probe->sender->motion.motion;
      const size_t candidate = source->original_call.candidate_offset;
      source->original_call.candidate_offset++;
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      source->original_call.candidate_offset = candidate;
      const uint64_t generation = probe->weapon->weapon->resource.source.generation;
      probe->weapon->weapon->resource.source.generation++;
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      probe->weapon->weapon->resource.source.generation = generation;
      const uint8_t attach = probe->weapon->attach_stage;
      probe->weapon->attach_stage = 4;
      CHECK(!gh_player_held_hit_sound_request(request->model, request));
      probe->weapon->attach_stage = attach;
      CHECK(gh_player_held_hit_sound_request(request->model, request) &&
            word(frame->b.player->view.bytes + 0x548) == hp &&
            !memcmp(&before, &frame->b.init->random, sizeof(before)));
    }
  }
  ++probe->sounds;
  if(probe->split&&probe->sounds>1&&!(blade&&probe->sounds==3)){++probe->successful_sounds;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;}
  *handle = 0;
  *pc = 0x2cba48;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

/* Isolated 109928 caller fixture: real entered EMS actor, real Give builder,
 * pair dispatch and Take publication. Only the sound seam is unavailable. */
static const gh_actor_model *registered_take_fixture_model(const gh_enemy_ems *owner,
    const gh_title_player_view *source,const gh_actor_model *candidate,int arena_combo)
{
  if(arena_combo)return gh_enemy_ems_default_long_grab_model(owner,source);
  if(candidate&&candidate->enemy_entry&&candidate->enemy_entry->request.object_kind==0x204&&
     candidate->enemy_entry->request.entry_number<2){
    const gh_enemy_entry *entry=candidate->enemy_entry;uint32_t handle;
    if(!gh_enemy_entry_model_is_registered(candidate)||&entry->object.view!=source||
       entry->b.init->enemy_r103_boss[entry->request.entry_number]!=&entry->object||
       !gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)||
       gh_enemy_ems_handle_for_actor(owner,&entry->object,&handle)||handle!=entry->handle)return NULL;
    return candidate;
  }
  if(candidate&&candidate->enemy_entry&&candidate->enemy_entry->request.object_kind==0x204&&
     candidate->enemy_entry->request.dependency_kind==0x20a)
    return gh_enemy_ems_r103_em0a_take_model(owner,source);
  if(candidate&&candidate->enemy_entry&&candidate->enemy_entry->request.object_kind==0x204&&
     (candidate->enemy_entry->request.dependency_kind==0x203||
      (candidate->enemy_entry->request.dependency_kind==0x200&&word(source->bytes+0x2f4)==0x16f00)))
    return gh_enemy_ems_r103_default_deflect_model(owner,source);
  return candidate&&candidate->work&&candidate->work->room==0x103?
      gh_enemy_ems_r103_em00_take_model(owner,source):gh_enemy_ems_unarmed_take_model(owner,source);
}
static int verify_registered_player_take(gh_enemy_ems *owner,
                                    const gh_enemy_actor_bindings *bindings,
                                    const uint8_t *elf, size_t elf_size, unsigned stamp, unsigned profile,
                                    unsigned give_power, unsigned kind, uint32_t bank, uint16_t cue, uint32_t scale,
                                    unsigned take_power, unsigned expected_hp,int attach361,gh_disc *disc) {
  const unsigned in_arena=bindings->entry.work->room==0x103;
  const unsigned arena_boss=in_arena&&stamp<2;
  const unsigned timed_md2=in_arena&&(stamp==4||stamp==5)&&(kind==0x3d||kind==0x37);
  const unsigned arena_f6_md2=in_arena&&(stamp==4||stamp==5)&&!bank&&cue==0xf6&&
      (kind==0x3c||kind==0x3e);
  const unsigned arena_default_md2=in_arena&&(stamp==4||stamp==5)&&kind==0x3e&&bank==UINT32_MAX&&!cue;
  const unsigned arena_md2=(in_arena&&kind==0x42)||timed_md2||arena_f6_md2||arena_default_md2;
  const unsigned split=kind==0x3e||kind==0x3f||kind==0x42;
  const unsigned deflect=kind==0x49;
  const unsigned md4_combo=!in_arena&&!attach361&&cue==0x11d&&
      (kind==0x3a||kind==0x3b);
  const unsigned held_combo=(attach361&&!deflect)||md4_combo;
  const int16_t entry_room_before=bindings->entry.work->room;
  const unsigned charge=kind==0x42&&bank==0&&cue==0xf5;
  const unsigned boss_short=arena_boss&&kind==0x37;
  const unsigned resume_sound=split||bank==0||timed_md2||boss_short;
  const unsigned retained=split?take_power/4u:0u;
  gh_game_init_state *init = bindings->entry.init;
  const gh_game_mt saved_random=init->random;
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
  const gh_enemy_request entry_request_before=enemy->entry.request;
  const unsigned md2_deflect=deflect&&enemy->entry.request.dependency_kind==0x20a;
  const unsigned md1_deflect=in_arena&&deflect&&enemy->entry.request.dependency_kind==0x203;
  const unsigned md0_deflect=in_arena&&deflect&&enemy->entry.request.dependency_kind==0x200;
  const unsigned arena_deflect=md0_deflect||md1_deflect||(in_arena&&md2_deflect);
  const unsigned arena_combo=in_arena&&!deflect&&enemy->entry.request.dependency_kind==0x203;
  uint8_t *p = actor->view.bytes;
  const int attach363=(deflect||md4_combo)&&!in_arena&&enemy->entry.request.dependency_kind==0x202;
  const int equipped=attach361||attach363;
  CHECK(registered_take_fixture_model(owner,&actor->view,live.model,arena_combo)==(attach363?NULL:live.model));
  gh_title_player_view copied = actor->view;
  CHECK(!registered_take_fixture_model(owner, &copied,live.model,arena_combo));
  gh_actor_motion saved_motion=enemy->motion.motion;
  const gh_enemy_timers original_timers=enemy->timers;
  gh_enemy_weapon_init *attachment=NULL;
  uint8_t *saved = malloc(actor->view.size);
  CHECK(saved);
  memcpy(saved, p, actor->view.size);
  if(attach363){
    attachment=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
    CHECK(attachment&&attachment->attach_stage==5&&attachment->weapon->kind==0x363);
  }
  if(attach361){
    CHECK((deflect||held_combo)&&!in_arena&&!enemy->timers.held&&enemy->entry.request.dependency_kind==0x203);
    /* Use the factory's authored constructor slot, then retain the registered
     * publisher for the deflection, collision and both player retries. */
    const gh_enemy_request original=enemy->entry.request;
    enemy->entry.request.entry_number=2;enemy->entry.request.appearance=0;
    memcpy(p+0x1644,&(uint32_t){1},4);
    enemy->timers=(gh_enemy_timers){0};
    CHECK(gh_enemy_timers_with_weapon_00205ae4(&enemy->timers,&enemy->nodes,enemy->b.numeric_policy,
          enemy->b.actors,enemy->b.weapon_scroll,&enemy->b.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&
          enemy->timers.frontier==0x2064fc);
    enemy->entry.request=original;
    attachment=gh_enemy_timers_held_weapon_runtime(&enemy->timers);
    CHECK(attachment&&attachment->attach_stage==5&&attachment->weapon->kind==0x361);
    /* The original registered owner keeps its placement through Give,
     * scaled Take and both player retries. */
  }
  for (unsigned i = 0; i < 64; ++i) {
    gh_game_title_player *other = init->enemy_actors[i];
    uint32_t other_handle;
    gh_enemy_ems_live other_live = {0};
    if (!other || gh_enemy_ems_handle_for_actor(owner, other, &other_handle) ||
        gh_enemy_ems_live_at(owner, other_handle, &other_live) ||
        !other_live.enemy202)
      continue;
    for (unsigned unit = 1; unit < 5; ++unit)
      if (other_live.enemy202->hitareas.created[unit]&&!(arena_deflect&&other==actor&&unit==3))
        CHECK(!gh_hitarea_object_set_active_001fd668(
            &other_live.enemy202->hitareas.units[unit], 0, &pc));
  }
  gh_game_title_player player = {0};
  /* The title factory zeroes storage before 107E40. The constructor alone
   * leaves PL00's abort and stop handles untouched. */
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
  CHECK(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  const uint32_t initial_hp=held_combo?(attach361==3?9u:51u):boss_short?55u:100u;
  const uint32_t health=(initial_hp<<16)|100u;
  memcpy(raw + 0x548, &health, 4);
  memcpy(raw + 0x54c, &(uint32_t){0}, 4);
  memcpy(player.view.alias_f0, actor->view.alias_f0, 16);
  if(!arena_deflect){
    memcpy(p + 0x2f4, &(uint32_t){deflect?0x00006f00:arena_combo?0x00011600:arena_boss&&split?0x00014200:charge?0x00031a00:kind==0x42?0x00014500:0x00011500}, 4);
    memcpy(p + 0x76c, &scale, 4);
    memcpy(p + 0x3ac, &(uint16_t){boss_short?0x941:1}, 2);
    const uint32_t give[5] = {profile, give_power, kind, bank, cue};
    memcpy(p + 0x1870, give, 18);
    memcpy(p + 0x1884, give, 18);
    if(held_combo){
      gh_actor_motion *motion=&enemy->motion.motion;const uint8_t *r=enemy->entry.resource.bytes;
      const unsigned row=kind==0x3b?0x4e0:0x4cc;uint16_t flags[128];
      const unsigned frames=test_attack_intervals(r,enemy->entry.resource.file_extent,row,row+4,flags,128);
      CHECK(frames&&profile==(kind==0x3b?0x12u:0x13u)&&give_power==(kind==0x3b?40u:20u)&&bank==0&&cue==(md4_combo?0x11du:0x111u));
      memcpy(p+0x2f4,&(uint32_t){kind==0x3b?0x61600u:0x41600u},4);p[0x17c3]=0;
      gh_actor_motion_call bind={0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,word(r+row),word(r+row+4),0,2,0,1)&&
        !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);++p[0x2f6];
      unsigned sample=0;while(sample<frames&&(flags[sample]&3u)!=(kind==0x3b?2u:1u))++sample;
      CHECK(sample<frames);memcpy(p+0x430,&(float){(float)sample},4);
      CHECK(!gh_actor_motion_sequence_002c7fd0(motion,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
        (word(p+0x3ac)&0xffffu)==flags[sample]&&(kind!=0x3a||flags[sample]==0x901));
      memcpy(p+0x430,&(float){(float)sample+1},4);
      memset(p+0x16ec,0,4); /* Isolate the original power_rate multiplier. */
      CHECK(gh_enemy_ems_armed_combo_take_model(owner,&actor->view,kind,cue)==live.model);
    }
  }
  gh_enemy202_move move = {.enemy = enemy,
                           .runtime = {&enemy->entry, &enemy->b, &enemy->nodes,
                                       &enemy->hitareas, &enemy->motion.motion,
                                       &enemy->timers},
                           .pending_ai_pc = held_combo||arena_combo?0x21fd50:arena_boss&&split?0x230f20:charge?0x224090:kind==0x42?0x232500:0x21a538};
  if(arena_deflect){
    /* The caller just finished the actual Move, including the 3BC or B64 bind,
     * impact, F6 and Give. Preserve that unit and its original motion. */
    CHECK(word(p+0x2f4)==0x00016f00&&enemy->hitareas.units[3].bytes[0x46]==0x49);
  }else if(deflect){
    /* Resume the real default23D7D0 at GIVE after its separately verified
     * motion/effect/F6 prefix. Do not fabricate the published ledger. */
    const uint16_t producer_score=(uint16_t)word(bindings->entry.save.bytes+0x1c);
    if(equipped){
      const uint8_t *r=enemy->entry.resource.bytes;
      gh_actor_motion_call bind={0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,&enemy->motion.motion,&enemy->motion.motion.b,
        word(r+0x3bc),word(r+0x3c0),0,1,p[0x17c3]?2:0,1));
      CHECK(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    }
    if(md2_deflect){
      memcpy(bindings->entry.save.bytes+0x1c,&(uint16_t){0},2);
      CHECK(enemy->entry.request.dependency_kind==0x20a&&
        enemy->entry.initialize.model.occurrence==2&&gh_enemy_entry_model_has_registered_resource(live.model));
      const uint8_t *r=enemy->entry.resource.bytes;
      gh_actor_motion_call bind={0};
      CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,&enemy->motion.motion,&enemy->motion.motion.b,
        word(r+0xb64),word(r+0xb68),0,1,p[0x17c3]?2:0,1));
      CHECK(!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    }
    move=(gh_enemy202_move){.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=104};
    gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
    if(md2_deflect)memcpy(bindings->entry.save.bytes+0x1c,&producer_score,2);
    fprintf(stderr,"registered deflect Give publication status%u pc%08X state%08X\n",status,move.frontier,word(p+0x2f4));
    CHECK(word(p+0x2f4)==0x00016f00&&enemy->hitareas.units[3].bytes[0x46]==0x49&&
      !word(enemy->hitareas.units[3].bytes+0x4c));
  }else{
    CHECK(!gh_enemy_attack_area_00260b30(&move));
    CHECK(word(enemy->hitareas.units[4].bytes + 0x4c) == take_power);
  }

  if(arena_md2){
    gh_game_mt expected=saved_random;uint32_t draw;
    if(charge)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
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
  /* Keep EM14 on the observed 1500p1 row. EM15 advances after Give. */
  const unsigned keep_short=boss_short&&stamp==0;
  if(!deflect&&!held_combo&&!keep_short&&(!arena_md2||stamp==4||timed_md2))memcpy(p + 0x2f4, &(uint32_t){0}, 4);
  if(held_combo)memset(p+0x76c,0,4); /* Never rescale the already committed Take. */
  if(arena_combo||(arena_boss&&!keep_short)||(arena_md2&&stamp==4)||timed_md2){
    /* Later AI parameters cannot rescale or replace the published Take. */
    memcpy(p+0x1874,&(uint32_t){999},4);
    memcpy(p+0x76c,&(uint32_t){0},4);
  }
  uint8_t old_heat[sizeof(init->heat)];
  memcpy(old_heat, init->heat, sizeof(old_heat));
  uint8_t old_save[GH_CORE_SAVE_BYTES];
  memcpy(old_save, bindings->entry.save.bytes, sizeof(old_save));
  int old_continue = init->continue_count;
  init->continue_count = 0;
  memset(init->heat, 0, sizeof(init->heat));
  memcpy(init->heat, &(float){100}, 4);
  /* Exercise the rank drop without a saved promotion shield. */
  if(held_combo)bindings->entry.save.bytes[0x1e]=0;
  const uint16_t score_before=held_combo?1042u:resume_sound||arena_deflect?900u:0u;
  memcpy(bindings->entry.save.bytes + 0x1c, &score_before, 2);
  bindings->entry.save.bytes[0x1f] = 1;
  /* The earlier cases run before first_punch loads PL00 into the global
   * registry. Build its real149738 model directly from the supplied disc;
   * no registry insertion, copied model identity or factory actor is invented. */
  gh_actor_model receiver_model = {0};
  uint8_t *receiver_data = NULL;
  if (held_combo) {
    size_t receiver_bytes;
    CHECK(disc);
    receiver_data = load(disc, "pl/pl00.dat", &receiver_bytes);
    CHECK(receiver_data);
    gh_bundle bundle;
    gh_bundle_entry md, tm;
    int original;
    CHECK(!gh_bundle_open(receiver_data, receiver_bytes, &bundle) &&
          !gh_bundle_find(&bundle, "MD", 0, &md) && !gh_bundle_find(&bundle, "TM3", 0, &tm));
    CHECK(gh_actor_model_initialize_00149738(
              &receiver_model, &player.view, bindings->entry.work, bindings->entry.pools, &md, &tm, 0, 0,
              GH_STATIC_BINARY32_REFERENCE, &original) == GH_ACTOR_MODEL_UNSUPPORTED &&
          receiver_model.bound && receiver_model.parts_ready &&
          receiver_model.native_identity == &receiver_model && receiver_model.root.bytes == raw &&
          word(raw + 0x548) == health);
  }
  em00_take_probe probe = {.split = resume_sound,
                           .program = bank == UINT32_MAX ? 0x6e : cue,
                           .receiver_model = held_combo ? &receiver_model : NULL,
                           .sender = enemy,
                           .weapon = attachment};
  if(resume_sound)memcpy(raw+0x1620,&(uint32_t){1},4);
  gh_sound_control abort_sound={.flags_ac=0x400000,.flags_b0=0x400000,.initialized=1};
  em00_damage_probe damage={.sound=&abort_sound,.model=probe.receiver_model};
  gh_player_frame_bindings pb = {.player = &player,
                                 .damage_effect=held_combo?em00_damage_effect:NULL,
                                 .damage_abort = held_combo||arena_md2||arena_deflect||kind==0x3f?em00_damage_abort:NULL,
                                 .damage_context = &damage,
                                 .work = bindings->entry.work,
                                 .init = init,
                                 .save = bindings->entry.save,
                                 .elf = elf,
                                 .elf_bytes = elf_size,
                                 .take_binding_known = 1,
                                 .take_object = &take,
                                 .enemies = owner,
                                 .model = held_combo?&receiver_model:live.model,
                                 .damage_sound = em00_take_sound,
                                 .damage_sound_context = &probe};
  /* Combo cases authenticate the actual PL00 model synchronously. Other
   * isolated caller cases retain their existing unavailable sound seam. */
  gh_game_player_frame frame = {
      .bound = 1, .stage = 10, .damage_stage = 3, .b = pb};
  probe.frame=&frame;
  const gh_game_mt random_before_damage=init->random;
  int slot = enemy->entry.slot;
  gh_game_title_player *published = init->enemy_actors[slot];
  init->enemy_actors[slot] = NULL;
  for (unsigned retry = 0; retry < 2; ++retry) {
    CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
              GH_PLAYER_FRAME_UNSUPPORTED &&
          frame.frontier == 0x12c0f8 && frame.damage_stage == 4 &&
          word(raw + 0x548) == health && !probe.sounds &&
          !word(init->heat + 4));
  }
  init->enemy_actors[slot] = published;
  gh_actor_model *identity = live.model->native_identity;
  live.model->native_identity = NULL;
  CHECK(!registered_take_fixture_model(owner, &actor->view,live.model,arena_combo));
  live.model->native_identity = identity;
  const uint8_t *resource = enemy->entry.initialize.model.resource;
  size_t registry = 0;
  while (registry < enemy->entry.b.pools->object_slots &&
         enemy->entry.b.pools->objects[registry].handle != enemy->entry.handle)
    ++registry;
  CHECK(registry < enemy->entry.b.pools->object_slots);
  const void *registry_owner = enemy->entry.b.pools->objects[registry].owner;
  const uint32_t take_flags = word(take.bytes + 0x60);
  gh_game_title_player *boss_owner=arena_boss?init->enemy_r103_boss[stamp]:NULL;
  const gh_object_view admitted_resource=enemy->entry.resource;
  const gh_model_view admitted_script=live.model->script;
  const unsigned admitted_occurrence=enemy->entry.initialize.model.occurrence;
  const gh_enemy_request admitted_request=enemy->entry.request;
  gh_title_player_view copied_player=player.view;
  const gh_actor_motion admitted_motion=enemy->motion.motion;
  const uint32_t admitted_source_state=word(p+0x2f4);
  const unsigned checks=equipped?39u:arena_deflect?36u:arena_md2?27u:md2_deflect?24u:deflect?18u:arena_boss?16u:in_arena?15u:split?14u:12u;
  for (unsigned wrong = 0; wrong < checks; ++wrong) {
    if(arena_boss&&(wrong==2||wrong==3))continue; /* weapon probes belong to the unarmed factory lane */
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
      memcpy(take.bytes + 0x46, &(uint16_t){split?0x37:boss_short?0x3d:0x3e}, 2);
    if (wrong == 10)
      frame.pending_damage = (int32_t)take_power + 1;
    if (wrong == 11)
      memcpy(raw + 0x160c, &(uint32_t){retained+1}, 4);
    if(wrong==12)memcpy(take.bytes+0x60,&(uint32_t){1},4);
    if(wrong==13)memcpy(take.bytes+0x60,&(uint32_t){2},4);
    if(wrong==14)memcpy(take.bytes+0x4c,&(uint32_t){1},4);
    if(arena_md2&&wrong==15)++enemy->entry.resource.source.generation;
    if(arena_md2&&wrong==16)enemy->entry.request.flags=0;
    if(arena_md2&&wrong==17)memcpy(take.bytes+0x44,&(uint16_t){0x111},2);
    if(!arena_md2&&wrong==15){
      if(arena_boss)init->enemy_r103_boss[stamp]=NULL;
      else memcpy(p+0x2f4,&(uint32_t){0x00026f00},4);
    }
    if(!arena_md2&&wrong==16)memcpy(p+0x2f4,&(uint32_t){0x01016f00},4);
    if(!arena_md2&&wrong==17)memcpy(p+0x2f4,&(uint32_t){0x00016900},4);
    if(wrong==18)enemy->entry.initialize.model.occurrence=md1_deflect||attach361?2:1;
    if(wrong==19)++live.model->script.bytes;
    if(wrong==20)enemy->entry.resource.source.owner=NULL;
    if(wrong==21)enemy->entry.resource.file_extent_known=0;
    if(wrong==22)enemy->entry.resource.kind=0x203;
    /* Deferred MD0 starts at one. Always change the admitted value. */
    if(wrong==23)enemy->entry.request.dependency_flags^=1;
    if(wrong==24)enemy->entry.request.dependency_kind=md1_deflect||attach361?0x20a:0x203;
    if(wrong==25){
      if(equipped)attachment->attach_stage=4;
      else enemy->entry.request.appearance=0;
    }
    if(equipped&&wrong==36)attachment->parent=&player.view;
    if(equipped&&wrong==37)++enemy->motion.motion.original_call.blend_frames;
    if(equipped&&wrong==38)++attachment->weapon->resource.source.generation;
    if(arena_deflect||equipped){
      gh_actor_motion *motion=&enemy->motion.motion;
      if(wrong==26)++enemy->entry.resource.source.generation;
      if(wrong==27)motion->original_call.release_previous=0;
      if(wrong==28)motion->b.borrowed_resource_handle=1;
      if(wrong==29)++motion->original_call.candidate_offset;
      if(wrong==30)motion->flags^=2;
      if(wrong==31)live.model->motion_owner=NULL;
      if(wrong==32)init->hitarea_native->last_hit_actors[take.index]=&copied;
      if(wrong==33)init->hitarea_native->actors[take.index]=&copied_player;
      if (md4_combo) {
        /* The registered hand supplies a live action row and a cue. */
        uint8_t *row = p + (kind == 0x3a ? 0x1870 : 0x1884);
        if (wrong == 34)
          row[4] ^= 1;
        if (wrong == 35)
          row[16] ^= 1;
      } else {
        if (wrong == 34)
          memcpy(p + 0x6f0, &(uint32_t){1}, 4);
        if (wrong == 35)
          memcpy(p + 0x708, &(uint32_t){1}, 4);
      }
    }else if(wrong==26){
      /* Default-bank 3E is a real retained EM0A class. Keep its split
       * internally consistent, but use an unadmitted cue to test the
       * original sound-class boundary independently of source AI. */
      frame.pending_damage_kind=0x3e;
      frame.pending_damage=(int32_t)(take_power-take_power/4u);
      memcpy(raw+0x160c,&(uint32_t){take_power/4u},4);
      memcpy(take.bytes+0x40,&(uint32_t){UINT32_MAX},4);
      memcpy(take.bytes+0x44,&(uint32_t){0x003e0001},4);
    }
    for (unsigned retry = 0; retry < 2; ++retry) {
      const gh_player_frame_status result=gh_game_player_frame_00108ab0(&frame,&pb);
      if(result!=GH_PLAYER_FRAME_UNSUPPORTED||frame.frontier!=0x12c0f8)
        fprintf(stderr,"Take stamp%u kind%02X mutation %u retry %u status %d frontier %08X\n",
                stamp,kind,wrong,retry,(int)result,frame.frontier);
      CHECK(result==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12c0f8&&
            word(raw + 0x548)==health&&!word(init->heat + 4)&&!probe.sounds);
    }
    memcpy(take.bytes + 0x44, &cue, 2);
    if (md4_combo && (wrong == 34 || wrong == 35)) {
      uint8_t *row = p + (kind == 0x3a ? 0x1870 : 0x1884);
      row[wrong == 34 ? 4 : 16] ^= 1;
    }
    memcpy(take.bytes + 0x40, &bank, 4);
    memcpy(p + 0x6ec, &(uint32_t){0}, 4);
    enemy->timers.room_weapon_stage = 0;
    enemy->entry.initialize.model.resource = resource;
    enemy->entry.resource=admitted_resource;live.model->script=admitted_script;
    enemy->entry.initialize.model.occurrence=admitted_occurrence;
    enemy->entry.request=admitted_request;
    if(arena_deflect||equipped){
      if(equipped){attachment->parent=&actor->view;attachment->attach_stage=5;}
      if(equipped&&wrong==38)--attachment->weapon->resource.source.generation;
      enemy->motion.motion=admitted_motion;
      live.model->motion_owner=&enemy->motion.motion;
      init->hitarea_native->last_hit_actors[take.index]=&actor->view;
      init->hitarea_native->actors[take.index]=&player.view;
      memcpy(p+0x6f0,saved+0x6f0,4);
      memcpy(p+0x708,saved+0x708,4);
    }
    live.model->native_identity = identity;
    enemy->entry.published = 1;
    if(arena_boss)init->enemy_r103_boss[stamp]=boss_owner;
    enemy->entry.b.pools->objects[registry].owner = registry_owner;
    memcpy(take.bytes + 0x60, &take_flags, 4);
    memcpy(take.bytes + 0x46, &(uint16_t){kind}, 2);
    if(deflect||in_arena||held_combo)memcpy(take.bytes+0x4c,&take_power,4);
    if(deflect)memcpy(p+0x2f4,&(uint32_t){0x00016f00},4);
    if(held_combo)memcpy(p+0x2f4,&admitted_source_state,4);
    frame.pending_damage_kind=(uint16_t)kind;
    frame.pending_damage = (int32_t)(take_power-retained);
    memcpy(raw + 0x160c, &retained, 4);
  }
  if(resume_sound)CHECK((uint16_t)word(bindings->entry.save.bytes+0x1c)==score_before);
  CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
            GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x2cba48 && frame.damage_stage == 6 &&
        word(raw + 0x548) == (expected_hp<<16|100u) && probe.sounds == 1 &&
        word(raw + 0x160c)==retained);
  CHECK(!memcmp(&random_before_damage,&init->random,sizeof(random_before_damage)));
  uint32_t heat_after = word(init->heat + 4);
  const uint16_t score_after=(uint16_t)word(bindings->entry.save.bytes+0x1c);
  if(deflect)CHECK(score_after==(arena_deflect?900:0)&&!heat_after&&!memcmp(&random_before_damage,&init->random,sizeof(random_before_damage)));
  if(resume_sound){
   CHECK(score_after==score_before-(kind==0x37||kind==0x3d?160u:320u)&&probe.successful_sounds==0);
   if (md4_combo) {
     /* 109B18 looks up the live blade after the first sound resumes.
      * Pause CORE137 independently without debiting the same Take twice. */
     CHECK(gh_game_player_frame_00108ab0(&frame, &pb) == GH_PLAYER_FRAME_UNSUPPORTED &&
           frame.frontier == 0x2cba48 && frame.damage_stage == 15 && probe.sounds == 3 &&
           probe.successful_sounds == 1 && word(raw + 0x548) == (expected_hp << 16 | 100u) &&
           word(init->heat + 4) == heat_after &&
           (uint16_t)word(bindings->entry.save.bytes + 0x1c) == score_after);
   }
   for(unsigned retry=0;retry<2;++retry){
    CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x2cbba0&&frame.damage_stage==8&&
      word(raw+0x548)==(expected_hp<<16|100u)&&word(raw+0x160c)==retained&&
      word(init->heat+4)==heat_after&&(uint16_t)word(bindings->entry.save.bytes+0x1c)==score_after&&
      probe.sounds==(md4_combo?4u:2u)&&probe.successful_sounds==(md4_combo?2u:1u));
   }
  }else{
  CHECK(gh_game_player_frame_00108ab0(&frame, &pb) ==
            GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x2cba48 && word(raw + 0x548) == (expected_hp<<16|100u) &&
        word(init->heat + 4) == heat_after && probe.sounds == 2);
  }
  if(arena_deflect){
    /* Complete CORE 6E once, the actual zero-handle abort and 109F80.
     * Re-enter before the solid update without repeating the sound. */
    probe.split=1;
    for(unsigned retry=0;retry<2;++retry){
      CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
        !abort_sound.flags_ac&&!abort_sound.flags_b0&&word(raw+0x2f4)==0x201&&
        word(raw+0x54c)==0x40400000&&word(raw+0x548)==0x00640064&&!word(raw+0x160c)&&
        !word(init->heat+4)&&(uint16_t)word(bindings->entry.save.bytes+0x1c)==score_after&&
        !memcmp(&random_before_damage,&init->random,sizeof(random_before_damage))&&
        probe.sounds==3&&probe.successful_sounds==1);
    }
  }
  if(kind==0x3f){
    gh_game_mt expected=random_before_damage;uint32_t draw;
    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    const uint32_t reaction=0x301u|((3u+draw%3u)<<24);
    const uint32_t stagger=word(raw+0x5f4),delay=word(raw+0x5f8);
    memset(raw+0x1620,0,4);
    for(unsigned retry=0;retry<2;++retry){
      CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
        word(raw+0x2f4)==reaction&&word(raw+0x5f4)==stagger+100&&word(raw+0x5f8)==delay+150&&
        !memcmp(&expected,&init->random,sizeof(expected))&&word(raw+0x160c)==retained&&
        probe.sounds==2&&probe.successful_sounds==1);
    }
    init->random=saved_random;
  }else if(timed_md2){
    memset(raw+0x1620,0,4);
    CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
      !abort_sound.flags_ac&&!abort_sound.flags_b0&&!word(raw+0x160c)&&
      word(raw+0x548)==(expected_hp<<16|100u)&&probe.sounds==2&&probe.successful_sounds==1);
    printf("PASS MD2 stamp%u timed %02X, score -160, no residual, 27 refusals and sound retry\n",stamp,kind);
  }else if(arena_f6_md2&&kind==0x3c){
    /* 41BB04 ->109FAC adds 40 stagger, with no retained power or MT.
     * Verify the real abort/selector and an idempotent solid retry. */
    memset(raw+0x1620,0,4);
    for(unsigned retry=0;retry<2;++retry){
      CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
        frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
        !abort_sound.flags_ac&&!abort_sound.flags_b0&&word(raw+0x2f4)==0x101&&
        word(raw+0x5f4)==40&&word(raw+0x5f8)==150&&!word(raw+0x160c)&&
        word(raw+0x548)==(expected_hp<<16|100u)&&word(init->heat+4)==heat_after&&
        (uint16_t)word(bindings->entry.save.bytes+0x1c)==score_after&&
        !memcmp(&random_before_damage,&init->random,sizeof(random_before_damage))&&
        probe.sounds==2&&probe.successful_sounds==1);
    }
    printf("PASS R103 MD2 stamp%u 3C/F6 unsplit, 27 refusals and solid retry\n",stamp);
  }else if(arena_md2){
    /* Resume after the deliberate stop-handle pause. Run the real zero-handle
     * abort and 109F80 living selector, stopping before the solid update. */
    memset(raw+0x1620,0,4);
    CHECK(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x1351d8&&frame.damage_stage==7&&frame.stage==11&&
      !abort_sound.flags_ac&&!abort_sound.flags_b0&&
      word(raw+0x2f4)==(kind==0x42?0x02000301u:0x301u)&&
      word(raw+0x160c)==retained&&word(raw+0x548)==(expected_hp<<16|100u)&&
      probe.sounds==2&&probe.successful_sounds==1);
    /* The fall's two 11ADD8 samples latch, then settle the retained power.
     * No attacker or Take binding is required by this original suffix. */
    pb.enemies=NULL;pb.take_object=NULL;pb.model=NULL;
    /* This fixture's 0.6 and 0.75 multipliers, rounded to nearest. */
    const unsigned loss=(retained*9u+10u)/20u;
    for(unsigned sample=0;sample<3;++sample){
      memcpy(raw+0x3ac,&(uint16_t){sample?0:0x20},2);
      gh_game_player_frame fall={.b=pb,.bound=1,.stage=15,.state_entry=0x11add8,.hurt_phase=12};
      (void)gh_game_player_frame_00108ab0(&fall,&pb);
      CHECK(fall.hurt_phase==13&&word(raw+0x15b0)==!sample&&word(raw+0x160c)==(sample?0:retained)&&
        (word(raw+0x548)>>16)==(sample?expected_hp-loss:expected_hp)&&
        (uint16_t)word(bindings->entry.save.bytes+0x1c)==score_after&&
        !memcmp(&random_before_damage,&init->random,sizeof(random_before_damage))&&probe.sounds==2);
    }
    printf("PASS R103 MD2 stamp%u %02X/%X 27 rejects, ELF fall v%u, residual%u settled once HP%u->%u\n",
      stamp,kind,cue,kind==0x42?2u:0u,retained,expected_hp,expected_hp-loss);
  }
  if(held_combo){
    /* Complete the weapon cue once, then the actual abort and original 3A/3B
     * selector. Retries after HP commitment do not re-read the sender. */
    memset(raw+0x1620,0,4);memcpy(p+0x76c,&(uint32_t){0},4);
    const uint32_t reaction=expected_hp?(kind==0x3b?0x301u:0x101u):(kind==0x3b?0x102u:2u);
    for(unsigned retry=0;retry<2;retry++)
      CHECK(gh_game_player_frame_00108ab0(&frame, &pb) == GH_PLAYER_FRAME_UNSUPPORTED &&
            frame.frontier == 0x1351d8 && frame.damage_stage == 7 && frame.stage == 11 &&
            word(raw + 0x2f4) == reaction && word(raw + 0x548) == (expected_hp << 16 | 100u) &&
            !word(raw + 0x160c) && (uint16_t)word(bindings->entry.save.bytes + 0x1c) == score_after &&
            word(init->heat + 4) == heat_after && probe.sounds == (md4_combo ? 4u : 2u) &&
            probe.successful_sounds == (md4_combo ? 2u : 1u) &&
            !memcmp(&random_before_damage, &init->random, sizeof(random_before_damage)));
  }
  if(deflect){
    /* Bounded PL00 suffix: real ELF dispatch, then CORECF must precede the
     * still-unavailable player-motion binding. No full animation is claimed. */
    const gh_game_mt before_reaction=init->random;const uint32_t original_room=bindings->entry.work->room;
    static const uint32_t rooms[]={0x100,0x102,0x103,0x200};
    pb.auxiliary_bindings_known=1;memset(raw+0x6a0,0,4);
    for(unsigned r=0;r<sizeof(rooms)/sizeof(*rooms);++r){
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
    if(equipped)CHECK(!check_attached_deflect_choice(enemy,&player.view,attachment,elf,elf_size));
    printf("PASS live registered %s Give49/0->typed collision Take, HP/Heat/score/MT unchanged,%u admission rejects; PL00 ELF01/02->CORECF->motion binding in4 rooms with no repeated sound on retry\n",attach363?"attached MD4":attach361?"attached MD1":md0_deflect?"R103 MD0":md1_deflect?"R103 MD1":arena_deflect?"R103 MD2":md2_deflect?"EM0A MD2":"EM03 default",checks);
  }
  CHECK(!gh_hitarea_object_clear_shapes_001fd580(&take, &present, &pc));
  CHECK(!gh_hitarea_object_release_empty_001fe278(&take, &pc));
  CHECK(!gh_hitarea_forget_actor_native(init, &player.view));
  if(attach361){
    CHECK(!gh_enemy_timers_release_native(&enemy->timers));
    enemy->timers=original_timers;
  }
  if (held_combo) {
    CHECK(damage.effects == 1 && probe.authenticated == 2 &&
          probe.secondary_rejected == (md4_combo ? 2u : 0u));
    CHECK(!receiver_model.motion_owner && !gh_actor_model_release(&receiver_model));
    free(receiver_data);
  }
  if(deflect||held_combo)enemy->motion.motion=saved_motion;
  if(held_combo){enemy->entry.request=entry_request_before;bindings->entry.work->room=entry_room_before;}
  memcpy(p, saved, actor->view.size);
  free(saved);
  memcpy(init->heat, old_heat, sizeof(old_heat));
  memcpy(bindings->entry.save.bytes, old_save, sizeof(old_save));
  init->continue_count = old_continue;
  if(arena_md2||held_combo)init->random=saved_random;
  if(deflect||arena_md2||held_combo){
    for(unsigned i=0;i<64;++i)if(init->enemy_actors[i])memcpy(((gh_game_title_player *)init->enemy_actors[i])->view.bytes+0x54c,&saved_cooldown[i],4);
    memcpy((uint8_t*)bindings->entry.work+0xac,&saved_ac,4);memcpy((uint8_t*)bindings->entry.work+0xb0,&saved_b0,4);memcpy((uint8_t*)bindings->entry.work+0x210,&saved_clock,4);
  }
  printf("PASS registered player Take stamp%u kind%02X real Give%u -> Take%u HP%u->%u once; retained source and rejection/retry checks\n",stamp,kind,give_power,take_power,initial_hp,expected_hp);
  if(split)printf("SPLIT_TAKE kind%X immediate%u retained%u CORE%X score900->580 single-successful-sound\n",kind,take_power-retained,retained,probe.program);
  return 0;
}

static int verify_registered_unarmed_take(gh_enemy_ems *owner,
                                    const gh_enemy_actor_bindings *bindings,
                                    const uint8_t *elf, size_t elf_size, unsigned stamp, unsigned profile,
                                    unsigned give_power, unsigned kind, uint32_t bank, uint16_t cue, uint32_t scale,
                                    unsigned take_power, unsigned expected_hp) {
  return verify_registered_player_take(owner,bindings,elf,elf_size,stamp,profile,give_power,
      kind,bank,cue,scale,take_power,expected_hp,0,NULL);
}
