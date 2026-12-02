/* Typed fixture for the observed historical handle265/kind30C virtual.
 * Only host-owned test buffers are varied; no replay state is injected. */
static gh_player_target_status camera_object_resolve(void *context, uint32_t handle,
                                                     gh_title_player_view *out,
                                                     uint32_t *frontier) {
  (void)frontier;
  if (handle != 265)
    return GH_PLAYER_TARGET_ARGUMENT;
  *out = *(gh_title_player_view *)context;
  return GH_PLAYER_TARGET_OK;
}
static void camera_object_position_fixture(const uint8_t *elf, size_t elf_bytes) {
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  fenv_t original;
  C(!fegetenv(&original));
  for (unsigned mode = 0; mode < 4; mode++)
    for (unsigned variant = 0; variant < 7; variant++) {
      uint8_t player_bytes[GH_TITLE_PLAYER_BYTES] = {0}, object_bytes[2208] = {0};
      gh_title_player_view player = {
          .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xb0};
      gh_title_player_view object = {.bytes = object_bytes,
                                     .size = sizeof(object_bytes),
                                     .alias_f0 = object_bytes + 0xb0,
                                     .original_vtable214 = 0x423ab8};
      put(player_bytes + 0x640, 265);
      object_bytes[0x2fe] = 0x0c;
      object_bytes[0x2ff] = 3;
      store(object.alias_f0, variant == 1 ? 4.f : 1.f);
      store(object.alias_f0 + 4, 2.f);
      gh_player_target_bindings bindings = {.player = &player,
                                            .resolve = camera_object_resolve,
                                            .context = &object,
                                            .elf = elf,
                                            .elf_bytes = elf_bytes};
      if (variant == 2)
        object.original_vtable214 = 0xffffffff;
      if (variant == 3)
        object.alias_f0 = NULL;
      if (variant == 4)
        object.alias_f0 = object_bytes + sizeof(object_bytes) - 8;
      if (variant == 5)
        put(object.alias_f0, 0x7fc00000);
      if (variant == 6)
        bindings.elf_bytes = 51;
      gh_game_pl_camera camera = {0};
      camera.policy = GH_CAMERA_NATIVE_BINARY32_REFERENCE;
      put(camera.fields + 0x51c, 1);
      gh_camera_follow follow = {.bound = 1, .stage = 6, .camera = &camera, .player = &player};
      gh_camera_envelope envelope = {.loaded = 1, .smoothing = .9f};
      uint32_t frontier = 0;
      C(!fesetround(modes[mode]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INEXACT));
      gh_camera_status status = gh_game_camera_finish_follow_target_00139c88(
          &envelope, &follow, &bindings, NULL, NULL, &frontier);
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == FE_INEXACT);
      if (variant < 2) {
        C(status == GH_CAMERA_OK && !frontier && !envelope.stage && !follow.stage);
        C(number(camera.fields + 0x510) == (variant == 1 ? 0.f : 1.f));
      } else {
        C(status == GH_CAMERA_UNSUPPORTED && envelope.stage == 1 && follow.stage == 6);
        C(frontier == ((variant == 3 || variant == 4 || variant == 5) ? 0x2a93a8 : 0x13a73c));
        uint32_t fov = word(camera.fields + 0x250);
        object.original_vtable214 = 0x423ab8;
        object.alias_f0 = object_bytes + 0xb0;
        store(object.alias_f0, 1.f);
        store(object.alias_f0 + 4, 2.f);
        bindings.elf_bytes = elf_bytes;
        C(!gh_game_camera_finish_follow_target_00139c88(&envelope, &follow, &bindings, NULL, NULL,
                                                        &frontier));
        C(word(camera.fields + 0x250) == fov && number(camera.fields + 0x510) == 1.f);
      }
    }
  C(!fesetenv(&original));
  puts("PASS camera registered object virtual near/far, invalid method/alias/NaN/ELF, retry/FOV "
       "and four FENV modes");
}
