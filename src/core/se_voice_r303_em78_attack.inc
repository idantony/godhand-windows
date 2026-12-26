static int r303_em78_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!v || !v->source_owner || v->part_index != -1)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t desc[11], pcm[4];
  } sounds[] = {
      {1,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x80ff80u, 0x60000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0xa100u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x80ff80u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xa940u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       6,
       {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x80ff80u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0xb380u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       17,
       {0x21e000du, 0x23cu, 0x200000u, 0x500050u, 0x5a0040u, 0x80ff80u, 0x70000u, 0x10005u, 0x400u, 0xffffu,
        0x0u},
       {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {1,
       44,
       {0x2200012u, 0x246u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x80ff00u, 0x0u, 0x10205u, 0x300u, 0xffffu,
        0x0u},
       {0x153e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {1,
       46,
       {0x2210014u, 0x246u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x80ff00u, 0x0u, 0x10005u, 0x300u, 0xffffu,
        0x0u},
       {0x182d0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0,
       131,
       {0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       132,
       {0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       135,
       {0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       141,
       {0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}}};
  unsigned ix = 0;
  for (; ix < sizeof(sounds) / sizeof(sounds[0]); ix++)
    if (sounds[ix].bank == (unsigned)v->info.bank && sounds[ix].program == (unsigned)v->info.program)
      break;
  if (ix == sizeof(sounds) / sizeof(sounds[0]) ||
      w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[ix].desc, 44) || (sample && memcmp(sample, sounds[ix].pcm, 16)))
    return 0;
  if (v->registered_r303_attack)
    return v->registered_finite_voice != 0;
  if (!o || v->direct_request || !v->model || !gh_r303_em78_attack_pair(v->model->motion_owner))
    return 0;
  const gh_actor_motion *m = v->model->motion_owner;
  const gh_enemy_entry *e = v->model->enemy_entry;
  const uint8_t *p = v->model->root.bytes, *r = e->resource.bytes;
  const size_t n = e->resource.file_extent, seq = m->sequence_offset;
  if (w(p + 0x2f4) != 0x11500u || v->request_key != &m->pending_sound || o->model != v->model ||
      o->resource != r || o->resource_bytes != n || o->sequence_offset != seq || seq > n || n - seq < 32)
    return 0;
  static const struct {
    unsigned row, delta, count;
    uint64_t hash;
  } calls[] = {
      {0x93c, 4, 4, UINT64_C(0x95cc6471b9f2a93c)},   {0x93c, 8, 4, UINT64_C(0x026eb6e290e011dd)},
      {0x8cc, 4, 5, UINT64_C(0xe7cc31ecf6bfa0d5)},   {0x8cc, 8, 5, UINT64_C(0x3ef55b094cbaa1d7)},
      {0xcc8, 4, 3, UINT64_C(0xc07d6bee2d3e8d94)},   {0xcc8, 8, 3, UINT64_C(0xc07d6bee2d3e8d94)},
      {0x908, 4, 7, UINT64_C(0xc6505fa51118a7f6)},   {0x908, 8, 7, UINT64_C(0xbeac5d753b247bef)},
      {0x930, 4, 6, UINT64_C(0xcf6f67cc9c957cff)},   {0x930, 8, 6, UINT64_C(0x672d81e7c7f5e37f)},
      {0x8e4, 4, 7, UINT64_C(0xd00a0b8d41131466)},   {0x8e4, 8, 7, UINT64_C(0xb34544942b276f82)},
      {0x200c, 4, 12, UINT64_C(0x8e7e3c2c30d820d9)}, {0x200c, 8, 12, UINT64_C(0x8e7e3c2c30d820d9)}};
  unsigned i = 0;
  for (; i < 14; i++)
    if (m->motion.offset == w(r + calls[i].row) && seq == w(r + calls[i].row + calls[i].delta))
      break;
  if (i == 14 || memcmp(r + seq, "SEQ\0", 4) || h(r + seq + 12) != 32 ||
      h(r + seq + 14) != calls[i].count || o->record_index >= calls[i].count ||
      calls[i].count > (n - seq - 32) / 12)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 0; j < calls[i].count * 12; j++)
    hash = (hash ^ r[seq + 32 + j]) * UINT64_C(1099511628211);
  const uint8_t *rec = r + seq + 32 + 12 * o->record_index;
  if (hash != calls[i].hash || memcmp(m->pending_sound.sequence_record, rec, 12) ||
      o->source_bank != rec[8] || o->source_program != h(rec + 2))
    return 0;
  if (o->source_bank == 1) {
    if (o->bank != 1 || v->requested_bank != 1 || v->requested_program != o->program ||
        o->program != o->source_program)
      return 0;
    return o->program == 4 ? (v->info.program >= 4 && v->info.program <= 5 && v->variants == 1)
                           : (v->info.program == o->program && !v->variants &&
                              (o->program == 6 || o->program == 44 || o->program == 46));
  }
  if (o->source_program == 0xaa)
    return o->bank == 1 && o->program == 17 && v->requested_bank == 1 && v->requested_program == 17 &&
           v->info.program == 17 && !v->variants;
  return !o->bank && !v->requested_bank && v->requested_program == o->program &&
         o->program == o->source_program && v->info.program == o->program && !v->variants;
}
