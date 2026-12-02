/* Actual historical t13825 target265/kind30C. Typed offline buffers only;
 * no route input or runtime actor/save is edited. */
static uint8_t *r101_position_slot(uint8_t *elf, size_t bytes) {
  const uint32_t address = 0x423ab8 + 0x68, ph = word(elf + 28);
  uint16_t stride, count;
  memcpy(&stride, elf + 42, 2);
  memcpy(&count, elf + 44, 2);
  C(stride == 32 && ph <= bytes && (size_t)count * 32 <= bytes - ph);
  for (unsigned i = 0; i < count; ++i) {
    const uint8_t *h = elf + ph + i * 32;
    const uint32_t start = word(h + 8), size = word(h + 16), offset = word(h + 4);
    if (word(h) != 1 || address < start || (uint64_t)address + 8 > (uint64_t)start + size)
      continue;
    const uint64_t at = (uint64_t)offset + address - start;
    C(at + 8 <= bytes);
    return elf + (size_t)at;
  }
  C(0);
  return NULL;
}
static void r101_target_position_fixture(const uint8_t *elf, size_t elf_bytes) {
  const uint32_t player_xyz[] = {3247914500u, 0, 3241496099u};
  const uint32_t target_xyz[] = {3248254369u, 0, 3239749863u};
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned mode = 0; mode < 4; ++mode)
    for (unsigned variant = 0; variant < 10; ++variant) {
      uint8_t player_bytes[GH_TITLE_PLAYER_BYTES] = {0}, object_bytes[2208] = {0};
      gh_game_title_player player = {0};
      player.view = (gh_title_player_view){
          .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xb0};
      memcpy(player.view.alias_f0, player_xyz, 12);
      memcpy(player_bytes + 0x640, &(uint32_t){265}, 4);
      gh_actor_model model = {0};
      model.root.bytes = player_bytes;
      model.root.size = sizeof(player_bytes);
      gh_game_init_state *init = calloc(1, sizeof(*init));
      C(init);
      gh_game_mt_seed_0030f2b0(&init->random, 77);
      const gh_game_mt random_before = init->random;
      gh_boot_work work = {0};
      work.room = 0x101;
      const float rate = 1;
      gh_player_frame_bindings frame = {.player = &player,
                                        .work = &work,
                                        .init = init,
                                        .model = &model,
                                        .rate = &rate,
                                        .numeric_policy = GH_CAMERA_NATIVE_BINARY32_REFERENCE};
      gh_player_target target = {.handle = 265,
                                 .view = {.bytes = object_bytes,
                                          .size = sizeof(object_bytes),
                                          .alias_f0 = object_bytes + 0xb0,
                                          .original_vtable214 = 0x423ab8,
                                          .original_kind4ac = 0x4289f0}};
      memcpy(object_bytes + 0xb0, target_xyz, 12);
      memcpy(object_bytes + 0x214, &(uint32_t){0x423ab8}, 4);
      memcpy(object_bytes + 0x2fe, &(uint16_t){0x30c}, 2);
      gh_player_target_bindings targets = {
          .player = &player.view, .elf = elf, .elf_bytes = elf_bytes};
      gh_player_square_frame_bindings attack = {
          .frame = &frame, .target_bindings = &targets, .target_640 = &target};
      gh_player_square_frame call = {.stage = 3};
      uint8_t *altered_elf = NULL;
      if (variant == 7 || variant == 8) {
        altered_elf = malloc(elf_bytes);
        C(altered_elf);
        memcpy(altered_elf, elf, elf_bytes);
        uint8_t *slot = r101_position_slot(altered_elf, elf_bytes);
        C(word(slot) == 0 && word(slot + 4) == 0x2a93a8);
        if (variant == 7)
          memcpy(slot, &(uint16_t){4}, 2);
        else
          memcpy(slot + 4, &(uint32_t){0}, 4);
        targets.elf = altered_elf;
      }
      if (variant == 1)
        target.view.original_vtable214 = 0xffffffffu;
      if (variant == 2)
        targets.elf_bytes = 51;
      if (variant == 3)
        target.view.alias_f0 = NULL;
      if (variant == 4)
        target.view.alias_f0 = object_bytes + sizeof(object_bytes) - 8;
      if (variant == 5)
        memcpy(object_bytes + 0xb0, &(uint32_t){0x7fc00000}, 4);
      /* Real cEm contract remains the existing275978 route, including scratch. */
      uint8_t enemy_bytes[0x1980] = {0};
      if (variant == 6 || variant == 9) {
        target.view = (gh_title_player_view){.bytes = enemy_bytes,
                                             .size = sizeof(enemy_bytes),
                                             .alias_f0 = enemy_bytes + 0xb0,
                                             .original_vtable214 = 0x4479c8};
        memcpy(enemy_bytes + 0xb0, target_xyz, 12);
        memcpy(enemy_bytes + 0x2fe, &(uint16_t){variant == 6 ? 0x202 : 0x30c}, 2);
      }
      uint8_t before[sizeof(object_bytes)];
      memcpy(before, object_bytes, sizeof(before));
      fenv_t saved;
      C(!fegetenv(&saved) && !fesetround(modes[mode]));
      C(!feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INEXACT));
      const int exceptions = fetestexcept(FE_ALL_EXCEPT);
      gh_player_frame_status status = gh_game_player_square_frame_0010d3a8(&call, &attack);
      C(status == GH_PLAYER_FRAME_UNSUPPORTED || status == GH_PLAYER_FRAME_ARGUMENT);
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == exceptions &&
        !memcmp(&init->random, &random_before, sizeof(random_before)));
      C(!memcmp(before, object_bytes, sizeof(before)));
      if (variant == 0 || variant == 6) {
        C(call.stage == 4 && call.frontier == 0x1fb830 &&
          word(player_bytes + 0x1588) == 0x3d99999a);
        if (variant == 6)
          C(!memcmp(enemy_bytes + 0x1680, target_xyz, 12));
        memcpy(target.view.alias_f0, &(uint32_t){0}, 4);
        C(gh_game_player_square_frame_0010d3a8(&call, &attack) == GH_PLAYER_FRAME_UNSUPPORTED);
        C(call.stage == 4 && call.frontier == 0x1fb830 &&
          word(player_bytes + 0x1588) == 0x3d99999a);
      } else {
        C(call.stage == 3 && word(player_bytes + 0x1588) == 0);
        C(call.frontier == ((variant < 3 || variant >= 7) ? 0x124e68 : 0x2a93a8));
        if (variant == 9) {
          C(!word(enemy_bytes + 0x1680));
          target.view.bytes = object_bytes;
          target.view.size = sizeof(object_bytes);
        }
        target.view.original_vtable214 = 0x423ab8;
        target.view.alias_f0 = object_bytes + 0xb0;
        targets.elf = elf;
        targets.elf_bytes = elf_bytes;
        memcpy(object_bytes + 0xb0, target_xyz, 12);
        C(gh_game_player_square_frame_0010d3a8(&call, &attack) == GH_PLAYER_FRAME_UNSUPPORTED);
        C(call.stage == 4 && call.frontier == 0x1fb830 &&
          word(player_bytes + 0x1588) == 0x3d99999a);
      }
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == exceptions &&
        !memcmp(&init->random, &random_before, sizeof(random_before)));
      C(!fesetenv(&saved));
      free(altered_elf);
      free(init);
    }
  puts("PASS registered30C target virtual position,negative bounds/method/ELF/NaN,retry and "
       "unchanged enemy scratch/RNG/FENV");
}
