#include "game_om382.h"
#include "mixed_cem00_update_fixture.inc"
static void verify_mixed_cem00_entries(gh_disc *disc, const gh_enemy_actor_bindings *parent)
{
  unsigned total = 0;
  for (unsigned sample = 0; sample < 6; sample++) {
#ifdef GH_TEST_MIXED_AUDIO
    if(sample!=1&&sample!=2&&sample!=4)continue;
#endif
    const uint16_t rooms[] = {0x407, 0x506, 0x603, 0x605, 0x803, 0x608};
    const unsigned own_kinds[] = {0x216, 0x213, 0x270, 0x211, 0x244, 0x214};
    const uint16_t target = rooms[sample];
    const unsigned own_kind = own_kinds[sample];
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
    snprintf(own_path, sizeof(own_path), "em/em%02x.dat", own_kind & 255u);
    uint8_t *own = load(disc, own_path, &own_n);
    const uint64_t own_hash = hash(own, own_n);
#ifdef GH_TEST_MIXED_AUDIO
    size_t mixed_pl_size = 0;
    uint8_t *mixed_pl = target == 0x603 ? load(disc, "pl/pl00.dat", &mixed_pl_size) : NULL;
    const uint64_t mixed_pl_hash = mixed_pl ? hash(mixed_pl, mixed_pl_size) : 0;
#endif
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
#ifdef GH_TEST_MIXED_AUDIO
    if (mixed_pl)
      C(!gh_game_objects_add_pinned_001fece0(global, 0x100, mixed_pl, mixed_pl_size, &added) && added &&
        !gh_game_objects_set_file_extent(global, 0x100, mixed_pl, mixed_pl_size));
#endif
    const unsigned kinds[] = {0x20d, 0x209, 0x21e, 0x276, 0x21d};
    const uint8_t *data[] = {em, em09, em1e, em76, em1d};
    const size_t sizes[] = {en, e9n, e1n, e76n, e1dn};
    for (unsigned i = 0; i < 5; i++)
      C(!gh_game_objects_add_pinned_001fece0(objects, kinds[i], data[i], sizes[i], &added) && added &&
        !gh_game_objects_set_file_extent(objects, kinds[i], data[i], sizes[i]));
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
    size_t weapon79_n;
    uint8_t *weapon79 = load(disc, "om/om79.dat", &weapon79_n);
    C(!gh_game_objects_add_pinned_001fece0(global, 0x379, weapon79, weapon79_n, &added) && added &&
      !gh_game_objects_set_file_extent(global, 0x379, weapon79, weapon79_n));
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
    gh_om_factory om_factory = {0};
    gh_om_initializer_bindings om_init = {.work = &work,
                                          .packet_heap = heap,
                                          .fog_rgb = &fog,
                                          .init = init,
                                          .shapes = &b.shapes,
                                          .solids = &solids,
                                          .elf = elf,
                                          .elf_bytes = elf_bytes,
                                          .save = save,
                                          .room_state = &room};
    if (target == 0x506) {
      const gh_om_factory_bindings om_bindings = {.pools = &pools,
                                                  .work = &work,
                                                  .room_state = &room,
                                                  .objects = global,
                                                  .room_objects = objects,
                                                  .factory_serial = &serial,
                                                  .initializer = &om_init};
      C(!gh_om_factory_bind(&om_factory, &om_bindings, 4));
      b.om_factory = &om_factory;
    }
    unsigned entered = 0;
    for (unsigned row = 0; row < room.active[8]; row++) {
      const uint8_t *raw = room.active + 12 + 24 * row;
      const unsigned kind = raw[18] + 0x200u;
      if (kind != own_kind || (target == 0x608 && raw[19] < 2))
        continue;
      if (word(raw + 8) & 0x80000000u)
        C(!gh_enemy_set_data_flags_00295498(&room, raw[19], word(raw + 8) & 0x7fffffffu));
      gh_enemy_request request;
      int spawn;
      int16_t saved_hp;
      C(!gh_enemy_request_from_room_00294ca0(&room, row, b.numeric_policy, &request, &spawn, &saved_hp,
                                             &pc) &&
        spawn && !saved_hp &&
        (target == 0x608 ? gh_enemy_stage6_is_cem00_entry(&request, target)
                         : gh_enemy_mixed_is_cem00_entry(&request, target)));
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
        C(!(target == 0x608 ? gh_enemy_stage6_is_cem00_entry(&wrong, wrong_room)
                            : gh_enemy_mixed_is_cem00_entry(&wrong, wrong_room)));
        work.room = wrong_room;
        gh_enemy_entry refused = {0};
        int ready = 1;
        C(gh_enemy_entry_002905d0(&refused, &b.entry, &wrong, 0, 0, &ready) == GH_ACTOR_MODEL_UNSUPPORTED &&
          !ready && !refused.object.allocation.pointer && serial == old_serial &&
          used == gh_heap_used(heap) && !memcmp(&before, &init->random, sizeof(before)));
        work.room = target;
      }
      /* R605 full211/OM3B8 Init and native retirement are exercised by
       * verify_r605_em11_child in the independent fixture. Keep this shared
       * six-room pass focused on its other native actors. */
      if (target == 0x605) {
        entered++;
        total++;
        continue;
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
      const uint8_t *p = object->view.bytes, *resource = actor->entry.resource.bytes;
      const unsigned runtime = word(p + 0x564);
      /* Independent original433400 first-pair and2DDEA0 occurrence evidence. */
      unsigned expected = request.dependency_kind, md = 0, first = 0;
      if (target == 0x608) {
        C(request.entry_number >= 2 && request.entry_number <= 5);
        md = request.entry_number - 2;
        first = md == 3 ? 0x828 : 0xc08;
        C(p[0x2f5] == (md == 3 ? 1 : 0x67));
        if (md == 3) {
          C(actor->entry.initialize.effect_bank.bytes == resource + word(resource + 0x3c34));
          unsigned matched = 0;
          for (unsigned fx = 0; fx < 64; fx++)
            if (effects->resources[fx].kind == 0x9f)
              matched += effects->resources[fx].references == effect_refs[fx] + 1;
          C(matched == 1);
        }
      }
      if (target == 0x407) {
        md = request.dependency_kind == 0x20d ? 1 : request.dependency_kind == 0x21d ? 0 : 3;
        if (request.dependency_kind == 0x21d && request.dependency_flags == 1)
          expected = 0x22e;
        first = request.appearance == 7 ? 0x1eac : request.dependency_kind == 0x207 ? 0x1560 : 0x10a8;
      }
      if (target == 0x506) {
        md = request.dependency_kind == 0x217 ? 0 : request.dependency_kind == 0x20e ? 1 : 2;
        first = request.appearance == 31 ? 0x2fb4 : request.dependency_kind == 0x20e ? 0x828 : 0x648;
      }
      if (target == 0x603) {
        md = request.dependency_kind == 0x274 ? 1 : 0;
        if (request.dependency_flags)
          expected = request.dependency_flags == 1 ? 0x271 : request.dependency_flags == 2 ? 0x272 : 0x273;
        first = 0xfbc;
      }
      if (target == 0x803) {
        md = request.dependency_kind == 0x21a ? 2 : request.dependency_kind == 0x21c ? 3 : 0;
        if (request.dependency_kind == 0x21a)
          expected = 0x22c;
        first = expected == 0x22c ? 0x3710 : expected == 0x21c ? 0x3708 : 0x36f0;
      }
      unsigned occurrence = 99;
      C(!gh_enemy_model_occurrence_002ddea0(kind, request.dependency_kind, &occurrence) &&
        occurrence == md && actor->entry.initialize.model.occurrence == md && resource == own &&
        runtime == expected);
      const size_t expected_candidate =
          target == 0x603 ? word(resource + first) : word(resource + first + 4);
      if (actor->motion.motion_offset != word(resource + first) ||
          actor->motion.sequence_offset != expected_candidate)
        fprintf(stderr, "mixed R%X stamp%u dep%X first%X actual%zx/%zx expected%X/%zx\n", target,
                request.entry_number, runtime, first, actor->motion.motion_offset,
                actor->motion.sequence_offset, word(resource + first), expected_candidate);
      C(actor->motion.motion_offset == word(resource + first) && word(p + 0x548) &&
        actor->motion.sequence_offset == expected_candidate);
      if (target != 0x608)
        C(gh_enemy_mixed_matches_runtime(&request, target, runtime) &&
          !gh_enemy_mixed_matches_runtime(&request, target, runtime ^ 1u));
      const gh_game_mt stable = init->random;
      const size_t allocated = gh_heap_used(heap);
      const uint8_t stable_serial = serial;
      gh_game_title_player *again = NULL;
      C(!gh_enemy_actor_enter_002905d0(actor, &b, &request, 0, 0, &again) && again == object &&
        stable_serial == serial && allocated == gh_heap_used(heap) &&
        !memcmp(&stable, &init->random, sizeof(stable)));
      if ((target == 0x407 || target == 0x506 || target == 0x603) && request.appearance != 31) {
        const gh_effect_release_bindings release = {.effects = effects,
                                                    .esp = esp,
                                                    .emitters = emit,
                                                    .esp_bytes = 0x100180,
                                                    .emitter_bytes = 0x26060,
                                                    .actor_match = gh_effect_create_actor_match,
                                                    .context = effects};
        verify_mixed_update(actor, &b, &bundle, &room, elf, elf_bytes, &release);
      }
#ifdef GH_TEST_MIXED_AUDIO
      verify_mixed_audio(disc,actor,elf,elf_bytes);
#endif
      const gh_om_object *held37a = NULL;
      if (target == 0x506 && request.dependency_kind == 0x213) {
        gh_bundle_entry embedded;
        C(!gh_enemy_resource_directory_entry(&actor->entry.resource, 0x2f0c, "DAT", &embedded) &&
          embedded.size == 61952);
        held37a = gh_enemy_r506_37a_object(actor);
        C(held37a && held37a->r506_parent == &actor->entry &&
          word(object->view.bytes + 0x708) == held37a->handle && gh_om_r506_37a_resource(held37a) &&
          held37a->resource.bytes == embedded.bytes &&
          held37a->initialization->model.external_parent == &actor->entry.initialize.model.model);
      }
      const gh_actor_motion_status retired = gh_enemy_actor_shutdown_native(actor);
      if (held37a) {
        /* The enemy abort ends the parent borrow. Its separately owned
         * factory weapon still owns two HitArea spheres; release the real
         * cOmWeapon state before asking that the shared pairs are empty. */
        C(!retired && held37a->runtime_created && held37a->runtime_kind == 0x37a && held37a->registered &&
          held37a->acquired && held37a->initialization && !held37a->r506_parent &&
          !held37a->initialization->model.external_parent);
        gh_om382_state *child = (gh_om382_state *)held37a->initialization;
        C(child->common.object == held37a && child->hit_owned && !gh_om382_abort(child) &&
          !child->hit_owned && !child->common.model.ready);
        /* The room-end factory release below still owns the registry,
         * source reference and allocation, and verifies both child slots. */
        C(held37a->registered && held37a->acquired && held37a->allocation.pointer);
      }
      C(!retired && !init->enemy_top && !init->enemy_last && gh_collision_solid_units_empty(&solids) &&
        !gh_collision_pair_shapes_have_live(&pairs));
      for (unsigned k = 0; k < 64; k++)
        C(effects->resources[k].references == effect_refs[k]);
      free(actor);
      entered++;
      total++;
    }
    C(entered == (sample == 0   ? 6
                  : sample == 1 ? 4
                  : sample == 2 ? 5
                  : sample == 3 ? 1
                  : sample == 4 ? 3
                                : 4));
    if(target==0x506){
      C(om_factory.count==2 && !gh_om_factory_release(&om_factory));
    }
    C(!gh_collision_scroll_mutation_release(&scroll));
    gh_scene_ray_triangle_state_release(&actors);
    C(!gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs));
    gh_game_objects_destroy(objects);
    gh_game_objects_destroy(global);
#ifdef GH_TEST_MIXED_AUDIO
    C(!mixed_pl||hash(mixed_pl,mixed_pl_size)==mixed_pl_hash);free(mixed_pl);
#endif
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
    free(weapon79);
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
#ifdef GH_TEST_MIXED_AUDIO
  C(total == 12);
  puts("PASS 12 genuine R506/R603/R803 EMS placements, original MD/C1 and balanced sound/effect owners.");
#else
  C(total == 23);
#endif
  #ifndef GH_TEST_MIXED_AUDIO
  puts(
      "PASS 23 placements in six rooms, 138 rejected mutations, 22 native initializations with original models, motions and balanced effect banks. R605 full child Init/retirement covered by the independent R605 fixture.");
  #endif
}
