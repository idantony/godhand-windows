#include "game_actor_motion_r701_melee.h"
#include "game_actor_motion_r701_em26.h"
#include "r701_em26_player_pair_fixture.inc"
#include "game_actor_motion_r702_em25.h"
/* These tests change only a saved state word for public parameter-predicate
 * contracts, restoring it fully before lifecycle checks. The actor/resource
 * registration and every MOT/SEQ pointer come from actual native constructors. */
static void stage78_check_r701_parameters(gh_enemy_actor *a)
{
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = a->entry.object.view.bytes;
  const uint8_t *r = a->entry.resource.bytes;
  const unsigned dep = word(p + 0x564);
  const uint32_t state = word(p + 0x2f4);
  const uint8_t mirror = p[0x17c3];
  const unsigned em24[] = {0x1610, 0x18c4, 0x18d0}, em25[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
  const unsigned em26[] = {0xe24, 0xe30, 0xe00, 0xdf4};
  const unsigned *rows = dep == 0x224 ? em24 : dep == 0x226 ? em26 : em25;
  const unsigned count = dep == 0x224 ? 3u : 4u;
  for (unsigned flip = 0; flip < 2; flip++)
    for (unsigned i = 0; i < count; i++)
      for (unsigned alt = 0; alt < 2; alt++) {
        put(p + 0x2f4, 0x1500);
        p[0x17c3] = (uint8_t)flip;
        const size_t mot = word(r + rows[i]), seq = word(r + rows[i] + 4 + 4 * alt);
        int (*valid)(const gh_actor_motion_bindings *, size_t, size_t, uint32_t, unsigned, uint16_t) =
            dep == 0x224   ? gh_r701_melee_parameters
            : dep == 0x226 ? gh_r701_em26_parameters
                           : gh_r702_em25_parameters;
        C(valid(&m->b, mot, seq, 0, 10, (uint16_t)(flip * 2)));
        C(!valid(&m->b, mot, seq + 1, 0, 10, (uint16_t)(flip * 2)));
        C(!valid(&m->b, mot, seq, 1, 10, (uint16_t)(flip * 2)));
        C(!valid(&m->b, mot, seq, 0, 9, (uint16_t)(flip * 2)));
        C(!valid(&m->b, mot, seq, 0, 10, 4));
      }
  if (dep == 0x226) {
    /* The same live type uses D40/D48 in the next pack. Neither
     * variant may select the alternate EM0F row. */
    for (unsigned v = 0; v < 2; ++v)
      for (unsigned side = 0; side < 2; ++side) {
        put(p + 0x2f4, 0x800u | (v << 24));
        p[0x17c3] = (uint8_t)v;
        const unsigned row = 0xd40 + side * 8;
        const size_t mot = word(r + row), seq = word(r + row + 4);
        C(mot && seq && mot < m->b.resource_bytes && seq < m->b.resource_bytes);
        C(gh_r701_em26_parameters(&m->b, mot, seq, 0, 5, 2 * v));
        C(gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 5, 2 * v));
        C(!gh_r701_em26_parameters(&m->b, mot, word(r + (row ^ 8) + 4), 0, 5, 2 * v));
        C(!gh_r701_em26_parameters(&m->b, mot, seq, 0, 5, 2 * !v));
        C(!gh_r701_em26_parameters(&m->b, mot, seq, 0, 10, 2 * v));
        ++a->entry.resource.source.generation;
        C(!gh_r701_em26_parameters(&m->b, mot, seq, 0, 5, 2 * v));
        --a->entry.resource.source.generation;
      }
  }
  put(p + 0x2f4, state);
  p[0x17c3] = mirror;
}
static void verify_stage78_native_entry_fixture(gh_disc *disc, const uint8_t *elf, size_t elf_bytes,
                                                unsigned room_id, unsigned kind)
{
  char path[40];
  snprintf(path, sizeof(path), "st%u/r%03x.dat", room_id >> 8, room_id);
  size_t rn, en, ln;
  uint8_t *rd = load(disc, path, &rn);
  snprintf(path, sizeof(path), "em/em%02x.dat", kind - 0x200);
  uint8_t *em = load(disc, path, &en), *language = load(disc, "etc/core_usa.bin", &ln);
  const uint64_t em_hash = hash(em, en), room_hash = hash(rd, rn);
  gh_bundle bundle, lang;
  gh_bundle_entry ems, idd;
  C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems));
  gh_heap *heap;
  gh_room_pools pools = {0};
  C(!gh_heap_create(64 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &bundle, heap));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t cold_pc = 0;
  C(!gh_hitarea_objects_construct_001fde00(init, &cold_pc));
  uint8_t save_data[GH_CORE_SAVE_BYTES] = {0}, scenario = 0, serial = 0, stop = 0, state = 0;
  float rate = 1;
  gh_core_save_view save = {save_data, sizeof(save_data)};
  gh_boot_work work = {.room = (uint16_t)room_id, .phase569 = 2, .canonical_rate574 = 1};
  C(!gh_core_save_system_init(save) && !gh_game_init_002a5b18(init, &work, &state, &rate, save));
  put((uint8_t *)&work + 0x5e4, 0x20000000);
  work.canonical_rate574 = 1;
  gh_game_prepare prepare = {0};
  gh_room_state room = {0};
  gh_em_scene_placements placements = {.stop_flag = &stop};
  int loaded = 0;
  C(!gh_game_prepare_002a5d40(&prepare, save, (uint16_t)room_id, &state) &&
    !gh_room_state_select_002bebc8(&prepare, (uint16_t)room_id, 0, &room) &&
    !gh_em_scene_load_native_00294b98(&placements, &room, &ems, &work, 0,
                                      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &loaded) &&
    loaded);
  const unsigned r805_rows[] = {0, 1, 2}, r701_rows[] = {2, 4, 15, 19, 20};
  const unsigned *selected = room_id == 0x805 ? r805_rows : r701_rows;
  const unsigned total = room_id == 0x805 ? 3u : 5u;
  C(word(ems.bytes + 4) == (room_id == 0x805 ? 3u : 23u));
  gh_enemy_request requests[5] = {{0}};
  uint32_t pc = 0;
  for (unsigned which = 0; which < total; which++) {
    const unsigned index = selected[which];
    uint8_t *saved = room.active + 12 + 24 * index;
    const unsigned stamp = saved[0x13];
    const uint32_t raw_flags = word(saved + 8);
    /* Exact original SetEm consumes bit31 and preserves every other bit. */
    C(!gh_enemy_set_data_flags_00295498(&room, (uint8_t)stamp, raw_flags & ~0x80000000u));
    int spawn = 0;
    int16_t hp = 0;
    C(!gh_enemy_request_from_room_00294ca0(&room, index, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                           requests + which, &spawn, &hp, &pc) &&
      spawn);
    gh_enemy_request *request = requests + which;
    C(request->object_kind == kind && request->entry_number == stamp &&
      gh_enemy_is_cem00_placement(request, (uint16_t)room_id));
    if (room_id == 0x805)
      C(request->appearance == 34 && !request->dependency_flags &&
        request->dependency_kind == (which ? 0x20cu : 0x24fu) &&
        request->flags == (which ? 0x44000000u : 0x44080000u));
    for (unsigned bad = 0; bad < 6; bad++) {
      gh_enemy_request denied = *request;
      if (!bad)
        denied.object_kind = 0x202;
      if (bad == 1)
        denied.dependency_kind = 0x200;
      if (bad == 2)
        denied.appearance = 0xff;
      if (bad == 3)
        denied.entry_number = 0xff;
      if (bad == 4)
        denied.dependency_flags ^= 0x80;
      if (bad == 5)
        denied.flags ^= 1;
      C(!(room_id == 0x805 ? gh_enemy_stage8_is_cem00_entry(&denied, 0x805)
                           : gh_enemy_stage7_is_cem00_entry(&denied, 0x701)));
    }
    C(!gh_enemy_is_cem00_placement(request, 0x100));
  }
  gh_stage_slots gs = {0}, rs = {0};
  gh_game_objects *global, *objects;
  int added = 0;
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &objects) &&
    !gh_stage_slots_reset(&gs, heap) && !gh_stage_slots_reset(&rs, heap));
  C(!gh_game_objects_add_pinned_001fece0(objects, kind, em, en, &added) && added &&
    !gh_game_objects_set_file_extent(objects, kind, em, en));
  gh_id_state *ids = calloc(1, sizeof(*ids));
  gh_id_runtime *id_runtime = NULL;
  gh_game_cockpit *cockpit = NULL;
  C(ids && !gh_bundle_open(language, ln, &lang) && !gh_id_find_language_data(&lang, &idd) &&
    !gh_id_system_init_002acc70(ids, &idd) && !gh_id_runtime_create(ids, 1, &id_runtime) &&
    !gh_id_runtime_set_path_policy(id_runtime, GH_ID_PATH_REFERENCE_NEAREST) &&
    !gh_game_cockpit_create(id_runtime, ids, &init->random, &cockpit) &&
    !gh_game_cockpit_initialize_00140c88(cockpit, save));
  uint32_t fog = 0;
  gh_enemy_entry_bindings b = {.init = init,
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
                               .policy = GH_STATIC_BINARY32_REFERENCE,
                               .boot_elf = elf,
                               .boot_elf_bytes = elf_bytes};
  size_t cn;
  uint8_t *core = load(disc, "etc/core.dat", &cn);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  C(effects && esp && emit &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, cn, &bundle));
  b.effects = effects;
  gh_motion_ik_globals ik = {0};
  C(!gh_motion_ik_globals_from_elf(&ik, elf, elf_bytes));
  gh_effect_create_bindings fx = {
      .storage = {effects, esp, emit, 0x100180, 0x26060, gh_effect_create_actor_match, effects},
      .work = &work,
      .random = &init->random};
  gh_game_scene_tables actors = {0};
  gh_game_math_globals math = {0};
  gh_camera_envelope camera = {0};
  gh_enemy_node_names names = {0};
  C(!gh_scene_actors_0012e670(&actors, &bundle) && !gh_game_math_globals_from_elf(&math, elf, elf_bytes) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff) &&
    !gh_game_camera_envelope_from_elf(&camera, elf, elf_bytes, &pc) &&
    !gh_enemy_node_names_from_elf(&names, elf, elf_bytes));
  gh_collision_pairs pairs = {0};
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_collision_scroll_mutation scroll = {0};
  gh_enemy_actor_bindings bindings = {.entry = b,
                                      .cockpit = cockpit,
                                      .ik = &ik,
                                      .canonical_rate = &work.canonical_rate574,
                                      .spawn_effect = &fx,
                                      .numeric_policy = GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                      .actors = &actors,
                                      .atan_coeff = camera.atan_coeff,
                                      .solids = &solids,
                                      .default_heap = heap,
                                      .node_names = &names,
                                      .shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE},
                                      .weapon_scroll = &scroll};

  gh_enemy_actor *native = calloc(total, sizeof(*native));
  C(native);
  for (unsigned which = 0; which < total; which++) {
    gh_enemy_actor *a = native + which;
    gh_game_title_player *actor = NULL;
    gh_actor_motion_status entered =
        gh_enemy_actor_enter_002905d0(a, &bindings, requests + which, 0, 0, &actor);
    if (entered)
      fprintf(stderr, "stage78 real entry R%X stamp%u status%d pc%X stage%u\n", room_id,
              requests[which].entry_number, entered, a->frontier, a->stage);
    C(!entered && actor == &a->entry.object && a->stage == 13 && a->entry.published && a->final.complete);
    gh_actor_model *model = &a->entry.initialize.model.model;
    gh_actor_motion *motion = &a->motion.motion;
    unsigned occurrence = 99;
    gh_bundle_entry md;
    C(!gh_enemy_model_occurrence_002ddea0(kind, requests[which].dependency_kind, &occurrence) &&
      occurrence == a->entry.initialize.model.occurrence &&
      !gh_enemy_bundle_find(em, en, "MD", occurrence, &md) && model->script.bytes == md.bytes &&
      model->script.size == md.size && gh_enemy_entry_model_has_registered_resource(model));
    const uint64_t generation = a->entry.resource.source.generation;
    a->entry.resource.source.generation++;
    C(!gh_enemy_entry_model_has_registered_resource(model));
    a->entry.resource.source.generation = generation;
    C(gh_enemy_entry_model_has_registered_resource(model));
    if (room_id == 0x805) {
      C(word(actor->view.bytes + 0x2f4) == 0x9400u && (word(actor->view.bytes + 0x250) & 2u) &&
        actor->view.bytes[0x623] == 1 && motion->motion.offset == word(em + 0x1f70) &&
        motion->sequence_offset == word(em + 0x1f74));
      const gh_effect_resource *bank = NULL;
      for (unsigned j = 0; j < 64; j++)
        if (effects->resources[j].kind == 0x64)
          bank = effects->resources + j;
      C(bank && bank->references == which + 1 && a->entry.initialize.effect_bank.bytes);
      gh_bundle_entry eff, tbl;
      gh_bundle embedded;
      C(!gh_enemy_bundle_find(em, en, "EFF", 1, &eff) && eff.bytes == em + word(em + 0x1ea8) &&
        !gh_bundle_open(eff.bytes, eff.size, &embedded) && !gh_bundle_find(&embedded, "TBL", 1, &tbl) &&
        bank->tbl1.bytes == tbl.bytes && bank->tbl1.size == tbl.size);
      for (unsigned member = 1; member <= 2; member++) {
        const size_t off = word(tbl.bytes + 4 * member);
        const uint8_t *est = tbl.bytes + off;
        const unsigned count = member == 1 ? 8u : 2u;
        C(off <= tbl.size && tbl.size - off >= 16 + count * 0x2f0 && word(est) == 0x545345u &&
          word(est + 4) == count);
        const uint8_t *seq = em + word(em + (member == 1 ? 0x1f74 : 0x1f7c));
        const unsigned fx = (unsigned)(seq[20] | seq[21] << 8);
        C(!memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && seq[22] == 1 && !seq[23] && !word(seq + fx) &&
          !seq[fx + 4] && !seq[fx + 5] && !seq[fx + 6] && seq[fx + 7] == 0x64 && seq[fx + 8] == member &&
          seq[fx + 9] == 0xff && seq[fx + 10] == 7 && !seq[fx + 11]);
      }
    } else {
      stage78_check_r701_parameters(a);
      stage78_check_em26_player_pair(disc,a,&ik);
    }
  }
  /* Non-LIFO release must leave each remaining real resource reference live. */
  for (unsigned pass = 0; pass < total; pass++) {
    const unsigned which = (pass + 1) % total;
    C(!gh_enemy_actor_shutdown_native(native + which));
    if (room_id == 0x805) {
      const gh_effect_resource *bank = NULL;
      for (unsigned j = 0; j < 64; j++)
        if (effects->resources[j].kind == 0x64)
          bank = effects->resources + j;
      C(pass + 1 == total ? !bank : (bank && bank->references == total - pass - 1));
    }
  }
  free(native);
  C(!gh_scene_actors_reset_0012e800(&actors) && !gh_collision_scroll_mutation_release(&scroll) &&
    !gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs) &&
    !gh_game_cockpit_destroy(cockpit));
  gh_id_runtime_destroy(id_runtime);
  free(ids);
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  free(init);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(em_hash == hash(em, en) && room_hash == hash(rd, rn));
  free(language);
  free(em);
  free(rd);
  free(core);
  free(esp);
  free(emit);
  free(effects);
}
