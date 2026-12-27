/* Original EM78 wait quartet: literal C2 local10/11/13/15/47,
 * plus the synchronous2744E0 random10/11 cue. No borrowed actor SEQ. */
static int r303_em78_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  if (!v || !v->source_owner || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->variants || v->requested_program != v->info.program)
    return 0;
  static const struct {
    unsigned program;
    uint32_t descriptor[11], sample[4];
  } sounds[] = {{10,
                 {0x22b0008u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x80ff80u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x19ee0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {11,
                 {0x22b0009u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x80ff80u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x19470u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {13,
                 {0x22b000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x100ff00u, 0x0u, 0x10005u, 0x400u,
                  0xffffu, 0x0u},
                 {0x15230u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {17,
                 {0x21e000du, 0x23cu, 0x200000u, 0x500050u, 0x5a0040u, 0x80ff80u, 0x70000u, 0x10005u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                {15,
                 {0x22b000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x80000u, 0x10085u, 0x400u,
                  0xffffu, 0x0u},
                 {0x1afe0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {47,
                 {0x2230015u, 0x246u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x80ff00u, 0x0u, 0x10085u, 0x300u,
                  0xffffu, 0x0u},
                 {0x11c00u, 0x3e80u, 0x5fcb80ffu, 0x0u}}};
  unsigned i = 0;
  for (; i < sizeof(sounds) / sizeof(sounds[0]); i++)
    if (sounds[i].program == (unsigned)v->info.program)
      break;
  if (i == sizeof(sounds) / sizeof(sounds[0]) ||
      w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[i].descriptor, 44) ||
      (sample && memcmp(sample, sounds[i].sample, 16)))
    return 0;
  /* Deferred preparation uses the captured resource/source generation and
  * immutable PCM descriptor, after the AI has legitimately moved on. */
  if (v->registered_finite_voice)
    return 1;
  if (!gh_enemy_r303_em78_wait_model(v->model))
    return 0;
  const gh_enemy_entry *e = v->model->enemy_entry;
  const gh_actor_motion *m = v->model->motion_owner;
  const uint8_t *p = v->model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4);
  /* 213820 selects DAT1FC8/1FCC. For EM78, 2C85BC maps CORE AA to
  * actor bank 1 and +424 plus 0x11 after applying the surface table. */
  const int creep=(state==0x500&&p[0x2f6]==1)||
                  (!state&&p[0x2f6]>=2&&p[0x2f6]<=3);
  if (((state==0x600&&p[0x2f6]==1)||creep) && !h(p + 0x424) && m->blend_frames == 10 &&
      m->flags == 2u * p[0x17c3] && !m->start_frame_bits &&
      gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
      m->motion.offset == w(r+(creep?0x1fb8:0x1fc8)) &&
      m->sequence_offset == w(r+(creep?0x1fbc:0x1fcc))) {
    if (!o || v->direct_request || v->request_key != &m->pending_sound || v->requested_program != 0x11 ||
        o->model != v->model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_bank || o->source_program != 0xaa ||
        o->source_flags || o->variations || o->program != 0x11 || o->bank != 1 || o->record_index >= 4)
      return 0;
    static const uint32_t steps[2][4] = {{0xaa0006u, 0xaa0012u, 0xaa0018u, 0xaa0026u},
                                         {0xaa000du, 0xaa0020u, 0xaa0034u, 0xaa0048u}};
    const uint32_t literal[] = {steps[creep][o->record_index], 0,
                                creep && o->record_index == 2 ? 0x80000000u : 0u};
    return literal_pending_sound_row(m, 4, o->record_index, literal);
  }
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] != 1 || h(p + 0x424) || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  unsigned row = 0;
  for (unsigned a = 0x2084; a <= 0x209c; a += 8)
    if (m->motion.offset == w(r + a) && m->sequence_offset == w(r + a + 4))
      row = a;
  if (!row)
    return 0;
  if (!o) {
    const gh_enemy202_move *c = e->reaction_move;
    return (v->requested_program == 10 || v->requested_program == 11) && v->direct_request && c &&
           c->enemy && &c->enemy->entry == e && c->runtime.entry == e && c->runtime.motion == m &&
           c->runtime.timers == &c->enemy->timers && c->substate67_stage == 109 &&
           c->substate67_phase == (state == 0x6c00 ? 0x6c : 0x6b) &&
           c->pending_ai_pc == (state == 0x6c00 ? 0x23c620u : 0x23b968u) &&
           v->request_key == &c->reaction_sound && c->reaction_sound.model == v->model &&
           c->reaction_sound.bank == 1 && c->reaction_sound.program == v->requested_program &&
           (h(p + 0x3ac) & 3u) && !w(p + 0x5f0);
  }
  if (v->direct_request || v->request_key != &m->pending_sound || o->model != v->model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 || o->source_flags ||
      o->variations || o->source_program != v->requested_program || o->program != v->requested_program)
    return 0;
  /* EM78's 2084,208C,2094 and209C tables contain 7,1,6 and1 cues. */
  static const unsigned counts[] = {7, 1, 6, 1};
  static const uint32_t commands[4][7] = {{0xa000f, 0xd000f, 0xd0011, 0xd0014, 0xd0018, 0xd001c, 0xd001f},
                                          {0xb000b},
                                          {0x2f000c, 0x2f001b, 0x2f002a, 0xb000c, 0xb001b, 0xb002a},
                                          {0xf0001}};
  const unsigned table = (row - 0x2084) / 8;
  if (o->record_index >= counts[table])
    return 0;
  const uint32_t literal[] = {commands[table][o->record_index], 0, 1};
  return (literal[0] >> 16) == (uint16_t)v->requested_program &&
         literal_pending_sound_row(m, counts[table], o->record_index, literal);
}
