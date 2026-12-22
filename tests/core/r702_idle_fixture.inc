/* Controlled 211C08 component states on each actual factory entry.
 * Real PFD/AT/camera and the full Move head/tail stay active. */
static void verify_r702_idle(gh_enemy_actor *actor, const gh_bundle *room, const gh_room_state *room_state,
                             const void *elf, size_t elf_bytes)
{
  gh_enemy_entry *e = &actor->entry;
  gh_actor_motion *motion = &actor->motion.motion;
  uint8_t *p = e->object.view.bytes;
  const size_t bytes = e->object.view.size;
  uint8_t *saved = malloc(bytes);
  C(saved);
  memcpy(saved, p, bytes);
  const gh_actor_motion original = *motion;
  const uint8_t attack_inhibit = e->b.init->enemies[0x5b5];
  e->b.init->enemies[0x5b5] = 1; /* Isolate the original idle/turn component from 262AA8. */
  const gh_game_mt random = e->b.init->random;
  const uint64_t generation = e->resource.source.generation;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, e->b.pools, e->b.work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  put(player.view.bytes + 0x574, 2);
  gh_bundle_entry pfd = {0};
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager areas = {0};
  const gh_bundle_error pfd_status = gh_bundle_find(room, "PFD", 0, &pfd);
  C((!pfd_status || pfd_status == GH_BUNDLE_NOT_FOUND) &&
    !gh_scene_nearcheck_bind_0031c1d0(&nav, pfd.bytes ? &pfd : NULL) &&
    !gh_scene_at_initialize_units_002c0f90(&areas, room, e->b.room_heap, e->b.work->room, 1));
  gh_game_pl_camera camera = {0};
  gh_game_camera *previous = e->b.init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &e->b.init->camera,
                                          GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  e->b.init->active_camera = camera.identity;
  gh_object_opacity_environment opacity = {e->b.init, &camera, &player.view, 1};
  const gh_effect_release_bindings release = {.effects = e->b.effects,
                                              .esp = e->b.effects->esp_storage,
                                              .emitters = e->b.effects->emitter_storage,
                                              .esp_bytes = e->b.effects->esp_storage_bytes,
                                              .emitter_bytes = e->b.effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = e->b.effects};
  for (unsigned trial = 0; trial < 4; trial++) {
    const unsigned vector = trial < 3 ? trial : 0;
    e->b.init->enemies[0x5b5] = trial == 3 ? 0 : 1;
    memcpy(p, saved, bytes);
    *motion = original;
    put(p + 0x2f4, vector ? 0x20000 : 0);
    put(p + 0x16c0, trial == 3 ? 0x42c80000u : 0);
    put(p + 0x16ec, 0);
    float xyz[3], yaw;
    memcpy(xyz, e->object.view.alias_f0, 12);
    memcpy(&yaw, p + 0x104, 4);
    const float angle = yaw + (vector == 1 ? 1.0f : vector == 2 ? -1.0f : 0);
    xyz[0] += sinf(angle) * 16.0f;
    xyz[2] += cosf(angle) * 16.0f;
    memcpy(player.view.alias_f0, xyz, 12);
    memcpy(player.view.bytes + 0x630, xyz, 12);
    memcpy(camera.fields + 0x200, e->object.view.alias_f0, 12);
    memcpy(camera.fields + 0x210, xyz, 12);
    const gh_actor_motion controlled = *motion;
    for (unsigned bad = 0; bad < 2; bad++) {
      if (!bad)
        motion->b.borrowed_resource_handle = 1;
      else
        e->resource.source.generation++;
      gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x211c08};
      const gh_actor_motion_status status =
          gh_enemy202_move_00208be0(&denied, actor, &player.view, elf, elf_bytes);
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && denied.frontier == 0x211c08 &&
        !denied.substate67_motion.active && !memcmp(&random, &e->b.init->random, sizeof(random)));
      *motion = controlled;
      e->resource.source.generation = generation;
    }
    motion->b.effect = stage2_release_weapon_effect;
    motion->b.context = (void *)&release;
    gh_enemy202_move move = {0};
    C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
      !gh_enemy202_move_bind_scene_jump(&move, &areas, room) &&
      !gh_enemy202_move_bind_opacity(&move, &opacity) &&
      !gh_enemy202_move_bind_room_state(&move, room_state));
    const unsigned runtime = word(p + 0x564), weapon = gh_enemy_timers_weapon_kind(&actor->timers);
    const int attached = weapon && weapon != 0x366;
    const int tall = runtime == 0x21a || runtime == 0x22c;
    const unsigned row = attached                                 ? (vector ? 0x454 : 0x44c)
                         : runtime == 0x209                       ? (vector ? 0x3420 : 0x3418)
                         : runtime == 0x210                       ? (!vector       ? 0xcf8
                                                                     : vector == 1 ? 0xd20
                                                                                   : 0xd18)
                         : (runtime == 0x206 || runtime == 0x224) ? (vector ? 0x1568 : 0x1560)
                         : (runtime == 0x225 || runtime == 0x24d)                       ? (vector ? 0x3c90 : 0x3c88)
                         : tall                                   ? (vector ? 0x10b0 : 0x10a8)
                                                                  : (vector ? 0xb0 : 0x98);
    const gh_actor_motion_status status =
        gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
    if (status)
      fprintf(stderr, "R%03X idle stamp%u dep%X weapon%X v%u e%d pc%X stage%u\n", e->b.work->room,
              e->request.entry_number, runtime, weapon, vector, status, move.frontier,
              move.substate67_stage);
    C(!status && move.original_returned && motion->motion.offset == word(e->resource.bytes + row) &&
      motion->sequence_offset == word(e->resource.bytes + row + 4) && motion->original_call.complete &&
      motion->original_call.release_previous && !motion->original_call.start_frame_bits &&
      motion->original_call.blend_frames == 10 && !motion->original_call.flags &&
      !memcmp(&random, &e->b.init->random, sizeof(random)));

    if (runtime == 0x209 && trial == 0) {
      /* Actual R702 stamp11 registration and real idle C1 supply the
       * three original2147D0 starts. Inhibit262AA8 via its existing manager
       * flag so the sidestep's own variant2 draw is independently checked. */
      uint8_t *step_saved = malloc(bytes);
      C(step_saved);
      memcpy(step_saved, p, bytes);
      const gh_actor_motion step_motion = *motion;
      for (unsigned variant = 0; variant < 3; variant++) {
        memcpy(p, step_saved, bytes);
        *motion = step_motion;
        e->b.init->random = random;
        put(p + 0x2f4, 0x900u | (variant << 24));
        const gh_actor_motion input = *motion;
        for (unsigned bad = 0; bad < 3; bad++) {
          if (!bad)
            motion->b.borrowed_resource_handle = 1;
          if (bad == 1)
            e->resource.source.generation++;
          if (bad == 2)
            motion->original_call.release_previous = 0;
          gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x2147d0};
          const gh_actor_motion_status failed =
              gh_enemy202_move_00208be0(&denied, actor, &player.view, elf, elf_bytes);
          C(failed == GH_ACTOR_MOTION_UNSUPPORTED && !denied.substate67_motion.active &&
            !memcmp(&random, &e->b.init->random, sizeof(random)));
          *motion = input;
          e->resource.source.generation = generation;
        }
        gh_game_mt expected_step = random;
        unsigned selected = variant;
        uint32_t draw = 0;
        if (variant == 2) {
          C(!gh_game_mt_next_0030f348(&expected_step, &draw));
          selected = draw & 1u;
        }
        gh_enemy202_move step = {0};
        C(!gh_enemy202_move_bind_navigation(&step, &nav) &&
          !gh_enemy202_move_bind_scene_jump(&step, &areas, room) &&
          !gh_enemy202_move_bind_opacity(&step, &opacity) &&
          !gh_enemy202_move_bind_room_state(&step, room_state));
        const gh_actor_motion_status moved =
            gh_enemy202_move_00208be0(&step, actor, &player.view, elf, elf_bytes);
        if (moved)
          fprintf(stderr, "R702 EM09 sidestep variant%u status%d pc%X stage%u\n", variant, moved,
                  step.frontier, step.substate67_stage);
        const unsigned selected_row = selected ? 0x343c : 0x3444;
        C(!moved && step.original_returned && word(p + 0x2f4) == (0x10900u | (variant << 24)) &&
          motion->motion.offset == word(e->resource.bytes + selected_row) &&
          motion->sequence_offset == word(e->resource.bytes + selected_row + 4) &&
          motion->original_call.complete && motion->original_call.release_previous &&
          !motion->original_call.start_frame_bits && motion->original_call.blend_frames == 10 &&
          !motion->original_call.flags &&
          !memcmp(&expected_step, &e->b.init->random, sizeof(expected_step)));
      }
      memcpy(p, step_saved, bytes);
      *motion = step_motion;
      e->b.init->random = random;
      free(step_saved);
    }
    if (trial == 3)
      C(word(p + 0x2f4) == 0x1300u);
  }
  e->b.init->enemies[0x5b5] = attack_inhibit;
  memcpy(p, saved, bytes);
  *motion = original;
  free(saved);
  C(!memcmp(&random, &e->b.init->random, sizeof(random)));
  e->b.init->active_camera = previous;
  C(!gh_scene_at_units_release(&areas));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
}
