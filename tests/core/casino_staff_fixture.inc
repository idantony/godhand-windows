/* Exercise the casino's first three active staff with their own pack,
 * original EMS conversion and real typed release. No room Move is implied. */
static int casino_staff(gh_disc *disc, gh_enemy2a2_init_bindings *bindings,
                        const gh_enemy2a2_pose_bindings *pose, gh_core_save_view save)
{
  gh_boot_work *work = bindings->work;
  const uint16_t old_room = work->room;
  work->room = 0;
  size_t size = 0, room_size = 0, elf_size = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *asset = load(disc, "em/ema5.dat", &size);
  uint8_t *data = load(disc, "st0/r000.dat", &room_size);
  uint8_t *elf = malloc(elf_size);
  gh_enemy2a2_node_names names = {0};
  CHECK(elf && !gh_disc_read_boot_elf(disc, 0, elf, elf_size));
  CHECK(!gh_enemy_ema5_node_names_from_elf(&names, elf, elf_size));
  free(elf);
  gh_bundle room_bundle;
  gh_bundle_entry ems;
  CHECK(asset && data && !gh_bundle_open(data, room_size, &room_bundle) &&
        !gh_bundle_find(&room_bundle, "EMS", 0, &ems));
  gh_game_prepare prepare = {0};
  gh_room_state room;
  gh_em_scene_placements em = {0};
  uint8_t state = 0;
  int loaded;
  CHECK(!gh_game_prepare_002a5d40(&prepare, save, 0, &state) &&
        !gh_room_state_select_002bebc8(&prepare, 0, 0, &room));
  CHECK(!gh_em_scene_load_native_00294b98(&em, &room, &ems, work, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                          &loaded) &&
        loaded);
  const gh_object_view resource = {
      .kind = 0x2a5, .bytes = asset, .size = size, .file_extent = size, .file_extent_known = 1};
  const size_t baseline = gh_heap_used(bindings->packet_heap);
  unsigned total = 0;
  for (unsigned i = 0; i < 6; i++) {
    int spawn;
    int16_t saved;
    uint32_t pc;
    gh_enemy_request r = {0};
    CHECK(!gh_enemy_request_from_room_00294ca0(&room, i, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &r, &spawn,
                                               &saved, &pc));
    CHECK(!!spawn == (i == 0 || i == 3 || i == 4));
    if (!spawn)
      continue;
    CHECK(r.entry_number == i && r.dependency_kind == 0x2ab && r.dependency_flags == 2 &&
          gh_enemy_ema5_is_entry(&r, 0));
    gh_enemy_request bad = r;
    bad.dependency_flags = 1;
    CHECK(!gh_enemy_ema5_is_entry(&bad, 0) && !gh_enemy_ema5_is_entry(&r, 0x101));
    gh_game_title_player actor = {0};
    int result = 0;
    CHECK(!gh_enemy_ema5_allocate_00313890(&actor, bindings->packet_heap, work, &result) && result);
    uint8_t *p = actor.view.bytes;
    CHECK(actor.view.size == 0x1600 && word(p + 0x214) == 0x448e20 && word(p + 0x4ac) == 0x448db0);
    CHECK(p[0x1561] == 255 && word(p + 0x15ec) == 0x3f800000 && !word(p + 0x15fc));
    memcpy(p + 0x2fe, &(uint16_t){0x2a5}, 2);
    memcpy(p + 0x300, &(uint16_t){0x2a5}, 2);
    gh_enemy2a2_virtual_init npc = {0};
    gh_game_mt expected = *bindings->random;
    for (unsigned n = 0; n < 3; n++) {
      uint32_t draw;
      CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
    }
    for (unsigned retry = 0; retry < 2; retry++) {
      CHECK(!gh_enemy_ema5_initialize_002897f0(&npc, &actor.view, &r, 0, &resource, bindings, pose, &names,
                                               GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &result) &&
            result == 1);
      CHECK(npc.final.complete && npc.prefix.model.occurrence == 7 && npc.prefix.motion.complete);
      CHECK(npc.prefix.motion_offset == word(asset + 0x78) &&
            npc.prefix.sequence_offset == word(asset + 0x7c));
      CHECK(half(p + 0x548) == 500 && half(p + 0x54a) == 500 && p[0x15f4] == 1);
      CHECK(!memcmp(&expected, bindings->random, sizeof(expected)));
    }
    CHECK(!gh_enemy_ema5_release_native(&npc) && !gh_game_title_player_release(&actor));
    CHECK(gh_heap_used(bindings->packet_heap) == baseline);
    ++total;
  }
  CHECK(total == 3);
  free(asset);
  free(data);
  work->room = old_room;
  return 0;
}
