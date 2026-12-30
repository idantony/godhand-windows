#include "game_enemy_em11_child.h"
#include "registered_idle_route_fixture.inc"
#include <stddef.h>
static void verify_r605_em11_child(gh_disc *disc, const gh_enemy_actor_bindings *parent)
{
  unsigned total = 0;
  for (unsigned sample = 0; sample < 1; sample++) {
    const uint16_t target = 0x605;
    const unsigned own_kind = 0x211;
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
    size_t child_bytes;
    uint8_t *child_data = load(disc, "om/omb8.dat", &child_bytes);
    const uint64_t child_hash = hash(child_data, child_bytes);
    C(!gh_game_objects_add_pinned_001fece0(objects, 0x3b8, child_data, child_bytes, &added) && added &&
      !gh_game_objects_set_file_extent(objects, 0x3b8, child_data, child_bytes));
    gh_object_view parent_baseline, child_baseline;
    C(!gh_game_objects_find(objects, 0x211, &parent_baseline) &&
      !gh_game_objects_find(objects, 0x3b8, &child_baseline));
    const gh_effect_release_bindings storage = {
        effects, esp, emit, 0x100180, 0x26060, gh_effect_create_actor_match, effects};
    const gh_effect_create_bindings fx = {
        .storage = storage, .work = &work, .random = &init->random, .atan_coeff = b.atan_coeff};
    const gh_om_initializer_bindings om_init = {.work = &work,
                                                .packet_heap = heap,
                                                .fog_rgb = &fog,
                                                .init = init,
                                                .shapes = &b.shapes,
                                                .solids = &solids,
                                                .elf = elf,
                                                .elf_bytes = elf_bytes,
                                                .save = save,
                                                .room_state = &room,
                                                .effects = &fx};
    const gh_om_factory_bindings om_bind = {.pools = &pools,
                                            .work = &work,
                                            .room_state = &room,
                                            .objects = global,
                                            .room_objects = objects,
                                            .factory_serial = &serial,
                                            .resources = &b.entry.resources,
                                            .initializer = &om_init};
    gh_om_factory factory = {0};
    C(!gh_om_factory_bind(&factory, &om_bind, 32));
    b.om_factory = &factory;

    unsigned entered = 0;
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
        spawn && !saved_hp && gh_enemy_mixed_is_cem00_entry(&request, target));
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
        C(!gh_enemy_mixed_is_cem00_entry(&wrong, wrong_room));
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
      const uint8_t *p = object->view.bytes, *resource = actor->entry.resource.bytes;
      const unsigned runtime = word(p + 0x564);
      unsigned occurrence = 99;
      C(!gh_enemy_model_occurrence_002ddea0(kind, request.dependency_kind, &occurrence) && !occurrence &&
        actor->entry.initialize.model.occurrence == 0 && resource == own && runtime == 0x211 &&
        actor->motion.motion_offset == word(resource + 0xfbc) &&
        actor->motion.sequence_offset == word(resource + 0xfbc) && word(p + 0x2f4) == 0x100 &&
        word(p + 0x548));
      check_idle_retreat(actor,elf,elf_bytes);
      const gh_game_mt stable = init->random;
      const size_t allocated = gh_heap_used(heap);
      const uint8_t stable_serial = serial;
      gh_game_title_player *again = NULL;
      C(!gh_enemy_actor_enter_002905d0(actor, &b, &request, 0, 0, &again) && again == object &&
        stable_serial == serial && allocated == gh_heap_used(heap) &&
        !memcmp(&stable, &init->random, sizeof(stable)));
      C(actor->em11_child_stage == 4 && actor->em11_child.complete && factory.count == 1 &&
        factory.objects == actor->em11_child.object);
      gh_om_object *child = actor->em11_child.object;
      gh_om382_state *child_init = (gh_om382_state *)child->initialization;
      C(child && child->registered && child->runtime_created && child->runtime_kind == 0x3b8 &&
        child->runtime_resource_id == 0xffff && child->stage == 4 && child->view.size == 0x790 &&
        child->view.original_vtable214 == 0x42aa98 && word(child->view.bytes + 0x214) == 0x42aa98 &&
        word(child->view.bytes + 0x2f4) == 0x20f00 && child_init->common.stage == 6 &&
        child_init->em11_effect_stage == 2 && child_init->hit_owned == 3 &&
        gh_om3b8_parent(child) == &actor->entry && child->em11_bank_owner == objects &&
        child->em11_bank_resource.bytes == own && !child_init->common.model.external_parent &&
        !child_init->common.model.external_owner && !word(child->view.bytes + 0x670) && !word(p + 0x730));
      float parent_xyz[3], expected_xyz[3];
      memcpy(parent_xyz, actor->entry.object.view.alias_f0, 12);
      memcpy(expected_xyz, parent_xyz, 12);
      expected_xyz[1] -= 0.6f;
      C(!memcmp(expected_xyz, child->view.alias_f0, 12) &&
        !memcmp(expected_xyz, child->view.bytes + 0x490, 12) && !word(child->view.bytes + 0x100) &&
        !word(child->view.bytes + 0x104) && !word(child->view.bytes + 0x108) &&
        word(child->view.bytes + 0x24c) == 0x3f800000 && word(child->view.bytes + 0x668) == 100);
      unsigned live_emitters = 0, groups[2] = {0};
      for (unsigned slot = 0; slot < 256; slot++)
        if (word(emit + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) {
          gh_effect_emitter_view v;
          C(!gh_effect_create_emitter_at(effects, slot, &v) && v.initialized && v.actor == &child->view &&
            v.selector == &child->view);
          const unsigned profile = word(v.payload + 0x18c), i = profile == 0x40069   ? 0
                                                                : profile == 0x90069 ? 1
                                                                                     : 2;
          C(i < 2 && word(v.payload + 0x110) == (i ? UINT32_MAX : 8u));
          C(gh_om3b8_effect_row(&child_init->common.model, profile, v.record));
          C(v.record.bytes == child_init->em11_effect[i].est.bytes + 16 + (size_t)groups[i] * 0x2f0);
          groups[i]++;
          live_emitters++;
        }
      C(live_emitters == 7 && groups[0] == 2 && groups[1] == 5);
      const gh_game_mt before_follow = init->random;
      uint8_t old_child_xyz[12];
      memcpy(old_child_xyz, child->view.alias_f0, 12);
      for (unsigned bad = 0; bad < 4; bad++) {
        const uint32_t parent_handle = child->em11_parent_handle;
        const uint64_t generation = child->resource.source.generation;
        const gh_enemy_request original = actor->entry.request;
        const gh_enemy_entry *actual = child->em11_parent;
        gh_enemy_entry copied = actor->entry;
        if (!bad)
          child->em11_parent_handle++;
        if (bad == 1)
          child->resource.source.generation++;
        if (bad == 2)
          actor->entry.request.flags ^= 1;
        if (bad == 3)
          child->em11_parent = &copied;
        C(!gh_om3b8_parent(child) && gh_om3b8_follow_001cd7a8(child, &pc) == GH_OBJSTEP_UNSUPPORTED &&
          pc == 0x1cd7a8 && !memcmp(old_child_xyz, child->view.alias_f0, 12) &&
          !memcmp(&before_follow, &init->random, sizeof(before_follow)));
        child->em11_parent_handle = parent_handle;
        child->resource.source.generation = generation;
        actor->entry.request = original;
        child->em11_parent = actual;
      }
      const gh_om_frame_runtime follow_runtime = {.init = init,
                                                  .canonical_rate = &work.canonical_rate574,
                                                  .solids = &solids,
                                                  .scene_tables = &actors};
      for (unsigned frame = 0; frame < 32; frame++) {
        float target_xyz[3] = {parent_xyz[0] + (float)frame * .125f, parent_xyz[1] + (float)frame * .25f,
                               parent_xyz[2] - (float)frame * .0625f};
        memcpy(actor->entry.object.view.alias_f0, target_xyz, 12);
        target_xyz[1] -= .6f;
        uint8_t phase = 0;
        float rate = 0;
        C(!gh_om382_move_prefix_001c9860(child_init, &follow_runtime, NULL, &phase, &rate,
                                         GH_STATIC_BINARY32_REFERENCE, &pc) &&
          phase == 6 && !pc && !memcmp(target_xyz, child->view.alias_f0, 12) &&
          word(child->view.bytes + 0x2f4) == 0x20f00 &&
          !memcmp(&before_follow, &init->random, sizeof(before_follow)));
      }
      memcpy(actor->entry.object.view.alias_f0, parent_xyz, 12);
      /* Original mark ends the typed target. Native cancellation is tested
       * separately from the future running Effects/mode3 drain. No reset of pools. */
      gh_audio_registry *audio = NULL;
      gh_se_voice_engine *voices = NULL;
      gh_se_mix mix;
      static max_align_t silent_token;
      C(!gh_audio_registry_create(&audio) &&
        !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
        !gh_se_voice_create(audio, (gh_audio_output *)&silent_token, &mix, &voices));
      C(!gh_enemy211_child_mark(actor, voices, &pc) && !child->em11_parent &&
        (word(child->view.bytes + 0x250) & 0x80000000u));
      gh_se_voice_destroy(voices);
      gh_audio_registry_destroy(audio);
      C(!gh_effect_create_begin_native_shutdown(effects));
      const gh_actor_motion_status retired = gh_enemy_actor_shutdown_native(actor);
      C(!retired && !init->enemy_top && !init->enemy_last);
      for (unsigned k = 0; k < 64; k++)
        C(effects->resources[k].references == effect_refs[k]);
      gh_object_view pinned_after_parent;
      /* Immutable fixture resources use the original negative pinned count.
       * Verify the retained typed source after parent shutdown; acquire/release
       * correctly leaves this special count unchanged. */
      C(!gh_game_objects_find(objects, 0x211, &pinned_after_parent) &&
        pinned_after_parent.use_count == parent_baseline.use_count && child->em11_bank_owner == objects &&
        child->em11_bank_resource.bytes == own &&
        !gh_game_objects_validate_source(objects, &child->em11_bank_resource.source, own, own_n));
      C(!gh_om_factory_release(&factory));
      C(gh_collision_solid_units_empty(&solids) && !gh_collision_pair_shapes_have_live(&pairs));
      gh_object_view parent_after, child_after;
      C(!gh_game_objects_find(objects, 0x211, &parent_after) &&
        !gh_game_objects_find(objects, 0x3b8, &child_after) &&
        parent_after.use_count == parent_baseline.use_count &&
        child_after.use_count == child_baseline.use_count && hash(child_data, child_bytes) == child_hash);

      free(actor);
      entered++;
      total++;
    }
    C(entered == 1);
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
    free(child_data);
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
  C(total == 1);
  puts(
      "PASS R605 genuine211/3B8:full Init/7 original69:4+9 emitters/retained typed DAT source/retry/4 owner negatives/32 original0F follow prefixes+zeroMT/original child mark/native cancellation+resource balance+heap0; running FX/mode3 separate");
}
