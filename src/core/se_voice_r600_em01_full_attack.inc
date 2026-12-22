/* The EM0D pack supplies the motion. Runtime dependencies supply
 * distinct local SES programs even where the cue numbers coincide. */
static int r600_em01_full_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                       const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || m->b.model != model || !gh_r600_reinforcement_binding(&m->b) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned core = !v->info.bank, base = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  if (!core && (base != 4 && base != 6))
    return 0;
  const unsigned dep = w(model->root.bytes + 0x564);
  const int md4 = !gh_r600_md0_dependency(dep);
  enum { LOCAL_EM01, SHARED_CORE, LOCAL_EM2C, LOCAL_EM1A };
  unsigned family;
  switch (dep) {
  case 0x201:
    family = LOCAL_EM01;
    break;
  case 0x21a:
    family = LOCAL_EM1A;
    break;
  case 0x228:
    family = LOCAL_EM01;
    break; /* TXE228 retains the original EM01 bank. */
  case 0x22c:
    family = LOCAL_EM2C;
    break;
  default:
    return 0;
  }
  if (core)
    family = SHARED_CORE;
  static const struct {
    unsigned family, program;
    uint32_t descriptor[11], pcm[4];
  } sounds[] = {
      {LOCAL_EM1A,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0x2240u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {LOCAL_EM1A,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x2a10u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {LOCAL_EM1A,
       6,
       {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x35c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {LOCAL_EM2C,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0x2150u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {LOCAL_EM2C,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x2800u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {LOCAL_EM2C,
       6,
       {0x2a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x2fa0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0x8e00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x9570u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       6,
       {0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0x9db0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       7,
       {0x22a0006u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xaba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       131,
       {0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       132,
       {0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       133,
       {0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       135,
       {0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       141,
       {0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       142,
       {0x20b005du, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       143,
       {0x20b005eu, 0x246u, 0x200000u, 0x640064u, 0x5a0040u, 0x1000100u, 0x0u, 0x5u, 0x300u, 0xffffu, 0x0u},
       {0x92400u, 0x4650u, 0x5fc080ffu, 0x0u}},
      {1,
       170,
       {0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u, 0x401u,
        0xffffu, 0x0u},
       {0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       171,
       {0x21c0064u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u, 0x401u,
        0xffffu, 0x0u},
       {0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       172,
       {0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u, 0x401u,
        0xffffu, 0x0u},
       {0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       173,
       {0x21c0066u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u, 0x401u,
        0xffffu, 0x0u},
       {0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       174,
       {0x21c0067u, 0x23cu, 0x100000u, 0x500050u, 0x5a0040u, 0x100ff00u, 0x30000u, 0x30005u, 0x401u,
        0xffffu, 0x0u},
       {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       175,
       {0x21c0068u, 0x23cu, 0x100000u, 0x3c003cu, 0x5a0040u, 0x100ff00u, 0x30000u, 0x30005u, 0x401u,
        0xffffu, 0x0u},
       {0x9ff70u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       176,
       {0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u, 0x401u,
        0xffffu, 0x0u},
       {0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {1,
       177,
       {0x21c006au, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u, 0x401u,
        0xffffu, 0x0u},
       {0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u}}};
  unsigned n = sizeof sounds / sizeof *sounds, i = 0, j = 0;
  for (; i < n; i++)
    if (sounds[i].family == family && sounds[i].program == selected)
      break;
  for (; j < n; j++)
    if (sounds[j].family == family && sounds[j].program == base)
      break;
  if (i == n || j == n || v->variants != ((sounds[j].descriptor[7] >> 8) & 255u) || selected < base ||
      selected > base + v->variants || w(v->descriptor) != ((selected << 16) | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[i].descriptor, 44) || (sample && memcmp(sample, sounds[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4), phase = p[0x2f6];
  if (!o || model != m->b.model || p[0x17c3] || p[0x2f7] || m->flags || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->source_bank != (core ? 0 : 1) || o->bank != (core ? 0 : 1) || o->program != (int16_t)base)
    return 0;
  int pair = 0;
  if (md4 && e->request.appearance == 6 && dep == 0x21a && state == 0x7500 && m->blend_frames == 3) {
    /* The fourth passenger uses the 240548 MD4 drop and landing. */
    unsigned row = phase == 1 ? 0x110c : phase == 3 ? 0x1114 : 0;
    pair = row && gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, row);
  } else if (md4) {
    const unsigned rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
    if (state != 0x1500 || phase != 1 || m->blend_frames != 10)
      return 0;
    for (unsigned k = 0; k < sizeof rows / sizeof *rows; k++)
      if (m->motion.offset == w(r + rows[k]) &&
          (m->sequence_offset == w(r + rows[k] + 4) || m->sequence_offset == w(r + rows[k] + 8)))
        pair = 1;
  } else if (state == 0x1500 && phase == 1 && m->blend_frames == 10) {
    const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
    for (unsigned k = 0; k < sizeof rows / sizeof *rows; k++)
      if (m->motion.offset == w(r + rows[k]) &&
          (m->sequence_offset == w(r + rows[k] + 4) || m->sequence_offset == w(r + rows[k] + 8)))
        pair = 1;
  } else if (state == 0x4b00 && phase == 1 && m->blend_frames == 10) {
    pair = m->motion.offset == w(r + 0x50c) &&
           (m->sequence_offset == w(r + 0x510) || m->sequence_offset == w(r + 0x514));
  } else if (m->blend_frames == 3) {
    unsigned row = state == 0x7400 && phase == 1                                          ? 0xf4
                   : state == 0x7400 && phase == 3                                        ? 0xfc
                   : state == 0x7500 && (phase == 1 || phase == 2)                        ? 0x104
                   : ((state == 0x7400 && phase == 5) || (state == 0x7500 && phase == 3)) ? 0x10c
                                                                                          : 0;
    pair = row && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row);
  }
  if (!pair)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && h(record + 2) == o->source_program && !w(record + 4) &&
         w(record + 8) == (core ? 0u : 1u) &&
         (o->source_program == base || (core && gh_actor_sequence_core_footstep_base(o) == (int)base));
}
