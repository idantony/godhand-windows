#include "game_enemy_3031.h"
#include "ema8_timer_cue_fixture.inc"
#include "game_actor_model_trans.h"
#include "game_actor_render.h"
static unsigned later_special_kind;
static uint32_t later_special_frame_clock(void *context){(void)context;return 0;}
/* Four original Init lottery outcomes, chosen by seed rather than raw edits. */
static unsigned later_heavy_offer_kind;
static gh_actor_motion_status later_heavy_unexpected_offer(void *context, gh_om_box_item_drop *drop,
                                                           const gh_actor_model *model, uint32_t handle,
                                                           uint32_t *pc)
{
  (void)context;
  (void)drop;
  (void)model;
  (void)handle;
  *pc = 0x2923e8;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
/* Real authored pages, explicitly isolate only the original heavy rows. */
static gh_object_step_status later_heavy_destroy(void *opaque, const gh_object_trans_request *r,
                                                 const gh_boot_work *work, uint32_t *pc)
{
  r206_ems_retire_context *c = opaque;
  (void)work;
  c->invokes++;
  C(r->kind == GH_OBJECT_TRANS_DESTROY && r->argument == 3 && !r->this_delta &&
    (later_special_kind?(r->original_vtable==(later_special_kind==0x230?0x447ba0u:0x447d48u)&&
      r->original_entry==(later_special_kind==0x230?0x2772f8u:0x2780c0u)):
      (r->original_vtable == 0x448ca0 && r->original_entry == 0x284a90)));
  return gh_enemy_ems_destroy_detached_mode3(c->owner, &c->call, r->handle, &r->actor, &c->bindings, pc)
             ? GH_OBJSTEP_UNSUPPORTED
             : GH_OBJSTEP_OK;
}
/* Explicit native no-loaded-bank branch, not a PCM or bank-admission test. */
static gh_actor_motion_status later_heavy_no_bank(void *context, const gh_motion_sound_request *q,
                                                  uint32_t *handle, uint32_t *pc)
{
  int32_t bank = -2;
  C(q && q->bank == 1 && q->program >= 0x5a && q->program <= 0x5f && q->actor && q->model &&
    q->actor->bytes == q->model->root.bytes && gh_enemy_entry_model_is_registered_heavy(q->model) &&
    (word(q->actor->bytes + 0x564) == 0x2a2 ||
     (q->model->enemy_entry->request.object_kind == 0x2a8 &&
      (word(q->actor->bytes + 0x564) == 0x2a3 || word(q->actor->bytes + 0x564) == 0x2a6))) &&
    !q->other_actor && !q->part && !q->argument7 && !q->argument8);
  C(!gh_enemy_se_resolve_002cb418(context, word(q->actor->bytes+0x564), &bank) && bank == -1);
  *handle = *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static gh_player_target_status later_heavy_target(void *context, uint32_t handle,
                                                  gh_title_player_view *view, uint32_t *pc)
{
  gh_enemy_ems_live live = {0};
  *pc = 0;
  if (gh_enemy_ems_live_at(context, handle, &live) || !live.actor)
    return GH_PLAYER_TARGET_UNSUPPORTED;
  *view = live.actor->view;
  return GH_PLAYER_TARGET_OK;
}
static void verify_later_heavy_entry(gh_disc *disc, const gh_enemy_actor_bindings *parent, uint16_t target)
{
  const int special=later_special_kind!=0;
  const int ema8=!special&&(target==0x600||target==0x601);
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
          *heavy = load(disc,
                        special           ? (later_special_kind == 0x230 ? "em/em30.dat" : "em/em31.dat")
                        : ema8            ? "em/ema8.dat"
                        : target == 0x402 ? "em/ema7.dat"
                        : (target == 0x501 || target == 0x503 || target == 0x508) ? "em/ema4.dat"
                                                                                  : "em/ema2.dat",
                        &hn),
          *scenery = load(disc, "em/emad.dat", &an),
          *aux = load(disc, special && target == 0x600 ? "em/em09.dat" : "em/em20.dat", &xn);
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
                                     : (target == 0x608                      ? 448
                                        : target == 0x600                    ? 2048
                                        : target == 0x601                    ? 1472
                                        : target == 0x501                    ? 1088
                                        : target == 0x503 || target == 0x508 ? 704
                                        : target == 0x402                    ? 960
                                                                             : 1536)) &&
    ems.bytes[4] == ((heavy3 || common3) ? (target == 0x300   ? 23
                                            : target == 0x304 ? 24
                                                              : 1)
                     : arms              ? 18
                     : street            ? 12
                     : bosses            ? 3
                                         : (target == 0x608                      ? 6
                                            : target == 0x600                    ? 31
                                            : target == 0x601                    ? 22
                                            : target == 0x501                    ? 16
                                            : target == 0x503 || target == 0x508 ? 10
                                            : target == 0x402                    ? 14
                                                                                 : 23)) &&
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
                            special                                                   ? later_special_kind
                            : ema8                                                    ? 0x2a8
                            : target == 0x402                                         ? 0x2a7
                            : (target == 0x501 || target == 0x503 || target == 0x508) ? 0x2a4
                                                                                      : 0x2a2,
                            0x2ad, special && target == 0x600 ? 0x209 : 0x220};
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
  gh_frame_random preload_aux={.auxiliary_word=257,.policy=GH_FRAME_CHOP_REFERENCE};
  gh_em_resource_bindings rb = {.em = &placements,
                                .room = &room,
                                .room_objects = objects,
                                .work = &work,
                                .scenario14 = &scenario,
                                .frame_random = &preload_aux,
                                .save = save,
                                .elf = elf,
                                .elf_bytes = elf_bytes};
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
  if (special) {
    eb.actor.effect = stage2_release_weapon_effect;
    eb.actor.effect_context = &eb.effects_2ad.storage;
    eb.actor.spawn_effect = &eb.effects_2ad;
    eb.effects_2ad.storage.actor_match = gh_effect_create_actor_match;
    eb.effects_2ad.storage.context = effects;
  }
  uint8_t original_page[64 * 24];
  const unsigned rows = room.active[8];
  C(rows <= 64);
  memcpy(original_page, room.active + 12, rows * 24);
  unsigned selected[6], count = 0;
  for (unsigned i = 0; i < rows; i++) {
    gh_enemy_request request;
    int spawn;
    int16_t hp;
    C(!gh_enemy_request_from_room_00294ca0(&room, i, b.numeric_policy, &request, &spawn, &hp, &pc));
    const uint8_t *raw_row = room.active + 12 + i * 24;
    const int deferred = target == 0x503 && i == 8 && raw_row[16] == 5 && raw_row[17] == 0xa2 &&
                         raw_row[18] == 0xa4 && raw_row[19] == 22 && word(raw_row + 8) == 0x80000000u &&
                         !word(raw_row + 12);
    if ((spawn && (special?gh_enemy3031_is_entry(&request,target):gh_enemy2a2_is_later_entry(&request, target))) || deferred) {
      C(count < 6);
      selected[count++] = i;
    } else
      room.active[12 + i * 24 + 0x14] = 1;
  }
  C(count == (special?(later_special_kind==0x231?5u:1u):target == 0x402 ? 6u : target == 0x606 ? 5u : ema8?3u:1u));
  const gh_scene_placement_status resources=gh_em_resources_00294ca0(&prefix,&rb);
  C(prefix.prefix_complete&&(target==0x503?!resources&&prefix.stage==9:resources==GH_PLACE_UNSUPPORTED&&prefix.frontier==0x2905d0));
  if (later_heavy_offer_kind) {
    C(target == 0x503);
    unsigned seed;
    gh_game_mt candidate;
    uint32_t timer, loot, bonus;
    for (seed = 1; seed < 4096; seed++) {
      gh_game_mt_seed_0030f2b0(&candidate, seed);
      C(!gh_game_mt_next_0030f348(&candidate, &timer) && !gh_game_mt_next_0030f348(&candidate, &loot) &&
        !gh_game_mt_next_0030f348(&candidate, &bonus));
      const uint32_t low = loot & 15u;
      const unsigned chosen = !(bonus & 7u) ? 0x3d8
                              : low < 7     ? 0x3c1
                              : low < 13    ? 0x3c8
                              : low < 15    ? 0x3d1
                                            : 0x3d0;
      if (chosen == later_heavy_offer_kind)
        break;
    }
    C(seed < 4096);
    gh_game_mt_seed_0030f2b0(&init->random, seed);
  }
  const gh_game_mt initial_rng = init->random;
  gh_scene_placement_status status = gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail);
  if (status)
    fprintf(stderr, "later heavy R%X spawn status%d pc%X cursor%u serial%u\n", target, status, pc,
            prefix.spawn_cursor, serial);
  C(!status && owner && !pc && prefix.stage == 9 && prefix.spawn_cursor == rows &&
    serial == (target == 0x503 ? 0 : count));
  if (target == 0x503) {
    gh_enemy_ems_set_call set = {0};
    gh_game_title_player *made = NULL;
    C(!gh_enemy_ems_set_002952d0(owner, &set, 22, &made, &pc) && made && set.stage == 2 && serial == 1 &&
      !word(room.active + 12 + 8 * 24 + 8));
    const gh_game_mt done = init->random;
    gh_game_title_player *again = NULL;
    C(!gh_enemy_ems_set_002952d0(owner, &set, 22, &again, &pc) && again == made && serial == 1 &&
      !memcmp(&done, &init->random, sizeof(done)));
  }
  gh_game_mt expected = initial_rng;
  unsigned draws = 0;
  uint32_t value;
  while (memcmp(&expected, &init->random, sizeof(expected)) && draws < 128) {
    C(!gh_game_mt_next_0030f348(&expected, &value));
    draws++;
  }
  fprintf(stderr, "later heavy R%X Init MT%u\n", target, draws);
  C(draws == count * (special?0u:3u));
  const gh_game_mt stable = init->random;
  const size_t stable_used = gh_heap_used(heap);
  C(!gh_enemy_ems_spawn_00294ca0(&owner, &prefix, &room, &eb, &pc, &detail) && serial == count &&
    stable_used == gh_heap_used(heap) && !memcmp(&stable, &init->random, sizeof(stable)));
  gh_audio_registry *bank_registry = NULL;
  gh_sound_control control = {0};
  gh_dvd_jobs dvd;
  gh_dvd_jobs_init(&dvd, disc);
  C(!gh_audio_registry_create(&bank_registry) && !gh_audio_startup_load(bank_registry, disc) &&
    !gh_sound_control_from_startup(&control, disc, bank_registry));
  gh_enemy_se_bindings bank_bindings = {.control = &control,
                                        .registry = bank_registry,
                                        .disc = disc,
                                        .dvd = &dvd,
                                        .default_heap = heap,
                                        .room_heap = heap};
  gh_enemy_se_banks *no_banks = NULL;
  C(!gh_enemy_se_banks_from_startup(&bank_bindings, &no_banks));
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  put(player.view.bytes + 0x574, 2);
  gh_game_pl_camera camera = {0};
  gh_game_camera *prior = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  gh_object_opacity_environment opacity = {init, &camera, &player.view, 1};
  gh_player_target_bindings targets = {.pools = &pools, .actors = &actors,
                                       .player = &player.view,
                                       .resolve = later_heavy_target,
                                       .context = owner,
                                       .elf = elf,
                                       .elf_bytes = elf_bytes};
  gh_scene_nearcheck navigation = {0};
  gh_bundle_entry pfd;
  C(!gh_bundle_find(&bundle, "PFD", 0, &pfd) && !gh_scene_nearcheck_bind_0031c1d0(&navigation, &pfd));
  gh_om_factory offer_factory = {0};
  gh_om_initializer_bindings offer_initializer = {0};
  gh_object_resource_bindings offer_resources = {0};
  gh_scene_dynamic_owner offer_dynamic = {0};
  uint8_t *offer_asset = NULL;
  size_t offer_asset_size = 0;
  uint64_t offer_asset_hash = 0;
  gh_om_runtime_create offer_create = {0};
  gh_om_object *offered = NULL;
  uint32_t handles[6] = {0};
  gh_enemy_ems_live live[6] = {0};
  for (unsigned k = 0; k < count; k++) {
    const unsigned row = selected[k], stamp = room.active[12 + row * 24 + 19];
    gh_game_title_player *actor = NULL;
    C(!gh_enemy_manager_get_00290868(init, stamp, &actor) && actor &&
      !gh_enemy_ems_handle_for_actor(owner, actor, handles + k) &&
      !gh_enemy_ems_live_at(owner, handles[k], live + k) && live[k].actor == actor &&
      (special ? live[k].enemy3031 != NULL : live[k].enemy2a2 != NULL));
    if (special) {
      gh_enemy3031 *sp = live[k].enemy3031;
      gh_enemy_entry *e = &sp->entry;
      uint8_t *p = actor->view.bytes;
      C(sp->stage == 14 && sp->model.occurrence == 0 && sp->model.resource == heavy &&
        gh_enemy3031_model_owner(live[k].model) && live[k].model == &sp->model.model &&
        actor->view.size == (later_special_kind == 0x230 ? 0x1570u : 0x15b0u) &&
        actor->view.original_vtable214 == (later_special_kind == 0x230 ? 0x447ba0u : 0x447d48u) &&
        word(p + 0x2f4) == (later_special_kind == 0x230 ? 0x100u : 0) && (word(p + 0x548) & 65535u) == 1u &&
        (word(p + 0x548) >> 16) == 1u && p[0x140] == 4 && p[0x617] == 1 && word(p + 0x1564) == 0x3ca3d70a &&
        !word(p + 0x1568) && sp->unit && sp->sphere &&
        (later_special_kind == 0x230 ? !sp->hitarea_created : sp->hitarea_created) &&
        sp->motion.original_call.complete && sp->motion.original_call.release_previous &&
        !sp->motion.blend_frames && !sp->motion.start_frame_bits &&
        sp->motion.motion.offset == word(heavy + (later_special_kind == 0x230 ? 0x54 : 0xc)) &&
        sp->motion.sequence_offset == word(heavy + (later_special_kind == 0x230 ? 0x58 : 0x10)));
      C(later_special_kind == 0x230 ? (p[0x531] == 3 && !p[0x616]) : (p[0x531] == 255 && p[0x616] == 1));
      for (unsigned bad = 0; bad < 7; bad++) {
        gh_enemy_request wrong = e->request;
        const uint16_t room = bad == 6 ? 0x607 : target;
        if (!bad)
          wrong.flags ^= 1;
        if (bad == 1)
          wrong.dependency_flags = 1;
        if (bad == 2)
          wrong.object_kind = 0x202;
        if (bad == 3)
          wrong.dependency_kind = 0x232;
        if (bad == 4)
          wrong.entry_number = 0;
        if (bad == 5)
          wrong.appearance = 1;
        C(!gh_enemy3031_is_entry(&wrong, room));
      }
      C(gh_enemy3031_shadow_absent(live[k].model));
      sp->shadow_constructor_empty = 0;
      C(!gh_enemy3031_shadow_absent(live[k].model));
      sp->shadow_constructor_empty = 1;
      put(p + 0x44c, 1);
      C(!gh_enemy3031_shadow_absent(live[k].model));
      put(p + 0x44c, 0);
      const gh_object_view resource = e->resource;
      e->resource.source.generation++;
      C(!gh_enemy3031_model_owner(live[k].model) && !gh_enemy3031_shadow_absent(live[k].model));
      e->resource = resource;
      const uint8_t *script = live[k].model->script.bytes;
      live[k].model->script.bytes++;
      C(!gh_enemy3031_model_owner(live[k].model));
      live[k].model->script.bytes = script;
      C(gh_enemy3031_model_owner(live[k].model));
      /* Authored +30 visibility predicate, explicit Work debug-suppression
       * branch. This is not an opaque draw callback or a rendered-frame claim. */
      const uint32_t work_flags = word((const uint8_t *)&work + 0x5e0);
      put((uint8_t *)&work + 0x5e0, work_flags | 0x40000000u);
      uint8_t depth_shift = 0;
      gh_actor_trans_bindings trans_bindings = {.work = &work,
                                                .camera = &camera,
                                                .depth_shift = &depth_shift,
                                                .elf = elf,
                                                .elf_bytes = elf_bytes,
                                                .numeric_policy = GH_STATIC_BINARY32_REFERENCE};
      gh_actor_trans_call trans = {0};
      C(!gh_actor_model_trans_0014a3e8(&trans, live[k].model, &trans_bindings, &pc) && trans.complete &&
        trans.phase == 1);
      e->resource.source.generation++;
      trans = (gh_actor_trans_call){0};
      C(gh_actor_model_trans_0014a3e8(&trans, live[k].model, &trans_bindings, &pc) ==
            GH_ACTOR_MODEL_UNSUPPORTED &&
        pc == (later_special_kind == 0x230 ? 0x277f18u : 0x2798d0u));
      e->resource = resource;
      put((uint8_t *)&work + 0x5e0, work_flags);
      if (later_special_kind == 0x231) {
        /* Explicit no-world-light branch isolates real28EDD0 glue. Downstream
         * packet consumers stay absent and must refuse, never return fake Draw. */
        const uint32_t original254 = word(p + 0x254), original250 = word(p + 0x250);
        put(p + 0x254, original254 & ~0x08000000u);
        put(p + 0x250, original250 | 0x10000u);
        const gh_actor_render_bindings render_bindings = {.work = &work,
                                                          .camera = &camera,
                                                          .depth_shift = &depth_shift,
                                                          .elf = elf,
                                                          .elf_bytes = elf_bytes,
                                                          .marker_save = save,
                                                          .policy = GH_STATIC_BINARY32_REFERENCE};
        gh_actor_render_call render = {0};
        sp->shadow_constructor_empty = 0;
        C(gh_actor_render_0014a3e8(&render, live[k].model, &render_bindings, &pc) ==
              GH_ACTOR_MODEL_UNSUPPORTED &&
          pc == 0x14efa8 && render.trans.phase == 3);
        sp->shadow_constructor_empty = 1;
        render = (gh_actor_render_call){0};
        gh_actor_model_status rendered =
            gh_actor_render_0014a3e8(&render, live[k].model, &render_bindings, &pc);
        if (rendered != GH_ACTOR_MODEL_UNSUPPORTED || render.marker_stage != 3 || render.trans.phase < 4)
          fprintf(stderr, "EM31 nullshadow glue status%d pc%X trans%u marker%u\n", rendered, pc,
                  render.trans.phase, render.marker_stage);
        C(rendered == GH_ACTOR_MODEL_UNSUPPORTED && pc != 0x14efa8 && render.marker_stage == 3 &&
          render.trans.phase >= 4);
        put(p + 0x254, original254);
        put(p + 0x250, original250);
      }
      float xyz[3];
      memcpy(xyz, actor->view.alias_f0, 12);
      xyz[2] += 100;
      memcpy(player.view.alias_f0, xyz, 12);
      gh_frame_random aux = {.auxiliary_word = 257, .policy = GH_FRAME_CHOP_REFERENCE};
      gh_frame_random expected = aux;
      uint8_t byte;
      C(!gh_frame_random_byte_0031cef8(&expected, &byte) && byte == 5);
      const gh_game_mt mt = init->random;
      gh_actor_motion_status moved =
          gh_enemy3031_move(sp, &eb.actor, &player.view, &aux, &targets, NULL, NULL);
      if (later_special_kind == 0x230) {
        if (moved)
          fprintf(stderr, "EM30 firstMove status%d pc%X stage%u\n", moved, sp->frontier, sp->move_stage);
        C(!moved && sp->move_returned && aux.auxiliary_word == 257 && word(p + 0x2f4) == 0x10100u &&
          sp->motion.original_call.complete && sp->motion.original_call.release_previous &&
          sp->motion.blend_frames == 3 && !sp->motion.start_frame_bits &&
          sp->motion.motion.offset == word(heavy + 0x54) &&
          sp->motion.sequence_offset == word(heavy + 0x58));
        C(sp->sequence_effect.complete && sp->sequence_effect.count == 1 && sp->sequence_effect.row == 1);
        gh_effect_emitter_view emitted = {0};
        C(!gh_effect_create_emitter_at(effects, sp->sequence_effect.slot, &emitted) &&
          gh_enemy3031_em30_emitter_bound(effects, &emitted));
        gh_effect_emitter_view wrong = emitted;
        wrong.selector = NULL;
        C(!gh_enemy3031_em30_emitter_bound(effects, &wrong));
        wrong = emitted;
        wrong.part = emitted.model->parts + 19;
        C(!gh_enemy3031_em30_emitter_bound(effects, &wrong));
        wrong = emitted;
        wrong.record.bytes++;
        C(!gh_enemy3031_em30_emitter_bound(effects, &wrong));
        const gh_object_view original_resource = sp->entry.resource;
        sp->entry.resource.source.generation++;
        C(!gh_enemy3031_em30_emitter_bound(effects, &emitted));
        sp->entry.resource = original_resource;
        C(gh_enemy3031_em30_emitter_bound(effects, &emitted));
        for (unsigned tick = 1; tick < 3; tick++) {
          gh_actor_motion_status again =
              gh_enemy_ems_move_3031(owner, handles[k], &player.view, &aux, &targets, NULL, NULL, &pc);
          if (again)
            fprintf(stderr, "EM30 continuous tick%u status%d pc%X stage%u\n", tick, again, pc,
                    sp->move_stage);
          C(!again && sp->move_returned && aux.auxiliary_word == 257 && word(p + 0x2f4) == 0x10100u);
        }

      } else {
        if (moved)
          fprintf(stderr, "EM31 R600 stamp%u Move pc%X stage%u status%d\n", stamp, sp->frontier,
                  sp->move_stage, moved);
        C(!moved && sp->move_returned && aux.auxiliary_word == expected.auxiliary_word &&
          sp->motion.original_call.start_frame_bits == 0x40a00000u &&
          sp->motion.original_call.blend_frames == 5 && sp->motion.original_call.release_previous &&
          word(p + 0x2f4) == 0x1010000u);
        const uint32_t sample = word(p + 0x430);
        C(!gh_enemy3031_move(sp, &eb.actor, &player.view, &aux, &targets, NULL, NULL) &&
          word(p + 0x430) == sample && aux.auxiliary_word == expected.auxiliary_word);
      }
      gh_game_mt expected_mt = mt;
      uint32_t original_seed;
      if (later_special_kind == 0x230)
        C(!gh_game_mt_next_0030f348(&expected_mt, &original_seed));
      C(!memcmp(&expected_mt, &init->random, sizeof(mt)));
      continue;
    }
    gh_enemy2a2_virtual_init *hv = live[k].enemy2a2;
    gh_enemy2a2_init *hp = &hv->prefix;
    const gh_enemy_entry *entry = live[k].model->enemy_entry;
    uint8_t *p = actor->view.bytes;
    const gh_enemy_request request = hp->request;
    const unsigned md = ema8?(target==0x601?k:k==1?1:0):target == 0x402 ? (k == 1 ? 2 : k == 2 || k == 4 ? 1 : 0) : 0;
    C(entry && hv->final.complete && gh_enemy2a2_is_later_entry(&request, target) &&
      hp->model.occurrence == md && gh_enemy_entry_model_is_registered_heavy(live[k].model) &&
      word(p + 0x2f4) == (ema8 && request.appearance == 12   ? 0xa00u
                          : ema8 && request.appearance == 15 ? 0xc00u
                          : target == 0x501                  ? 0xb00u
                          : target == 0x402                  ? 0x900u
                          : request.appearance == 5          ? 0x1000200u
                                                             : 0x200u) &&
      hp->motion_offset == word(heavy + (ema8 && request.appearance == 12   ? 0x180
                                         : ema8 && request.appearance == 15 ? 0x140
                                         : target == 0x501                  ? 0x140
                                         : target == 0x402                  ? 0x168
                                                                            : 0x28)) &&
      hp->sequence_offset == word(heavy + (ema8 && request.appearance == 12   ? 0x184
                                           : ema8 && request.appearance == 15 ? 0x144
                                           : target == 0x501                  ? 0x144
                                           : target == 0x402                  ? 0x16c
                                                                              : 0x2c)));
    if ((ema8 && request.appearance != 5) || target == 0x402 || target == 0x501)
      C(hp->motion.initial_zero_rate);
    if(target==0x501)C(word(p+0x15b0)&0x40u);
    for (unsigned bad = 0; bad < 7; bad++) {
      gh_enemy_request wrong = request;
      uint16_t wrong_room = bad == 6 ? 0x608 : target;
      if (!bad)
        wrong.flags = 1;
      if (bad == 1)
        wrong.dependency_flags = 1;
      if (bad == 2)
        wrong.object_kind = 0x2ad;
      if (bad == 3)
        wrong.dependency_kind = 0x2ad;
      if (bad == 4)
        wrong.entry_number = 62;
      if (bad == 5)
        wrong.appearance = 10;
      C(!gh_enemy2a2_is_later_entry(&wrong, wrong_room));
      const gh_game_mt mt = init->random;
      const size_t used = gh_heap_used(heap);
      const uint8_t before_serial = serial;
      work.room = wrong_room;
      gh_enemy_entry refused = {0};
      int returned = 1;
      C(gh_enemy_entry_prepare_2a2_002905d0(&refused, &b.entry, &wrong, 0, 0, &returned) ==
            GH_ACTOR_MODEL_UNSUPPORTED &&
        !returned && !refused.published && !refused.object.allocation.pointer && serial == before_serial &&
        gh_heap_used(heap) == used && !memcmp(&mt, &init->random, sizeof(mt)));
      work.room = target;
    }
    gh_object_source_witness stale = entry->resource.source;
    stale.generation++;
    C(gh_game_objects_validate_source(stale.owner, &stale, entry->resource.bytes,
                                      entry->resource.file_extent));
    if (target == 0x402) {
      C(gh_enemy_ems_ema7_retirement_owner(owner, handles[k]));
      const uint8_t *script = live[k].model->script.bytes;
      live[k].model->script.bytes++;
      C(!gh_enemy_ems_ema7_retirement_owner(owner, handles[k]));
      live[k].model->script.bytes = script;
      C(gh_enemy_ems_ema7_retirement_owner(owner, handles[k]));
    }
    if (request.object_kind == 0x2a4) {
      C(gh_enemy_ems_ema4_retirement_owner(owner, handles[k]));
      const uint8_t *script = live[k].model->script.bytes;
      live[k].model->script.bytes++;
      C(!gh_enemy_ems_ema4_retirement_owner(owner, handles[k]));
      live[k].model->script.bytes = script;
      C(gh_enemy_ems_ema4_retirement_owner(owner, handles[k]));
    }
    float xyz[3];
    memcpy(xyz, actor->view.alias_f0, 12);
    xyz[2] += 100;
    memcpy(player.view.alias_f0, xyz, 12);
    memcpy(player.view.bytes + 0x630, xyz, 12);
    memcpy(camera.fields + 0x200, actor->view.alias_f0, 12);
    memcpy(camera.fields + 0x210, xyz, 12);
    const gh_game_mt move_mt = init->random;
    unsigned ticks = 3;
    for (unsigned tick = 0; tick < ticks; tick++) {
      gh_enemy_other_move move = {0};
      C(!gh_enemy_other_move_bind_targets(&move, &targets) &&
        !gh_enemy_other_move_bind_2a2_services(&move, &opacity, NULL, NULL, later_heavy_no_bank,
                                               no_banks) &&
        !gh_enemy_other_move_bind_navigation(&move, &navigation));
      gh_actor_motion_status moved = gh_enemy2a2_move_002856c0(&move, hv, &player.view);
      if (moved)
        fprintf(stderr, "later heavy R%X stamp%u tick%u state%X pc%X status%d stage%u\n", target, stamp,
                tick, word(p + 0x2f4), move.frontier, moved, move.stage);
      C(!moved && move.original_returned && !memcmp(&move_mt, &init->random, sizeof(move_mt)));
      if (target == 0x402)
        C(word(p + 0x2f4) == 0x10900u && hp->motion.motion.offset == word(heavy + 0x168) &&
          hp->motion.sequence_offset == word(heavy + 0x16c) && hp->motion.original_call.complete &&
          !hp->motion.original_call.release_previous && hp->motion.blend_frames == 3);

      if (target == 0x501)
        C(word(p + 0x2f4) == 0x10b00u && p[0x1560] == 5 &&
          hp->motion.motion.offset == word(heavy + 0x140) &&
          hp->motion.sequence_offset == word(heavy + 0x144) && hp->motion.original_call.complete &&
          hp->motion.original_call.release_previous && hp->motion.blend_frames == 10);
      const uint32_t sample = word(p + 0x430);
      C(!gh_enemy2a2_move_002856c0(&move, hv, &player.view) && word(p + 0x430) == sample);
    }
    if (ema8) {
      C(gh_enemy_ems_ema8_retirement_owner(owner, handles[k]));
      const uint8_t *script = live[k].model->script.bytes;
      live[k].model->script.bytes++;
      C(!gh_enemy_ems_ema8_retirement_owner(owner, handles[k]));
      live[k].model->script.bytes = script;
      if (request.appearance == 12)
        C(word(p + 0x2f4) == 0x10a00u && hp->motion.blend_frames == 3 &&
          hp->motion.motion.offset == word(heavy + 0x180) &&
          hp->motion.sequence_offset == word(heavy + 0x184));
      if (request.appearance == 15)
        C(word(p + 0x2f4) == 0x10c00u && hp->motion.blend_frames == 10 &&
          hp->motion.motion.offset == word(heavy + 0xd8) &&
          hp->motion.sequence_offset == word(heavy + 0xdc));
      check_ema8_timer_cue(disc,hv,&eb.effects_2ad.storage);
      /* Explicit reaction components on each true MD0/1/2 actor. The last
       * attacker is genuinely empty; no fake player/contact is inserted. */
      for (unsigned sub = 0; sub < 2; sub++) {
        put(p + 0x2f4, sub ? 0x101u : 1u);
        gh_game_mt expected = init->random;
        uint32_t draw;
        C(!gh_game_mt_next_0030f348(&expected, &draw));
        const size_t row = sub ? ((draw & 1u) ? 0xa8 : 0xb0) : ((draw & 1u) ? 0x50 : 0x58);
        gh_enemy_other_move reaction = {0};
        C(!gh_enemy_other_move_bind_targets(&reaction, &targets) &&
          !gh_enemy_other_move_bind_2a2_services(&reaction, &opacity, NULL, NULL, later_heavy_no_bank,
                                                 no_banks));
        gh_actor_motion_status result = gh_enemy2a2_move_002856c0(&reaction, hv, &player.view);
        if (result)
          fprintf(stderr, "EMA8 reaction R%X stamp%u sub%u pc%X status%d stage%u\n", target, stamp, sub,
                  reaction.frontier, result, reaction.stage);
        C(!result && reaction.original_returned && !memcmp(&expected, &init->random, sizeof(expected)) &&
          hp->motion.motion.offset == word(heavy + row) &&
          hp->motion.sequence_offset == word(heavy + row + 4) && hp->motion.original_call.complete &&
          hp->motion.original_call.release_previous && hp->motion.blend_frames == (sub ? 10u : 5u) &&
          p[0x2f4] == 1 && p[0x2f5] == sub && p[0x2f6] == 1 && (!sub ? word(p + 0x5f0) == 9 : 1));
        const uint32_t sample = word(p + 0x430);
        C(!gh_enemy2a2_move_002856c0(&reaction, hv, &player.view) && word(p + 0x430) == sample &&
          !memcmp(&expected, &init->random, sizeof(expected)));
        if (!sub) {
          const gh_object_view saved = entry->resource;
          ((gh_enemy_entry *)entry)->resource.source.generation++;
          gh_enemy_other_move denied = {0};
          C(gh_enemy2a2_move_002856c0(&denied, hv, &player.view) == GH_ACTOR_MOTION_UNSUPPORTED &&
            word(p + 0x430) == sample);
          ((gh_enemy_entry *)entry)->resource = saved;
          hp->motion.original_call.candidate_offset++;
          denied = (gh_enemy_other_move){0};
          C(!gh_enemy_other_move_bind_targets(&denied, &targets) &&
            !gh_enemy_other_move_bind_2a2_services(&denied, &opacity, NULL, NULL, later_heavy_no_bank,
                                                   no_banks));
          C(gh_enemy2a2_move_002856c0(&denied, hv, &player.view) == GH_ACTOR_MOTION_UNSUPPORTED &&
            denied.frontier == 0x288660 && word(p + 0x430) == sample);
          hp->motion.original_call.candidate_offset--;
        }
      }
    }
    if (target == 0x501) {
      /* Explicit continuation components retain the real factory/resource.
       * No claim that another EMS actor has triggered the proximity branch. */
      const uint32_t sample = word(p + 0x430);
      hp->motion.original_call.candidate_offset++;
      gh_enemy_other_move denied = {0};
      C(!gh_enemy_other_move_bind_targets(&denied, &targets) &&
        !gh_enemy_other_move_bind_2a2_services(&denied, &opacity, NULL, NULL, later_heavy_no_bank,
                                               no_banks));
      C(gh_enemy2a2_move_002856c0(&denied, hv, &player.view) == GH_ACTOR_MOTION_UNSUPPORTED &&
        denied.frontier == 0x288350 && word(p + 0x430) == sample &&
        !memcmp(&move_mt, &init->random, sizeof(move_mt)));
      hp->motion.original_call.candidate_offset--;
      put(p + 0x2f4, 0x20b00u);
      for (unsigned tick = 0; tick < 2; tick++) {
        gh_enemy_other_move leave = {0};
        C(!gh_enemy_other_move_bind_targets(&leave, &targets) &&
          !gh_enemy_other_move_bind_2a2_services(&leave, &opacity, NULL, NULL, later_heavy_no_bank,
                                                 no_banks) &&
          !gh_enemy_other_move_bind_navigation(&leave, &navigation));
        gh_actor_motion_status moved = gh_enemy2a2_move_002856c0(&leave, hv, &player.view);
        if (moved)
          fprintf(stderr, "R501 leave component tick%u pc%X status%d\n", tick, leave.frontier, moved);
        C(!moved && leave.original_returned && hp->motion.motion.offset == word(heavy + 0x48) &&
          hp->motion.sequence_offset == word(heavy + 0x4c) && hp->motion.original_call.complete &&
          hp->motion.original_call.release_previous && hp->motion.blend_frames == 10 &&
          (word(p + 0x15b0) & 3u) == (tick ? 1u : 3u) && !memcmp(&move_mt, &init->random, sizeof(move_mt)));
      }
    }
    if (later_heavy_offer_kind) {
      C(target == 0x503 && count == 1 && word(p + 0x560) == later_heavy_offer_kind);
      /* Explicit genuine F8/FC birth component. The native SEQ reaches its
       * authored frame33 bit1; this is not a room-script replay assertion. */
      put(p + 0x2f4, 0x90000);
      gh_actor_motion_call offer_call = {0};
      gh_actor_motion_bindings mb = hp->motion.b;
      C(!gh_actor_motion_call_open_parameters_002a8578(&offer_call, &hp->motion, &mb, word(heavy + 0xf8),
                                                       word(heavy + 0xfc), 0, 10, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&offer_call));
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      unsigned sample;
      for (sample = 0; sample < 64 && !(word(p + 0x3ac) & 1u); sample++) {
        int ended;
        C(!gh_actor_motion_step_00157c18(&hp->motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
      }
      fprintf(
          stderr,
          "EMA4 offer birth kind%X steps%u owner%d MTsame%d state%X seqflags%X time%f clip%zX seq%zX call%u release%u blend%u\n",
          later_heavy_offer_kind, sample, gh_enemy_entry_later_offer_owner(live[k].model, handles[k]),
          !memcmp(&move_mt, &init->random, sizeof(move_mt)), word(p + 0x2f4), word(p + 0x3ac),
          hp->motion.sequence_time, hp->motion.motion.offset, hp->motion.sequence_offset,
          hp->motion.original_call.complete, hp->motion.original_call.release_previous,
          hp->motion.original_call.blend_frames);
      C(sample == 34 && hp->motion.sequence_time == 33.0f &&
        gh_enemy_entry_later_offer_owner(live[k].model, handles[k]) &&
        !memcmp(&move_mt, &init->random, sizeof(move_mt)));
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k] + 1));
      hp->motion.original_call.candidate_offset++;
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      hp->motion.original_call.candidate_offset--;
      const uint32_t borrow = hp->motion.b.borrowed_resource_handle;
      hp->motion.b.borrowed_resource_handle = handles[k];
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      hp->motion.b.borrowed_resource_handle = borrow;
      const gh_object_view resource = entry->resource;
      ((gh_enemy_entry *)entry)->resource.source.generation++;
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      ((gh_enemy_entry *)entry)->resource = resource;
      const uint8_t *script = live[k].model->script.bytes;
      live[k].model->script.bytes++;
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      live[k].model->script.bytes = script;
      C(gh_enemy_entry_later_offer_owner(live[k].model, handles[k]));
      C(!gh_actor_model_update_hierarchy_00149eb8(live[k].model, GH_STATIC_BINARY32_REFERENCE));
      char item_path[24];
      snprintf(item_path, sizeof(item_path), "om/om%02x.dat", later_heavy_offer_kind & 255u);
      offer_asset = load(disc, item_path, &offer_asset_size);
      offer_asset_hash = hash(offer_asset, offer_asset_size);
      C(!gh_game_objects_add_pinned_001fece0(global, later_heavy_offer_kind, offer_asset, offer_asset_size,
                                             &added) &&
        added &&
        !gh_game_objects_set_file_extent(global, later_heavy_offer_kind, offer_asset, offer_asset_size) &&
        !gh_scene_dynamic_bind(&offer_dynamic, &actors, heap));
      offer_initializer = (gh_om_initializer_bindings){.work = &work,
                                                       .packet_heap = heap,
                                                       .fog_rgb = &fog,
                                                       .init = init,
                                                       .shapes = &b.shapes,
                                                       .dynamic = &offer_dynamic,
                                                       .solids = &solids,
                                                       .elf = elf,
                                                       .elf_bytes = elf_bytes,
                                                       .save = save,
                                                       .room_state = &room};
      const gh_om_factory_bindings ob = {.pools = &pools,
                                         .work = &work,
                                         .room_state = &room,
                                         .objects = global,
                                         .room_objects = objects,
                                         .factory_serial = &serial,
                                         .resources = &offer_resources,
                                         .initializer = &offer_initializer};
      C(!gh_om_factory_bind(&offer_factory, &ob, 8) &&
        !gh_om_factory_create_0030fa98(&offer_factory, &offer_create, (uint16_t)later_heavy_offer_kind,
                                       UINT16_MAX, &offered) &&
        offered);
      int ready = 0;
      C(!gh_om_factory_initialize_runtime_item_001c0128(&offer_factory, offered, &ready) && ready &&
        gh_om_runtime_item_resource(offered));
      put(offered->view.bytes + 0x630, handles[k]);
      put(offered->view.bytes + 0x634, 10);
      memset(offered->view.bytes + 0x640, 0, 12);
      memset(offered->view.bytes + 0x650, 0, 12);
      offered->view.bytes[0x2f6] = 2;
      offered->initialization->item_attachment_owner = live[k].model;
      put(p + 0x15c4, offered->handle);
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]) &&
        gh_enemy_entry_later_offer_attached(live[k].model, handles[k], offered->handle) &&
        !gh_enemy_entry_later_offer_attached(live[k].model, handles[k] + 1, offered->handle) &&
        !gh_enemy_entry_later_offer_attached(live[k].model, handles[k], offered->handle + 1) &&
        !gh_om_r101_item_follow_001c2378(offered->initialization));
      r206_ems_retire_context resolver_context = {.owner = owner};
      gh_om_frame_state item_frame = {0};
      const gh_om_frame_runtime rt = {.init = init,
                                      .canonical_rate = &work.canonical_rate574,
                                      .solids = &solids,
                                      .context = &resolver_context,
                                      .resolve_actor = r206_ems_resolve,
                                      .scene_tables = &actors};
      C(!gh_om_frame_bind_environment(&item_frame, &opacity) &&
        !gh_om_frame_bind_runtime(&item_frame, &rt));
      const gh_object_move_request request = {
          .handle = offered->handle, .original_entry = 0x1c0378, .actor = offered->view};
      gh_object_step_status moved =
          gh_om_frame_move(&item_frame, &offer_factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &pc);
      if (moved)
        fprintf(stderr, "EMA4 offer%X itemMove status%d pc%X phase%u\n", later_heavy_offer_kind, moved, pc,
                item_frame.phase);
      C(!moved && item_frame.complete && word(offered->view.bytes + 0x630) == handles[k] &&
        offered->initialization->item_attachment_owner == live[k].model);
      r500_ema2_targets combined = {owner, &offer_factory};
      gh_player_target_bindings offered_targets = targets;
      offered_targets.resolve = r500_ema2_target;
      offered_targets.context = &combined;
      const uint16_t real_kind = offered->runtime_kind;
      offered->runtime_kind = (uint16_t)(real_kind == 0x3c8 ? 0x3c1 : 0x3c8);
      gh_enemy_other_move wrong_kind = {0};
      C(!gh_enemy_other_move_bind_targets(&wrong_kind, &offered_targets) &&
        !gh_enemy_other_move_bind_2a2_services(&wrong_kind, &opacity, NULL, NULL, later_heavy_no_bank,
                                               no_banks) &&
        !gh_enemy_other_move_bind_2a2_offer(&wrong_kind, later_heavy_unexpected_offer, &offer_factory,
                                            handles[k]));
      C(gh_enemy2a2_move_002856c0(&wrong_kind, hv, &player.view) == GH_ACTOR_MOTION_UNSUPPORTED &&
        wrong_kind.frontier == 0x286044 && word(p + 0x15c4) == offered->handle);
      offered->runtime_kind = real_kind;
      gh_enemy_other_move held_move = {0};
      C(!gh_enemy_other_move_bind_targets(&held_move, &offered_targets) &&
        !gh_enemy_other_move_bind_2a2_services(&held_move, &opacity, NULL, NULL, later_heavy_no_bank,
                                               no_banks) &&
        !gh_enemy_other_move_bind_2a2_offer(&held_move, later_heavy_unexpected_offer, &offer_factory,
                                            handles[k]));
      C(!gh_enemy2a2_move_002856c0(&held_move, hv, &player.view) && held_move.original_returned &&
        word(p + 0x15c4) == offered->handle);
      C(!memcmp(&move_mt, &init->random, sizeof(move_mt)));
    }
    if (!ema8 && target != 0x402 && !later_heavy_offer_kind) {
      /* Explicit mode0 component invocation on the genuinely registered actor.
    * This does not claim the wait clip/audio has naturally finished. */
      put(p + 0x2f4, 0);
      const gh_game_mt idle_mt = init->random;
      for (unsigned tick = 0; tick < 3; tick++) {
        gh_enemy_other_move idle = {0};
        C(!gh_enemy_other_move_bind_targets(&idle, &targets) &&
          !gh_enemy_other_move_bind_2a2_services(&idle, &opacity, NULL, NULL, later_heavy_no_bank,
                                                 no_banks) &&
          !gh_enemy_other_move_bind_navigation(&idle, &navigation));
        gh_actor_motion_status moved = gh_enemy2a2_move_002856c0(&idle, hv, &player.view);
        if (moved)
          fprintf(stderr, "later heavy R%X idle component tick%u state%X pc%X status%d\n", target, tick,
                  word(p + 0x2f4), idle.frontier, moved);
        C(!moved && idle.original_returned && !p[0x2f5] &&
          !memcmp(&idle_mt, &init->random, sizeof(idle_mt)));
      }
    }
  }
  C(!gh_enemy_se_banks_destroy(no_banks));
  gh_audio_registry_destroy(bank_registry);
  init->active_camera = prior;
  gh_scene_nearcheck_release(&navigation);
  C(!gh_game_title_player_release(&player));
  gh_scene_dynamic_owner dynamic = {0};gh_scene_dynamic_owner *retire_dynamic=&dynamic;
  if(offered)retire_dynamic=&offer_dynamic;else C(!gh_scene_dynamic_bind(&dynamic, &actors, heap));
  gh_audio_registry *registry;
  gh_se_mix mix;
  gh_se_voice_engine *voices;
  max_align_t unused_output;
  C(!gh_audio_registry_create(&registry) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(registry, (gh_audio_output *)&unused_output, &mix, &voices));
  const gh_game_mt retire_mt = init->random;
  for (unsigned k = 0; k < count; k++) {
    gh_enemy_manager_remove remove = {.r200_release_all = gh_enemy_room_releases_placements(work.room)};
    int removed = 0;
    gh_actor_motion_status removed_status =
        gh_enemy_ems_remove_00290770(owner, &remove, handles[k], voices, &removed, &pc);
    if (removed_status)
      fprintf(stderr, "later heavy remove R%X k%u pc%X status%d\n", target, k, pc, removed_status);
    C(!removed_status && removed);
    if (later_special_kind == 0x230) {
      gh_effects_frame_globals globals = {0};
      gh_game_scene_aux profile = {0};
      C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
      gh_effects_frame_bindings fb = {.storage = eb.effects_2ad.storage,
                                      .work = &work,
                                      .init = init,
                                      .current_player = &player.view,
                                      .globals = &globals,
                                      .profile = &profile,
                                      .clock = later_special_frame_clock,
                                      .atan_coeff = b.atan_coeff,
                                      .actors = &actors,
                                      .camera = &camera,
                                      .policy = GH_STATIC_BINARY32_REFERENCE};
      int borrowed = 1;
      unsigned cleanup_ticks = 0;
      for (; borrowed && cleanup_ticks < 120; cleanup_ticks++) {
        gh_game_effects_frame frame = {0};
        gh_effect_status result = gh_game_effects_frame_update_0030f228(&frame, &fb);
        if (result)
          fprintf(stderr, "EM30 FX retirement tick%u status%d pc%X stage%u emitter%u\n", cleanup_ticks,
                  result, frame.frontier, frame.stage, frame.emitter_index);
        C(!result && !gh_effect_create_actor_has_live_refs(effects, &live[k].actor->view, &borrowed));
      }
      C(!borrowed && cleanup_ticks == 3);
    }
    if (offered) {
      C(!gh_enemy_entry_later_offer_owner(live[k].model, handles[k]) &&
        gh_enemy_entry_later_offer_attached(live[k].model, handles[k], offered->handle));
    }
    r206_ems_retire_context context = {.owner = owner,
                                       .bindings = {.effects = effects, .dynamic = retire_dynamic,
          .release_effect=special?stage2_release_weapon_effect:NULL,
          .effect_context=special?&eb.effects_2ad.storage:NULL}};
    gh_game_object_step trans = {0};
    C(!gh_game_object_step_construct_002c53a8(&trans, init));
    const gh_object_move_bindings resolver = {r206_ems_resolve, r206_ems_unused_move, &context, elf,
                                              elf_bytes};
    const gh_object_trans_bindings destroy = {
        .invoke = later_heavy_destroy, .context = &context, .erase = r206_ems_erase};
    C(!gh_game_object_step_bind_live(&trans, &resolver) &&
      !gh_game_object_step_bind_trans(&trans, &destroy));
    int erased = 0;
    for (unsigned age = 0; age < 3; age++) {
      gh_object_step_status result =
          gh_object_live_trans_one_0030f650(&trans, &pools, &work, handles[k], &erased, &pc);
      if (result)
        fprintf(stderr, "later heavy mode3 R%X k%u age%u pc%X status%d\n", target, k, age, pc, result);
      C(!result && erased == (age == 2));
    }
    C(context.call.stage == 7 && context.erases == 1);
  }
  if (offered) {
    C(!word(offered->view.bytes + 0x630) && !offered->initialization->item_attachment_owner &&
      !offered->view.bytes[0x660] && gh_om_runtime_item_resource(offered));
    C(!gh_om_factory_release(&offer_factory) && !gh_scene_dynamic_release(&offer_dynamic) &&
      offer_asset_hash == hash(offer_asset, offer_asset_size));
    free(offer_asset);
  }
  C(!memcmp(&retire_mt, &init->random, sizeof(retire_mt)));
  gh_se_voice_destroy(voices);
  gh_audio_registry_destroy(registry);
  C(!gh_enemy_ems_release_native(&owner, &pc) && !owner && !init->enemy_top && !init->enemy_last &&
    gh_collision_solid_units_empty(&solids));
  if(!offered)C(!gh_scene_dynamic_release(&dynamic));
  for (unsigned i = 0; i < rows; i++) {
    int chosen = 0;
    for (unsigned k = 0; k < count; k++)
      chosen |= selected[k] == i;
    if (!chosen) {
      C(room.active[12 + i * 24 + 0x14] == 1);
      room.active[12 + i * 24 + 0x14] = original_page[i * 24 + 0x14];
      C(!memcmp(room.active + 12 + i * 24, original_page + i * 24, 24));
    }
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
  if (special)
    printf(
        "PASS real R%03X selected%u original3031 factories/fullInit, MD0+source+tuple negatives, suppressed nativeTrans, 231 auxiliary-byte seek+firstMove and230 three nativeMove+terrain+original one-seed effect+marked Effects cleanup, original mark+manager+mode3 and heap0\n",
        target, count);
  else
    printf(
        "PASS real R%03X selected%u original heavy EMS factories/MD/app pairs, source+generation+tuple negatives, native firstMoves and explicit mode0 component, manager+physical mode3 and heap0; excluded rows restored\n",
        target, count);
}
