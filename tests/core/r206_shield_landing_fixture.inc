#include "game_actor_motion_call.h"
#include "game_effects_frame.h"
static uint32_t r206_landing_test_clock(void *p)
{
  return (*(uint32_t *)p)++;
}
static gh_actor_motion_status r206_landing_test_release(void *opaque, const gh_title_player_view *actor,
                                                        int32_t kind, uint32_t mode, uint32_t *pc)
{
  unsigned slot = 0;
  return gh_game_effect_release_00306200(opaque, actor, kind, mode, pc, &slot) ? GH_ACTOR_MOTION_UNSUPPORTED
                                                                               : GH_ACTOR_MOTION_OK;
}
/* A component test of the original1114 C1 ->58:2 native producer.
 * The full wall query/airborne Move is exercised by the s188 replay. */
static void verify_r206_landing(gh_enemy_ems_live live[24], const gh_enemy_actor_bindings *b,
                                       const gh_bundle *room, const uint8_t *core, size_t core_bytes,
                                       const void *elf, size_t elf_bytes, unsigned stamp, uint32_t state, int early_door)
{
  gh_enemy_actor *enemy = NULL;
  for (unsigned i = 0; i < 24; i++)
    if (live[i].enemy202->entry.request.entry_number == stamp)
      enemy = live[i].enemy202;
  C(enemy && enemy->entry.request.dependency_kind == (stamp == 7 ? 0x21a : 0x201));
  const unsigned landing = stamp == 7 ? 0x1114 : 0x10c;
  gh_actor_model *model = &enemy->entry.initialize.model.model;
  gh_actor_motion *motion = &enemy->motion.motion;
  uint8_t *actor = model->root.bytes;
  const size_t bytes = model->root.size;
  uint8_t *saved = malloc(bytes);
  C(saved);
  memcpy(saved, actor, bytes);
  const gh_actor_motion original = *motion;
  const gh_game_mt random = b->entry.init->random;
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  C(effects && esp && emit &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, core_bytes, room));
  gh_game_effects *previous = enemy->entry.b.effects;
  enemy->entry.b.effects = effects;
  const gh_effect_release_bindings storage = {.effects = effects,
                                              .esp = esp,
                                              .emitters = emit,
                                              .esp_bytes = 0x100180,
                                              .emitter_bytes = 0x26060,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = effects};
  gh_actor_motion_bindings binding = motion->b;
  binding.effect = r206_landing_test_release;
  binding.context = (void *)&storage;
  put(actor + 0x2f4, state);
  actor[0x1650] = actor[0x17c3] = 0;
  put(actor + 0x6ec, 0);
  put(actor + 0x6f0, 0);
  gh_actor_motion_call call = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, motion, &binding, word(binding.resource + landing),
                                                   word(binding.resource + landing + 4), 0, 3, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&call) && call.complete &&
    gh_actor_motion_matches_enemy_call(&enemy->entry, motion, 0, 1, 0));
  const gh_effect_create_bindings producer = {.storage = storage,
                                              .work = b->entry.work,
                                              .random = &b->entry.init->random,
                                              .model = model,
                                              .atan_coeff = b->atan_coeff};
  gh_effect_create_call create = {0};
  C(!gh_effect_create_enemy_death_part0_00306900(&create, &enemy->entry.object.view, -1) &&
    !gh_game_effect_create_00306528(&create, &producer) && create.complete && create.count == 1);
  gh_effect_emitter_view view;
  C(!gh_effect_create_emitter_at(effects, create.slot, &view) &&
    gh_effect_stamp19_death_part_is_bound(&view));
  gh_effect_emitter_view wrong = view;
  wrong.serial++;
  C(!gh_effect_stamp19_death_part_is_bound(&wrong));
  const uint64_t generation = enemy->entry.resource.source.generation;
  enemy->entry.resource.source.generation++;
  C(!gh_effect_stamp19_death_part_is_bound(&view));
  enemy->entry.resource.source.generation = generation;
  /* A live resource is retained across the later C1/selector change. */
  motion->original_call.candidate_offset++;
  put(actor + 0x2f4, 0x1300);
  C(gh_effect_stamp19_death_part_is_bound(&view));
  gh_effects_frame_globals globals = {0};
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0;
  C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
  const gh_effects_frame_bindings frame_binding = {.storage = storage,
                                                   .work = b->entry.work,
                                                   .init = b->entry.init,
                                                   .globals = &globals,
                                                   .profile = &profile,
                                                   .clock = r206_landing_test_clock,
                                                   .clock_context = &clock,
                                                   .atan_coeff = b->atan_coeff,
                                                   .actors = b->actors,
                                                   .policy = GH_STATIC_BINARY32_REFERENCE};
  unsigned saw = 0;
  for (unsigned tick = 0; tick < 32; tick++) {
    gh_game_effects_frame frame = {0};
    const gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &frame_binding);
    if (status)
      fprintf(stderr, "R206 landing frame%u e%d pc%X\n", tick, status, frame.frontier);
    C(!status);
    for (unsigned slot = 0; slot < 1024; slot++) {
      gh_effect_esp_view sprite;
      if (gh_effect_create_esp_at(effects, slot, &sprite))
        continue;
      C(sprite.type == 0x1a && sprite.initialized && sprite.actor == &enemy->entry.object.view &&
        sprite.record.bytes == view.record.bytes);
      saw++;
    }
    if(early_door && saw)break;
  }
  C(saw);
  if (early_door) {
    /* Stop live 58:2 children between the landing and their natural expiry. */
    const gh_title_player_view *owner = &enemy->entry.object.view;
    unsigned cursor = 0;
    uint32_t frontier = 0;
    int held = 0;
    C(gh_effect_create_quiesce_actor_room_exit(effects, owner) == GH_EFFECT_ARGUMENT);
    put(actor + 0x250, word(actor + 0x250) | 0xe0000000u);
    C(gh_effect_create_quiesce_actor_room_exit(effects, owner) == GH_EFFECT_UNSUPPORTED);
    C(!gh_effect_create_actor_has_live_refs(effects, owner, &held) && held);
    C(!gh_game_effect_sweep_003062a8(&storage, &cursor, 0, -1, 0, &frontier) && !cursor);
    C(!gh_effect_create_quiesce_actor_room_exit(effects, owner));
    C(!gh_effect_create_actor_has_live_refs(effects, owner, &held) && !held);
    puts("PASS R206 paused landing dust releases only after room exit and child sweep");
  }
  gh_effect_create_forget_on_owner_destroy(effects);
  enemy->entry.b.effects = previous;
  free(effects);
  free(esp);
  free(emit);
  memcpy(actor, saved, bytes);
  *motion = original;
  b->entry.init->random = random;
  free(saved);
  puts(
      "PASS R206 real landing C1/58:2 native ESP1A movement, serial/generation negatives and retained C1 lifetime");
}
