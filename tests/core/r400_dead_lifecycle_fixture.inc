#include "game_enemy_r400_dead_retire.h"
/* The published Take seam has separate coverage. Here a real R400 EMS
 * actor receives that packet, executes native death/SEQ/FX and manager
 * removal, then frees its backing while real world-space dust survives.
 * Sound is an isolated consumer probe; actual8/9 PCM is tested separately. */
static gh_enemy_actor *r400_life_enemy;
static gh_enemy_ems *r400_life_owner;
static gh_se_voice_engine *r400_life_voices;
static gh_effects_frame_globals r400_life_globals;
static gh_game_scene_aux r400_life_profile;
static gh_effects_frame_bindings r400_life_update;
static uint32_t r400_life_clock_value;
static gh_title_player_view r400_life_listener;
static uint8_t r400_life_listener_bytes[GH_TITLE_PLAYER_BYTES];
static unsigned r400_life_manager_calls, r400_life_sounds, r400_life_slots[64], r400_life_count;
static uint32_t r400_life_serials[64];
static int r400_life_foreign_reuse;
static uint32_t r400_life_initial_esp[1024];
static gh_object_view r400_life_resource;
static uint32_t r400_life_bank58_refs, r400_life_bank72_refs;
static const uint8_t *r400_life_bank58, *r400_life_bank72;
static uint32_t r400_life_clock(void *opaque)
{
  (void)opaque;
  return r400_life_clock_value++;
}
static gh_actor_motion_status r400_life_sound(void *opaque, const gh_motion_sound_request *q,
                                              uint32_t *handle, uint32_t *pc)
{
  (void)opaque;
  *handle = 0;
  *pc = 0;
  C(q && q->model == &r400_life_enemy->entry.initialize.model.model);
  if (q->bank == 1)
    C(q->program == 8 && gh_enemy_r400_death_sound_request(q->model, q));
  else {
    gh_sequence_sound_proof proof = {0};
    C(!q->bank && q->program == 0xb4 && gh_actor_motion_sequence_sound_proof(q, &proof) &&
      proof.source_program == 0xb4);
  }
  r400_life_sounds++;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r400_life_remove(void *opaque, const gh_enemy_actor *enemy, uint32_t *pc)
{
  (void)opaque;
  C(enemy == r400_life_enemy && gh_r400_dead_retirement_owner(enemy));
  gh_enemy_actor *a = r400_life_enemy;
  uint8_t *p = a->entry.object.view.bytes;
  gh_game_init_state *init = a->entry.b.init;
  const uint64_t generation = a->entry.resource.source.generation;
  const uint32_t state = word(p + 0x2f4), power = word(p + 0x17b4), saved = word(p + 0x17ac),
                 sample = word(p + 0x430);
  const unsigned md = a->entry.initialize.model.occurrence;
  const gh_game_mt mt = init->random;
  for (unsigned bad = 0; bad < 6; bad++) {
    if (!bad)
      a->entry.resource.source.generation++;
    if (bad == 1)
      put(p + 0x2f4, 0x10002);
    if (bad == 2)
      put(p + 0x17b4, 4);
    if (bad == 3)
      put(p + 0x17ac, 0);
    if (bad == 4)
      put(p + 0x430, 0);
    if (bad == 5)
      a->entry.initialize.model.occurrence ^= 1;
    gh_enemy_manager_remove no = {0};
    int removed = 0;
    uint32_t denied = 0;
    C(!gh_r400_dead_retirement_owner(a) &&
      gh_enemy_ems_remove_00290770(r400_life_owner, &no, a->entry.handle, r400_life_voices, &removed,
                                   &denied) == GH_ACTOR_MOTION_UNSUPPORTED &&
      denied == 0x2956f0 && !removed && !no.stage && a->entry.published &&
      init->enemy_actors[a->entry.slot] == &a->entry.object && a->hitareas.created[0] &&
      !memcmp(&mt, &init->random, sizeof(mt)));
    a->entry.resource.source.generation = generation;
    put(p + 0x2f4, state);
    put(p + 0x17b4, power);
    put(p + 0x17ac, saved);
    put(p + 0x430, sample);
    a->entry.initialize.model.occurrence = md;
  }
  gh_enemy_manager_remove yes = {0};
  int removed = 0;
  gh_actor_motion_status status =
      gh_enemy_ems_remove_00290770(r400_life_owner, &yes, a->entry.handle, r400_life_voices, &removed, pc);
  C(!status && removed && yes.stage == 2 && !a->entry.published && !init->enemy_actors[a->entry.slot] &&
    !a->hitareas.created[0] && !a->solids.unit &&
    gh_enemy_entry_model_has_marked_resource(&a->entry.initialize.model.model) &&
    !memcmp(&mt, &init->random, sizeof(mt)));
  gh_enemy_manager_remove retry = {0};
  removed = 1;
  C(!gh_enemy_ems_remove_00290770(r400_life_owner, &retry, a->entry.handle, r400_life_voices, &removed,
                                  pc) &&
    !removed && !memcmp(&mt, &init->random, sizeof(mt)));
  r400_life_manager_calls++;
  return GH_ACTOR_MOTION_OK;
}
static void r400_life_frame(void)
{
  gh_game_effects_frame f = {0};
  gh_effect_status status = gh_game_effects_frame_update_0030f228(&f, &r400_life_update);
  if (status)
    fprintf(stderr, "R400 LIFE FX pc%X stage%u status%u\n", f.frontier, f.stage, status);
  C(!status);
}
#ifdef GH_TEST_R400_DROP
#include "r400_fallback_drop_fixture.inc"
#endif
static void r400_life_prepare(gh_enemy_ems *owner, gh_enemy_actor *a, gh_title_player_view *player,
                              const gh_bundle *room, const gh_room_state *room_state,
                              gh_scene_nearcheck *nav, gh_scene_at_manager *at,
                              const gh_object_opacity_environment *opacity, const uint8_t *elf,
                              size_t elf_bytes)
{
  r400_life_enemy = a;
  r400_life_owner = owner;
  r400_life_manager_calls = r400_life_sounds = r400_life_count = r400_life_clock_value = 0;
  r400_life_foreign_reuse = 0;
  gh_game_init_state *init = a->entry.b.init;
  gh_boot_work *work = a->entry.b.work;
  uint8_t *p = a->entry.object.view.bytes;
  const gh_motion_sound_consumer sound = a->motion.motion.b.sound;
  void *sound_context = a->motion.motion.b.sound_context;
  const gh_motion_effect_consumer effect = a->motion.motion.b.effect;
  void *effect_context = a->motion.motion.b.context;
  const uint32_t flags = word((const uint8_t *)work + 0x5e4);
  put((uint8_t *)work + 0x5e4, flags & ~0x20000000u);
  a->motion.motion.b.sound = r400_life_sound;
  a->motion.motion.b.sound_context = NULL;
  gh_effect_create_bindings fx = {.storage = {.effects = a->entry.b.effects,
                                              .esp = a->entry.b.effects->esp_storage,
                                              .esp_bytes = a->entry.b.effects->esp_storage_bytes,
                                              .emitters = a->entry.b.effects->emitter_storage,
                                              .emitter_bytes = a->entry.b.effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = a->entry.b.effects},
                                  .work = work,
                                  .random = &init->random,
                                  .atan_coeff = a->b.atan_coeff};
  a->motion.motion.b.effect = stage2_release_weapon_effect;
  a->motion.motion.b.context = &fx.storage;
#ifdef GH_TEST_R400_DROP
  r400_drop_seeded=r400_drop_allow=0;r400_drop_tries=r400_drop_spawns=0;a->motion.motion.b.effect=r400_drop_release;
#endif
  r400_life_globals = (gh_effects_frame_globals){0};
  r400_life_profile = (gh_game_scene_aux){0};
  C(!gh_effects_frame_globals_from_elf(&r400_life_globals, elf, elf_bytes));
  C(player->size <= sizeof(r400_life_listener_bytes));
  r400_life_listener = *player;
  memcpy(r400_life_listener_bytes, player->bytes, player->size);
  r400_life_listener.bytes = r400_life_listener_bytes;
  r400_life_listener.alias_f0 =
      (r400_life_listener_bytes + ((const uint8_t *)player->alias_f0 - player->bytes));
  r400_life_update = (gh_effects_frame_bindings){.storage = fx.storage,
                                                 .work = work,
                                                 .init = init,
                                                 .current_player = &r400_life_listener,
                                                 .globals = &r400_life_globals,
                                                 .profile = &r400_life_profile,
                                                 .clock = r400_life_clock,
                                                 .atan_coeff = fx.atan_coeff,
                                                 .policy = GH_STATIC_BINARY32_REFERENCE,
                                                 .actors = a->b.actors};
  gh_audio_registry *audio = NULL;
  gh_se_mix mix;
  max_align_t output;
  C(!gh_audio_registry_create(&audio) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(audio, (gh_audio_output *)&output, &mix, &r400_life_voices));
  gh_game_mt predict;
  unsigned seed = 0;
  uint32_t draw = 0;
  for (; seed < 1000; seed++) {
    gh_game_mt_seed_0030f2b0(&predict, seed);
    C(!gh_game_mt_next_0030f348(&predict, &draw));
    if (!(draw & 1u))
      break;
  }
  C(seed < 1000);
  gh_game_mt_seed_0030f2b0(&init->random, seed);
  put(p + 0x2f4, 0x6b00);
  put(p + 0x54c, 0);
  gh_enemy202_move wake = {0};
  C(!gh_enemy202_move_bind_navigation(&wake, nav) && !gh_enemy202_move_bind_scene_jump(&wake, at, room) &&
    !gh_enemy202_move_bind_opacity(&wake, opacity) && !gh_enemy202_move_bind_impact(&wake, &fx) &&
    !gh_enemy202_move_bind_player_aux_698(&wake, NULL) &&
    !gh_enemy202_move_00208be0(&wake, a, player, elf, elf_bytes) && wake.original_returned &&
    wake.reaction_resource_offset == 0x13f0);
  /* Same component Take seam as r400_wait_give07_fixture; no fabricated
  * collision/ranged action is claimed by this cleanup regression. */
  memset(r400_life_initial_esp, 0, sizeof(r400_life_initial_esp));
  for (unsigned i = 0; i < 1024; i++) {
    gh_effect_esp_view v = {0};
    if (!gh_effect_create_esp_at(fx.storage.effects, i, &v))
      r400_life_initial_esp[i] = v.serial;
  }
  const uint16_t one = 1, kind = 0x100;
  memcpy(p + 0x54a, &one, 2);
  put(p + 0x54c, 0);
  put(player->bytes + 0x2f4, 0x10b00);
  put(player->bytes + 0x5fc, 0);
  memcpy(player->bytes + 0x2fe, &kind, 2);
  gh_hitarea_object *body = &a->hitareas.units[0];
  init->hitarea_native->last_hit_actors[body->index] = player;
  put(body->bytes + 0x40, 0);
  put(body->bytes + 0x44, 0x70064);
  put(body->bytes + 0x4c, 3);
  put(body->bytes + 0x60, 3);
  gh_enemy202_hit_call hit = {0};
  uint32_t pc = 0;
  C(!gh_enemy202_hit_0020a178(&hit, a, player, 1, &pc) && hit.reacted && word(p + 0x2f4) == 2 &&
    !r400_take_half(p + 0x54a));
  put(p + 0x16d0, word(p + 0x16d0) | 0x200u);
  init->enemies[0x53e] = 1;
  unsigned age = 0;
  for (; a->entry.published && age < 180; age++) {
    gh_enemy202_move move = {0};
    C(!gh_enemy202_move_bind_navigation(&move, nav) && !gh_enemy202_move_bind_scene_jump(&move, at, room) &&
      !gh_enemy202_move_bind_opacity(&move, opacity) && !gh_enemy202_move_bind_impact(&move, &fx) &&
      !gh_enemy202_move_bind_player_aux_698(&move, NULL) &&
      !gh_enemy202_move_bind_room_state(&move, room_state) &&
      !gh_enemy202_move_bind_death_release(&move, r400_life_remove, NULL));

#ifdef GH_TEST_R400_DROP
    r400_drop_active = &move;
    move.death_item_spawn = r400_drop_factory;
#endif
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, player, elf, elf_bytes);
#ifdef GH_TEST_R400_DROP
    if(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x30fa98){r400_drop_validate_pause(&move,a,player,elf,elf_bytes);status=GH_ACTOR_MOTION_OK;}
#endif
    if (status)
      fprintf(stderr, "R400 LIFE MOVE age%u pc%X stage%u death%u state%X\n", age, move.frontier, move.stage,
              move.death_phase, word(p + 0x2f4));
    C(!status && move.original_returned);
    if (a->entry.published)
      r400_life_frame();
  }
  C(age < 180 && r400_life_manager_calls == 1 && r400_life_sounds >= 2 && word(p + 0x2f4) == 0x40202u &&
    !init->enemies[0x53e]);
  a->motion.motion.b.sound = sound;
  a->motion.motion.b.sound_context = sound_context;
  a->motion.motion.b.effect = effect;
  a->motion.motion.b.context = effect_context;
  put((uint8_t *)work + 0x5e4, flags);
  gh_se_voice_destroy(r400_life_voices);
  r400_life_voices = NULL;
  gh_audio_registry_destroy(audio);
  /* Reuse the old slot with a genuine positioned58:10 emitter. Leave it
  * unadvanced until after dust retention; retire its emitter below. */
  gh_effect_create_call foreign = {0};
  uint32_t xyz[3];
  memcpy(xyz, a->entry.object.view.alias_f0, 12);
  C(!gh_effect_create_enemy_impact_begin_00306838(&foreign, xyz) &&
    !gh_game_effect_create_00306528(&foreign, &fx) && foreign.complete);
  for (unsigned i = 0; i < 1024; i++) {
    gh_effect_esp_view v = {0};
    if (gh_effect_create_esp_at(fx.storage.effects, i, &v) || v.actor != &a->entry.object.view)
      continue;
    gh_effect_emitter_view now = {0};
    if (!gh_effect_create_emitter_at(fx.storage.effects, v.emitter_slot, &now) &&
        now.serial != v.emitter_serial && word(now.payload + 0x18c) == 0x00100058u &&
        now.record.bytes != v.record.bytes)
      r400_life_foreign_reuse = 1;
  }
  C(r400_life_foreign_reuse);
  C(!gh_game_objects_find(a->entry.resource.source.owner, 0x210, &r400_life_resource) &&
    r400_life_resource.use_count > 1);
  for (unsigned i = 0; i < 64; i++) {
    const gh_effect_resource *r = a->entry.b.effects->resources + i;
    if (r->kind == 0x58) {
      r400_life_bank58_refs = r->references;
      r400_life_bank58 = r->tbl1.bytes;
    }
    if (r->kind == 0x72) {
      r400_life_bank72_refs = r->references;
      r400_life_bank72 = r->tbl1.bytes;
    }
  }
  C(r400_life_bank58 && r400_life_bank72 && r400_life_bank72_refs == 7);
  fprintf(
      stderr,
      "PASS real R400 native death/SEQ/FX %u Moves, manager mark+unlink and6 refusal gates; sharedEM10 refs%d bank72 refs%u\n",
      age, r400_life_resource.use_count, r400_life_bank72_refs);
}
static gh_object_step_status r400_life_destroy(void *opaque, const gh_object_trans_request *request,
                                               const gh_boot_work *work, uint32_t *pc)
{
  r206_ems_retire_context *context = opaque;
  gh_game_effects *effects = context->bindings.effects;
  gh_title_player_view *actor = &r400_life_enemy->entry.object.view;
  uint8_t *p = actor->bytes;
  int borrowed = 0;
  C(request->actor.bytes == p && !r400_life_enemy->entry.published && word(p + 0x2f4) == 0x40202u &&
    !gh_effect_create_actor_has_live_refs(effects, actor, &borrowed) && borrowed);
  /* This component fixture calls native Move directly. Represent only the
   * observed outer object-Move mark-consumption flags at this API seam;
   * the manager, pool registration, MD and source remain genuinely live. */
  const uint32_t original_flags = word(p + 0x250);
  put(p + 0x250, (original_flags & ~2u) | 0x210020u);
  C(gh_enemy_entry_model_has_r400_death_tail_resource(&r400_life_enemy->entry.initialize.model.model));
  gh_actor_model copied_model = r400_life_enemy->entry.initialize.model.model;
  C(!gh_enemy_entry_model_has_r400_death_tail_resource(&copied_model));
  const uint32_t old_flags = word(p + 0x250);
  const uint64_t old_generation = r400_life_enemy->entry.resource.source.generation;
  const unsigned old_md = r400_life_enemy->entry.initialize.model.occurrence;
  for (unsigned bad = 0; bad < 3; bad++) {
    if (!bad)
      put(p + 0x250, old_flags ^ 0x20u);
    if (bad == 1)
      r400_life_enemy->entry.resource.source.generation++;
    if (bad == 2)
      r400_life_enemy->entry.initialize.model.occurrence ^= 1u;
    C(!gh_enemy_entry_model_has_r400_death_tail_resource(&r400_life_enemy->entry.initialize.model.model));
    put(p + 0x250, old_flags);
    r400_life_enemy->entry.resource.source.generation = old_generation;
    r400_life_enemy->entry.initialize.model.occurrence = old_md;
  }
  put(p + 0x250, original_flags);
  const uint32_t state = word(p + 0x2f4), hp = word(p + 0x548), power = word(p + 0x17b4),
                 saved = word(p + 0x17ac), dep = word(p + 0x564);
  const gh_game_mt mt = r400_life_enemy->entry.b.init->random;
  for (unsigned bad = 0; bad < 5; bad++) {
    if (!bad)
      put(p + 0x2f4, 0x10002);
    if (bad == 1)
      put(p + 0x548, hp | 0x10000u);
    if (bad == 2)
      put(p + 0x17b4, 4);
    if (bad == 3)
      put(p + 0x17ac, 0);
    if (bad == 4)
      put(p + 0x564, 0x24c);
    C(!gh_effect_create_prepare_actor_retirement(effects, actor) &&
      !gh_effect_create_actor_has_live_refs(effects, actor, &borrowed) && borrowed &&
      !memcmp(&mt, &r400_life_enemy->entry.b.init->random, sizeof(mt)));
    put(p + 0x2f4, state);
    put(p + 0x548, hp);
    put(p + 0x17b4, power);
    put(p + 0x17ac, saved);
    put(p + 0x564, dep);
  }
  gh_title_player_view copy = *actor;
  C(!gh_effect_create_prepare_actor_retirement(effects, &copy) &&
    !gh_effect_create_actor_has_live_refs(effects, actor, &borrowed) && borrowed);
  uint8_t before[64][0x400];
  unsigned different_sources = 0;
  uint32_t first_serial = 0;
  for (unsigned i = 0; i < 1024; i++) {
    gh_effect_esp_view v = {0};
    if (gh_effect_create_esp_at(effects, i, &v) || v.actor != actor)
      continue;
    C(r400_life_count < 64 && v.type == 0x1a && v.selector == actor && v.parent_emitter == -1 &&
      v.previous == -1 && v.next == -1 && !v.parent_serial && !v.retired_actor.valid &&
      word(v.payload + 0x23a) == 0x20058u && word(v.payload + 0x10c) == UINT32_MAX &&
      v.target120_known_null && !word(v.payload + 0x120));
    if (!first_serial)
      first_serial = v.emitter_serial;
    else if (first_serial != v.emitter_serial)
      different_sources = 1;
    const unsigned j = r400_life_count++;
    r400_life_slots[j] = i;
    r400_life_serials[j] = v.serial;
    memcpy(before[j], v.payload, 0x400);
    put(v.payload + 0x120, 1);
  }
  C(r400_life_count && (different_sources || r400_life_foreign_reuse));
  C(!gh_effect_create_prepare_actor_retirement(effects, actor) &&
    !gh_effect_create_actor_has_live_refs(effects, actor, &borrowed) && borrowed);
  for (unsigned i = 0; i < r400_life_count; i++) {
    gh_effect_esp_view v = {0};
    C(!gh_effect_create_esp_at(effects, r400_life_slots[i], &v) && v.actor == actor &&
      !v.retired_actor.valid);
    put(v.payload + 0x120, 0);
  }
  const uint64_t generation = r400_life_enemy->entry.resource.source.generation;
  r400_life_enemy->entry.resource.source.generation++;
  C(!gh_effect_create_prepare_actor_retirement(effects, actor));
  r400_life_enemy->entry.resource.source.generation = generation;
  C(!gh_effect_create_actor_has_live_refs(effects, actor, &borrowed) && !borrowed &&
    !memcmp(&mt, &r400_life_enemy->entry.b.init->random, sizeof(mt)));
  for (unsigned i = 0; i < r400_life_count; i++) {
    gh_effect_esp_view v = {0};
    C(!gh_effect_create_esp_at(effects, r400_life_slots[i], &v) && v.serial == r400_life_serials[i] &&
      !v.actor && !v.selector && v.retired_actor.valid && v.retired_actor.flags == word(p + 0x250) &&
      !memcmp(before[i], v.payload, 0x400));
  }
  return r400_ems_destroy(opaque, request, work, pc);
}
static void r400_life_after_erase(gh_enemy_ems_live *live,unsigned death_row)
{
  gh_game_effects *effects = r400_life_update.storage.effects;
  gh_game_init_state *init = r400_life_update.init;
  const gh_game_mt mt = init->random;
  gh_object_view remaining = {0};
  C(!gh_game_objects_find(r400_life_resource.source.owner, 0x210, &remaining) &&
    remaining.use_count == r400_life_resource.use_count - 1 && remaining.use_count > 0 &&
    remaining.bytes == r400_life_resource.bytes &&
    remaining.file_extent == r400_life_resource.file_extent &&
    remaining.source.generation == r400_life_resource.source.generation);
  unsigned found = 0;
  for (unsigned i = 0; i < 64; i++) {
    const gh_effect_resource *r = effects->resources + i;
    if (r->kind == 0x58) {
      C(r->references == r400_life_bank58_refs && r->tbl1.bytes == r400_life_bank58);
      found++;
    }
    if (r->kind == 0x72) {
      C(r->references == r400_life_bank72_refs - 1 && r->references == 6 &&
        r->tbl1.bytes == r400_life_bank72);
      found++;
    }
  }
  C(found == 2);
  for (unsigned i = 0; i < 7; i++)
    if(i!=death_row)C(gh_enemy_entry_model_has_registered_resource(live[i].model));
  unsigned age = 0;
  for (; age < 160; age++) {
    gh_game_effects_frame frame = {.b = r400_life_update, .stage = 4, .bound = 1};
    frame.identity = &frame;
    gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &r400_life_update);
    if (status)
      fprintf(stderr, "R400 LIFE freed FX age%u pc%X stage%u\n", age, frame.frontier, frame.stage);
    C(!status);
    unsigned count = 0;
    for (unsigned i = 0; i < r400_life_count; i++) {
      gh_effect_esp_view v = {0};
      if (gh_effect_create_esp_at(effects, r400_life_slots[i], &v))
        continue;
      C(v.serial == r400_life_serials[i] && !v.actor && !v.selector && v.retired_actor.valid);
      count++;
    }
    if (!count)
      break;
  }
  C(age < 160 && !memcmp(&mt, &init->random, sizeof(mt)));
  r400_life_enemy = NULL;
  r400_life_owner = NULL;
  fprintf(
      stderr,
      "PASS real R400 mode3: retain%u dust after emitter reuse,6 pointer/state negatives, no payload/life/MT mutation, natural expiry%u after backing free; EM10 refs%d->%d and72 7->6, other6 models live/core58 unchanged\n",
      r400_life_count, age, r400_life_resource.use_count, remaining.use_count);
}

static void r400_life_finish_extra(void)
{
  /* The extra impact exercises slot reuse only. Its residual ESP06 belongs
  * to this test's effect context, not an enemy. Do not force-expire it. */
  unsigned age = 0;
  for (; age < 160; age++) {
    r400_life_frame();
    uint32_t emitters = 0;
    const uint8_t *em = r400_life_update.storage.emitters;
    for (unsigned i = 0; i < 8; i++)
      emitters |= word(em + 0x26000 + 4 * i);
    for (unsigned i = 0; i < 1024; i++) {
      gh_effect_esp_view v = {0};
      if (!gh_effect_create_esp_at(r400_life_update.storage.effects, i, &v) && v.type != 6)
        emitters = 1;
    }
    if (!emitters)
      break;
  }
  C(age < 160);
  unsigned residual = 0;
  for (unsigned i = 0; i < 1024; i++) {
    gh_effect_esp_view v = {0};
    if (gh_effect_create_esp_at(r400_life_update.storage.effects, i, &v))
      continue;
    C(v.type == 6 && !v.actor && !v.selector);
    residual++;
  }
  C(residual == 1);
  gh_effect_create_forget_on_owner_destroy(r400_life_update.storage.effects);
  fprintf(
      stderr,
      "PASS foreign58:10 reused emitter expires at%u; one actor-free ESP06 retained until explicit fixture-owner teardown\n",
      age);
}
