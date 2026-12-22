#include "game_cloth_runtime.h"
#include "frame_state.h"
/* Actual R802 EMS keeps its constructor/model/resource for the public Move. */
static void verify_mixed_update(gh_enemy_actor *actor, const gh_enemy_actor_bindings *b,
                                const gh_bundle *bundle, gh_room_state *room, const uint8_t *elf,
                                size_t elf_bytes, const gh_effect_release_bindings *release)
{
  const unsigned target = b->entry.work->room;
  (void)release;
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

  const int leaving_wait =
      request.appearance != 7 && ((word(p + 0x16d0) & 0x20000000u) || field(p + 0x16c0) > 0);
  if (leaving_wait) {
    /* Choose a real MT seed whose original wait-exit draw naturally selects6B.
    * Keep authored EMS flags, HP, C1 and source pose unchanged. */
    unsigned found = 0;
    for (unsigned seed = 1; seed <= 32 && !found; seed++) {
      gh_game_mt candidate, probe;
      uint32_t draw;
      gh_game_mt_seed_0030f2b0(&candidate, seed);
      probe = candidate;
      C(!gh_game_mt_next_0030f348(&probe, &draw));
      if (draw & 1u) {
        init->random = candidate;
        found = 1;
      }
    }
    C(found);
  }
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
                                .pending_ai_pc = request.appearance == 7 ? 0x227bb0 : 0x20fbb8};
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
  if (leaving_wait) {
    uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected, &draw) && (draw & 1u));
  }
  if (actor->tail.springs_ready) {
    uint32_t draw;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
    if (target == 0x603) {
      C(word(p + 0x183c) == 0x500);
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    }
  }
  gh_enemy202_move move = {0};
  C(!gh_enemy204_move_bind_springs(&move, &cloth, &pivot) &&
    !gh_enemy202_move_bind_navigation(&move, &nav) &&
    !gh_enemy202_move_bind_scene_jump(&move, &areas, bundle) &&
    !gh_enemy202_move_bind_opacity(&move, &opacity) && !gh_enemy202_move_bind_room_state(&move, room));
  const gh_actor_motion_status status =
      gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
  if (status)
    fprintf(stderr, "mixed firstMove stamp%u runtime%X app%u status%d pc%X stage%u C1%X\n",
            request.entry_number, runtime, request.appearance, status, move.frontier, move.substate67_stage,
            word(p + 0x2f4));
  const unsigned row = target == 0x603                        ? 0xcf8
                       : request.appearance == 7              ? 0x1eac
                       : runtime == 0x20e                     ? 0x828
                       : runtime == 0x207                     ? 0x1560
                       : runtime == 0x21d || runtime == 0x22e ? 0x10a8
                                                              : 0x648;
  const unsigned seq = (runtime == 0x213 || runtime == 0x217) && !request.appearance ? 0x9c : row + 4;
  fprintf(
      stderr,
      "MIXED MOVE R%X stamp%u dep%X status%d returned%u phase%u variant%u mot%zx/%X seq%zx/%X call %u/%u/%X/%u/%u RNG%u/%u\n",
      target, request.entry_number, runtime, status, move.original_returned, p[0x2f6], p[0x2f7],
      motion->motion.offset, word(resource + row), motion->sequence_offset, word(resource + seq),
      motion->original_call.complete, motion->original_call.release_previous,
      motion->original_call.start_frame_bits, motion->original_call.blend_frames,
      motion->original_call.flags, init->random.index, expected.index);
  C(!status && move.original_returned && p[0x2f6] == (leaving_wait ? 0u : 1u) && !p[0x2f7] &&
    (!leaving_wait || word(p + 0x2f4) == 0x6b00) && motion->motion.offset == word(resource + row) &&
    motion->sequence_offset == word(resource + seq) && motion->original_call.complete &&
    motion->original_call.release_previous && !motion->original_call.start_frame_bits &&
    !motion->original_call.blend_frames && !motion->original_call.flags &&
    !memcmp(&expected, &init->random, sizeof(expected)));
  memcpy((uint8_t *)b->entry.work + 0x55c, saved_rates, sizeof(saved_rates));
  init->active_camera = prior;
  C(!gh_scene_at_units_release(&areas));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
}
