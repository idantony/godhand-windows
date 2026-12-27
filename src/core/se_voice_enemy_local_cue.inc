static int enemy_local_cue_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                   const uint8_t *sample)
{
  /* Original23C620, actual EM65.SES descriptors260/290 and samplesCC0/CD0. */
  if (v->source_owner && v->direct_request && gh_enemy_r704_model(v->model) && v->requested_bank == 1 &&
      bank == 1 && v->requested_program == program && (program == 10 || program == 11) &&
      v->part_index == -1 && !v->variants) {
    return w(p) == ((uint32_t)program << 16 | 1u) && w(p + 4) == 0x022b000au + (program == 11) &&
           w(p + 8) == 0x255 && w(p + 12) == 0x200000 && w(p + 16) == 0x7f007f && w(p + 20) == 0x5a0040 &&
           w(p + 24) == 0x64ff38 && w(p + 28) == 0x30000 && w(p + 32) == 0x85 && w(p + 36) == 0x400 &&
           w(p + 40) == 0xffff && !w(p + 44) &&
           (!sample || (w(sample) == (program == 10 ? 0x594e0u : 0x5d610u) && w(sample + 4) == 16000 &&
                        w(sample + 8) == 0x5fcb80ff && !w(sample + 12)));
  }

  /* Actual EM03.SES program4/5, sample-table A50/A60. */
  if (r103_md1_air_voice_owner(v) && v->requested_bank == bank && bank > 0 && v->requested_program == 4 &&
      (program == 4 || program == 5)) {
    const unsigned alternate = program - 4;
    return w(p) == ((uint32_t)program << 16 | (unsigned)bank) && w(p + 4) == 0x022a0003u + alternate &&
           w(p + 8) == 0x250 && w(p + 12) == 0x00200000 && w(p + 16) == 0x007d007d &&
           w(p + 20) == 0x005a0040 && w(p + 24) == 0x00c8ff38 && w(p + 28) == 0x00060000 &&
           w(p + 32) == (alternate ? 0x00010085u : 0x00010185u) && w(p + 36) == 0x400 &&
           w(p + 40) == 0xffff && !w(p + 44) &&
           (!sample || (w(sample) == (alternate ? 0x5280u : 0x4a20u) && w(sample + 4) == 11025 &&
                        w(sample + 8) == 0x5fcb80ff && !w(sample + 12)));
  }
  /* Direct 23C620 and 26B240 calls use the resolved MD2 bank. The
  * request was captured before the actor advanced to another clip. */
  if (v->registered_r202_reaction && v->direct_request && v->requested_bank == bank && bank > 0 &&
      v->source_owner && v->part_index == -1 && v->requested_program == program && !v->variants &&
      (program == 10 || program == 11 || program == 0x1e)) {
    const int blade = program == 0x1e;
    const int native_blade = blade && v->model && v->model->motion_owner &&
                             gh_r700_em24_recovery_binding(&v->model->motion_owner->b);
    const uint32_t offset = blade ? 0 : program == 10 ? 0xca40u : 0xfa50u;
    return w(p) == ((uint32_t)program << 16 | (unsigned)bank) &&
           w(p + 4) ==
               (blade ? (native_blade ? 0x0220000du : 0x0223000du) : 0x022b0008u + (program == 11)) &&
           w(p + 8) == (blade ? 0x246u : 0x255u) && w(p + 12) == 0x200000 &&
           w(p + 16) == (blade ? 0x640064u : 0x780078u) && w(p + 20) == 0x5a0040 &&
           w(p + 24) == (blade ? 0x100ff00u : 0x64ff38u) && w(p + 28) == (blade ? 0u : 0x30000u) &&
           w(p + 32) == (blade ? (native_blade ? 0x10005u : 5u) : 0x10085u) &&
           w(p + 36) == (blade ? 0x300u : 0x400u) && w(p + 40) == 0xffff && !w(p + 44) &&
           (!sample || (w(sample) == offset && w(sample + 4) == (blade ? 16000u : 11025u) &&
                        w(sample + 8) == 0x5fcb80ff && !w(sample + 12)));
  }
  /* Stamp 2 uses the original dep0200 recovery SEQ and live bank 8. */
  if (bank == 8 && (program == 0x0a || program == 0x0b || program == 0x10) && v->source_owner &&
      v->requested_bank == bank && v->requested_program == program && v->part_index == -1 && v->model &&
      v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (r200_em00_wait_birth(v) ||
        (v->registered_r200_em1a_wait && w(a + 0x564) == 0x200 && r200_em1a_group_wait_live(v)) ||
        (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
         w(a + 0x564) == 0x200 && h(a + 0x640) == 2 && !a[0x1650] && w(a + 0x2f4) == 0x00016b00u &&
         program != 0x10)) {
      const unsigned alternate = program == 0x0b, long_cue = program == 0x10;
      return w(p) == (((uint32_t)program << 16) | 8u) &&
             w(p + 4) == (long_cue ? 0x022d000cu : 0x022d0009u + alternate) && w(p + 8) == 0x255u &&
             w(p + 12) == 0x00200000u && w(p + 16) == 0x007d007du && w(p + 20) == 0x005a0040u &&
             w(p + 24) == ((alternate || long_cue) ? 0x0064ff38u : 0x00640000u) &&
             w(p + 28) == 0x00030000u && w(p + 32) == 0x00010085u && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (long_cue    ? 0x131a0u
                                        : alternate ? 0x11bc0u
                                                    : 0xff80u) &&
                          w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
  }
  /* The two R200 opening cEm01 instances use different dependency-loaded banks. */
  if (bank == 9 && (program == 0x0a || program == 0x0b || program == 0x10) && v->source_owner &&
      v->requested_bank == bank && v->requested_program == program && v->part_index == -1 && v->model &&
      v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (a && root->size >= 0x642 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        ((w(a + 0x564) == 0x201 && (h(a + 0x640) == 0x0d || h(a + 0x640) == 6 || h(a + 0x640) == 7)) ||
         (w(a + 0x564) == 0x228 && h(a + 0x640) == 11 && gh_enemy_entry_model_is_r200(v->model) &&
          v->model->enemy_entry->request.dependency_kind == 0x201 &&
          v->model->enemy_entry->request.dependency_flags == 1 &&
          gh_enemy_entry_model_has_registered_resource(v->model))) &&
        (w(a + 0x2f4) == (program == 0x10 ? 0x00016c00u : 0x00016b00u) ||
         /* EM01.DAT recovery rows 3C4, 3D4 and 3EC carry the same bank1 cue 0A. */
         ((h(a + 0x640) == 7 || h(a + 0x640) == 11) && program == 0x0a && w(a + 0x2f4) == 0x00016c00u)))
      return w(p) == (((uint32_t)program << 16) | 9u) &&
             w(p + 4) == (program == 0x10 ? 0x022b000cu : 0x022b0009u + (program == 0x0b)) &&
             w(p + 8) == 0x255u && w(p + 12) == 0x00200000u &&
             w(p + 16) == (program == 0x10 ? 0x00780078u : 0x007f007fu) && w(p + 20) == 0x005a0040u &&
             w(p + 24) == 0x0064ff38u && w(p + 28) == 0x00030000u && w(p + 32) == 0x00010085u &&
             w(p + 36) == 0x400u && w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (program == 0x10   ? 0x19690u
                                        : program == 0x0a ? 0x17660u
                                                          : 0x15470u) &&
                          w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
  }
  if (bank == 1 && (program == 0xa || program == 0xb || program == 0x10) && v->source_owner &&
      v->requested_bank == bank && v->requested_program == program && v->part_index == -1 && v->model &&
      v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (r200_em1a_group_wait_live(v) || r200_em1a_group_wait_birth(v) ||
        (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
         w(a + 0x564) == 0x21a && !h(a + 0x640) && !a[0x1650] &&
         (w(a + 0x2f4) == 0x00016b00u || (program == 0x10 && w(a + 0x2f4) == 0x00016c00u) ||
          /* Original EM1A 6C clips carry the same authenticated local cues. */
          (w(a + 0x2f4) == 0x00016c00u && gh_enemy_entry_model_is_registered(v->model))))) {
      const unsigned slot = program == 0x10 ? 12u : (unsigned)program - 2u;
      const unsigned gain = program == 0x10 ? 0x007d007du : 0x00780078u;
      const uint32_t offset = program == 0x10 ? 0x151d0u : program == 0xb ? 0x12830u : 0x101a0u;
      return h(p) == 1 && h(p + 2) == (unsigned)program && w(p + 4) == (0x022b0000u | slot) &&
             w(p + 8) == 0x255u && w(p + 12) == 0x00200000u && w(p + 16) == gain &&
             w(p + 20) == 0x005a0040u && w(p + 24) == 0x0064ff38u && w(p + 28) == 0x00030000u &&
             w(p + 32) == 0x00010085u && w(p + 36) == 0x400u && w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == offset && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                          !w(sample + 12)));
    }
  }
  if (r200_em1a_combat_pcm(v, bank, program, p, sample))
    return 1;
  /* EM1A row 114C resolves its original attack cues from the live dependency bank. */
  if (bank == 1 && (program == 4 || program == 5) && v->source_owner && v->requested_bank == 1 &&
      v->requested_program == 4 && v->part_index == -1 && v->model && v->model->work &&
      v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        w(a + 0x564) == 0x21a && !h(a + 0x640) && !a[0x1650] && w(a + 0x2f4) == 0x00011500u) {
      const unsigned alternate = program - 4;
      return h(p) == 1 && h(p + 2) == (unsigned)program && w(p + 4) == 0x022a0003u + alternate &&
             w(p + 8) == 0x250u && w(p + 12) == 0x00200000u && w(p + 16) == 0x007f007fu &&
             w(p + 20) == 0x005a0040u && w(p + 24) == 0x00c8ff38u && w(p + 28) == 0x00060000u &&
             w(p + 32) == (alternate ? 0x00010085u : 0x00010185u) && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (alternate ? 0x2a10u : 0x2240u) && w(sample + 4) == 11025u &&
                          w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
  }

  /* EM01 stamps 6/7 bind authored bank 9 attack rows and their paired variants. */
  if (bank == 9 && program >= 4 && program <= 7 && v->source_owner && v->requested_bank == 9 &&
      v->requested_program == (program & ~1) && v->part_index == -1 && v->model && v->model->work &&
      v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        w(a + 0x564) == 0x201 && (h(a + 0x640) == 6 || h(a + 0x640) == 7) && !a[0x1650] &&
        (w(a + 0x2f4) == 0x00011500u || (program >= 6 && w(a + 0x2f4) == 0x00014b00u))) {
      static const uint32_t samples[] = {0x8e00, 0x9570, 0x9db0, 0xaba0};
      return w(p) == ((uint32_t)program << 16 | 9u) && w(p + 4) == 0x022a0000u + (unsigned)program - 1u &&
             w(p + 8) == 0x250u && w(p + 12) == 0x00200000u &&
             w(p + 16) == (program == 7 ? 0x00730073u : 0x007d007du) && w(p + 20) == 0x005a0040u &&
             w(p + 24) == 0x00c8ff38u && w(p + 28) == 0x00060000u &&
             w(p + 32) == (program & 1 ? 0x00010085u : 0x00010185u) && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == samples[program - 4] && w(sample + 4) == 11025u &&
                          w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
  }
  /* EM02 selector 15 binds its attack SEQ to the stage's original bank7. */
  if (bank == 7 && (program == 4 || program == 5 || program == 6) && v->source_owner &&
      (v->requested_bank == bank || v->requested_bank == 1) &&
      v->requested_program == (program == 5 ? 4 : program) && v->part_index == -1 && v->model &&
      v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        r200_plain_em02_voice_owner(v) && !a[0x1650] && w(a + 0x2f4) == 0x00011500u) {
      const int short_row = program == 4;
      return h(p) == 7 && h(p + 2) == (unsigned)program &&
             w(p + 4) == (0x022a0000u + (unsigned)program - 1) && w(p + 8) == 0x250u &&
             w(p + 12) == 0x00200000u && w(p + 16) == (short_row ? 0x00780078u : 0x007d007du) &&
             w(p + 20) == 0x005a0040u && w(p + 24) == 0x00c8ff38u && w(p + 28) == 0x00060000u &&
             w(p + 32) == (short_row ? 0x00010185u : 0x00010085u) && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (short_row      ? 0x2c00u
                                        : program == 5 ? 0x32a0u
                                                       : 0x3b80u) &&
                          w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
  }

  if (bank == 10 && (program == 0x11 || program == 0x12) && v->source_owner && v->requested_bank == 10 &&
      (v->requested_program == 0x11 || (v->requested_program == 0x12 && r200_em0c_cue_owner(v))) &&
      v->part_index == -1 && v->model && v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    const unsigned alternate = program == 0x12;
    if (a && root->size > 0x1650 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        w(a + 0x564) == 0x20c && h(a + 0x640) == 12 && !a[0x1650] &&
        (w(a + 0x2f4) == 0x00010600u || r200_em0c_cue_owner(v)))
      return w(p) == ((uint32_t)program << 16 | 10u) && w(p + 4) == 0x0223000au + alternate &&
             w(p + 8) == 0x23cu && w(p + 12) == 0x00200000u && w(p + 16) == 0x005a005au &&
             w(p + 20) == 0x005a0040u && w(p + 24) == 0x0080ff80u &&
             w(p + 28) == (alternate ? 0x00040000u : 0x00070000u) && w(p + 32) == 0x00050005u &&
             w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == 0x5be0u && w(sample + 4) == 16000u && w(sample + 8) == 0x5fcb80ffu &&
                          !w(sample + 12)));
  }
  /* The original local clips for 6B and 6C share these bank descriptors. */
  if (bank == 10 && program == 6 && v->source_owner && v->requested_bank == bank &&
      v->requested_program == program && v->part_index == -1 && v->model && v->model->work &&
      v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    return a && root->size >= 0x642 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
           w(a + 0x564) == 0x20c && h(a + 0x640) == 0x0c &&
           (w(a + 0x2f4) == 0x00016b00u ||
            (w(a + 0x2f4) == 0x00016c00u && gh_enemy_entry_model_is_registered(v->model))) &&
           w(p) == 0x0006000au && w(p + 4) == 0x022a0005u && w(p + 8) == 0x250u &&
           w(p + 12) == 0x00200000u && w(p + 16) == 0x007f007fu && w(p + 20) == 0x005a0040u && !w(p + 24) &&
           w(p + 28) == 0x00060000u && w(p + 32) == 0x00010085u && w(p + 36) == 0x400u &&
           w(p + 40) == 0xffffu && !w(p + 44) &&
           (!sample || (w(sample) == 0xd040u && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                        !w(sample + 12)));
  }
  if (bank == 7 && (program == 0xa || program == 0xb || program == 0x10) && v->source_owner &&
      v->requested_bank == bank && v->requested_program == program && v->part_index == -1 && v->model &&
      v->model->work && v->model->work->room == 0x200) {
    const gh_title_player_view *root = &v->model->root;
    const uint8_t *a = root->bytes;
    if (a && root->size >= 0x642 && root->original_vtable214 == 0x4479c8 && h(a + 0x2fe) == 0x201 &&
        r200_plain_em02_voice_owner(v) &&
        (w(a + 0x2f4) == 0x00016b00u ||
         (w(a + 0x2f4) == 0x00016c00u && gh_enemy_entry_model_is_registered(v->model)))) {
      unsigned slot = program == 0x10 ? 11u : program == 0xb ? 9u : 8u;
      const unsigned gain = program == 0x10 ? 0x007d007du : 0x00730073u;
      const uint32_t offset = program == 0x10 ? 0x11010u : program == 0xb ? 0xe360u : 0xc9f0u;
      return h(p) == 7 && h(p + 2) == (unsigned)program && w(p + 4) == (0x022d0000u | slot) &&
             w(p + 8) == 0x255u && w(p + 12) == 0x00200000u && w(p + 16) == gain &&
             w(p + 20) == 0x005a0040u && w(p + 24) == 0x0064ff38u && w(p + 28) == 0x00030000u &&
             w(p + 32) == 0x00010085u && w(p + 36) == 0x400u && w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == offset && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                          !w(sample + 12)));
    }
  }
  /* Both original West capture clips request their dependency-specific 1E row. */
  if (program == 0x1e) {
    const gh_actor_model *model = v->model;
    if (!v->source_owner || v->requested_program != 0x1e || v->part_index != -1 || !model || !model->work ||
        model->work->room != 0x100 || !model->root.bytes || model->root.size < 0x16c8 ||
        model->root.original_vtable214 != 0x4479c8)
      return 0;
    const uint8_t *a = model->root.bytes;
    const unsigned stamp = h(a + 0x640), appearance = a[0x1650];
    const uint32_t mode = w(a + 0x16c4), dependency = w(a + 0x564);
    if (h(a + 0x2fe) != 0x202 || h(a + 0x2f4) != 0x1800 || a[0x2f6] != 1)
      return 0;
    const int em03 = bank == 7 && dependency == 0x203 && stamp == 19 && !appearance;
    const int em02 = bank == 9 && dependency == 0x202 &&
                     ((stamp == 4 && appearance == 2 && mode == 6) ||
                      (!appearance && ((stamp == 29 && mode == 2) || (stamp == 32 && !mode))));
    if (!em03 && !em02)
      return 0;
    return w(p) == (0x001e0000u | (unsigned)bank) && w(p + 4) == (em03 ? 0x04230010u : 0x0221000fu) &&
           w(p + 8) == 0x250u && w(p + 12) == 0x00210000u && w(p + 16) == 0x00500050u &&
           w(p + 20) == 0x005a0040u && w(p + 24) == 0x00800000u && w(p + 28) == 0x00ff0000u &&
           w(p + 32) == 5 && w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44) &&
           (!sample || (w(sample) == (em03 ? 0u : 0x14560u) && w(sample + 4) == 14000 &&
                        w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
  }
  if (!v->source_owner || bank < 1 || bank == 2 || bank == 3 ||
      (program != 0x0a && program != 0x0b && program != 0x10) || v->requested_program != program ||
      h(p) != (unsigned)bank || h(p + 2) != (unsigned)program)
    return 0;
  uint32_t dependency = 0;
  if (v->model) {
    const gh_title_player_view *root = &v->model->root;
    if (!root->bytes || root->size < 0x568 || root->original_vtable214 != 0x4479c8)
      return 0;
    dependency = w(root->bytes + 0x564);
    const uint8_t *actor = root->bytes;
    const unsigned stamp = root->size > 0x1650 ? h(actor + 0x640) : 0;
    if (dependency == 0x20f && program == 0xb && v->part_index == -1 && v->requested_bank == bank &&
        root->size > 0x1650 && v->model->work && v->model->work->room == 0x101 &&
        h(actor + 0x2fe) == 0x202 && actor[0x1650] == 6 && gh_enemy202_is_r101_em0f_stamp(stamp) &&
        h(actor + 0x2f4) == 0x6c00 && actor[0x2f6] == 1 && !actor[0x2f7])
      return w(p + 4) == 0x022b0009u && w(p + 8) == 0x255u && w(p + 12) == 0x00200000u &&
             w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u && w(p + 24) == 0x0064ff38u &&
             w(p + 28) == 0x00030000u && w(p + 32) == 0x00010085u && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == 0x135b0u && w(sample + 4) == 11025u &&
                          w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    const uint8_t *boss = r103_boss_voice_actor(v);
    const unsigned boss_state = boss ? h(boss + 0x2f4) : 0;
    const int throw_partner =
        boss && dependency == 0x214 && boss_state == 0x5200 && boss[0x2f6] == 3 && !boss[0x2f7];
    const int recovery = boss && boss_state == 0x6c00 && boss[0x2f6] == 1 && !boss[0x2f7];
    const int pincer =
        boss && (boss_state == 0x3b00 || boss_state == 0x3c00) && boss[0x2f6] <= 1 && !boss[0x2f7];
    if ((recovery || throw_partner || pincer || (program == 0xb && r103_em14_hold_voice(v, boss, 5))) &&
        v->part_index == -1 && v->requested_bank == bank && program != 0x10) {
      /* Original EM14.SES exertion cues for recovery and paired moves. */
      const unsigned alternate = program == 0x0b;
      return w(p + 4) == 0x022b0009u + alternate && w(p + 8) == 0x255u && w(p + 12) == 0x00200000u &&
             w(p + 16) == 0x00780078u && w(p + 20) == 0x005a0040u && w(p + 24) == 0x0064ff38u &&
             w(p + 28) == 0x00080000u && w(p + 32) == 0x00010085u && w(p + 36) == 0x400u &&
             w(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (alternate ? 0x1f450u : 0x1d090u) && w(sample + 4) == 11025u &&
                          w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
    const int arena_em03 =
        (r103_em03_voice_actor(v) && h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1) ||
        (program == 11 && r103_throw_voice(v, bank, 11));
    const int balcony = v->sequence_default_recovery && v->sequence_recovery_dependency == 0x227 &&
                        gh_enemy_entry_model_is_r103_balcony(v->model);
    const int carrier = v->sequence_default_recovery && v->sequence_recovery_dependency == 0x202 &&
                        gh_enemy_entry_model_requests_weapon(v->model, 0x3b7);
    if (h(root->bytes + 0x2fe) != 0x202 && !r103_em00_voice_actor(v) && !arena_em03 && !balcony && !carrier)
      return 0;
    if (dependency == 0x20a) {
      if (program == 0x10 || v->part_index != -1 || !v->model->work || root->size < 0x16c8 ||
          root->bytes[0x2f6] != 1)
        return 0;
      const uint8_t *actor = root->bytes;
      const unsigned state = h(actor + 0x2f4);
      const int16_t room = v->model->work->room;
      const int gate = room == 0x102 && h(actor + 0x640) == 2 && actor[0x1650] == 5 &&
                       (state == 0x6b00 || state == 0x6c00) && !w(actor + 0x16c4);
      const int west = room == 0x100 && !h(actor + 0x640) && actor[0x1650] == 3 && state == 0x6c00 &&
                       !actor[0x2f7] && w(actor + 0x16c4) == 9;
      if (!gate && !west)
        return 0;
      /* 2744E0's EM0A entry takes the common 0A/0B cues from EM0A.SES. */
      const unsigned alternate = program == 0x0b;
      return h(p + 4) == 8u + alternate && w(p + 6) == 0x0255022bu && w(p + 12) == 0x00200000u &&
             w(p + 16) == (alternate ? 0x00780078u : 0x007d007du) && w(p + 20) == 0x005a0040u &&
             !w(p + 24) && w(p + 28) == 0x00030000u && w(p + 32) == 0x00010085u && w(p + 36) == 0x400 &&
             !h(p + 42) && h(p + 40) == 0xffffu && !w(p + 44) &&
             (!sample || (w(sample) == (alternate ? 0x1bfd0u : 0x19130u) && w(sample + 4) == 11025 &&
                          w(sample + 8) == 0x5fcb80ffu && !w(sample + 12)));
    }
    if (dependency == 0x227) {
      const int r102 =
          program != 0x10 && (r102_east_em27_voice(v, 0x6b00, 1) || r102_east_em27_voice(v, 0x6c00, 1));
      const int r101 =
          program != 0x10 && v->model->work && v->model->work->room == 0x101 && root->size > 0x1650 &&
          (h(root->bytes + 0x640) == 10 || h(root->bytes + 0x640) == 11) && root->bytes[0x1650] == 4 &&
          h(root->bytes + 0x2f4) == 0x6b00 && root->bytes[0x2f6] == 1;
      const int r101_wave4 =
          v->part_index == -1 && v->model->work && v->model->work->room == 0x101 && root->size > 0x1650 &&
          root->bytes[0x1650] == 6 && gh_enemy202_is_r101_wave4_stamp(h(root->bytes + 0x640)) &&
          h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1 && !root->bytes[0x2f7];
      int32_t registered_bank = -1;
      const uint32_t recovery_state = w(root->bytes + 0x2f4);
      const int registered_recovery =
          v->part_index == -1 &&
          (recovery_state == 0x00016c00u || (program != 0x10 && recovery_state == 0x00016b00u)) &&
          gh_enemy_entry_model_is_registered(v->model) && v->model->enemy_entry->b.banks &&
          !gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks, 0x227, &registered_bank) &&
          registered_bank == bank;
      if (!registered_recovery && !r105_em27_voice_source(v) && !r102 && !r101 && !r101_wave4)
        return 0;
    } else if (dependency != 0x200 && dependency != 0x202 && dependency != 0x203)
      return 0;
    if (program == 0x10 && dependency != 0x227) {
      if (root->size < 0x642 || !v->model->work || v->part_index != -1)
        return 0;
      const unsigned stamp = h(root->bytes + 0x640), room = v->model->work->room;
      const int r100 =
          room == 0x100 && ((stamp == 19 && dependency == 0x203) || (stamp == 20 && dependency == 0x200));
      /* The west EM00 recovery requests its loaded dependency bank. */
      const int r100_west_em00 = room == 0x100 && bank == 8 && v->requested_bank == bank &&
                                 dependency == 0x200 && stamp == 10 && root->size > 0x1650 &&
                                 actor[0x1650] == 5 && w(actor + 0x2f4) == 0x00016c00u;
      /* Actual tick8768 uses the same original EM00 local10 row on stamp31. */
      const int r100_west_patrol_em00 =
          room == 0x100 && bank == 8 && v->requested_bank == bank && dependency == 0x200 && stamp == 31 &&
          root->size >= 0x16d8 && h(actor + 0x2fe) == 0x202 && !actor[0x1650] && !w(actor + 0x16c4) &&
          w(actor + 0x2f4) == 0x00016c00u && w(actor + 0x16d4) == 0x08000000u && w(p + 8) == 0x255u &&
          w(p + 12) == 0x00200000u;
      /* Armed EM02's original 3E4 motion directly requests local row 10. */
      const int r100_armed_em02 = room == 0x100 && dependency == 0x202 && stamp == 18 &&
                                  root->size > 0x1650 && root->bytes[0x1650] == 9 &&
                                  h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1;
      /* R101's held weapon overrides the EM02 motion to SEQ2092C0,
    * which selects the existing EM03 program10 at sample7. */
      const int r101 =
          room == 0x101 && root->size > 0x1650 &&
          ((stamp == 13 && dependency == 0x203 && !root->bytes[0x1650]) ||
           (stamp == 12 && dependency == 0x200 && root->bytes[0x1650] == 4 &&
            h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1 && !root->bytes[0x2f7]));
      /* Both observed R102 EM00 state 6C motions use the same SES slot 12. */
      const int r102 =
          room == 0x102 && dependency == 0x200 && root->size > 0x1650 &&
          ((stamp == 11 && root->bytes[0x1650] == 5) || (stamp == 3 && root->bytes[0x1650] == 1));
      /* AT0B stamp 7 uses local program 10 during the original 6C move. */
      const int r102_at0b = room == 0x102 && stamp == 7 && dependency == 0x200 && root->size >= 0x16c8 &&
                            !root->bytes[0x1650] && w(root->bytes + 0x16c4) == 2 &&
                            h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1;
      const int r105_em00 = room == 0x105 && bank == 1 && v->requested_bank == bank &&
                            dependency == 0x200 && !stamp && root->size == 0x1980 &&
                            h(actor + 0x2fe) == 0x202 && !actor[0x1650] && w(actor + 0x2f4) == 0x00016c00u;
      const int r105_em03 = room == 0x105 && bank == 7 && v->requested_bank == bank &&
                            dependency == 0x203 && stamp == 1 && root->size == 0x1980 &&
                            h(actor + 0x2fe) == 0x202 && !actor[0x1650] && w(actor + 0x2f4) == 0x00016c00u;
      const int west_wave = room == 0x100 && root->size >= 0x16c8 && !root->bytes[0x1650] &&
                            ((dependency == 0x203 && stamp == 30 && w(root->bytes + 0x16c4) == 2) ||
                             (dependency == 0x202 && stamp == 32 && !w(root->bytes + 0x16c4))) &&
                            h(root->bytes + 0x2f4) == 0x6c00 && root->bytes[0x2f6] == 1;
      const int captured_recovery = v->sequence_default_recovery &&
                                    dependency == v->sequence_recovery_dependency &&
                                    v->requested_bank == bank;
      if (!captured_recovery && !r100 && !r100_west_em00 && !r100_west_patrol_em00 && !r100_armed_em02 &&
          !west_wave && !r101 && !r102 && !r102_at0b && !r105_em00 && !r105_em03 &&
          !r103_em00_voice_actor(v) && !arena_em03)
        return 0;
    }
  } else if (v->combat_profile && v->sequence_default_recovery && v->requested_bank == bank &&
             program == 0x10) {
    /* 2CE488 returned the model borrow. Recheck the original PCM row on repitch. */
    dependency = v->sequence_recovery_dependency;
  } else if (!v->combat_profile || program == 0x10)
    return 0;
  if (v->sequence_default_recovery && (w(p + 8) != 0x255u || w(p + 12) != 0x00200000u))
    return 0;
  const unsigned alternate = program == 0x0b;
  if (w(p + 6) != (dependency == 0x227 ? 0x0255022bu : 0x0255022du) || h(p + 0xe) != 0x20 ||
      w(p + 0x14) != 0x005a0040 || h(p + 0x1a) != 100 || w(p + 0x1c) != 0x00030000 ||
      w(p + 0x20) != 0x00010085 || w(p + 0x24) != 0x400 || w(p + 0x28) != 0xffff || w(p + 0x2c))
    return 0;
  if (sample && (w(sample + 4) != 11025 || w(sample + 8) != 0x5fcb80ff || w(sample + 12)))
    return 0;
  if (program == 0x10) {
    const uint32_t offset = dependency == 0x227   ? 0x153a0u
                            : dependency == 0x200 ? 0x131a0u
                            : dependency == 0x202 ? 0x11010u
                                                  : 0x12d20u;
    const unsigned slot = dependency == 0x202 ? 11 : 12;
    return h(p + 4) == slot && w(p + 0x10) == 0x007d007du && h(p + 0x18) == 0xff38 &&
           (!sample || w(sample) == offset);
  }
  if (dependency == 0x227)
    return h(p + 4) == 9u + alternate && w(p + 0x10) == 0x00780078u && h(p + 0x18) == 0xff38 &&
           (!sample || w(sample) == (alternate ? 0x14330u : 0x11e80u));
  if (h(p + 4) == 8u + alternate && w(p + 0x10) == 0x00730073u)
    return (!dependency || dependency == 0x202) && h(p + 0x18) == 0xff38 &&
           (!sample || w(sample) == (alternate ? 0xe360u : 0xc9f0u));
  if (h(p + 4) != 9u + alternate || w(p + 0x10) != 0x007d007du || dependency == 0x202)
    return 0;
  const int em00 = dependency != 0x203 && h(p + 0x18) == (alternate ? 0xff38 : 0) &&
                   (!sample || w(sample) == (alternate ? 0x11bc0u : 0xff80u));
  const int em03 = dependency != 0x200 && h(p + 0x18) == 0xff38 &&
                   (!sample || w(sample) == (alternate ? 0x10be0u : 0xfc20u));
  return em00 || em03;
}
