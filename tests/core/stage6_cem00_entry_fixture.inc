/* Real unmodified st6 EMS rows, activated only through original295498.
 * Tests native cEm00 construction/Init and scoped shutdown, not room Move. */
#include "stage6_home_fixture.inc"
#include "r702_idle_fixture.inc"
#include "r702_em25_authored_currency_fixture.inc"
#include "r601_shield93_fixture.inc"
#include "r702_room_effect_fixture.inc"

static void verify_stage6_cem00_entries(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
 unsigned total=0;
 #ifdef GH_TEST_R607_AUDIO
 for (unsigned sample = 7; sample < 8; sample++) {
#else
 for (unsigned sample = 0; sample < 8; sample++) {
#endif
   const uint16_t target = sample == 0   ? 0x600
                           : sample == 1 ? 0x601
                           : sample == 2 ? 0x604
                           : sample == 3 ? 0x702
                           : sample == 4 ? 0x606
                           : sample == 5 ? 0x700
                           : sample == 6 ? 0x701 : 0x607;
   char path[24];
   snprintf(path, sizeof(path), "st%u/r%03x.dat", target >> 8, target);
   size_t rn, en, e9n, cn, bn, sn, c3n, c8n, e1n, c1n, e76n;
   uint8_t *rd = load(disc, path, &rn), *em = load(disc, "em/em0d.dat", &en),
           *em09 = load(disc, "em/em09.dat", &e9n), *core = load(disc, "etc/core.dat", &cn),
           *weapon_b7 = load(disc, "om/omb7.dat", &bn), *shield = load(disc, "om/om66.dat", &sn);
   uint8_t *em1e = load(disc, "em/em1e.dat", &e1n), *om361 = load(disc, "om/om61.dat", &c1n);
   uint8_t *om363 = load(disc, "om/om63.dat", &c3n), *om368 = load(disc, "om/om68.dat", &c8n);
   uint8_t *em76=load(disc,"em/em76.dat",&e76n);const uint64_t em76_hash=hash(em76,e76n);
   size_t e1dn; uint8_t *em1d=load(disc,"em/em1d.dat",&e1dn); const uint64_t em1d_hash=hash(em1d,e1dn);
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
   size_t e42n = 0;
   uint8_t *em42 = target == 0x607 ? load(disc, "em/em42.dat", &e42n) : NULL;
   const uint64_t em42_hash = em42 ? hash(em42, e42n) : 0;
   const unsigned kinds[] = {0x20d, 0x209, 0x21e, 0x276, 0x21d, 0x242};
   const uint8_t *data[] = {em, em09, em1e, em76, em1d, em42};
   const size_t sizes[] = {en, e9n, e1n, e76n, e1dn, e42n};
   for (unsigned i = 0; i < (em42 ? 6u : 5u); i++)
     C(!gh_game_objects_add_pinned_001fece0(objects, kinds[i], data[i], sizes[i], &added) && added &&
       !gh_game_objects_set_file_extent(objects, kinds[i], data[i], sizes[i]));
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
     const int em25_wave = kind == 0x225 && (target == 0x606 || (target == 0x604 && raw[19]));
     if (!em25_wave && kind != 0x20d && kind != 0x209 && kind != 0x21e && kind != 0x276 && kind != 0x21d && kind!=0x242)
       continue;
     if (target == 0x700 && (raw[19]<1 || raw[19]>6)) continue;
     if (target == 0x702 && raw[16] != 0)
       continue;
     if (word(raw + 8) & 0x80000000u)
       C(!gh_enemy_set_data_flags_00295498(&room, raw[19], word(raw + 8) & 0x7fffffffu));
     gh_enemy_request request;
     int spawn;
     int16_t saved_hp;
     C(!gh_enemy_request_from_room_00294ca0(&room, row, b.numeric_policy, &request, &spawn, &saved_hp,
                                            &pc) &&
       spawn && !saved_hp &&
       (gh_enemy_stage6_is_cem00_entry(&request, target) ||
        gh_enemy_stage7_is_cem00_entry(&request, target)));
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
     if (status || !object || !actor->final.complete || !gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model))
       fprintf(stderr, "R%03X init stamp%u kind%X dep%X app%u flags%X exchange%u status%d pc%X stage%u\n",
               target, request.entry_number, kind, request.dependency_kind, request.appearance,
               request.flags, request.dependency_flags, status, actor->frontier, actor->stage);
     C(!status && object == &actor->entry.object && actor->final.complete &&
       gh_enemy_entry_model_has_registered_resource(&actor->entry.initialize.model.model));
     if (request.dependency_kind == 0x225 || request.dependency_kind == 0x209 || request.dependency_kind==0x242) {
       const unsigned bank = request.dependency_kind == 0x225 ? 0x72 : request.dependency_kind==0x242?0x9a:0x61;
       const size_t directory = request.dependency_kind == 0x225 ? 0x10a4 : request.dependency_kind==0x242?0x35c8:0x340c;
       gh_bundle_entry eff;
       C(!gh_enemy_resource_directory_entry(&actor->entry.resource, directory, "EFF", &eff) &&
         actor->entry.initialize.effect_bank.bytes == eff.bytes &&
         actor->entry.initialize.effect_bank.size == eff.size);
       unsigned found = 0;
       for (unsigned k = 0; k < 64; k++)
         if (effects->resources[k].kind == (int)bank) {
           C(effects->resources[k].references == effect_refs[k] + 1);
           found++;
         }
       C(found == 1);
       const gh_effect_status denied =
           bank == 0x72
               ? gh_game_effects_release_em09_00305778(effects, actor->entry.initialize.effect_bank)
               : gh_game_effects_release_21a_00305778(effects, actor->entry.initialize.effect_bank);
       C(denied);
     }
     unsigned occurrence = 99;
     C(!gh_enemy_model_occurrence_002ddea0(kind, request.dependency_kind, &occurrence) &&
       actor->entry.initialize.model.occurrence == occurrence);
     const uint8_t *p = object->view.bytes, *resource = actor->entry.resource.bytes;
     const unsigned runtime = word(p + 0x564);
     if(target==0x702 && request.entry_number==10)
       C(request.dependency_kind==0x225 && request.dependency_flags==1 && runtime==0x24d);
     size_t first = runtime == 0x21a || runtime == 0x22c     ? 0x10a8
                    : (runtime == 0x206 || runtime == 0x224) ? 0x1560
                    : runtime == 0x225 || runtime == 0x24d                       ? 0x3c88
                    : runtime == 0x209                       ? 0x3418
                    : runtime == 0x210                       ? 0xfbc
                                                             : 0x98;
     unsigned detail = 0, state = 0x100;
     if (target == 0x607) {
       const unsigned dep = request.dependency_kind;
       const unsigned expected = !request.dependency_flags ? dep
                                 : dep == 0x242            ? 0x243
                                 : dep == 0x225            ? 0x24d
                                 : dep == 0x21a            ? 0x22c
                                                           : 0x228;
       C(resource == em42 && runtime == expected);
       if (request.appearance == 24) {
         unsigned offset = runtime == 0x22c ? 0x13f8 : runtime == 0x24d ? 0x1450 : 0x3f4;
         C(gh_enemy_appearance24_offset_0020fec8(runtime) == offset && word(resource + offset) < e42n &&
           word(resource + offset + 4) < e42n);
       }
       C(actor->tail.springs_ready == (runtime == 0x243));
       if (runtime == 0x243) {
         C(actor->tail.spring_records.pointer && actor->tail.spring_profile.loaded &&
           actor->tail.spring_profile.original_scratch == 0x61ad90 &&
           actor->tail.spring_profile.count == 10 && word(p + 0x17e0) == 10 && word(p + 0x1818) == 8 &&
           word(p + 0x181c) == 0x3ba3d70a && word(p + 0x1820) == 0x3f000000);
       }
       if (dep == 0x242)
         first = 0x35cc;
     }
     if (em25_wave) {
       const unsigned authored = request.dependency_kind;
       unsigned expected = authored;
       if (request.dependency_flags & 1u)
         expected = authored == 0x225 ? 0x24d : 0x228;
       C(runtime == expected && resource == em25);
       if (runtime == 0x24d)
         first = 0x3c88;
       if (request.appearance == 1) {
         first = 0x3fc;
         detail = 2;
       }
     }
     if (request.appearance == 4) {
       first = runtime == 0x21a ? 0x1418 : 0x40c;
       detail = 1;
     }
     if (request.appearance == 2) {
       first = 0x41c;
       state = 0x7100;
     }
     if (request.appearance == 5) {
       first = runtime == 0x21a ? 0x1438 : 0x3fc;
       detail = 3;
     }
     if(target==0x700&&request.appearance==7){first=0x1eac;state=0x2600;}
     if (target == 0x701) {
       C(kind == 0x21d && resource == em1d);
       if (runtime == 0x216 || runtime == 0x22a)
         first = 0x648;
       if (runtime == 0x226)
         first = 0xfbc;
       if (request.appearance == 1) {
         first = 0x3fc;
         detail = 2;
       }
       if (request.appearance == 2)
         first = 0x41c;
       if (request.appearance == 4)
         first = 0x1800;
       if (request.appearance == 17) {
         first = 0xd78;
         state = 0x8700;
       }
     }
     if (request.appearance == 6)
       state = 0x200;
     if (request.appearance == 29) {
       first = 0x10a8;
       state = 0x9300;
     }
     const uint32_t scale = runtime == 0x20d || runtime == 0x209 || runtime == 0x206 || runtime == 0x224 ? 0x3f800000
                            : runtime == 0x210 || runtime == 0x226 ? 0x3fa00000
                            : runtime == 0x225 || runtime == 0x228 || runtime == 0x24d || runtime == 0x204 || runtime == 0x22a || runtime==0x243 ? 0x3f99999a
                            : runtime == 0x22c                                       ? 0x3f933333
                                                                                     : scales[entered & 7];
     C(actor->motion.motion_offset == word(resource + first) &&
       actor->motion.sequence_offset ==
           (target == 0x701 && request.appearance == 17
                ? SIZE_MAX
                : word(resource + first + (runtime == 0x210 || runtime == 0x226 ? 0 : 4))) &&
       word(p + 0x2f4) == (state | (detail << 24)) && word(p + 0x110) == scale &&
       word(p + 0x114) == scale && word(p + 0x118) == scale &&
       actor->entry.object.view.original_vtable214 == 0x4479c8 && object->view.size == GH_EM202_BYTES);
     const gh_game_mt stable = init->random;
     const size_t allocated = gh_heap_used(heap);
     const uint8_t stable_serial = serial;
     gh_game_title_player *again = NULL;
     C(!gh_enemy_actor_enter_002905d0(actor, &b, &request, 0, 0, &again) && again == object &&
       stable_serial == serial && allocated == gh_heap_used(heap) &&
       !memcmp(&stable, &init->random, sizeof(stable)));
     if (target!=0x607 && target != 0x701 && !em25_wave && (request.appearance == 0 || request.appearance == 2 || request.appearance == 4 ||
          request.appearance == 5 || request.appearance == 25 || (target == 0x700 && request.appearance == 7))) {
       gh_game_title_player player = {0};
       int present = 0;
       C(!gh_game_player_construct_00312f00(&player, &pools, &work, &present) && present);
       put(player.view.bytes + 0x548, 0x00640064);
       put(player.view.bytes + 0x574, 2);
       float xyz[3];
       memcpy(xyz, object->view.alias_f0, 12);
       xyz[2] += target==0x700&&request.appearance==7?32:16;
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
       gh_actor_motion *motion = &actor->motion.motion;
       const gh_actor_motion valid_motion = *motion;
       for (unsigned bad = 0; bad < 2; bad++) {
         if (!bad)
           motion->b.borrowed_resource_handle = 1;
         else
           actor->entry.request.flags ^= 1;
         if (request.appearance == 2) {
           C(!gh_actor_motion_parameters_supported(&motion->b, word(resource + 0x41c),
                                                   word(resource + 0x420),
                                                   gh_state71_start_bits(word(p + 0x17d0)), 10, 0) &&
             !memcmp(&before_move, &init->random, sizeof(before_move)));
         } else {
           gh_enemy202_move refused = {.stage = 10, .pending_ai_pc = target==0x700&&request.appearance==7?0x227bb0:0x20fbb8};
           const gh_actor_motion_status status =
               gh_enemy202_move_00208be0(&refused, actor, &player.view, elf, elf_bytes);
           C(status == GH_ACTOR_MOTION_UNSUPPORTED && !refused.substate67_motion.active &&
             !memcmp(&before_move, &init->random, sizeof(before_move)));
         }
         *motion = valid_motion;
         actor->entry.request = request;
       }
       const gh_effect_release_bindings release = {.effects = effects,
                                                   .esp = esp,
                                                   .emitters = emit,
                                                   .esp_bytes = 0x100180,
                                                   .emitter_bytes = 0x26060,
                                                   .actor_match = gh_effect_create_actor_match,
                                                   .context = effects};
       motion->b.effect = stage2_release_weapon_effect;
       motion->b.context = (void *)&release;
       gh_enemy202_move move = {0};
       C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
         !gh_enemy202_move_bind_scene_jump(&move, &areas, &bundle) &&
         !gh_enemy202_move_bind_opacity(&move, &opacity) &&
         !gh_enemy202_move_bind_room_state(&move, &room));
       const unsigned weapon = gh_enemy_timers_weapon_kind(&actor->timers);
       const int tall = runtime == 0x21a || runtime == 0x22c || runtime == 0x225 || runtime == 0x24d;
       const size_t wait_row = target==0x700&&request.appearance==7?0x1eac:request.appearance == 2                  ? 0x41c
                               : (weapon && weapon != 0x366)            ? 0x44c
                               : request.appearance == 25               ? 0x1458
                               : request.appearance == 4                ? (tall ? 0x1418 : 0x40c)
                               : request.appearance == 5                ? 0x424
                               : runtime == 0x209                       ? 0x3418
                               : runtime == 0x210                       ? 0xcf8
                               : (runtime == 0x206 || runtime == 0x224) ? 0x1560
                               : runtime == 0x225 || runtime == 0x24d                       ? 0x3c88
                               : tall                                   ? 0x10a8
                                                                        : 0x98;
       const gh_actor_motion_status moved =
           gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
       if (moved)
         fprintf(stderr, "R%03X firstwait stamp%u dep%X status%d pc%X stage%u\n", target,
                 request.entry_number, runtime, moved, move.frontier, move.substate67_stage);
       C(!moved && move.original_returned && object->view.bytes[0x2f6] == 1 &&
         motion->original_call.complete && motion->original_call.release_previous &&
         motion->original_call.start_frame_bits ==
             (request.appearance == 2 ? gh_state71_start_bits(word(p + 0x17d0)) : 0) &&
         motion->original_call.blend_frames == (request.appearance == 2 ? 10u : 0u) &&
         !motion->original_call.flags && motion->motion.offset == word(resource + wait_row) &&
         !memcmp(&before_move, &init->random, sizeof(before_move)));
       if (target == 0x702) {
         const uint32_t saved_state = word(p + 0x2f4), saved_flags = word(p + 0x16d0),
                        saved_escape = word(p + 0x16c0);
         put(object->view.bytes + 0x16d0, saved_flags | 0x20000000u);
         put(object->view.bytes + 0x16c0, 0x3f800000u);
         gh_game_mt expected = init->random;
         uint32_t draw = 0;
         for (unsigned attempt = 0; attempt < 64; attempt++) {
           gh_game_mt candidate = expected;
           C(!gh_game_mt_next_0030f348(&candidate, &draw));
           if (!(draw & 1u)) {
             init->random = expected;
             expected = candidate;
             break;
           }
           expected = candidate;
           C(attempt < 63);
         }

         move = (gh_enemy202_move){0};
         C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
           !gh_enemy202_move_bind_scene_jump(&move, &areas, &bundle) &&
           !gh_enemy202_move_bind_opacity(&move, &opacity) &&
           !gh_enemy202_move_bind_room_state(&move, &room));
         const gh_actor_motion_status leaving =
             gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
         if (leaving)
           fprintf(stderr, "R702 wait exit stamp%u dep%X e%d pc%X stage%u\n", request.entry_number, runtime,
                   leaving, move.frontier, move.substate67_stage);
         C(!leaving && move.original_returned &&
           (word(p + 0x2f4) == 0 || word(p + 0x2f4) == 0x800u || word(p + 0x2f4) == 0x1300u) &&
           !memcmp(&expected, &init->random, sizeof(expected)));
         put(object->view.bytes + 0x2f4, saved_state);
         put(object->view.bytes + 0x16d0, saved_flags);
         put(object->view.bytes + 0x16c0, saved_escape);
       }
       if (target == 0x700 && request.appearance == 7) {
         C(word(p + 0x2f4) == 0x12600u && p[0x186a] == 2 && (word(p + 0x16d4) & 0x400u));
         memcpy(xyz, object->view.alias_f0, 12);
         xyz[2] += 22;
         memcpy(player.view.alias_f0, xyz, 12);
         memcpy(player.view.bytes + 0x630, xyz, 12);
         move = (gh_enemy202_move){0};
         C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
           !gh_enemy202_move_bind_scene_jump(&move, &areas, &bundle) &&
           !gh_enemy202_move_bind_opacity(&move, &opacity) &&
           !gh_enemy202_move_bind_room_state(&move, &room));
         C(!gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes) &&
           move.original_returned && word(p + 0x2f4) == 0x12600u &&
           !memcmp(&stable, &init->random, sizeof(stable)));
         memcpy(xyz, object->view.alias_f0, 12);
         xyz[2] += 16;
         memcpy(player.view.alias_f0, xyz, 12);
         memcpy(player.view.bytes + 0x630, xyz, 12);
         move = (gh_enemy202_move){0};
         C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
           !gh_enemy202_move_bind_scene_jump(&move, &areas, &bundle) &&
           !gh_enemy202_move_bind_opacity(&move, &opacity) &&
           !gh_enemy202_move_bind_room_state(&move, &room));
         const gh_actor_motion_status next =
             gh_enemy202_move_00208be0(&move, actor, &player.view, elf, elf_bytes);
         if (next)
           fprintf(stderr, "R700 EM0D near stamp%u e%d pc%X stage%u\n", request.entry_number, next,
                   move.frontier, move.substate67_stage);
         C(!next && move.original_returned && word(p + 0x2f4) == 0x2500u &&
           !memcmp(&stable, &init->random, sizeof(stable)));
       }
       init->active_camera = prior;
       C(!gh_scene_at_units_release(&areas));
       gh_scene_nearcheck_release(&nav);
       C(!gh_game_title_player_release(&player));
     }
     if (target == 0x702 && request.entry_number == 3)
       verify_r702_room_fx(actor,&b,elf,elf_bytes);
     if (target == 0x601 && request.entry_number == 1) {
       verify_r601_shield93(actor, &b, &bundle, &room, elf, elf_bytes, 0);
       gh_game_effects *temporary = calloc(1, sizeof(*temporary));
       uint8_t *particles = calloc(1, 0x100180), *emitters = calloc(1, 0x26060);
       C(temporary && particles && emitters &&
         !gh_game_effects_initialize_00305a68(temporary, particles, 0x100180, emitters, 0x26060, core, cn,
                                              &bundle));
       gh_enemy_weapon_init *shield = gh_enemy_timers_held_weapon_runtime(&actor->timers);
       C(shield && shield->weapon && shield->weapon->bindings.effects == effects);
       actor->entry.b.effects = shield->weapon->bindings.effects = temporary;
       verify_r601_shield93(actor, &b, &bundle, &room, elf, elf_bytes, 1);
       actor->entry.b.effects = shield->weapon->bindings.effects = effects;
       gh_effect_create_forget_on_owner_destroy(temporary);
       free(temporary);
       free(particles);
       free(emitters);
     }
#ifdef GH_TEST_R607_AUDIO
     if(target==0x607)verify_r607_recovery_audio(disc,actor,elf,elf_bytes);
#endif
     if (target!=0x607 && !em25_wave && target != 0x700 && target != 0x701) verify_stage6_home(actor, &bundle, &room, elf, elf_bytes);
     if(target==0x702)verify_r702_idle(actor,&bundle,&room,elf,elf_bytes);
     if(target==0x702&&request.entry_number==10)verify_r702_em25_authored_currency(actor);
     if ((request.flags & 255u) == 8) {
       gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&actor->timers);
       C(held && held->weapon && held->weapon->kind == 0x366);
       const gh_enemy_weapon_init valid = *held;
       const gh_object_view resource = held->weapon->resource;
       const gh_game_mt before = init->random;
       held->weapon->resource.source.generation++;
       gh_enemy_other_move reject = {.stage = 4};
       C(gh_enemy363_move_001c9860(&reject, held, NULL, NULL) == GH_ACTOR_MOTION_UNSUPPORTED &&
         reject.frontier == 0x1c9a50 && !reject.original_returned);
       held->weapon->resource = resource;
       held->parent_model = NULL;
       reject = (gh_enemy_other_move){.stage = 4};
       C(gh_enemy363_move_001c9860(&reject, held, NULL, NULL) == GH_ACTOR_MOTION_ARGUMENT &&
         !reject.original_returned);
       *held = valid;
       for (unsigned frame = 0; frame < 40; frame++) {
         gh_enemy_other_move move = {0};
         const gh_actor_motion_status moved = gh_enemy363_move_001c9860(&move, held, NULL, NULL);
         if (moved)
           fprintf(stderr, "R%03X shield stamp%u frame%u e%d pc%X stage%u\n", target, request.entry_number,
                   frame, moved, move.frontier, move.stage);
         C(!moved && move.original_returned && held->parent_model == &actor->entry.initialize.model.model &&
           held->model.external_owner == held && held->model.external_parent == held->parent_model &&
           held->model.external_parent_index == 16);
       }
       C(!memcmp(&before, &init->random, sizeof(before)));
     }
     C(!gh_enemy_actor_shutdown_native(actor) && !init->enemy_top && !init->enemy_last &&
       gh_collision_solid_units_empty(&solids) && !gh_collision_pair_shapes_have_live(&pairs));
     for (unsigned k = 0; k < 64; k++)
       C(effects->resources[k].references == effect_refs[k]);
     free(actor);
     entered++;
     total++;
   }
   C(entered == (target == 0x600   ? 23u
                 : target == 0x601 ? 19u
                 : target == 0x702 ? 9u
                 : target == 0x606 ? 18u
                 : target == 0x700 ? 6u
                 : target == 0x607 ? 10u : target == 0x701 ? 21u
                                   : 9u));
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
   free(rd);
   free(em);
   if(em25) C(hash(em25,e25n) == em25_hash);
   free(em25);
   if(em42)C(hash(em42,e42n)==em42_hash);
   free(em42);
   free(em09);
   free(core);
   free(weapon_b7);
   free(shield);
   free(om363);
   free(om368);
   free(em1e);
   free(om361);
   C(hash(em76,e76n)==em76_hash);free(em76);
   C(hash(em1d,e1dn)==em1d_hash);free(em1d);
 }
#ifdef GH_TEST_R607_AUDIO
 C(total==10);
#else
 C(total == 115);
#endif
 puts(
     "PASS 115 real stage 6/7 placements including 10 R607 originals, C1, geometry, scale, 690 invalid entries, retry and shutdown");
}
