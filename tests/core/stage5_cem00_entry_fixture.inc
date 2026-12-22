#include "r507_throw_wait_fixture.inc"

static void verify_stage5_cem00_entries(gh_disc *disc, const gh_enemy_actor_bindings *parent)
{
  unsigned total = 0;
  for (unsigned sample = 0; sample < 4; sample++) {
    const uint16_t target = sample == 0 ? 0x501 : sample == 1 ? 0x503 : sample == 2 ? 0x507 : 0x508;
    char path[24];
    snprintf(path, sizeof(path), "st%u/r%03x.dat", target >> 8, target);
    size_t rn, en, e9n, cn, bn, sn, c3n, c8n, e1n, c1n, e76n;
    uint8_t *rd = load(disc, path, &rn), *em = load(disc, "em/em0d.dat", &en),
            *em09 = load(disc, "em/em09.dat", &e9n), *core = load(disc, "etc/core.dat", &cn),
            *weapon_b7 = load(disc, "om/omb7.dat", &bn), *shield = load(disc, "om/om66.dat", &sn);
    uint8_t *em1e = load(disc, "em/em1e.dat", &e1n), *om361 = load(disc, "om/om61.dat", &c1n);
    uint8_t *om363 = load(disc, "om/om63.dat", &c3n), *om368 = load(disc, "om/om68.dat", &c8n);
    uint8_t *em76 = load(disc, "em/em76.dat", &e76n);
    const uint64_t em76_hash = hash(em76, e76n);
    size_t e1dn;
    uint8_t *em1d = load(disc, "em/em1d.dat", &e1dn);
    const uint64_t em1d_hash = hash(em1d, e1dn);
    size_t own_n;
    char own_path[24];
    snprintf(own_path, sizeof(own_path), "em/em%02x.dat",
             target == 0x501   ? 0x1c
             : target == 0x503 ? 7
             : target == 0x507 ? 0x1a
                               : 0x1b);
    uint8_t *own = load(disc, own_path, &own_n);
    const uint64_t own_hash = hash(own, own_n);
    const uint64_t room_hash = hash(rd, rn), em_hash = hash(em, en), em09_hash = hash(em09, e9n);
    gh_bundle bundle;
    gh_bundle_entry ems;
    C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems));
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
    const unsigned kinds[] = {0x20d, 0x209, 0x21e, 0x276, 0x21d};
    const uint8_t *data[] = {em, em09, em1e, em76, em1d};
    const size_t sizes[] = {en, e9n, e1n, e76n, e1dn};
    for (unsigned i = 0; i < 5; i++)
      C(!gh_game_objects_add_pinned_001fece0(objects, kinds[i], data[i], sizes[i], &added) && added &&
        !gh_game_objects_set_file_extent(objects, kinds[i], data[i], sizes[i]));
    const unsigned own_kind = target == 0x501   ? 0x21c
                              : target == 0x503 ? 0x207
                              : target == 0x507 ? 0x21a
                                                : 0x21b;
    C(!gh_game_objects_add_pinned_001fece0(objects, own_kind, own, own_n, &added) && added &&
      !gh_game_objects_set_file_extent(objects, own_kind, own, own_n));
    C(!gh_game_objects_add_pinned_001fece0(global, 0x3b7, weapon_b7, bn, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x3b7, weapon_b7, bn) &&
      !gh_game_objects_add_pinned_001fece0(global, 0x366, shield, sn, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x366, shield, sn));
    C(!gh_game_objects_add_pinned_001fece0(global, 0x363, om363, c3n, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x363, om363, c3n));
    C(!gh_game_objects_add_pinned_001fece0(global, 0x368, om368, c8n, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x368, om368, c8n));
    C(!gh_game_objects_add_pinned_001fece0(global, 0x361, om361, c1n, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x361, om361, c1n));
    size_t e25n = 0;
    uint8_t *em25 = NULL;
    uint64_t em25_hash = 0;
    if (target == 0x604 || target == 0x606) {
      em25 = load(disc, "em/em25.dat", &e25n);
      em25_hash = hash(em25, e25n);
      C(!gh_game_objects_add_pinned_001fece0(objects, 0x225, em25, e25n, &added) && added &&
        !gh_game_objects_set_file_extent(objects, 0x225, em25, e25n));
    }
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

    b.entry.boot_elf = elf;
    b.entry.boot_elf_bytes = elf_bytes;
    unsigned entered = 0;
    static const uint32_t scales[] = {0x3f851eb8, 0x3f88f5c3, 0x3f87ae14, 0x3f8ccccd,
                                      0x3f8a3d71, 0x3f8ccccd, 0x3f866666, 0x3f8b851f};
    for (unsigned row = 0; row < room.active[8]; row++) {
      const uint8_t *raw = room.active + 12 + 24 * row;
      const unsigned kind = raw[18] + 0x200u;
      if (kind != own_kind)
        continue;
      if (word(raw + 8) & 0x80000000u)
        C(!gh_enemy_set_data_flags_00295498(&room, raw[19], word(raw + 8) & 0x7fffffffu));
      gh_enemy_request request;
      int spawn;
      int16_t saved_hp;
      C(!gh_enemy_request_from_room_00294ca0(&room, row, b.numeric_policy, &request, &spawn, &saved_hp,
                                             &pc) &&
        spawn && !saved_hp && gh_enemy_stage5_is_cem00_entry(&request, target));
      const gh_game_mt before = init->random;
      const uint8_t old_serial = serial;
      const size_t used = gh_heap_used(heap);
      for (unsigned bad = 0; bad < 6; bad++) {
        gh_enemy_request wrong = request;
        uint16_t wrong_room = target;
        if (!bad)
          wrong.flags ^= 1;
        if (bad == 1)
          wrong.appearance ^= 1;
        if (bad == 2)
          wrong.dependency_flags ^= 2;
        if (bad == 3)
          wrong.entry_number = 63;
        if (bad == 4)
          wrong.dependency_kind = 0x200;
        if (bad == 5)
          wrong_room = 0x602;
        C(!gh_enemy_stage6_is_cem00_entry(&wrong, wrong_room));
        work.room = wrong_room;
        gh_enemy_entry refused = {0};
        int ready = 1;
        C(gh_enemy_entry_002905d0(&refused, &b.entry, &wrong, 0, 0, &ready) == GH_ACTOR_MODEL_UNSUPPORTED &&
          !ready && !refused.object.allocation.pointer && serial == old_serial &&
          used == gh_heap_used(heap) && !memcmp(&before, &init->random, sizeof(before)));
        work.room = target;
      }
      uint32_t effect_refs[64];
      for (unsigned k = 0; k < 64; k++)
        effect_refs[k] = effects->resources[k].references;
      gh_enemy_actor *actor = calloc(1, sizeof(*actor));
      gh_game_title_player *object = NULL;
      C(actor);
      gh_actor_motion_status status = gh_enemy_actor_enter_002905d0(actor, &b, &request, 0, 0, &object);
      if (status || !object || !actor->final.complete ||
          !gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model))
        fprintf(stderr, "R%03X init stamp%u kind%X dep%X app%u flags%X exchange%u status%d pc%X stage%u\n",
                target, request.entry_number, kind, request.dependency_kind, request.appearance,
                request.flags, request.dependency_flags, status, actor->frontier, actor->stage);
      C(!status && object == &actor->entry.object && actor->final.complete &&
        gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model));
      if (request.dependency_kind == 0x246) {
        gh_bundle_entry member;
        C(!gh_enemy_resource_directory_entry(&actor->entry.resource, 0x3bf8, "EFF", &member));
        C(actor->entry.initialize.effect_bank.bytes == member.bytes &&
          actor->entry.initialize.effect_bank.size == member.size &&
          !actor->entry.initialize.second_effect_bank.bytes);
        unsigned seen = 0;
        for (unsigned k = 0; k < 64; ++k)
          if (effects->resources[k].kind == 0x9e) {
            C(effects->resources[k].references == effect_refs[k] + 1);
            seen++;
          }
        C(seen == 1);
        size_t family_n;
        uint8_t *family = load(disc, "em/em78.dat", &family_n);
        gh_object_view family_view = {0};
        family_view.bytes = family;
        family_view.size = family_n;
        family_view.file_extent = family_n;
        family_view.file_extent_known = 1;
        gh_bundle_entry shared;
        C(!gh_enemy_resource_directory_entry(&family_view, 0x3bf8, "EFF", &shared) &&
          member.size == 11904 && shared.size == member.size &&
          !memcmp(shared.bytes, member.bytes, member.size));
        free(family);
        for (unsigned k = 0; k < 64; ++k)
          C(effects->resources[k].references ==
            effect_refs[k] + (effects->resources[k].kind == 0x9e ? 1u : 0u));
      }
      unsigned occurrence = 99;
      C(!gh_enemy_model_occurrence_002ddea0(kind, request.dependency_kind, &occurrence) &&
        actor->entry.initialize.model.occurrence == occurrence);
      const uint8_t *p = object->view.bytes, *resource = actor->entry.resource.bytes;
      const unsigned runtime = word(p + 0x564);
      unsigned expected = request.dependency_kind;
      if (request.dependency_flags & 1u) {
        switch (expected) {
        case 0x201:
          expected = 0x228;
          break;
        case 0x202:
          expected = 0x229;
          break;
        case 0x203:
          expected = 0x22a;
          break;
        case 0x216:
          expected = 0x24b;
          break;
        case 0x21b:
          expected = 0x22d;
          break;
        case 0x242:
          expected = 0x243;
          break;
        case 0x248:
          expected = 0x24c;
          break;
        }
      }
      C(runtime == expected && resource == own);
      const size_t first = (runtime == 0x203 || runtime == 0x216 || runtime == 0x22a || runtime == 0x24b ||
                            runtime == 0x202 || runtime == 0x229)
                               ? 0x648
                           : (runtime == 0x21b || runtime == 0x22d || runtime == 0x248 || runtime == 0x24c)
                               ? 0x10a8
                           : (runtime == 0x242 || runtime == 0x243) ? 0x35cc
                           : (runtime == 0x245 || runtime == 0x246) ? 0x828
                           : runtime == 0x205                       ? 0x1560
                                                                    : 0x98;
      const unsigned state = request.appearance == 6 ? 0x200 : request.appearance == 14 ? 0x7c00 : 0x100;
      const uint32_t scale = (runtime == 0x22a || runtime == 0x24b || runtime == 0x228 ||
                              runtime == 0x229 || runtime == 0x243 || runtime == 0x246)
                                 ? 0x3f99999a
                             : runtime == 0x22d                       ? 0x3f933333
                             : (runtime == 0x205 || runtime == 0x245) ? 0x3f800000
                                                                      : scales[entered & 7];
      if (actor->motion.motion_offset != word(resource + first) || word(p + 0x2f4) != state ||
          word(p + 0x110) != scale)
        fprintf(stderr, "ST5 row room%X stamp%u runtime%X MOT%zx/%X C1%X/%X scale%X/%X\n", target,
                request.entry_number, runtime, actor->motion.motion_offset, word(resource + first),
                word(p + 0x2f4), state, word(p + 0x110), scale);
      C(actor->motion.motion_offset == word(resource + first) &&
        actor->motion.sequence_offset == word(resource + first + 4) && word(p + 0x2f4) == state &&
        word(p + 0x110) == scale && word(p + 0x114) == scale && word(p + 0x118) == scale);
      const gh_game_mt stable = init->random;
      const size_t allocated = gh_heap_used(heap);
      const uint8_t stable_serial = serial;
      gh_game_title_player *again = NULL;
      C(!gh_enemy_actor_enter_002905d0(actor, &b, &request, 0, 0, &again) && again == object &&
        stable_serial == serial && allocated == gh_heap_used(heap) &&
        !memcmp(&stable, &init->random, sizeof(stable)));
      if ((request.flags & 255u) == 8) {
        gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&actor->timers);
        C(held && held->weapon && held->weapon->kind == 0x366 && held->attach_stage == 5 &&
          gh_registered_equipment_owner(&actor->entry, held, 0x366) &&
          held->parent_model == &actor->entry.initialize.model.model);
        const gh_game_mt before_move = init->random;
        for (unsigned frame = 0; frame < 40; ++frame) {
          gh_enemy_other_move move = {0};
          const gh_actor_motion_status status = gh_enemy363_move_001c9860(&move, held, NULL, NULL);
          if (status)
            fprintf(stderr, "ST5 SHIELD room%X stamp%u frame%u rc%d pc%X stage%u\n", target,
                    request.entry_number, frame, status, move.frontier, move.stage);
          C(!status && move.original_returned && held->model.external_owner == held &&
            held->model.external_parent == held->parent_model && held->model.external_parent_index == 16);
        }
        C(!memcmp(&before_move, &init->random, sizeof(before_move)));
        const gh_enemy_weapon_init certified = *held;
        const gh_object_view certified_resource = held->weapon->resource;
        held->weapon->resource.source.generation++;
        gh_enemy_other_move refused = {.stage = 4};
        C(gh_enemy363_move_001c9860(&refused, held, NULL, NULL) == GH_ACTOR_MOTION_UNSUPPORTED &&
          refused.frontier == 0x1c9a50 && !refused.original_returned);
        held->weapon->resource = certified_resource;
        gh_actor_model copied = *held->parent_model;
        held->parent_model = &copied;
        refused = (gh_enemy_other_move){.stage = 4};
        C(gh_enemy363_move_001c9860(&refused, held, NULL, NULL) == GH_ACTOR_MOTION_UNSUPPORTED &&
          refused.frontier == 0x1c9a50 && !refused.original_returned);
        *held = certified;
        C(!memcmp(&before_move, &init->random, sizeof(before_move)));
      }
      if ((request.flags & 255u) == 8 || request.dependency_kind == 0x246) {
        gh_game_title_player player = {0};
        int present = 0;
        C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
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
        gh_bundle_error pfd_status = gh_bundle_find(&bundle, "PFD", 0, &pfd);
        C((!pfd_status || pfd_status == GH_BUNDLE_NOT_FOUND) &&
          !gh_scene_nearcheck_bind_0031c1d0(&nav, pfd.bytes ? &pfd : NULL) &&
          !gh_scene_at_initialize_units_002c0f90(&areas, &bundle, heap, target, 1));
        gh_game_pl_camera camera = {0};
        gh_game_camera *prior = init->active_camera;
        C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera,
                                                GH_CAMERA_NATIVE_BINARY32_REFERENCE));
        init->active_camera = camera.identity;
        memcpy(camera.fields + 0x200, object->view.alias_f0, 12);
        memcpy(camera.fields + 0x210, xyz, 12);
        gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
        const gh_game_mt before_move = init->random;
        gh_enemy202_move move = {0};
        C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
          !gh_enemy202_move_bind_scene_jump(&move, &areas, &bundle) &&
          !gh_enemy202_move_bind_opacity(&move, &opacity) &&
          !gh_enemy202_move_bind_room_state(&move, &room));
        const gh_actor_motion_status status =
            gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
        if (status)
          fprintf(stderr, "ST5 SHIELD WAIT room%X stamp%u rc%d pc%X stage%u\n", target,
                  request.entry_number, status, move.frontier, move.substate67_stage);
        C(!status && move.original_returned && object->view.bytes[0x2f6] == 1 &&
          actor->motion.motion.original_call.complete &&
          actor->motion.motion.motion.offset ==
              word(resource + (request.appearance == 24 ? (runtime == 0x246 ? 0xbcc : 0x13f8) : 0x10a8)) &&
          actor->motion.motion.sequence_offset ==
              word(resource + (request.appearance == 24 ? (runtime == 0x246 ? 0xbd0 : 0x13fc) : 0x10ac)) &&
          !memcmp(&before_move, &init->random, sizeof(before_move)));
        init->active_camera = prior;
        C(!gh_scene_at_units_release(&areas));
        gh_scene_nearcheck_release(&nav);
        C(!gh_game_title_player_release(&player));
      }
      if(target==0x507&&request.entry_number==9)verify_r507_throw_wait(actor,&b,&bundle,&room,elf,elf_bytes);
      const gh_actor_motion_status retired = gh_enemy_actor_shutdown_native(actor);
      C(!retired && !init->enemy_top && !init->enemy_last && gh_collision_solid_units_empty(&solids) &&
        !gh_collision_pair_shapes_have_live(&pairs));
      for (unsigned k = 0; k < 64; k++)
        C(effects->resources[k].references == effect_refs[k]);
      free(actor);
      entered++;
      total++;
    }
    C(entered == (target == 0x501 ? 15u : target == 0x503 ? 8u : target == 0x507 ? 15u : 9u));
    C(!gh_collision_scroll_mutation_release(&scroll));
    gh_scene_ray_triangle_state_release(&actors);
    C(!gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs));
    gh_game_objects_destroy(objects);
    gh_game_objects_destroy(global);
    C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
    C(room_hash == hash(rd, rn) && em_hash == hash(em, en) && em09_hash == hash(em09, e9n));
    gh_effect_create_forget_on_owner_destroy(effects);
    free(init);
    free(effects);
    free(esp);
    free(emit);
    free(elf);
    C(hash(own, own_n) == own_hash);
    free(own);
    free(rd);
    free(em);
    if (em25)
      C(hash(em25, e25n) == em25_hash);
    free(em25);
    free(em09);
    free(core);
    free(weapon_b7);
    free(shield);
    free(om363);
    free(om368);
    free(em1e);
    free(om361);
    C(hash(em76, e76n) == em76_hash);
    free(em76);
    C(hash(em1d, e1dn) == em1d_hash);
    free(em1d);
  }
  C(total == 47);
  puts(
      "PASS 47 original stage5 placements/full Init/MD-TXE-MOT-C1-scale/282 entry negatives/4 real shields 160 child Moves+5 first enemy Moves/8 owner-generation negatives/9E original shared bank+unchanged D0/refcount balance/retry/native shutdown/heap0");
}
