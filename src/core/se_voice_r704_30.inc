/* Actual EM65.SES ADPCM and state30's authored local records.
 * CORE-normalized footsteps and ADX program2B keep separate contracts. */
static int r704_literal_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank != 1 ||
      v->info.bank != 1 || !gh_enemy_r704_model(v->model))
    return 0;
  unsigned variation;
  switch (v->requested_program) {
  case 0x0:
    variation = 2;
    break;
  case 0x2:
    variation = 0;
    break;
  case 0x4:
    variation = 2;
    break;
  case 0x6:
    variation = 0;
    break;
  case 0x1a:
    variation = 1;
    break;
  case 0x21:
    variation = 1;
    break;
  case 0x2a:
    variation = 0;
    break;
  case 0x2d:
    variation = 1;
    break;
  default:
    return 0;
  }
  if (v->variants != variation || v->info.program < v->requested_program ||
      v->info.program - v->requested_program > (int)variation)
    return 0;
  if (o) {
    const gh_enemy_entry *e = v->model->enemy_entry;
    const gh_actor_motion *m = v->model->motion_owner;
    const uint8_t *r = e->resource.bytes, *p = v->model->root.bytes;
    if (!m || v->request_key != &m->pending_sound || o->model != v->model || o->source_bank != 1 ||
        o->bank != 1 || o->source_program != v->requested_program || o->program != v->requested_program ||
        o->source_flags || o->variations || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        h(p + 0x2f4) != 0x3000 || p[0x2f7] || p[0x17c3] || m->blend_frames != 3 || m->flags ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 0, 0))
      return 0;
    static const struct {
      uint16_t motion, seq, index, program;
      uint8_t record[12];
    } authored[] = {
        {0x3758, 0x375c, 2, 0x4, {4, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3758, 0x375c, 3, 0x6, {34, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3758, 0x375c, 5, 0x2a, {34, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37ac, 0x37b0, 4, 0x2d, {11, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37ac, 0x37b0, 5, 0x2d, {22, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37ac, 0x37b4, 4, 0x2d, {11, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37ac, 0x37b4, 5, 0x2d, {22, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37b8, 0x37bc, 2, 0x2, {3, 0, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37b8, 0x37bc, 3, 0x21, {10, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37c0, 0x37c4, 1, 0x21, {4, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37c0, 0x37c4, 2, 0x21, {41, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37c0, 0x37c4, 3, 0x1a, {4, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37c8, 0x37cc, 0, 0x0, {5, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37c8, 0x37cc, 4, 0x21, {20, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
    };
    int found = 0;
    for (unsigned i = 0; i < sizeof(authored) / sizeof(*authored); i++) {
      if (authored[i].program != o->source_program || authored[i].index != o->record_index ||
          m->motion.offset != w(r + authored[i].motion) || m->sequence_offset != w(r + authored[i].seq))
        continue;
      const size_t seq = m->sequence_offset, n = e->resource.file_extent;
      if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
        return 0;
      const size_t off = h(r + seq + 12), count = h(r + seq + 14);
      if (o->record_index >= count || off < 32 || off > n - seq || count > (n - seq - off) / 12)
        return 0;
      const uint8_t *record = r + seq + off + 12 * o->record_index;
      if (memcmp(record, authored[i].record, 12) || memcmp(m->pending_sound.sequence_record, record, 12))
        return 0;
      found = 1;
      break;
    }
    if (!found)
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  static const struct {
    uint16_t program;
    uint32_t descriptor[12], sample[4];
  } programs[] = {
      {0x0,
       {0x1u, 0x2280000u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x245u, 0x400u,
        0xffffu, 0x0u},
       {0x4c5e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x1,
       {0x10001u, 0x2280001u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x45u, 0x400u,
        0xffffu, 0x0u},
       {0x4d6b0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x2,
       {0x20001u, 0x2280002u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x45u, 0x400u,
        0xffffu, 0x0u},
       {0x4e6a0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x4,
       {0x40001u, 0x22a0004u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x285u, 0x400u,
        0xffffu, 0x0u},
       {0x447f0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x5,
       {0x50001u, 0x22a0005u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x460f0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x6,
       {0x60001u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x47120u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x1a,
       {0x1a0001u, 0x2280015u, 0x264u, 0x200000u, 0x410041u, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x105u, 0x400u,
        0xffffu, 0x0u},
       {0x0u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x1b,
       {0x1b0001u, 0x2280016u, 0x264u, 0x200000u, 0x410041u, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0x3f00u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x21,
       {0x210001u, 0x223001au, 0x264u, 0x200000u, 0x5a005au, 0x5a0040u, 0x64ff9cu, 0x0u, 0x105u, 0x400u,
        0xffffu, 0x0u},
       {0x21130u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x22,
       {0x220001u, 0x223001bu, 0x264u, 0x200000u, 0x5a005au, 0x5a0040u, 0x64ff9cu, 0x0u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0x1d070u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x2a,
       {0x2a0001u, 0x221001fu, 0x264u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x64ff9cu, 0x0u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0x30320u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x2d,
       {0x2d0001u, 0x21f0020u, 0x264u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x64ff9cu, 0x0u, 0x105u, 0x400u,
        0xffffu, 0x0u},
       {0x333f0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x2e,
       {0x2e0001u, 0x21f0021u, 0x264u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x64ff9cu, 0x0u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0x346f0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
  };
  for (unsigned i = 0; i < sizeof(programs) / sizeof(*programs); i++)
    if (programs[i].program == v->info.program)
      return !memcmp(v->descriptor, programs[i].descriptor, 48) &&
             (!sample || !memcmp(sample, programs[i].sample, 16));
  return 0;
}
