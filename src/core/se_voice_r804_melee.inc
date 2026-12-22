 #include "game_enemy_r804_recovery_sound.h"
/* EM79 original 15 and the four 6B/6C recovery sequences use SE78. */
static int r804_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || model != m->b.model || model->part_count != 30 ||
      e->resource.file_extent != 2034944u || !v->source_owner || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int recovery=base==10||base==11||base==13||base==15||base==47;
  if (!((base == 4 && v->variants == 1 && selected >= 4 && selected <= 5) ||
        (base == 44 && v->variants == 2 && selected >= 44 && selected <= 46) ||
        ((base == 6 || base == 17 || base == 46 || recovery) && !v->variants && selected == base)))
    return 0;
  static const unsigned programs[] = {4, 5, 6, 17, 44, 45, 46, 10, 11, 13, 15, 47};
  static const uint64_t fingerprints[] = {
      UINT64_C(0x4041A925E9F4A678), UINT64_C(0x9CE0AE028FCDE838), UINT64_C(0x29A9FDDD4F13B681),
      UINT64_C(0xA7FC42EACAE7E090), UINT64_C(0x2671206B99D255D3), UINT64_C(0xC6FC3AEE8A23E2D8),
      UINT64_C(0x4D523FFAF09B00F2), UINT64_C(0x39B4BD6D9A14490E), UINT64_C(0x567B850C4D8F777F),
      UINT64_C(0x48BF81ECE0F16B0A), UINT64_C(0x9201EB7364E470A7), UINT64_C(0x6B7BE4BA71DCBA0D)};
  static const uint32_t samples[][4] = {
      {0xa100u, 0x2b11u, 0x5fcb80ffu, 0x0u},  {0xa940u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb380u, 0x2b11u, 0x5fcb80ffu, 0x0u},  {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x153e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}, {0x16900u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x182d0u, 0x3e80u, 0x5fcb80ffu, 0x0u}, {0x19ee0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x19470u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x15230u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x1afe0u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x11c00u, 0x3e80u, 0x5fcb80ffu, 0x0u}};
  const unsigned count = sizeof(programs) / sizeof(*programs);
  unsigned which = 0;
  while (which < count && programs[which] != selected)
    ++which;
  if (which == count)
    return 0;
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(0x100000001b3);
  if (w(d) != (selected << 16 | (uint16_t)v->info.bank) || hash != fingerprints[which] ||
      (sample && memcmp(sample, samples[which], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request) {
    return !o && (base == 10 || base == 11) &&
           gh_enemy_r804_recovery_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  }
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state=w(p+0x2f4);
  /*2147D0's two own sidesteps carry CORE AA -> local SE78:17. */
  if (state == 0x10900u && base == 17) {
    if (!o || o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
        o->program != 17 || o->source_program != 0xaa || o->source_bank ||
        v->request_key != &m->pending_sound || h(p + 0x424) || p[0x17c3] > 1 ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->blend_frames != 10 ||
        m->flags != 2u * p[0x17c3] || o->record_index >= 2)
      return 0;
    const unsigned rows[] = {0x1ff4, 0x1ffc};
    for (unsigned i = 0; i < 2; ++i) {
      if (m->motion.offset != w(r + rows[i]) || m->sequence_offset != w(r + rows[i] + 4))
        continue;
      const size_t at = m->sequence_offset, n = o->resource_bytes;
      if (at > n || n - at < 32 || memcmp(r + at, "SEQ", 4) || h(r + at + 14) != 2)
        return 0;
      const size_t off = h(r + at + 12) + 12u * o->record_index;
      if (off > n - at || n - at - off < 12)
        return 0;
      const uint8_t *cue = r + at + off;
      return !memcmp(cue, m->pending_sound.sequence_record, 12) && !w(cue + 4) && !w(cue + 8) &&
             h(cue + 2) == 0xaa && h(cue) == (o->record_index ? (i ? 18u : 17u) : 5u);
    }
    return 0;
  }
  if (state == 0x11700u || state == 0x14a00u || state==0x11600u) {
    /* EM79 22FEC0 and 2349F8 read SE78 through the same owner as 21D75C.
     * Authenticate the live SEQ record before accepting a variation. */
    const int side = state == 0x14a00u,combo=state==0x11600u;
    if (!o || o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
        o->program != v->requested_program || v->request_key != &m->pending_sound || h(p + 0x424) ||
        p[0x17c3] > 1 || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
        m->blend_frames != (side||combo ? 10 : 3) || m->flags != 2u * p[0x17c3])
      return 0;
    static const uint16_t rows[] = {0x2030, 0x203c, 0x2048, 0x2054,0x2024};
    static const uint8_t counts[] = {3, 14, 6, 11,25};
    for (unsigned j = combo?4u:side ? 0 : 1; j < (combo?5u:side ? 1u : 4u); ++j) {
      if (m->motion.offset != w(r + rows[j]) ||
          (m->sequence_offset != w(r + rows[j] + 4) && m->sequence_offset != w(r + rows[j] + 8)))
        continue;
      const size_t at = m->sequence_offset, n = o->resource_bytes;
      if (at > n || n - at < 32 || o->record_index >= counts[j] || h(r + at + 14) != counts[j])
        return 0;
      const size_t off = h(r + at + 12) + o->record_index * 12;
      if (off > n - at || n - at - off < 12)
        return 0;
      const uint8_t *cue = r + at + off;
      return !memcmp(cue, m->pending_sound.sequence_record, 12) && !w(cue + 4) &&
             (base == 17 || base == 4 || base == 6 || base == 44 || base == 46) &&
             h(cue + 2) == (base == 17 ? 0xaa : base) && w(cue + 8) == (base == 17 ? 0u : 1u) &&
             o->source_program == h(cue + 2) && o->source_bank == w(cue + 8);
    }
    return 0;
  }
  const int grab=state==0x14b00u;
  const int hold = base == 17 && (state == 0x15600u || state == 0x35600u);
  if (!o || (recovery ? (state != 0x16b00u && state != 0x16c00u) : (!grab && !hold && state != 0x11500u)) ||
      (hold||grab?p[0x17c3]!=0:p[0x17c3]>1) || h(p + 0x424) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->blend_frames != (hold ? 0 : 10) ||
      m->flags != 2u*p[0x17c3] || o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
      o->program != v->requested_program)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (w(record + 4) || h(record + 2) != (base == 17 ? 0xaa : base) ||
      w(record + 8) != (base == 17 ? 0u : 1u) || o->source_program != (base == 17 ? 0xaau : base) ||
      o->source_bank != (base == 17 ? 0u : 1u))
    return 0;
  if (hold) {
    const int exit = state == 0x35600u;
    const unsigned row = exit ? 0x2120 : 0x2118;
    return m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4) && o->record_index == 3 &&
           h(record) == (exit ? 53u : 64u);
  }
  if (grab) {
    /* 234F38 chooses three grab motions. Both heat tracks preserve
     * the local cry and authored footfall indices on each clip. */
    static const unsigned rows[] = {0x20cc, 0x20f0, 0x210c};
    static const uint8_t feet[3][6] = {{0, 0, 13}, {0, 0, 19, 24, 29, 52}, {0, 0, 0, 0, 29, 51}};
    const size_t k = o->record_index;
    if (k >= 6)
      return 0;
    for (unsigned i = 0; i < 3; i++) {
      const unsigned row = rows[i];
      if (m->motion.offset == w(r + row) &&
          (m->sequence_offset == w(r + row + 4) || m->sequence_offset == w(r + row + 8))) {
        if (base == 4)
          return k == 1 && h(record) == (i == 2 ? 10 : 8);
        return base == 17 && feet[i][k] && h(record) == feet[i][k];
      }
    }
    return 0;
  }
  if (recovery) {
    /* 23BD38 / 23CB98. Check the exact frame and ordinal, including
     * the two simultaneous voices on the first and third clips. */
    static const uint8_t programs_by_row[4][7] = {
        {10, 13, 13, 13, 13, 13, 13}, {11}, {47, 47, 47, 11, 11, 11}, {15}};
    static const uint8_t frames_by_row[4][7] = {
        {15, 15, 17, 20, 24, 28, 31}, {11}, {12, 27, 42, 12, 27, 42}, {1}};
    const size_t k = o->record_index;
    if (k >= 7)
      return 0;
    for (unsigned i = 0; i < 4; i++) {
      const unsigned row = 0x2084 + 8 * i;
      if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4))
        return base == programs_by_row[i][k] && h(record) == frames_by_row[i][k];
    }
    return 0;
  }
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
