/* Component endpoint with genuine PL00 factory-zero memory. The damage
 * and native MOT are not replayed; this isolates original123AA8 input. */
static unsigned hurt_door_calls;
static int hurt_door_allow;
static gh_player_frame_status hurt_door_probe(void *opaque, const gh_title_player_view *player,
                                              uint32_t *pc)
{
  (void)opaque;
  C(player && player->bytes);
  hurt_door_calls++;
  *pc = hurt_door_allow ? 0 : 0x2c2b58;
  return hurt_door_allow ? GH_PLAYER_FRAME_OK : GH_PLAYER_FRAME_UNSUPPORTED;
}
static void check_hurt_door_input(const void *elf, size_t elf_bytes)
{
  gh_game_init_state *init = calloc(1, sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  for (unsigned sample = 0; sample < 6; sample++) {
    uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
    gh_game_title_player player = {0};
    C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
    gh_boot_work work = {.room = 0x400};
    put((uint8_t *)&work + 0x5d8, sample == 4 ? 0 : 0x02000000u);
    put(raw + 0x2f4, sample == 1 ? 0 : 0x10001u);
    put(raw + 0x3ac, sample == 5 ? 0 : 0x40u);
    put(raw + 0x548, 0x00590064u);
    put(raw + 0x15f4, 0x20);
    put(raw + 0x54c, 0x40000000u);
    raw[0x627] = 2;
    raw[0x61e] = 1; /* Must not take buffered evade/directional dodge. */
    hurt_door_calls = 0;
    hurt_door_allow = sample != 3;
    gh_game_mt_seed_0030f2b0(&init->random, 418);
    const gh_game_mt before = init->random;
    gh_player_frame_bindings b = {.player = &player,
                                  .work = &work,
                                  .init = init,
                                  .current_player = &player.view,
                                  .elf = elf,
                                  .elf_bytes = elf_bytes,
                                  .take_binding_known = 1,
                                  .auxiliary_bindings_known = sample != 2 && sample != 4,
                                  .door_probe = hurt_door_probe,
                                  .numeric_policy = GH_CAMERA_NATIVE_BINARY32_REFERENCE};
    gh_game_player_frame frame = {
        .b = b, .bound = 1, .stage = 15, .state_entry = 0x11a8f8, .hurt_phase = 11};
    gh_player_frame_status status = gh_game_player_frame_00108ab0(&frame, &b);
    C(status == GH_PLAYER_FRAME_UNSUPPORTED && w(raw + 0x548) == 0x00590064u &&
      !memcmp(&before, &init->random, sizeof(before)));
    if (sample == 2)
      C(frame.frontier == 0x12bfb8 && w(raw + 0x2f4) == 0x10001u && !hurt_door_calls);
    else if (sample == 4)
      C(frame.frontier == 0x123938 && w(raw + 0x2f4) == 0x10001u && !hurt_door_calls);
    else if (sample == 3) {
      C(frame.frontier == 0x2c2b58 && w(raw + 0x2f4) == 0x10001u && hurt_door_calls == 1);
      hurt_door_allow = 1;
      C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED &&
        frame.frontier == 0x1236e8 && !w(raw + 0x2f4) && frame.input_result == 1 && hurt_door_calls == 2);
    } else {
      C(frame.frontier == 0x1236e8 && frame.stage == 17 && hurt_door_calls == (sample == 0));
      C(sample == 5 ? (w(raw + 0x2f4) == 0x10001u && !frame.input_result)
                    : (!w(raw + 0x2f4) && frame.input_result == (sample == 0)));
    }
    C(raw[0x627] == 2 && raw[0x61e] == 1 && !memcmp(&before, &init->random, sizeof(before)));
  }
  free(init);
  puts(
      "PASS hurt door inhibit original123AA8/1244E4: cleanup and idle return, missing-aux/work/SEQ refusal boundaries, retry, unchangedHP/MT and buffered input");
}
