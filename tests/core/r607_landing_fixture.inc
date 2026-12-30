#include "game_room_death_dispatch.h"
#include "game_effects_frame.h"
#include "game_effect_node.h"
#include "game_enemy_damage.h"
#include "r607_jump_contact_fixture.inc"
static uint32_t r607_landing_clock(void *opaque)
{
  uint32_t *n = opaque;
  return (*n)++;
}
/* These landing fixtures exercise Effects directly at the real C1 issue
 * seam. All factories/EMS slots/resources and all mark/retire calls are native. */
static void verify_r607_landing(gh_disc *disc, const gh_enemy_actor_bindings *parent)
{
  size_t rn, en, cn;
  uint8_t *rd = load(disc, "st6/r607.dat", &rn), *em = load(disc, "em/em42.dat", &en),
          *core = load(disc, "etc/core.dat", &cn);
  C(en == 4803968);
  const uint64_t rh = hash(rd, rn), eh = hash(em, en), ch = hash(core, cn);
  gh_bundle bundle;
  gh_bundle_entry ems;
  C(!gh_bundle_open(rd, rn, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems));
  gh_heap *heap = NULL;
  gh_room_pools pools = {0};
  C(!gh_heap_create(64 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &bundle, heap));
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  uint32_t pc = 0;
  C(!gh_hitarea_objects_construct_001fde00(init, &pc) && !gh_game_enemy_reset_00290230(init));
  gh_boot_work work = {.room = 0x607, .phase569 = 2, .canonical_rate574 = 1};
  put((uint8_t *)&work + 0x5e4, 0x20000000);
  uint8_t saved[GH_CORE_SAVE_BYTES], scenario = 0, serial = 0, stop = 0;
  gh_core_save_view save = {saved, sizeof(saved)};
  C(!gh_core_save_system_init(save));
  gh_game_prepare prepare = {0};
  uint8_t state = 0;
  float rate = 1;
  gh_room_state room = {0};
  gh_em_scene_placements placements = {.stop_flag = &stop};
  int loaded = 0;
  C(!gh_game_init_002a5b18(init, &work, &state, &rate, save));
  work.canonical_rate574 = 1;
  C(!gh_game_prepare_002a5d40(&prepare, save, 0x607, &state) &&
    !gh_room_state_select_002bebc8(&prepare, 0x607, 0, &room) &&
    !gh_em_scene_load_native_00294b98(&placements, &room, &ems, &work, 0,
                                      GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &loaded) &&
    loaded);
  unsigned wanted = 0;
  for (unsigned i = 0; i < room.active[8]; i++) {
    const uint8_t *row = room.active + 12 + 24 * i;
    if (row[18] == 0x42 && (word(row + 8) & 0x80000000u))
      C(!gh_enemy_set_data_flags_00295498(&room, row[19], word(row + 8) & 0x7fffffffu));
    gh_enemy_request r = {0};
    int spawn = 0;
    int16_t vital = 0;
    C(!gh_enemy_request_from_room_00294ca0(&room, i, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &r, &spawn,
                                           &vital, &pc));
    if (spawn && gh_enemy_stage6_is_cem00_entry(&r, 0x607))
      wanted++;
    else
      room.active[12 + 24 * i + 0x14] = 1;
  }
  C(wanted == 10);
  gh_game_objects *objects = NULL, *global = NULL;
  gh_stage_slots rs = {0}, gs = {0};
  int added = 0;
  size_t a20n, a23n;
  uint8_t *a20 = load(disc, "em/em20.dat", &a20n), *a23 = load(disc, "em/em23.dat", &a23n);
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &objects) &&
    !gh_stage_slots_reset(&gs, heap) && !gh_stage_slots_reset(&rs, heap) &&
    !gh_game_objects_add_pinned_001fece0(objects, 0x242, em, en, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x242, em, en) &&
    !gh_game_objects_add_pinned_001fece0(objects, 0x220, a20, a20n, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x220, a20, a20n) &&
    !gh_game_objects_add_pinned_001fece0(objects, 0x223, a23, a23n, &added) && added &&
    !gh_game_objects_set_file_extent(objects, 0x223, a23, a23n));
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  C(effects && esp && emit &&
    !gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emit, 0x26060, core, cn, &bundle));
  gh_game_scene_tables actors = {0};
  C(!gh_scene_actors_0012e670(&actors, &bundle));
  gh_game_math_globals math = *parent->shapes.math;
  C(!gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_collision_pairs pairs = {0};
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  gh_collision_scroll_mutation scroll = {0};
  gh_enemy_actor_bindings b = *parent;
  uint32_t fog = 0;
  size_t elf_bytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(elf_bytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, elf_bytes));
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
                                      .policy = GH_STATIC_BINARY32_REFERENCE,
                                      .boot_elf = elf,
                                      .boot_elf_bytes = elf_bytes};
  b.actors = &actors;
  b.canonical_rate = &work.canonical_rate574;
  b.solids = &solids;
  b.default_heap = heap;
  b.weapon_scroll = &scroll;
  b.shapes = (gh_hitarea_shape_bindings){&pairs, &math, GH_STATIC_BINARY32_REFERENCE};
  gh_frame_random frame_random = {0};
  C(!gh_frame_seed_0031ceb8(&frame_random, &init->random, GH_FRAME_CHOP_REFERENCE));
  gh_em_resource_bindings rb = {.em = &placements,
                                .room = &room,
                                .room_objects = objects,
                                .work = &work,
                                .scenario14 = &scenario,
                                .frame_random = &frame_random,
                                .save = save,
                                .elf = elf,
                                .elf_bytes = elf_bytes};
  gh_em_resource_prefix prefix = {0};
  C(gh_em_resources_00294ca0(&prefix, &rb) == GH_PLACE_UNSUPPORTED && prefix.prefix_complete &&
    prefix.frontier == 0x2905d0);
  gh_enemy_ems_bindings eb = {.actor = b};
  gh_enemy_ems *owner = NULL;
  int detail = 0;
  const gh_scene_placement_status spawned =
      gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail);
  if (spawned || serial != 10)
    fprintf(stderr, "R607 EMS spawn status%d pc%X detail%d serial%u cursor%u stage%u owner%u\n", spawned,
            pc, detail, serial, prefix.spawn_cursor, prefix.stage, owner != NULL);
  C(!spawned && owner && serial == 10);
  verify_r607_jump_contact(owner,init,&pools,&work);
  const unsigned stamps[] = {4, 6, 12};
  gh_enemy_actor *selected[3] = {0};
  gh_effect_create_call created[3] = {0};
  gh_effect_release_bindings storage = {.effects = effects,
                                        .esp = esp,
                                        .esp_bytes = 0x100180,
                                        .emitters = emit,
                                        .emitter_bytes = 0x26060,
                                        .actor_match = gh_effect_create_actor_match,
                                        .context = effects};
#ifdef GH_TEST_R607_MELEE
 gh_effects_frame_globals globals = {0};
 verify_r607_melee_fx(owner,&b,&storage,elf,elf_bytes,disc,&globals);
#endif
  for (unsigned i = 0; i < 3; i++) {
    gh_game_title_player *body = NULL;
    uint32_t handle = 0;
    gh_enemy_ems_live live = {0};
    C(!gh_enemy_manager_get_00290868(init, (uint8_t)stamps[i], &body) && body &&
      !gh_enemy_ems_handle_for_actor(owner, body, &handle) && !gh_enemy_ems_live_at(owner, handle, &live) &&
      live.enemy202);
    gh_enemy_actor *a = selected[i] = live.enemy202;
    uint8_t *p = body->view.bytes;
    gh_actor_motion *m = &a->motion.motion;
    const uint8_t *r = a->entry.resource.bytes;
    const unsigned row = i == 1 ? 0x1114 : 0x10c;
    put(p + 0x2f4, 0x37500);
    p[0x17c3] = 0;
    gh_actor_motion_call call = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, word(r + row), word(r + row + 4), 0,
                                                     3, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&call) && call.complete);
    gh_effect_create_bindings fx = {.storage = storage,
                                    .work = &work,
                                    .random = &init->random,
                                    .model = live.model,
                                    .atan_coeff = b.atan_coeff};
    const gh_game_mt mt = init->random;
    const size_t old = m->original_call.candidate_offset;
    for (unsigned bad = 0; bad < 2; bad++) {
      if (!bad)
        m->original_call.candidate_offset++;
      else
        a->entry.resource.source.generation++;
      gh_effect_create_call denied = {0};
      C(!gh_effect_create_enemy_death_part0_00306900(&denied, &body->view, -1) &&
        gh_game_effect_create_00306528(&denied, &fx) == GH_EFFECT_UNSUPPORTED &&
        denied.frontier == 0x306900 && !denied.complete && !memcmp(&mt, &init->random, sizeof(mt)));
      m->original_call.candidate_offset = old;
      if (bad)
        a->entry.resource.source.generation--;
    }
    C(!gh_effect_create_enemy_death_part0_00306900(created + i, &body->view, -1) &&
      !gh_game_effect_create_00306528(created + i, &fx) && created[i].complete && created[i].count == 1);
    gh_effect_emitter_view v;
    C(!gh_effect_create_emitter_at(effects, created[i].slot, &v) &&
      gh_effect_stamp19_death_part_is_bound(&v) && v.part == live.model->parts && v.actor == v.selector);
    a->entry.resource.source.generation++;
    C(!gh_effect_stamp19_death_part_is_bound(&v));
    a->entry.resource.source.generation--;
  }
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
#ifndef GH_TEST_R607_MELEE
  gh_effects_frame_globals globals = {0};
#endif
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0;
  C(globals.initialized||!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
  gh_effects_frame_bindings fb = {.storage = storage,
                                  .work = &work,
                                  .init = init,
                                  .current_player = &player.view,
                                  .globals = &globals,
                                  .profile = &profile,
                                  .clock = r607_landing_clock,
                                  .clock_context = &clock,
                                  .atan_coeff = b.atan_coeff,
                                  .policy = GH_STATIC_BINARY32_REFERENCE,
                                  .actors = &actors};
  unsigned age = 0;
  for (; age < 120; age++) {
    gh_game_effects_frame frame = {0};
    const gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &fb);
    if (status)
      fprintf(stderr, "R607 landing frame%u pc%X stage%u emitter%u esp%u status%d\n", age, frame.frontier,
              frame.stage, frame.emitter_index, frame.esp_index, status);
    C(!status);
    unsigned remaining = 0;
    for (unsigned i = 0; i < 3; i++) {
      gh_effect_emitter_view v;
      remaining +=
          !gh_effect_create_emitter_at(effects, created[i].slot, &v) && v.serial == created[i].serial;
    }
    if (!remaining)
      break;
  }
  C(age < 120);
  unsigned slots[3][64] = {{0}}, counts[3] = {0};
  uint32_t serials[3][64] = {{0}};
  for (unsigned slot = 0; slot < 1024; slot++) {
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(effects, slot, &v))
      continue;
    for (unsigned i = 0; i < 3; i++)
      if (v.actor == &selected[i]->entry.object.view) {
        C(v.type == 0x1a && gh_effect_knockdown_esp_is_bound(effects, &v) && v.parent_emitter == -1 &&
          !v.parent_serial && counts[i] < 64);
        slots[i][counts[i]] = slot;
        serials[i][counts[i]++] = v.serial;
        C(!gh_effect_create_esp_pause_002fbe50(effects, slot, v.serial, &pc));
      }
  }
  for (unsigned i = 0; i < 3; i++)
    C(counts[i]);
  /* Reuse the old emitter slot before mark: children retain their own birth. */
  const uint32_t origin[3] = {0, 0, 0};
  gh_effect_create_call reuse = {0};
  gh_effect_create_bindings other = {
      .storage = storage, .work = &work, .random = &init->random, .atan_coeff = b.atan_coeff};
  C(!gh_effect_create_om_sparkle_begin_00306838(&reuse, origin) &&
    !gh_game_effect_create_00306528(&reuse, &other) && reuse.complete);
  gh_audio_registry *registry = NULL;
  gh_se_mix mix;
  gh_se_voice_engine *voices = NULL;
  max_align_t unused = {0};
  C(!gh_audio_registry_create(&registry) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, (gh_audio_output *)&unused, &mix, &voices));
  C(!gh_game_title_player_release(&player));
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, &actors, heap));
  gh_scene_meshes meshes = {.pools = &pools};
  gh_room_death_bindings db = {.scroll_meshes = &meshes,
                               .hitarea = init,
                               .pairs = &pairs,
                               .dynamic = &dynamic,
                               .effects = effects,
                               .voices = voices,
                               .enemies = owner,
                               .enemy = {.effects = effects,
                                         .dynamic = &dynamic,
                                         .release_effect = stage2_release_weapon_effect,
                                         .effect_context = &storage,
                                         .voices = voices}};
  gh_room_death_dispatch death = {0};
  /* Real312708 mark and two30F8B0 visits leave the canonical manager
  * published while setting E0000000, exactly as s800..805 demonstrate. */
  for (unsigned stamp = 0; stamp < 64; stamp++) {
    gh_game_title_player *actor = NULL;
    C(!gh_enemy_manager_get_00290868(init, (uint8_t)stamp, &actor));
    if (!actor)
      continue;
    uint32_t handle = 0;
    C(!gh_enemy_ems_handle_for_actor(owner, actor, &handle));
    gh_enemy_death_mark mark = {.release_placements = 1};
    C(!gh_enemy_death_mark_00312708(&mark, owner, handle, voices, &pc));
  }
  for (unsigned pass = 0; pass < 2; pass++) {
    gh_room_pool_status status = gh_room_death_dispatch_0030f8b0(&death, &db);
    if (status)
      fprintf(stderr, "R607 mark pass%u pc%X handle%u status%d\n", pass, death.frontier,
              death.blocked_handle, status);
    C(!status);
  }
  for (unsigned i = 0; i < 3; i++)
    C(selected[i]->entry.published &&
      (word(selected[i]->entry.object.view.bytes + 0x250) & 0xe0000000u) == 0xe0000000u);
  const gh_game_mt unchanged = init->random;
  for (unsigned i = 0; i < 3; i++) {
    gh_enemy_actor *a = selected[i];
    int refs = 0;
    a->entry.resource.source.generation++;
    C(!gh_effect_create_prepare_actor_retirement(effects, &a->entry.object.view) &&
      !gh_effect_create_actor_has_live_refs(effects, &a->entry.object.view, &refs) && refs);
    a->entry.resource.source.generation--;
  }
  /* The direct room-exit consumer verifies the genuine raw242 model,
  * while the upper death dispatcher correctly uses its202 controller. */
  C(!gh_effect_create_quiesce_actor_room_exit(effects, &selected[1]->entry.object.view));
  for (unsigned i = 0; i < 3; i++)
    if (i != 1) {
      int refs = 1;
      C(!gh_effect_create_prepare_actor_retirement(effects, &selected[i]->entry.object.view) &&
        !gh_effect_create_actor_has_live_refs(effects, &selected[i]->entry.object.view, &refs) && !refs);
      for (unsigned j = 0; j < counts[i]; j++) {
        gh_effect_esp_view v;
        C(!gh_effect_create_esp_at(effects, slots[i][j], &v) && v.serial == serials[i][j] && !v.actor &&
          !v.selector && v.retired_actor.valid);
      }
    }
  C(!memcmp(&unchanged, &init->random, sizeof(unchanged)));
  for (unsigned pass = 0; pass < 4; pass++) {
    const gh_room_pool_status status = gh_room_death_dispatch_0030f8b0(&death, &db);
    if (status)
      fprintf(stderr, "R607 physical retire pass%u pc%X handle%u status%d\n", pass, death.frontier,
              death.blocked_handle, status);
    C(!status);
  }
  C(!gh_collision_pairs_step_002b9d58(&pairs, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    !gh_collision_pairs_step_002b9d58(&pairs, GH_STATIC_BINARY32_REFERENCE, &pc));
  C(!init->enemy_top && !init->enemy_last && !gh_enemy_ems_release_native(&owner, &pc) && !owner &&
    gh_collision_solid_units_empty(&solids) && !gh_collision_pair_shapes_have_live(&pairs));
  C(!gh_scene_dynamic_release(&dynamic));
  gh_se_voice_destroy(voices);
  gh_audio_registry_destroy(registry);
  C(!gh_collision_scroll_mutation_release(&scroll));
  gh_scene_ray_triangle_state_release(&actors);
  C(!gh_game_object_pool_release_001fdfa8(init, &pc) && !gh_collision_pairs_release(&pairs));
  gh_game_objects_destroy(objects);
  gh_game_objects_destroy(global);
  C(!gh_effect_create_begin_native_shutdown(effects));
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  C(rh == hash(rd, rn) && eh == hash(em, en) && ch == hash(core, cn));
  free(elf);
  free(init);
  free(effects);
  free(esp);
  free(emit);
  free(rd);
  free(em);
  free(core);
  free(a20);
  free(a23);
  puts(
      "PASS original R607 EMS/MD0 MD1 MD2 landing58:2 emitter and ESP lifetime, reused source, stale C1/resource refusal, native312708+30F8B0 published/marked retirement");
}
