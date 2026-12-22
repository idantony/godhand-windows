static void verify_stage4_em0a(gh_disc *disc, const gh_enemy_actor_bindings *parent, uint16_t target)
{
  C(target == 0x405 || target == 0x408);
  size_t rn, en, cn, hn, an, xn, sn;
  uint8_t *rd = load(disc, target == 0x405 ? "st4/r405.dat" : "st4/r408.dat", &rn),
          *em = load(disc, "em/em0a.dat", &en), *core = load(disc, "etc/core.dat", &cn),
          *heavy = load(disc, "em/ema3.dat", &hn), *scenery = load(disc, "em/emad.dat", &an),
          *aux = load(disc, "em/em20.dat", &xn);
  uint8_t *shield = load(disc, "om/om66.dat", &sn);
  const uint64_t room_hash = hash(rd,rn), em_hash = hash(em,en), shield_hash = hash(shield,sn);
  gh_bundle bundle;
  gh_bundle_entry ems;
  C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems) &&
    ems.size == (target == 0x405 ? 896u : 512u) &&
    ems.bytes[4] == (target == 0x405 ? 13 : 7) && en == 4351616);
  gh_heap *heap = NULL;
  gh_room_pools pools = {0};
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init && !gh_heap_create(64 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &bundle, heap));
  gh_game_init_state_initialize(init);
  uint32_t pc = 0;
  C(!gh_hitarea_objects_construct_001fde00(init, &pc) && !gh_game_enemy_reset_00290230(init));
  gh_boot_work work = {.room = target, .phase569 = 2, .canonical_rate574 = 1};
  put((uint8_t *)&work + 0x5e4, 0x20000000);
  uint8_t saved[GH_CORE_SAVE_BYTES], scenario = 0, serial = 0, stop = 0;
  gh_core_save_view save = {saved, sizeof(saved)};
  C(!gh_core_save_system_init(save));
  gh_game_prepare prepare = {0};
  uint8_t state = 0;
  gh_room_state room = {0};
  gh_em_scene_placements placements = {.stop_flag = &stop};
  int loaded = 0;
  float init_rate = 1;
  C(!gh_game_init_002a5b18(init, &work, &state, &init_rate, save));
  work.canonical_rate574 = 1;
  C(!gh_game_prepare_002a5d40(&prepare, save, target, &state) &&
    !gh_room_state_select_002bebc8(&prepare, target, 0, &room) &&
    !gh_em_scene_load_native_00294b98(&placements, &room, &ems, &work, 0,
                                      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &loaded) &&
    loaded && room.active[8] == ems.bytes[4]);
  gh_stage_slots gs = {0}, rs = {0};
  gh_game_objects *global = NULL, *objects = NULL;
  int added = 0;
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &objects) &&
    !gh_stage_slots_reset(&gs, heap) && !gh_stage_slots_reset(&rs, heap));
  const unsigned kinds[] = {0x20a, 0x2a3, 0x2ad, 0x220};
  const uint8_t *data[] = {em, heavy, scenery, aux};
  const size_t sizes[] = {en, hn, an, xn};
  for (unsigned i = 0; i < 4; i++)
    C(!gh_game_objects_add_pinned_001fece0(objects, kinds[i], data[i], sizes[i], &added) && added &&
      !gh_game_objects_set_file_extent(objects, kinds[i], data[i], sizes[i]));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x366, shield, sn, &added) && added &&
    !gh_game_objects_set_file_extent(global, 0x366, shield, sn));
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  C(effects && esp && emit &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, cn, &bundle));
  gh_game_scene_tables actors = {0};
  C(!gh_scene_actors_0012e670(&actors, &bundle));
  gh_game_math_globals math = *parent->shapes.math;
  C(!gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_collision_pairs pairs = {0};
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  gh_enemy_actor_bindings b = *parent;
  uint32_t fog = 0;
  b.entry = (gh_enemy_entry_bindings){.init = init,
                                      .pools = &pools,
                                      .global_objects = global,
                                      .room_objects = objects,
                                      .work = &work,
                                      .room_heap = heap,
                                      .packet_heap = heap,
                                      .fog_rgb = &fog,
                                      .save = save,
                                      .scenario14 = &scenario,
                                      .factory_serial = &serial,
                                      .effects = effects,
                                      .policy = GH_STATIC_BINARY32_REFERENCE};
  b.actors = &actors;
  b.canonical_rate = &work.canonical_rate574;
  b.solids = &solids;
  b.default_heap = heap;
  b.shapes = (gh_hitarea_shape_bindings){&pairs, &math, GH_STATIC_BINARY32_REFERENCE};
  size_t elf_bytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(elf_bytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, elf_bytes));
  gh_enemy2a2_node_names names = {0};
  C(!gh_enemy2a2_node_names_from_elf(&names, elf, elf_bytes));
  C(word(elf + 0x28fe48 - 0xff000) == 0x03e00008u && !word(elf + 0x28fe4c - 0xff000));
  gh_collision_scroll_mutation scroll = {0};
  b.weapon_scroll = &scroll;
  gh_em_resource_bindings rb = {
      .em = &placements, .room = &room, .room_objects = objects, .work = &work, .scenario14 = &scenario};
  gh_em_resource_prefix prefix = {0};
  gh_enemy_ems_bindings eb = {.actor = b, .names_2a2 = &names};
  gh_enemy_ems *owner = NULL;
  int detail = 0;
  b.entry.boot_elf = elf;
  b.entry.boot_elf_bytes = elf_bytes;
  eb.effects_2ad = (gh_effect_create_bindings){.storage = {.effects = effects,
                                                           .esp = esp,
                                                           .esp_bytes = 0x100180,
                                                           .emitters = emit,
                                                           .emitter_bytes = 0x26060},
                                               .work = &work,
                                               .random = &init->random,
                                               .atan_coeff = b.atan_coeff};
  if (target == 0x405) {
    static const uint16_t dependencies[] = {0x249, 0x22e, 0x24e, 0x248, 0x24a, 0x249, 0x24e,
                                            0x24c, 0x248, 0x249, 0x24e, 0x22e, 0x24c};
    static const unsigned meshes[] = {4, 3, 4, 2, 0, 4, 4, 2, 2, 4, 4, 3, 2};
    for (unsigned i = 0; i < 13; ++i) {
      const uint8_t *row = room.active + 12 + 24 * i;
      if (i >= 8)
        C(!gh_enemy_set_data_flags_00295498(&room, row[19], word(row + 8) & 0x7fffffffu));
      gh_enemy_request req;
      int spawn;
      int16_t saved;
      C(!gh_enemy_request_from_room_00294ca0(&room, i, b.numeric_policy, &req, &spawn, &saved, &pc) &&
        spawn && !saved && req.entry_number == (i == 12 ? 13 : i) && req.appearance == (i < 8 ? 24 : 0) &&
        gh_enemy_stage4_is_cem00_entry(&req, target));
      gh_enemy_request wrong = req;
      wrong.dependency_flags ^= 1;
      C(!gh_enemy_stage4_is_cem00_entry(&wrong, target));
      wrong = req;
      wrong.entry_number = 12;
      C(!gh_enemy_stage4_is_cem00_entry(&wrong, target));
      gh_enemy_actor *a = calloc(1, sizeof(*a));
      gh_game_title_player *actor = NULL;
      C(a && !gh_enemy_actor_enter_002905d0(a, &b, &req, 0, 0, &actor) && actor && a->final.complete &&
        a->entry.initialize.model.occurrence == meshes[i] &&
        word(actor->view.bytes + 0x564) == dependencies[i] &&
        gh_enemy_timers_weapon_kind(&a->timers) == (i == 7 ? 0x366 : 0) &&
        a->motion.motion_offset == word(em + (i == 4 ? 0x98 : 0x10a8)));
      if (i < 8) {
        const unsigned motion = i == 4 ? 0x3f4 : 0x13f8;
        gh_actor_motion_call call = {0};
        uint32_t seek;
        float sample = (float)(7 - i);
        memcpy(&seek, &sample, 4);
        gh_actor_motion *m = &a->motion.motion;
        C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, word(em + motion),
                                                         word(em + motion + 4), seek, 0, 0, 1) &&
          !gh_actor_motion_call_step_002a8578(&call) && call.complete &&
          m->motion.offset == word(em + motion) && m->sequence_offset == word(em + motion + 4));
      }
      C(!gh_enemy_actor_shutdown_native(a) && !init->enemy_top && !init->enemy_last &&
        gh_collision_solid_units_empty(&solids) && !gh_collision_pair_shapes_have_live(&pairs));
      free(a);
    }
  } else {
    C(gh_em_resources_00294ca0(&prefix, &rb) == GH_PLACE_UNSUPPORTED && prefix.prefix_complete &&
      prefix.frontier == 0x2905d0);
    const gh_game_mt initial_rng = init->random;
    uint8_t inactive[5 * 24];
    memcpy(inactive, room.active + 12, sizeof(inactive));
    C(!gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail) && owner && !pc &&
      serial == 2 && prefix.spawn_cursor == 7 && prefix.stage == 9);
    gh_game_mt expected = initial_rng;
    unsigned draws = 0;
    uint32_t value;
    while (memcmp(&expected, &init->random, sizeof(expected)) && draws < 64) {
      C(!gh_game_mt_next_0030f348(&expected, &value));
      draws++;
    }
    C(draws == 12);
    const gh_game_mt stable = init->random;
    const size_t stable_used = gh_heap_used(heap);
    C(!gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail) && serial == 2 &&
      stable_used == gh_heap_used(heap) && !memcmp(&stable, &init->random, sizeof(stable)));
    gh_enemy_ems_live live[7] = {0};
    uint32_t handles[7] = {0};
    for (unsigned row = 5; row < 7; row++) {
      const uint8_t *r = room.active + 12 + 24 * row;
      gh_game_title_player *actor = NULL;
      C(!gh_enemy_manager_get_00290868(init, r[19], &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, handles + row) &&
        !gh_enemy_ems_live_at(owner, handles[row], live + row) && live[row].actor == actor);
      gh_enemy_actor *a = live[row].enemy202;
      const uint8_t *bytes = actor->view.bytes;
      const gh_enemy_request request = a->entry.request;
      const unsigned runtime = 0x21d;
      C(a && a->final.complete && request.object_kind == 0x20a && request.entry_number == row &&
        request.dependency_kind == 0x21d && !request.appearance && !request.flags &&
        !request.dependency_flags && gh_enemy_stage4_is_cem00_entry(&request, target) &&
        gh_enemy_entry_model_has_registered_resource(live[row].model) && word(bytes + 0x564) == runtime &&
        a->entry.initialize.model.occurrence == 3 && word(bytes + 0x548) == 148u * 0x10001u &&
        word(bytes + 0x2f4) == 0x100u && a->motion.motion_offset == word(em + 0x10a8) &&
        !gh_enemy_timers_weapon_kind(&a->timers));
      const gh_game_mt mt = init->random;
      const size_t used = gh_heap_used(heap);
      const uint8_t old_serial = serial;
      for (unsigned bad = 0; bad < 6; bad++) {
        gh_enemy_request wrong = request;
        const uint16_t wrong_room = bad == 5 ? 0x409 : target;
        if (!bad)
          wrong.appearance = 1;
        if (bad == 1)
          wrong.flags = 1;
        if (bad == 2)
          wrong.dependency_flags = 2;
        if (bad == 3)
          wrong.object_kind = 0x202;
        if (bad == 4)
          wrong.entry_number = 62;
        C(!gh_enemy_stage4_is_cem00_entry(&wrong, wrong_room));
        work.room = wrong_room;
        gh_enemy_entry refused = {0};
        int returned = 1;
        C(gh_enemy_entry_002905d0(&refused, &b.entry, &wrong, 0, 0, &returned) ==
              GH_ACTOR_MODEL_UNSUPPORTED &&
          !returned && !refused.published && !refused.object.allocation.pointer && serial == old_serial &&
          gh_heap_used(heap) == used && !memcmp(&mt, &init->random, sizeof(mt)));
        work.room = target;
      }
      if (row < 7) {
        gh_game_title_player player = {0};
        int present = 0;
        C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
        put(player.view.bytes + 0x548, 0x00640064);
        put(player.view.bytes + 0x574, 2);
        float xyz[3];
        memcpy(xyz, live[row].actor->view.alias_f0, 12);
        xyz[2] += 16;
        memcpy(player.view.alias_f0, xyz, 12);
        memcpy(player.view.bytes + 0x630, xyz, 12);
        gh_bundle_entry pfd;
        gh_scene_nearcheck nav = {0};
        gh_scene_at_manager at = {0};
        C(!gh_bundle_find(&bundle, "PFD", 0, &pfd) && !gh_scene_nearcheck_bind_0031c1d0(&nav, &pfd) &&
          !gh_scene_at_initialize_units_002c0f90(&at, &bundle, heap, target, 1));
        gh_game_pl_camera camera = {0};
        gh_game_camera *prior = init->active_camera;
        C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera,
                                                GH_CAMERA_NATIVE_BINARY32_REFERENCE));
        init->active_camera = camera.identity;
        memcpy(camera.fields + 0x200, live[row].actor->view.alias_f0, 12);
        memcpy(camera.fields + 0x210, xyz, 12);
        gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
        gh_enemy202_move move = {0};
        C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
          !gh_enemy202_move_bind_scene_jump(&move, &at, &bundle) &&
          !gh_enemy202_move_bind_opacity(&move, &opacity));
        if (row == 5) {
          put(live[row].actor->view.bytes + 0x1860, 1);
          gh_actor_motion_status denied = gh_enemy202_move_00208be0(&move, a, &player.view, elf, elf_bytes);
          if (denied != GH_ACTOR_MOTION_UNSUPPORTED || move.frontier != 0x2714e8)
            fprintf(stderr, "R408 spring negative status%d pc%X stage%u\n", denied, move.frontier,
                    move.stage);
          C(denied == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2714e8 && !move.original_returned);
          put(live[row].actor->view.bytes + 0x1860, 0);
        }
        gh_actor_motion_status moved = gh_enemy202_move_00208be0(&move, a, &player.view, elf, elf_bytes);
        if (moved)
          fprintf(stderr, "R408 firstMove row%u runtime%X pc%X status%d stage%u\n", row, runtime,
                  move.frontier, moved, move.stage);
        C(!moved && move.original_returned && bytes[0x2f6] == 1);
        init->active_camera = prior;
        C(!gh_scene_at_units_release(&at));
        gh_scene_nearcheck_release(&nav);
        C(!gh_game_title_player_release(&player));
      }
    }
    /* Drive the original manager remove -> mark -> Trans2 age -> mode3.
  * The inactive portion of the R408 placement page remains exactly as loaded. */
    gh_scene_dynamic_owner dynamic = {0};
    C(!gh_scene_dynamic_bind(&dynamic, &actors, heap));
    gh_audio_registry *registry;
    gh_se_mix mix;
    gh_se_voice_engine *voices;
    max_align_t unused_output;
    C(!gh_audio_registry_create(&registry) &&
      !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
      !gh_se_voice_create(registry, (gh_audio_output *)&unused_output, &mix, &voices));
    const gh_game_mt retire_rng = init->random;
    for (unsigned row = 5; row < 7; row++) {
      gh_enemy_manager_remove remove = {.r200_release_all = gh_enemy_room_releases_placements(work.room)};
      int removed = 0;
      C(!gh_enemy_ems_remove_00290770(owner, &remove, handles[row], voices, &removed, &pc) && removed);
      r206_ems_retire_context context = {.owner = owner,
                                         .bindings = {.effects = effects, .dynamic = &dynamic}};
      gh_game_object_step trans = {0};
      C(!gh_game_object_step_construct_002c53a8(&trans, init));
      const gh_object_move_bindings resolver = {r206_ems_resolve, r206_ems_unused_move, &context, elf,
                                                elf_bytes};
      const gh_object_trans_bindings destroy = {
          .invoke = r402_ems_destroy, .context = &context, .erase = r402_ems_erase};
      C(!gh_game_object_step_bind_live(&trans, &resolver) &&
        !gh_game_object_step_bind_trans(&trans, &destroy));
      int erased = 0;
      C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc) && !erased &&
        !context.invokes);
      C(!gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc) && !erased &&
        !context.invokes);
      if (row == 5) {
        C(!gh_actor_model_sound_borrow(live[row].model));
        C(gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc) ==
              GH_OBJSTEP_UNSUPPORTED &&
          pc == 0x1496c0 && !erased);
        C(!gh_actor_model_sound_return(live[row].model));
      }
      gh_object_step_status result =
          gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[row], &erased, &pc);
      if (result)
        fprintf(stderr, "R408 mode3 row%u status%d pc%X\n", row, result, pc);
      C(!result && erased && context.call.stage == 7 && context.erases == 1);
    }
    C(!gh_collision_pairs_step_002b9d58(&pairs, GH_STATIC_BINARY32_REFERENCE, &pc) &&
      !gh_collision_pairs_step_002b9d58(&pairs, GH_STATIC_BINARY32_REFERENCE, &pc) &&
      !memcmp(&retire_rng, &init->random, sizeof(retire_rng)) &&
      !memcmp(inactive, room.active + 12, sizeof(inactive)));
    gh_se_voice_destroy(voices);
    gh_audio_registry_destroy(registry);
    C(!gh_enemy_ems_release_native(&owner, &pc) && !owner && !init->enemy_top && !init->enemy_last &&
      gh_collision_solid_units_empty(&solids));
    C(!gh_scene_dynamic_release(&dynamic));
  }
  free(elf);
  C(!gh_collision_scroll_mutation_release(&scroll));
  gh_scene_ray_triangle_state_release(&actors);
  C(!gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs));
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(room_hash == hash(rd, rn) && em_hash == hash(em, en) && shield_hash == hash(shield, sn));
  free(init);
  free(effects);
  free(esp);
  free(emit);
  free(rd);
  free(em);
  free(core);
  free(heavy);
  free(scenery);
  free(aux);
  free(shield);
  puts(target == 0x405 ? "PASS R405 EM0A 13 real placements, exchanges, shield, staggered waits and 26 negative checks" :
      "PASS real R408 EMS7: two natural EM0A21D MD3 registered factories, twelve entry negatives, native firstMoves and manager/mode3 release, five inactive rows and DAT unchanged");
}
