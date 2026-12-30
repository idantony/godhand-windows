#include "game_cloth_runtime.h"
#include "frame_state.h"
/* Actual R802 EMS keeps its constructor/model/resource for the public Move. */
static void verify_r802_update(gh_enemy_actor *actor, const gh_enemy_actor_bindings *b,
                               const gh_bundle *bundle, gh_room_state *room, const uint8_t *elf,
                               size_t elf_bytes, const gh_effect_release_bindings *release, gh_disc **probe)
{
  const unsigned target = 0x802;
  gh_game_init_state *init = b->entry.init;
  gh_game_title_player *object = &actor->entry.object;
  uint8_t *p = object->view.bytes;
  gh_actor_motion *motion = &actor->motion.motion;
  const uint8_t *resource = actor->entry.resource.bytes;
  const unsigned runtime = word(p + 0x564);
  const gh_enemy_request request = actor->entry.request;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, b->entry.pools, b->entry.work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  put(player.view.bytes + 0x574, 2);
  float xyz[3];
  memcpy(xyz, object->view.alias_f0, 12);
  xyz[2] += 32;
  memcpy(player.view.alias_f0, xyz, 12);
  memcpy(player.view.bytes + 0x630, xyz, 12);
  gh_bundle_entry pfd = {0};
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager areas = {0};
  gh_bundle_error pfd_status = gh_bundle_find(bundle, "PFD", 0, &pfd);
  C((!pfd_status || pfd_status == GH_BUNDLE_NOT_FOUND) &&
    !gh_scene_nearcheck_bind_0031c1d0(&nav, pfd.bytes ? &pfd : NULL) &&
    !gh_scene_at_initialize_units_002c0f90(&areas, bundle, b->entry.room_heap, target, 1));
  gh_game_pl_camera camera = {0};
  gh_game_camera *prior = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  memcpy(camera.fields + 0x200, object->view.alias_f0, 12);
  memcpy(camera.fields + 0x210, xyz, 12);
  gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};

  const gh_game_mt before_move = init->random;
  const gh_actor_motion valid_motion = *motion;
  for (unsigned bad = 0; bad < 3; ++bad) {
    if (!bad)
      motion->b.borrowed_resource_handle = 1;
    if (bad == 1)
      actor->entry.request.flags ^= 1;
    const uint64_t generation = actor->entry.resource.source.generation;
    if (bad == 2)
      actor->entry.resource.source.generation++;
    gh_enemy202_move refused = {.stage = 10,
                                .pending_ai_pc = request.appearance == 6 ? 0x210ee8 : 0x20fbb8};
    const gh_actor_motion_status status =
        gh_enemy202_move_00208be0(&refused, actor, &player.view, elf, elf_bytes);
    C(status == GH_ACTOR_MOTION_UNSUPPORTED && !refused.substate67_motion.active &&
      !memcmp(&before_move, &init->random, sizeof(before_move)));
    *motion = valid_motion;
    actor->entry.request = request;
    actor->entry.resource.source.generation = generation;
  }
  uint8_t saved_rates[16];
  memcpy(saved_rates, (const uint8_t *)b->entry.work + 0x55c, sizeof(saved_rates));
  C(!gh_frame_rate_policy(b->entry.work));
  gh_cloth_templates templates = {0};
  gh_cloth_runtime_globals globals = {0};
  gh_player_shared_vector pivot = {0};
  C(!gh_cloth_templates_from_elf(&templates, elf, elf_bytes) &&
    !gh_cloth_templates_initialize_00100fb8(&templates, 1, 0xffff) &&
    !gh_cloth_runtime_from_elf(&globals, elf, elf_bytes) &&
    !gh_cloth_runtime_initialize_00107de0(&globals, 1, 0xffff) &&
    !gh_player_shared_vector_from_elf(&pivot, elf, elf_bytes));
  const gh_cloth_step_bindings cloth = {.templates = &templates,
                                        .globals = &globals,
                                        .random = &init->random,
                                        .actors = b->actors,
                                        .matrix_policy = GH_STATIC_BINARY32_REFERENCE,
                                        .random_policy = GH_FRAME_CHOP_REFERENCE};
  gh_game_mt expected = before_move;
  if (actor->tail.springs_ready) {
    uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
  }
  gh_enemy202_move move = {0};
  C(!gh_enemy204_move_bind_springs(&move, &cloth, &pivot) &&
    !gh_enemy202_move_bind_navigation(&move, &nav) &&
    !gh_enemy202_move_bind_scene_jump(&move, &areas, bundle) &&
    !gh_enemy202_move_bind_opacity(&move, &opacity) && !gh_enemy202_move_bind_room_state(&move, room));
  const gh_actor_motion_status status =
      gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
  if (status)
    fprintf(stderr, "R802 firstMove stamp%u runtime%X app%u status%d pc%X stage%u C1%X\n",
            request.entry_number, runtime, request.appearance, status, move.frontier, move.substate67_stage,
            word(p + 0x2f4));
  const unsigned row = (request.flags & 255u) == 0x40           ? 0x44c
                       : (runtime == 0x242 || runtime == 0x243) ? 0x35cc
                       : (runtime == 0x225 || runtime == 0x24d) ? 0x3c88
                                                                : 0x98;
  C(!status && move.original_returned && p[0x2f6] == 1 && !p[0x2f7] &&
    motion->motion.offset == word(resource + row) && motion->sequence_offset == word(resource + row + 4) &&
    motion->original_call.complete && motion->original_call.release_previous &&
    !motion->original_call.start_frame_bits && !motion->original_call.blend_frames &&
    !motion->original_call.flags && !memcmp(&expected, &init->random, sizeof(expected)));
#ifdef GH_TEST_R402_MELEE
  if (*probe && runtime == 0x23a && row == 0x98) {
    verify_default_melee_audio(*probe, actor, &player.view, elf, elf_bytes, 0);
    verify_default_melee_audio(*probe, actor, &player.view, elf, elf_bytes, 1);
    *probe = NULL;
  }
#else
  (void)probe;
#endif
  if ((request.flags & 255u) == 0x40) {
    gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&actor->timers);
    C(held && held->weapon && held->weapon->kind == 0x379 && held->attach_stage == 5 &&
      gh_registered_equipment_owner(&actor->entry, held, 0x379) &&
      held->model.external_parent_index == 16 && field(p + 0x5a8) > 0);
    const gh_game_mt before_child = init->random;
    const gh_enemy_weapon_init valid = *held;
    const gh_object_view source = held->weapon->resource;
    for (unsigned bad = 0; bad < 3; ++bad) {
      const uint64_t parent_generation = actor->entry.resource.source.generation;
      gh_actor_model copied = *held->parent_model;
      if (bad == 0)
        held->weapon->resource.source.generation++;
      if (bad == 1)
        actor->entry.resource.source.generation++;
      if (bad == 2)
        held->parent_model = &copied;
      uint8_t bytes[0x790];
      C(held->weapon->object.view.size == sizeof(bytes));
      memcpy(bytes, held->weapon->object.view.bytes, sizeof(bytes));
      gh_enemy_other_move denied = {0};
      C(gh_enemy363_move_001c9860(&denied, held, stage2_release_weapon_effect, (void *)release) ==
            GH_ACTOR_MOTION_UNSUPPORTED &&
        denied.frontier == 0x1c9a50 && !denied.original_returned &&
        !memcmp(bytes, held->weapon->object.view.bytes, sizeof(bytes)) &&
        !memcmp(&before_child, &init->random, sizeof(before_child)));
      held->weapon->resource = source;
      actor->entry.resource.source.generation = parent_generation;
      *held = valid;
    }
    for (unsigned frame = 0; frame < 40; ++frame) {
      gh_enemy_other_move child = {0};
      const gh_actor_motion_status status =
          gh_enemy363_move_001c9860(&child, held, stage2_release_weapon_effect, (void *)release);
      if (status)
        fprintf(stderr, "R802379 frame%u status%d pc%X stage%u\n", frame, status, child.frontier,
                child.stage);
      C(!status && child.original_returned && field(held->weapon->object.view.bytes + 0x5a8) > 0 &&
        held->model.external_owner == held && held->model.external_parent == held->parent_model &&
        held->model.external_parent_index == 16 &&
        !memcmp(&before_child, &init->random, sizeof(before_child)));
    }
  }
  memcpy((uint8_t *)b->entry.work + 0x55c, saved_rates, sizeof(saved_rates));
  init->active_camera = prior;
  C(!gh_scene_at_units_release(&areas));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
}
