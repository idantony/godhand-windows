/* R501 EMS[1] EM17 MD0..3: original23B968/23C620 own wait
 * SEQ/direct274750 cues10/11. Keep the actual EM02/03/16/17 SES descriptors. */
static int r501_em17_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* Both R600 waves use EM0D motion, but the live TXE dependency
   * owns its SES. Read it only after confirming the model binding. */
  const int reinforcement = e && m && m->b.model == model && gh_r600_reinforcement_binding(&m->b);
  const unsigned dep = reinforcement ? w(model->root.bytes + 0x564) : e ? e->request.dependency_kind : 0;
  const unsigned bank_owner = dep == 0x228 ? 0x201 : dep;
  if (!e || !m || (!reinforcement && !gh_r501_em17_binding(&m->b)) || m->b.model != model ||
      !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->variants || v->requested_program != v->info.program)
    return 0;
  static const struct {
    unsigned dependency, program;
    uint32_t descriptor[11], sample[4];
  } sounds[] = {{0x21a,
                 10,
                 {0x22b0008u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x101a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x21a,
                 11,
                 {0x22b0009u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x12830u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x21a,
                 16,
                 {0x22b000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x151d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x22c,
                 10,
                 {0x22b0008u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xc3a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x22c,
                 11,
                 {0x22b0009u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xd900u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x22c,
                 16,
                 {0x22b000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x10c30u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x201,
                 10,
                 {0x22b0009u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x17660u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x201,
                 11,
                 {0x22b000au, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x15470u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x201,
                 16,
                 {0x22b000cu, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x19690u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x202,
                 10,
                 {0x22d0008u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xc9f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x202,
                 11,
                 {0x22d0009u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xe360u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x203,
                 10,
                 {0x22d0009u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xfc20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x203,
                 11,
                 {0x22d000au, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x10be0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x216,
                 10,
                 {0x22b0009u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xddd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x216,
                 11,
                 {0x22b000au, 0x255u, 0x200000u, 0x5f005fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xf410u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x217,
                 10,
                 {0x22b000au, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x25d70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x217,
                 11,
                 {0x22b000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x27f70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x202,
                 16,
                 {0x22d000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x11010u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x203,
                 16,
                 {0x22d000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x12d20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x216,
                 16,
                 {0x22b000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x11200u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0x217,
                 16,
                 {0x22b000fu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x2d440u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  unsigned i = 0;
  for (; i < sizeof(sounds) / sizeof(sounds[0]); i++)
    if (sounds[i].dependency == bank_owner &&
        sounds[i].program == (unsigned)v->info.program)
      break;
  if (i == sizeof(sounds) / sizeof(sounds[0]) ||
      w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[i].descriptor, 44) ||
      (sample && memcmp(sample, sounds[i].sample, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] || h(p + 0x424) ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
    return 0;
  int pair = 0;
  if (reinforcement && !gh_r600_md0_dependency(bank_owner)) {
    /* Both MD4 identities retain the original pair of wait clips. */
    pair = gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13e8) ||
           gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, 0x13f0);
  } else if (e->request.dependency_kind == 0x217) {
    /*43AC50/43AEE0[217-202] ->23BB2C/23C838. The real one-bit
     * draw selects2FA4/2FAC, unlike the other three EMS[1] MD rows. */
    pair = (m->motion.offset == w(r + 0x2fa4) && m->sequence_offset == w(r + 0x2fa8)) ||
           (m->motion.offset == w(r + 0x2fac) && m->sequence_offset == w(r + 0x2fb0));
  } else {
    for (unsigned k = 0; k < (state == 0x6c00 ? DEFAULT_6C_COUNT : DEFAULT_6C_COUNT - 1); k++) {
      const unsigned row = state == 0x6c00 ? default_6c_rows[k] : default_6b_row(k);
      if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4))
        pair = 1;
    }
  }
  if (!pair)
    return 0;
  if (!o) {
    const gh_enemy202_move *c = e->reaction_move;
    return v->direct_request && c && c->enemy && &c->enemy->entry == e && c->runtime.entry == e &&
           c->runtime.motion == m && c->substate67_stage == 109 &&
           c->substate67_phase == (state == 0x6c00 ? 0x6c : 0x6b) &&
           c->pending_ai_pc == (state == 0x6c00 ? 0x23c620u : 0x23b968u) &&
           v->request_key == &c->reaction_sound && c->reaction_sound.model == model &&
           c->reaction_sound.bank == 1 && c->reaction_sound.program == v->requested_program &&
           (h(p + 0x3ac) & 3u) && !w(p + 0x5f0);
  }
  if (v->direct_request || v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_flags || o->variations ||
      o->source_program != v->requested_program || o->program != v->requested_program)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && h(record + 2) == (uint16_t)v->requested_program &&
         !w(record + 4) && w(record + 8) == 1;
}
