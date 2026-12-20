/* Settlement starts after actual HP debit; no runtime actor is injected. */
static void check_r101_short_death(uint8_t *elf, size_t bytes) {
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  fenv_t original;
  C(!fegetenv(&original));
  for (unsigned mode = 0; mode < 4; mode++)
    for (unsigned variant = 0; variant < 5; variant++) {
      gh_game_init_state *init = calloc(1, sizeof(*init));
      C(init);
      gh_game_init_state_initialize(init);
      uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
      gh_game_title_player player = {0};
      C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
      gh_boot_work work = {.room = variant == 4 ? 0x302 : 0x101};
      gh_player_frame_bindings b = {
          .player = &player, .work = &work, .init = init, .elf = elf, .elf_bytes = bytes};
      gh_game_player_frame frame = {.b = b,
                                    .bound = 1,
                                    .stage = 10,
                                    .damage_stage = 13,
                                    .pending_damage_kind = variant == 3 ? 0x36 : 0x37,
                                    .pending_damage = 20};
      put(raw + 0x548, 0x00000064);
      put(raw + 0x54c, 0x40400000);
      put(raw + 0x2f4, 0x07020301);
      uint8_t header = elf[0];
      if (variant == 1)
        elf[0] = 0;
      if (variant == 2)
        b.elf_bytes = frame.b.elf_bytes = 51;
      C(!fesetround(modes[mode]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INEXACT));
      C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED);
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == FE_INEXACT);
      if (variant == 0 || variant == 4) {
        C(frame.frontier == 0x1351d8 && frame.stage == 11 && frame.damage_stage == 7 &&
          w(raw + 0x2f4) == 2);
      } else {
        C(frame.frontier == 0x109de8 && frame.stage == 10 && frame.damage_stage == 13 &&
          w(raw + 0x2f4) == 0x07020301);
        if (variant < 3) {
          elf[0] = header;
          b.elf_bytes = frame.b.elf_bytes = bytes;
          C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED &&
            frame.frontier == 0x1351d8 && w(raw + 0x2f4) == 2);
        }
      }
      C(w(raw + 0x548) == 0x64 && w(raw + 0x54c) == 0x40400000);
      uint32_t state = w(raw + 0x2f4);
      C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED &&
        w(raw + 0x2f4) == state && w(raw + 0x548) == 0x64);
      elf[0] = header;
      free(init);
    }
  C(!fesetenv(&original));
  puts("PASS R101 kind37 short death actual ELF, malformed/truncated retry, unknown kind, shared room selector "
       "guards, no HP/cooldown re-debit, four FENV");
  const uint16_t rooms[] = {0x100,0x101,0x102,0x103,0x104,0x105,0x200,0x999};
  for(unsigned i=0;i<sizeof(rooms)/sizeof(*rooms);++i){
    gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
    gh_game_init_state_initialize(init);
    const gh_game_mt random=init->random;
    uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
    C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
    gh_boot_work work={.room=rooms[i]};
    gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.elf=elf,.elf_bytes=bytes};
    gh_game_player_frame frame={.b=b,.bound=1,.stage=10,.damage_stage=13,.pending_damage_kind=0x3d};
    put(raw+0x548,100);put(raw+0x2f4,0x07020301);
    C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x1351d8&&frame.damage_stage==7&&w(raw+0x2f4)==2&&w(raw+0x548)==100&&
      !memcmp(&random,&init->random,sizeof(random)));
    free(init);
  }
  puts("PASS actual ELF kind3D lethal table selector shared across eight rooms, no HP/RNG writes");
}
