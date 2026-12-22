#include "game_enemy_2ad.h"
#include "game_effects_frame.h"
static uint32_t later_emad_clock(void *context)
{
  return ++*(uint32_t *)context;
}
/* Real AD owner; no legacy CEM/heavy cast. */
static gh_object_step_status later_emad_destroy(void *opaque, const gh_object_trans_request *r,
                                                const gh_boot_work *work, uint32_t *pc)
{
  r206_ems_retire_context *c = opaque;
  (void)work;
  c->invokes++;
  C(r->kind == GH_OBJECT_TRANS_DESTROY && r->argument == 3 && !r->this_delta &&
    r->original_vtable == 0x44a528 && r->original_entry == 0x28e068);
  return gh_enemy_ems_destroy_detached_mode3(c->owner, &c->call, r->handle, &r->actor, &c->bindings, pc)
             ? GH_OBJSTEP_UNSUPPORTED
             : GH_OBJSTEP_OK;
}
static void verify_later_emad_entry(gh_disc *disc, const gh_enemy_actor_bindings *parent, uint16_t target,
                                    int completed)
{
  const int common3 = 0;
  const int arms = target == 0x201, street = target == 0x205, bosses = target == 0x203,
            heavy3 = (target == 0x300 || target == 0x304 || target == 0x305) && !common3;
  char room_path[24];
  snprintf(room_path, sizeof(room_path), "st%u/r%03x.dat", target >> 8, target);
  char stage3_path[24];
  snprintf(stage3_path, sizeof(stage3_path), "st3/r%03x.dat", target);
  size_t rn, en, cn, hn, an, xn, bn, sn;
  uint8_t *rd = load(disc,
                     (heavy3 || common3) ? stage3_path
                     : arms              ? "st2/r201.dat"
                     : street            ? "st2/r205.dat"
                     : bosses            ? "st2/r203.dat"
                                         : room_path,
                     &rn),
          *em = load(disc,
                     (heavy3 || common3) ? "em/em0b.dat"
                     : arms              ? "em/em08.dat"
                     : street            ? "em/em01.dat"
                     : bosses            ? "em/em06.dat"
                                         : "em/em0a.dat",
                     &en),
          *core = load(disc, "etc/core.dat", &cn),
          *heavy = load(disc, target == 0x402 ? "em/ema7.dat" : "em/ema2.dat", &hn),
          *scenery = load(disc, "em/emad.dat", &an), *aux = load(disc, "em/em20.dat", &xn);
  uint8_t *weapon_b7 = load(disc, "om/omb7.dat", &bn), *shield = load(disc, "om/om66.dat", &sn);
  size_t tooln = 0;
  uint8_t *tool = load(disc, "om/om79.dat", &tooln);
  C(tooln == 15712);
  const uint64_t room_hash = hash(rd, rn), em_hash = hash(em, en), shield_hash = hash(shield, sn),
                 tool_hash = hash(tool, tooln);
  gh_bundle bundle;
  gh_bundle_entry ems;
  C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems) &&
    ems.size == ((heavy3 || common3) ? (target == 0x300   ? 1536
                                        : target == 0x304 ? 1600
                                                          : 128)
                 : arms              ? 1216
                 : street            ? 832
                 : bosses            ? 256
                                     : (target==0x503?704:target==0x802?1152:target == 0x607 ? 768 : 1536)) &&
    ems.bytes[4] == ((heavy3 || common3) ? (target == 0x300   ? 23
                                            : target == 0x304 ? 24
                                                              : 1)
                     : arms              ? 18
                     : street            ? 12
                     : bosses            ? 3
                                         : (target==0x503?10:target==0x802?17:target == 0x607 ? 11 : 23)) &&
    en == ((heavy3 || common3) ? 5366464
           : arms              ? 4093120
           : street            ? 5101120
           : bosses            ? 3746112
                               : 4351616));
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
  const uint32_t complete_mask = target==0x503?0x200u:target==0x802?0x40u:target == 0x607 ? 0x100u : 0x80u;
  put(saved + 0x14, completed ? complete_mask : 0x4000u);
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
  const unsigned kinds[] = {(heavy3 || common3) ? 0x20b
                            : arms              ? 0x208
                            : street            ? 0x201
                            : bosses            ? 0x206
                                                : 0x20a,
                            target == 0x402 ? 0x2a7 : 0x2a2, 0x2ad, 0x220};
  const uint8_t *data[] = {em, heavy, scenery, aux};
  const size_t sizes[] = {en, hn, an, xn};
  for (unsigned i = 0; i < 4; i++)
    C(!gh_game_objects_add_pinned_001fece0(objects, kinds[i], data[i], sizes[i], &added) && added &&
      !gh_game_objects_set_file_extent(objects, kinds[i], data[i], sizes[i]));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x379, tool, tooln, &added) && added &&
    !gh_game_objects_set_file_extent(global, 0x379, tool, tooln));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x3b7, weapon_b7, bn, &added) && added &&
    !gh_game_objects_set_file_extent(global, 0x3b7, weapon_b7, bn) &&
    !gh_game_objects_add_pinned_001fece0(global, 0x366, shield, sn, &added) && added &&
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
  uint8_t original_page[64 * 24];
  const unsigned rows = room.active[8];
  C(rows == (target==0x503?10u:target==0x802?17u:target == 0x607 ? 11u : 23u));
  memcpy(original_page, room.active + 12, rows * 24);
  unsigned selected = ~0u;
  for (unsigned i = 0; i < rows; i++) {
    gh_enemy_request request;
    int spawn;
    int16_t hp;
    C(!gh_enemy_request_from_room_00294ca0(&room, i, b.numeric_policy, &request, &spawn, &hp, &pc));
    if (spawn && gh_enemy2ad_is_room_supported_profile(&request, target)) {
      C(selected == ~0u);
      selected = i;
    } else
      room.active[12 + i * 24 + 0x14] = 1;
  }
  C(selected == rows - 1);
  gh_enemy_request request;
  int spawn;
  int16_t hp;
  C(!gh_enemy_request_from_room_00294ca0(&room, selected, b.numeric_policy, &request, &spawn, &hp, &pc) &&
    spawn && request.object_kind == 0x2ad && request.dependency_kind == 0x2ad && !request.appearance &&
    !request.flags && !request.dependency_flags && request.entry_number == (target == 0x607 ? 23u : 63u));
  for (unsigned bad = 0; bad < 7; bad++) {
    gh_enemy_request wrong = request;
    uint16_t wrong_room = bad == 6 ? 0x608 : target;
    if (!bad)
      wrong.flags = 1;
    if (bad == 1)
      wrong.dependency_flags = 1;
    if (bad == 2)
      wrong.object_kind = 0x2a2;
    if (bad == 3)
      wrong.dependency_kind = 0x2a2;
    if (bad == 4)
      wrong.entry_number = 62;
    if (bad == 5)
      wrong.appearance = 1;
    C(!gh_enemy2ad_is_room_supported_profile(&wrong, wrong_room));
    gh_enemy_entry refused = {0};
    int returned = 1;
    const gh_game_mt mt = init->random;
    const size_t used = gh_heap_used(heap);
    work.room = wrong_room;
    C(gh_enemy_entry_prepare_2ad_002905d0(&refused, &b.entry, &wrong, &returned) ==
          GH_ACTOR_MODEL_UNSUPPORTED &&
      !returned && !refused.published && !refused.object.allocation.pointer && !serial &&
      gh_heap_used(heap) == used && !memcmp(&mt, &init->random, sizeof(mt)));
    work.room = target;
  }
  C(gh_em_resources_00294ca0(&prefix, &rb) == GH_PLACE_UNSUPPORTED && prefix.prefix_complete &&
    prefix.frontier == 0x2905d0);
  const gh_game_mt initial_rng = init->random;
  gh_scene_placement_status status = gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail);
  if (status)
    fprintf(stderr, "AD R%X complete%d spawn status%d pc%X detail%d cursor%u\n", target, completed, status,
            pc, detail, prefix.spawn_cursor);
  C(!status && owner && !pc && prefix.stage == 9 && prefix.spawn_cursor == rows && serial == 1);
  gh_game_mt expected = initial_rng;
  unsigned draws = 0;
  uint32_t value;
  while (memcmp(&expected, &init->random, sizeof(expected)) && draws < 64) {
    C(!gh_game_mt_next_0030f348(&expected, &value));
    draws++;
  }
  fprintf(stderr, "AD R%X complete%d MT%u\n", target, completed, draws);
  C(completed ? !draws : draws == 3);
  const gh_game_mt stable = init->random;
  const size_t stable_used = gh_heap_used(heap);
  C(!gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail) && serial == 1 &&
    stable_used == gh_heap_used(heap) && !memcmp(&stable, &init->random, sizeof(stable)));
  gh_game_title_player *actor = NULL;
  C(!gh_enemy_manager_get_00290868(init, request.entry_number, &actor));
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, &actors, heap));
  if (completed) {
    C(!actor && !init->enemy_top && !init->enemy_last);
  } else {
    C(actor);
    uint32_t handle = 0;
    gh_enemy_ems_live live = {0};
    C(!gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
      !gh_enemy_ems_live_at(owner, handle, &live) && live.actor == actor && live.enemy2ad &&
      live.enemy2ad->stage == 7 && live.model->ready && actor->view.original_vtable214 == 0x44a528);
    gh_enemy2ad_init *ap = (gh_enemy2ad_init *)live.enemy2ad->prefix;
    C(ap && ap->stage == 4 && ap->actor == &actor->view && word(actor->view.bytes + 0x1538) == 0x2ad &&
      actor->view.bytes[0x1541] == request.entry_number);
    gh_object_view resource;
    C(!gh_game_objects_find(objects, 0x2ad, &resource));
    gh_object_view stale = resource;
    stale.source.generation++;
    int returned = 1;
    C(gh_enemy2ad_init_prefix_0028e0e0(ap, ap->actor, &request, &stale, &work, save, effects, &pools, heap,
                                       &fog, b.cockpit, &init->random, b.entry.policy,
                                       &returned) == GH_ACTOR_MODEL_BUSY &&
      !returned && !memcmp(&stable, &init->random, sizeof(stable)));
    int borrowed = 0;
    gh_effect_view backing;
    C(!gh_enemy2ad_effect_data(&resource, &backing) &&
      !gh_effect_create_source_has_live_refs(effects, backing.bytes, backing.size, &borrowed) && borrowed);
    gh_audio_registry *registry = NULL;
    gh_se_mix mix;
    gh_se_voice_engine *voices = NULL;
    max_align_t unused_output;
    C(!gh_audio_registry_create(&registry) &&
      !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
      !gh_se_voice_create(registry, (gh_audio_output *)&unused_output, &mix, &voices));
    gh_enemy_manager_remove remove = {.r200_release_all = gh_enemy_room_releases_placements(target)};
    int removed = 0;
    C(!gh_enemy_ems_remove_00290770(owner, &remove, handle, voices, &removed, &pc) && removed);
    gh_effect_release_bindings release = {.effects = effects,
                                          .esp = esp,
                                          .esp_bytes = 0x100180,
                                          .emitters = emit,
                                          .emitter_bytes = 0x26060,
                                          .actor_match = gh_effect_create_actor_match,
                                          .context = effects};
    r206_ems_retire_context context = {.owner = owner,
                                       .bindings = {.effects = effects,
                                                    .dynamic = &dynamic,
                                                    .voices = voices,
                                                    .release_effect = stage2_release_weapon_effect,
                                                    .effect_context = &release}};
    gh_game_object_step trans = {0};
    C(!gh_game_object_step_construct_002c53a8(&trans, init));
    const gh_object_move_bindings resolver = {r206_ems_resolve, r206_ems_unused_move, &context, elf,
                                              elf_bytes};
    const gh_object_trans_bindings destroy = {
        .invoke = later_emad_destroy, .context = &context, .erase = r206_ems_erase};
    C(!gh_game_object_step_bind_live(&trans, &resolver) &&
      !gh_game_object_step_bind_trans(&trans, &destroy));
    int erased = 0;
    for (unsigned age = 0; age < 3; age++) {
      if (age == 2) {
        C(!gh_actor_model_sound_borrow(live.model));
        C(gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) ==
              GH_OBJSTEP_UNSUPPORTED &&
          pc == 0x1496c0 && !erased && live.model->ready);
        C(!gh_actor_model_sound_return(live.model));
        C(init->hitarea_cold_constructed && !init->hitarea_native);
        init->hitarea_cold_constructed = 0;
        C(gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) ==
              GH_OBJSTEP_UNSUPPORTED &&
          pc == 0x1fe370 && !erased);
        init->hitarea_cold_constructed = 1;
        init->object_pool[0x4a] = 1;
        C(gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc) ==
              GH_OBJSTEP_UNSUPPORTED &&
          pc == 0x1fe370 && !erased);
        init->object_pool[0x4a] = 0;
      }
      gh_object_step_status result =
          gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc);
      if (result && age == 2 && pc == 0x305778) {
        C(context.call.stage == 2 && !erased);
        gh_effects_frame_globals globals = {0};
        gh_game_scene_aux profile = {0};
        gh_game_effects_frame frame = {0};
        uint32_t clock = 0;
        C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
        const gh_effects_frame_bindings fb = {.storage = release,
                                              .work = &work,
                                              .init = init,
                                              .globals = &globals,
                                              .profile = &profile,
                                              .clock = later_emad_clock,
                                              .clock_context = &clock,
                                              .atan_coeff = b.atan_coeff,
                                              .policy = GH_STATIC_BINARY32_REFERENCE,
                                              .actors = &actors};
        for (unsigned tick = 0; result && tick < 16; tick++) {
          gh_effect_status fx = gh_game_effects_frame_update_0030f228(&frame, &fb);
          if (fx)
            fprintf(stderr, "AD drain R%X tick%u status%d pc%X\n", target, tick, fx, frame.frontier);
          C(!fx);
          result = gh_object_live_trans_one_0030f650(&trans, &pools, &work, handle, &erased, &pc);
        }
      }
      if (result)
        fprintf(stderr, "AD mode3 R%X age%u status%d pc%X stage%u\n", target, age, result, pc,
                context.call.stage);
      C(!result && erased == (age == 2));
    }
    C(context.call.stage == 7 && context.erases == 1);
    gh_se_voice_destroy(voices);
    gh_audio_registry_destroy(registry);
  }
  C(!gh_enemy_ems_release_native(&owner, &pc) && !owner && !init->enemy_top && !init->enemy_last &&
    gh_collision_solid_units_empty(&solids));
  C(!gh_scene_dynamic_release(&dynamic));
  for (unsigned i = 0; i < rows; i++)
    if (i != selected) {
      C(room.active[12 + i * 24 + 0x14] == 1);
      room.active[12 + i * 24 + 0x14] = original_page[i * 24 + 0x14];
      C(!memcmp(room.active + 12 + i * 24, original_page + i * 24, 24));
    }
  memcpy(room.active + 12, original_page, rows * 24);
  free(elf);
  C(!gh_collision_scroll_mutation_release(&scroll));
  gh_scene_ray_triangle_state_release(&actors);
  C(!gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs));
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(room_hash == hash(rd, rn) && em_hash == hash(em, en) && shield_hash == hash(shield, sn) &&
    tool_hash == hash(tool, tooln));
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
  free(weapon_b7);
  free(shield);
  free(tool);
  printf(
      "PASS real R%03X AD stamp%u completed%d original save mask/EMS/source-generation/tuple negatives, FX borrow guard and native manager/mode3; heap0, excluded page restored\n",
      target, request.entry_number, completed);
}
