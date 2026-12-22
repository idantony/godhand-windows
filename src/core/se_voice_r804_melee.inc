/* EM79 original15: 2018/CC8/908 normal/Heat and their typed local calls. */
static int r804_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || model != m->b.model || model->part_count != 30 ||
      e->resource.file_extent != 2034944u || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  if (!((base == 4 && v->variants == 1 && selected >= 4 && selected <= 5) ||
        (base == 44 && v->variants == 2 && selected >= 44 && selected <= 46) ||
        ((base == 6 || base == 17 || base == 46) && !v->variants && selected == base)))
    return 0;
  static const unsigned programs[] = {4, 5, 6, 17, 44, 45, 46};
  unsigned which = 0;
  while (which < 7 && programs[which] != selected)
    which++;
  if (which == 7)
    return 0;
  static const uint64_t fingerprints[] = {UINT64_C(0x4041A925E9F4A678), UINT64_C(0x9CE0AE028FCDE838),
                                          UINT64_C(0x29A9FDDD4F13B681), UINT64_C(0xA7FC42EACAE7E090),
                                          UINT64_C(0x2671206B99D255D3), UINT64_C(0xC6FC3AEE8A23E2D8),
                                          UINT64_C(0x4D523FFAF09B00F2)};
  static const uint32_t samples[7][4] = {
      {0xa100u, 0x2b11u, 0x5fcb80ffu, 0x0u},  {0xa940u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb380u, 0x2b11u, 0x5fcb80ffu, 0x0u},  {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x153e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}, {0x16900u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x182d0u, 0x3e80u, 0x5fcb80ffu, 0x0u}};
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(0x100000001b3);
  if (w(d) != (selected << 16 | (uint16_t)v->info.bank) || hash != fingerprints[which] ||
      (sample && memcmp(sample, samples[which], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || w(p + 0x2f4) != 0x11500u || p[0x17c3] || h(p + 0x424) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10 || m->flags ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
      o->program != v->requested_program)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (w(record + 4) || h(record + 2) != (base == 17 ? 0xaa : base) ||
      w(record + 8) != (base == 17 ? 0u : 1u) || o->source_program != (base == 17 ? 0xaau : base) ||
      o->source_bank != (base == 17 ? 0u : 1u))
    return 0;
  static const unsigned rows[] = {0x2018, 0xcc8, 0x908};
  for (unsigned i = 0; i < 3; i++)
    for (unsigned hot = 0; hot < 2; hot++)
      if (m->motion.offset == w(r + rows[i]) &&
          m->sequence_offset == w(r + rows[i] + (i ? 8u : 4u) + 4 * hot)) {
        const unsigned index = o->record_index, frame = h(record);
        if (i == 0)
          return (base == 4 && index == 0 && frame == 13) || (base == 6 && index == 1 && frame == 21) ||
                 (base == 44 && index == 2 && frame == 15) || (base == 46 && index == 3 && frame == 22);
        if (i == 1)
          return (base == 4 && !index && frame == 4) || (base == 17 && index == 1 && frame == 12);
        if (base == 4)
          return !index && frame == 18;
        static const unsigned feet[2][5] = {{11, 17, 38, 41, 59}, {11, 17, 38, 41, 59}};
        return base == 17 && index >= 2 && index <= 6 && frame == feet[hot][index - 2];
      }
  return 0;
}
