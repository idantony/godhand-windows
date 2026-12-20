/* Original mode2 table dispatch, using typed offline owned buffers. */
static void check_r101_dying_dispatch(uint8_t *elf, size_t bytes) {
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  uint32_t ph = w(elf + 28);
  uint16_t stride, count;
  memcpy(&stride, elf + 42, 2);
  memcpy(&count, elf + 44, 2);
  size_t method_offset = 0;
  for (unsigned i = 0; i < count; i++) {
    uint8_t *h = elf + ph + i * stride;
    uint32_t base = w(h + 8), size = w(h + 16);
    if (w(h) == 1 && base <= 0x3bd45c && 0x3bd460u <= base + size)
      method_offset = w(h + 4) + 0x3bd45c - base;
  }
  C(method_offset && method_offset + 4 <= bytes && w(elf + method_offset) == 0x122d18);
  fenv_t original;
  C(!fegetenv(&original));
  for (unsigned mode = 0; mode < 4; mode++)
    for (unsigned variant = 0; variant < 10; variant++) {
      gh_game_init_state *init = calloc(1, sizeof(*init));
      C(init);
      gh_game_init_state_initialize(init);
      uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
      gh_game_title_player player = {0};
      C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
      gh_boot_work work = {.room = (variant == 6 || variant == 9) ? 0x302 : 0x101};
      gh_player_frame_bindings b = {.player = &player,
                                    .work = &work,
                                    .init = init,
                                    .elf = elf,
                                    .elf_bytes = variant == 2 ? 51 : bytes,
                                    .auxiliary_bindings_known = variant != 7};
      put(raw + 0x2f4, variant == 5 ? 0x202 : variant == 9 ? 0x102 : 2);
      put(raw + 0x640, 265);
      raw[0x648] = 1;
      put(raw + 0x548, variant == 4 ? 0x00010064 : 0x64);
      if (variant == 8)
        put(raw + 0x698, 42);
      gh_game_player_frame frame = {.b = b, .bound = 1, .stage = 14, .state_entry = 0x122c48};
      uint8_t magic = elf[0];
      if (variant == 1)
        elf[0] = 0;
      if (variant == 3)
        put(elf + method_offset, 0x123456);
      C(!fesetround(modes[mode]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INEXACT));
      C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED);
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == FE_INEXACT);
      if (variant == 0 || variant == 6 || variant == 9) {
        C(frame.stage == 15 && frame.state_entry == (variant == 9 ? 0x122e90u : 0x122d18u) && frame.frontier == 0x2cba48);
        C(!w(raw + 0x640) && !raw[0x648] && w(raw + 0x54c) == 0x41f00000);
      } else {
        C(frame.stage == 14 &&
          frame.frontier == ((variant == 7 || variant == 8) ? 0x12ac28 : 0x122c48));
        if (variant < 4) {
          elf[0] = magic;
          put(elf + method_offset, 0x122d18);
          frame.b.elf_bytes = b.elf_bytes = bytes;
          C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED &&
            frame.stage == 15 && frame.state_entry == 0x122d18 && frame.frontier == 0x2cba48);
        }
      }
      C((w(raw + 0x548) >> 16) == (variant == 4 ? 1u : 0u));
      elf[0] = magic;
      put(elf + method_offset, 0x122d18);
      free(init);
    }
  C(!fesetenv(&original));
  puts("PASS R101 dying dispatch actual table/method, target clear, malformed/truncated/wrong "
       "method retry, living/selector/aux guards, shared room selector, four FENV");
}
