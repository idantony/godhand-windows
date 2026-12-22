/* Handwritten public-API regression. No disc/ELF/binary assets or
 * authored EST byte copies: synthetic tables intentionally cannot pass
 * the production asset certificate. Real five-row playback is integration QA. */
static void test_r701_wave_request_contract(void)
{
  uint32_t xyz[3] = {0x41a00000u, 0, 0x43060000u}; /*20,0,134*/
  gh_effect_create_call call = {0};
  C(!gh_effect_create_r701_wave_begin_00306838(&call, xyz));
  C(call.active && !call.complete && !call.stage && call.identity == &call && call.request.bank == 1 &&
    call.request.index == 1 && !call.request.actor && call.request.mode == -1 &&
    call.request.selector == -1 && call.configuration_positioned && !call.configuration_positioned_yaw &&
    !call.configuration_scale_explicit &&
    !memcmp(call.configuration_positioned_position, xyz, sizeof(xyz)));
  xyz[0] = 0; /*The call owns captured numeric values, not a borrowed position.*/
  C(call.configuration_positioned_position[0] == 0x41a00000u);
  C(gh_effect_create_r701_wave_begin_00306838(NULL, xyz) == GH_EFFECT_ARGUMENT);
  C(gh_effect_create_r701_wave_begin_00306838(&call, NULL) == GH_EFFECT_ARGUMENT);
  const uint32_t invalid[] = {0x7f800000u, 0xff800000u, 0x7fc00001u};
  for (unsigned i = 0; i < 3; i++)
    for (unsigned axis = 0; axis < 3; axis++) {
      gh_effect_create_call bad = {0};
      uint32_t p[3] = {0};
      p[axis] = invalid[i];
      C(gh_effect_create_r701_wave_begin_00306838(&bad, p) == GH_EFFECT_UNSUPPORTED && !bad.active);
    }
  enum { PREFIX = 16 + 5 * 0x2f0, TABLE = 12 + PREFIX };
  uint8_t *table = calloc(1, TABLE), *esp = calloc(1, 0x100180), *emit = calloc(1, 0x26060);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  C(table && esp && emit && effects);
  put(table, 2);
  put(table + 4, 12);
  put(table + 8, 12);
  put(table + 12, 0x545345);
  put(table + 16, 5);
  effects->ready = 1;
  effects->resources[0].kind = 1;
  effects->resources[0].tbl1 = (gh_effect_view){table, TABLE};
  gh_boot_work work = {.room = 0x701};
  gh_game_mt random = {0};
  gh_game_mt_seed_0030f2b0(&random, 701);
  const gh_game_mt before = random;
  const gh_effect_create_bindings binding = {.storage = {.effects = effects,
                                                         .esp = esp,
                                                         .esp_bytes = 0x100180,
                                                         .emitters = emit,
                                                         .emitter_bytes = 0x26060},
                                             .work = &work,
                                             .random = &random};
  for (unsigned trial = 0; trial < 4; trial++) {
    call = (gh_effect_create_call){0};
    C(!gh_effect_create_r701_wave_begin_00306838(&call, xyz));
    effects->resources[0].tbl1.size = trial == 2 ? TABLE - 1 : TABLE;
    put(table + 16, trial == 1 ? 6 : 5);
    table[TABLE - 1] = (uint8_t)(trial == 3);
    const gh_effect_status status = gh_game_effect_create_00306528(&call, &binding);
    C(status == ((trial == 1 || trial == 2) ? GH_EFFECT_BOUNDS : GH_EFFECT_UNSUPPORTED) &&
      call.frontier == 0x3066d0 && !call.stage && !call.complete && !effects->native &&
      !memcmp(&before, &random, sizeof(random)));
    for (unsigned i = 0; i < 8; i++)
      C(!w(emit + 0x26000 + i * 4) && !w(esp + 0x100000 + i * 4));
  }
  /*A lookalike world07 record has no real creator/birth receipt.*/
  uint8_t row[0x2f0] = {0}, payload[0x400] = {0};
  row[0x133] = 7;
  put(payload + 0x23a, 0x10001);
  put(payload + 0x10c, UINT32_MAX);
  gh_effect_esp_view forged = {.record = {row, sizeof(row)},
                               .payload = payload,
                               .payload_size = sizeof(payload),
                               .type = 7,
                               .serial = 1,
                               .creator_identity = 1};
  C(!gh_effect_esp_type7_record_bound(effects, &forged));
  free(effects);
  free(emit);
  free(esp);
  free(table);
}
