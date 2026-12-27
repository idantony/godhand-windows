#include "game_actor_motion_r704_hold5e.h"
/*238F10's two own SEQs and25EA24's3988 share the existing native
 *finite PCM source lifetime. Every sound keeps its exact authored record. */
static int r704_hold5e_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!v || !m || !gh_r704_hold_binding(&m->b) || !v->source_owner ||
      (v->direct_request && v->requested_program != 8) || v->part_index != -1 ||
      v->requested_bank != v->info.bank)
    return 0;
  static const struct {
    int bank, base, variants;
  } bases[] = {{1, 8, 1},    {1, 0x0, 2},   {1, 0x2, 0},   {1, 0x3, 0},  {1, 0x6, 0},
               {1, 0xC, 0},  {1, 0x11, 0},  {1, 0x1D, 0},  {1, 0x21, 1}, {1, 0x2D, 1},
               {0, 0xB4, 0}, {0, 0x11C, 0}, {0, 0x121, 0}, {0, 0x123, 0}};
  int base_ok = 0;
  for (unsigned i = 0; i < sizeof(bases) / sizeof(*bases); i++)
    if (v->requested_bank == bases[i].bank && v->requested_program == bases[i].base &&
        v->variants == bases[i].variants && v->info.program >= bases[i].base &&
        v->info.program <= bases[i].base + bases[i].variants)
      base_ok = 1;
  if (!base_ok)
    return 0;
  static const struct {
    int bank, program;
    uint32_t d[12], sample[4];
  } rows[] = {{1,
               0x8,
               {0x80001u, 0x12E0008u, 0x25Fu, 0x200000u, 0x7F007Fu, 0x5A0040u, 0x64FF38u, 0x0u, 0x145u,
                0x400u, 0xFFFFu, 0x0u},
               {0x51F30u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x9,
               {0x90001u, 0x12E0009u, 0x25Fu, 0x200000u, 0x7F007Fu, 0x5A0040u, 0x64FF38u, 0x0u, 0x45u,
                0x400u, 0xFFFFu, 0x0u},
               {0x51F30u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x0,
               {0x1u, 0x2280000u, 0x255u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0xC8FF38u, 0x10000u, 0x245u,
                0x400u, 0xFFFFu, 0x0u},
               {0x4C5E0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x1,
               {0x10001u, 0x2280001u, 0x255u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0xC8FF38u, 0x10000u, 0x45u,
                0x400u, 0xFFFFu, 0x0u},
               {0x4D6B0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x2,
               {0x20001u, 0x2280002u, 0x255u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0xC8FF38u, 0x10000u, 0x45u,
                0x400u, 0xFFFFu, 0x0u},
               {0x4E6A0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x3,
               {0x30001u, 0x2280003u, 0x255u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0xC8FF38u, 0x10000u, 0x45u,
                0x400u, 0xFFFFu, 0x0u},
               {0x4FE60u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x6,
               {0x60001u, 0x22A0006u, 0x250u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0xC8FF38u, 0x60000u, 0x85u,
                0x400u, 0xFFFFu, 0x0u},
               {0x47120u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0xC,
               {0xC0001u, 0x12E000Cu, 0x255u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0x64FF9Cu, 0x20000u, 0x45u,
                0x400u, 0xFFFFu, 0x0u},
               {0x557A0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x11,
               {0x110001u, 0x224000Fu, 0x246u, 0x200000u, 0x500050u, 0x5A0040u, 0x1000100u, 0x0u, 0x5u,
                0x300u, 0xFFFFu, 0x0u},
               {0x2CCB0u, 0x5622u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x1D,
               {0x1D0001u, 0x2230017u, 0x264u, 0x200000u, 0x7F007Fu, 0x5A0040u, 0x64FF9Cu, 0x50000u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x152F0u, 0x5622u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x21,
               {0x210001u, 0x223001Au, 0x264u, 0x200000u, 0x5A005Au, 0x5A0040u, 0x64FF9Cu, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x21130u, 0x5622u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x22,
               {0x220001u, 0x223001Bu, 0x264u, 0x200000u, 0x5A005Au, 0x5A0040u, 0x64FF9Cu, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x1D070u, 0x5622u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x2D,
               {0x2D0001u, 0x21F0020u, 0x264u, 0x200000u, 0x6E006Eu, 0x5A0040u, 0x64FF9Cu, 0x0u, 0x105u,
                0x400u, 0xFFFFu, 0x0u},
               {0x333F0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {1,
               0x2E,
               {0x2E0001u, 0x21F0021u, 0x264u, 0x200000u, 0x6E006Eu, 0x5A0040u, 0x64FF9Cu, 0x0u, 0x5u,
                0x400u, 0xFFFFu, 0x0u},
               {0x346F0u, 0x3E80u, 0x5FCB80FFu, 0x0u}},
              {0,
               0xB4,
               {0xB40000u, 0x420006Cu, 0x25Au, 0x200000u, 0x640064u, 0x5A0040u, 0x80FF80u, 0x10000u,
                0x60005u, 0x301u, 0xFFFFu, 0x0u},
               {0xE6D0u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {0,
               0x11C,
               {0x11C0000u, 0x100008Eu, 0x264u, 0x220000u, 0x6E006Eu, 0x5A0040u, 0x0u, 0x0u, 0x60005u, 0x0u,
                0xFFFFu, 0x0u},
               {0xCDE10u, 0x3E80u, 0x5FC080FFu, 0x0u}},
              {0,
               0x121,
               {0x1210000u, 0x1000093u, 0x64u, 0x230000u, 0x780078u, 0x5A0040u, 0x80FF80u, 0xFF0000u,
                0x60005u, 0x0u, 0xFFFFu, 0x0u},
               {0x176D0u, 0x4E20u, 0x5FC080FFu, 0x0u}},
              {0,
               0x123,
               {0x1230000u, 0x1000095u, 0x64u, 0x230000u, 0x780078u, 0x5A0040u, 0x80FF80u, 0xFF0000u,
                0x60005u, 0x0u, 0xFFFFu, 0x0u},
               {0x35460u, 0x4650u, 0x5FC080FFu, 0x0u}}};
  int desc_ok = 0;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (v->info.bank == rows[i].bank && v->info.program == rows[i].program &&
        !memcmp(v->descriptor, rows[i].d, 48) && (!sample || !memcmp(sample, rows[i].sample, 16)))
      desc_ok = 1;
  if (!desc_ok)
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (v->direct_request)
    return !o && gh_r704_hold_death_binding(&m->b) &&
           gh_enemy_r704_death_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned row = gh_r704_hold_bound(m, 0x39dc)                                        ? 0x39dc
                       : gh_r704_hold_bound(m, 0x39e4)                                      ? 0x39e4
                       : gh_r704_hold_death_binding(&m->b) && gh_r704_hold_bound(m, 0x3988) ? 0x3988
                                                                                            : 0;
  if (!o || !row || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->bank != v->requested_bank || o->program != v->requested_program || p[0x17c3])
    return 0;
  if (row != 0x3988 && ((p[0x2f4] + 256u * p[0x2f5]) != 0x5e00 || p[0x2f6] != (row == 0x39dc ? 1u : 3u)))
    return 0;
  const uint8_t *rec = m->pending_sound.sequence_record;
  static const struct {
    unsigned row, index;
    uint8_t record[12];
  } records[] = {{0x39DC, 0, {53, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 1, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 2, {1, 0, 29, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 3, {36, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 4, {83, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 5, {92, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 6, {96, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 7, {100, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 8, {104, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 9, {108, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 10, {116, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39DC, 11, {134, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39E4, 0, {25, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 1, {25, 0, 33, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 2, {36, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 3, {36, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 4, {58, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 5, {58, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x39E4, 6, {25, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x39E4, 7, {58, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x3988, 0, {103, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x3988, 1, {103, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x3988, 2, {22, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                 {0x3988, 3, {77, 0, 12, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x3988, 4, {3, 0, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                 {0x3988, 5, {34, 0, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0}}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].row == row && records[i].index == o->record_index &&
        !memcmp(rec, records[i].record, 12)) {
      const unsigned bank = rec[8], program = h(rec + 2);
      if (!bank && program == 0xaa && v->requested_bank == 1 && v->requested_program == 17 && !h(p + 0x424))
        return o->source_bank == 0 && o->source_program == 0xaa;
      return o->source_bank == bank && o->source_program == (int)program &&
             v->requested_bank == (int)bank && v->requested_program == (int)program;
    }
  return 0;
}

/* R704 state30 original CORE11C/123: exact SEQ records and real CORE.SES samples. */
/* The normal and braced branches of 21E3A0 each select three
 * rows. CORE and EM65 cues must agree on the owning action. */
static int r704_melee_voice_row(unsigned row)
{
  return row == 0x37a0 || row == 0x37d0 || row == 0x37dc || row == 0x38f0 || row == 0x38fc || row == 0x391c;
}

static int r704_core30_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank ||
      v->info.bank || v->requested_program != v->info.program || v->variants ||
      !gh_enemy_r704_model(v->model))
    return 0;
  if (o) {
    const gh_enemy_entry *e = v->model->enemy_entry;
    const gh_actor_motion *m = v->model->motion_owner;
    const uint8_t *r = e->resource.bytes, *p = v->model->root.bytes;
    if (!m || o->model != v->model || o->source_bank || o->bank ||
        o->source_program != v->requested_program || o->program != v->requested_program ||
        o->source_flags || o->variations || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        v->request_key != &m->pending_sound ||
        (h(p + 0x2f4) == 0x1500 ? (p[0x2f6] != 1 || m->blend_frames != 10 || m->start_frame_bits)
                                : (h(p + 0x2f4) != 0x3000 || m->blend_frames != 3)) ||
        p[0x2f7] || p[0x17c3] || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
      return 0;
    static const struct {
      uint16_t motion, seq;
      uint8_t phase, index;
      uint16_t program;
      uint8_t record[12];
    } rows[] = {
        {0x37a0, 0x37a4, 1, 2, 0x11c, {23, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37a0, 0x37a4, 1, 3, 0x123, {23, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37a0, 0x37a8, 1, 2, 0x11c, {23, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37a0, 0x37a8, 1, 3, 0x123, {23, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e0, 1, 3, 0x11c, {24, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e0, 1, 4, 0x123, {24, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e0, 1, 5, 0x11c, {43, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e0, 1, 6, 0x123, {43, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e4, 1, 3, 0x11c, {24, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e4, 1, 4, 0x123, {24, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e4, 1, 5, 0x11c, {43, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e4, 1, 6, 0x123, {43, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x391c, 0x3920, 1, 2, 0x11c, {35, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x391c, 0x3920, 1, 3, 0x123, {35, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x391c, 0x3924, 1, 2, 0x11c, {35, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x391c, 0x3924, 1, 3, 0x123, {35, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37b8, 0x37bc, 5, 1, 0xb4, {26, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37c0, 0x37c4, 7, 0, 0xb4, {83, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x3758, 0x375c, 1, 0, 0x11c, {54, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x3758, 0x375c, 1, 1, 0x123, {54, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b0, 3, 0, 0x11c, {13, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b0, 3, 1, 0x123, {13, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b0, 3, 2, 0x11c, {25, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b0, 3, 3, 0x123, {25, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b4, 3, 0, 0x11c, {13, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b4, 3, 1, 0x123, {13, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b4, 3, 2, 0x11c, {25, 0, 28, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37ac, 0x37b4, 3, 3, 0x123, {25, 0, 35, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
    };
    int found = 0;
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
      if (r704_melee_voice_row(rows[i].motion) != (h(p + 0x2f4) == 0x1500) ||
          rows[i].phase != p[0x2f6] || rows[i].program != o->source_program ||
          rows[i].index != o->record_index || m->motion.offset != w(r + rows[i].motion) ||
          m->sequence_offset != w(r + rows[i].seq))
        continue;
      const size_t seq = m->sequence_offset, n = e->resource.file_extent;
      if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ", 4))
        return 0;
      const size_t off = h(r + seq + 12), count = h(r + seq + 14);
      if (o->record_index >= count || off < 32 || off > n - seq || count > (n - seq - off) / 12)
        return 0;
      const uint8_t *rec = r + seq + off + 12 * o->record_index;
      if (memcmp(rec, rows[i].record, 12) || memcmp(m->pending_sound.sequence_record, rec, 12))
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
      {0xb4,{0xb40000u,0x420006cu,0x25au,0x200000u,0x640064u,0x5a0040u,0x80ff80u,0x10000u,0x60005u,0x301u,0xffffu,0x0u},{0xe6d0u,0x3e80u,0x5fc080ffu,0x0u}},
      {0x11c,
       {0x11c0000u, 0x100008eu, 0x264u, 0x220000u, 0x6e006eu, 0x5a0040u, 0x0u, 0x0u, 0x60005u, 0x0u,
        0xffffu, 0x0u},
       {0xcde10u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0x123,
       {0x1230000u, 0x1000095u, 0x64u, 0x230000u, 0x780078u, 0x5a0040u, 0x80ff80u, 0xff0000u, 0x60005u,
        0x0u, 0xffffu, 0x0u},
       {0x35460u, 0x4650u, 0x5fc080ffu, 0x0u}},
  };
  for (unsigned i = 0; i < sizeof(programs) / sizeof(*programs); i++)
    if (programs[i].program == v->info.program)
      return !memcmp(v->descriptor, programs[i].descriptor, 48) &&
             (!sample || !memcmp(sample, programs[i].sample, 16));
  return 0;
}

/* Actual EM65.SES ADPCM and state30's authored local records.
 * CORE-normalized footsteps and ADX program2B keep separate contracts. */
static int r704_literal_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  if (!v || !v->source_owner ||
      (v->direct_request && !v->registered_r704_periodic && !v->registered_r704_throw31 && !v->registered_r704_fall && !v->registered_r704_recovery) ||
      v->part_index != -1 || v->requested_bank != 1 || v->info.bank != 1 || !gh_enemy_r704_model(v->model))
    return 0;
  if (v->registered_r704_recovery && (o || !v->direct_request ||
                                      (v->requested_program != 10 && v->requested_program != 11 &&
                                       v->requested_program != 14 && v->requested_program != 15)))
    return 0;
  if(v->registered_r704_periodic&&(o||!v->direct_request||(v->requested_program!=0x1e&&v->requested_program!=0x1f)))return 0;
  if(v->registered_r704_throw31&&(o||!v->direct_request||v->requested_program!=0x1e))return 0;
  if(v->registered_r704_fall&&(o||!v->direct_request||v->requested_program!=(v->registered_r704_fall==2?8:0)))return 0;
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
  case 0x5:
    variation = 0;
    break;
  case 0x6:
    variation = 0;
    break;
  case 0x7:
    variation = 0;
    break;
  case 10:
  case 11:
  case 14:
  case 15:
    if (!v->registered_r704_recovery)
      return 0;
    variation = 0;
    break;
  case 17:
    variation = 0;
    break;
  case 0x1e:
    variation = 0;
    break;
  case 0x1f:
    variation = 0;
    break;
  case 0x1a:
    variation = 1;
    break;
  case 0x21:
    variation = 1;
    break;
  case 0x28:
    variation = 0;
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
    const int footstep = o->source_program == 0xaa && !o->source_bank && v->requested_program == 17 &&
                         o->bank == 1 && o->program == 17 && !h(p + 0x424);
    const int approach = w(p + 0x2f4) == 0x10500u || w(p + 0x2f4) == 0x10600u;
    if (!m || v->request_key != &m->pending_sound || o->model != v->model ||
        (!footstep && o->source_bank != 1) || o->bank != 1 ||
        (!footstep && o->source_program != v->requested_program) || o->program != v->requested_program ||
        o->source_flags || o->variations || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        ((!approach || !footstep || m->blend_frames != 10 || m->start_frame_bits || m->motion.frames != 84) &&
         ((h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || p[0x2f6] != 1 || m->blend_frames != 10) &&
         (h(p + 0x2f4) != 0x3000 || m->blend_frames != 3) &&
         (h(p + 0x2f4) != 0x9a00 || p[0x2f6] > 3 || m->blend_frames != (p[0x2f6] < 2 ? 0u : 3u)) &&
         (h(p + 0x2f4) != 0x9e00 || p[0x2f6] != 1 || m->blend_frames != 10) &&
         (h(p + 0x2f4) != 0x3100 || p[0x2f6] != 1 || m->blend_frames != 3) &&
         (h(p + 0x2f4) != 0x9f00 || p[0x2f6] != 1 || m->blend_frames != 3) &&
         (h(p + 0x2f4) != 0x1700 || p[0x2f6] != 1 || m->blend_frames != 3) &&
         /*2350F4 shares the original literal lane on39D0 normal/hot. */
         (h(p + 0x2f4) != 0x4b00 || p[0x2f6] != 1 || m->blend_frames != 10 || m->start_frame_bits) &&
         /* The six 21E3A0 rows use the same EM65.SES voice lane,
          * with a ten-frame original C1 and its own immutable SEQ rows. */
         (w(p + 0x2f4) != 0x11500u || m->blend_frames != 10 || m->start_frame_bits)) ||
        ((h(p + 0x2f4) == 0x9f00 || h(p + 0x2f4) == 0x9e00) ? p[0x2f7] > 1 : p[0x2f7] != 0) || p[0x17c3] || m->flags ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
      return 0;
    static const struct {
      uint16_t motion, seq, index, program;
      uint8_t record[12];
    } authored[] = {
        /* Original CORE-AA records normalize to EM65 local17. Keep the
         * existing exact C1, sampled record and full SES/PCM proof. */
        /* The two ground approach sequences have different interval
         * tables but identical four steps. The omitted record bytes are zero. */
        {0x3734, 0x3738, 0, 0xaa, {14, 0, 0xaa}},
        {0x3734, 0x3738, 1, 0xaa, {38, 0, 0xaa}},
        {0x3734, 0x3738, 2, 0xaa, {59, 0, 0xaa}},
        {0x3734, 0x3738, 3, 0xaa, {79, 0, 0xaa}},
        {0x3734, 0x373c, 0, 0xaa, {14, 0, 0xaa}},
        {0x3734, 0x373c, 1, 0xaa, {38, 0, 0xaa}},
        {0x3734, 0x373c, 2, 0xaa, {59, 0, 0xaa}},
        {0x3734, 0x373c, 3, 0xaa, {79, 0, 0xaa}},
        {0x3768, 0x376c, 0, 0xaa, {32, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37c8, 0x37cc, 1, 0xaa, {8, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37c8, 0x37cc, 2, 0xaa, {26, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37c8, 0x37cc, 3, 0xaa, {34, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x380c, 0x3810, 7, 0xaa, {55, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x380c, 0x3814, 7, 0xaa, {55, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x39d0, 0x39d4, 0, 0x5, {2, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d4, 1, 0x6, {35, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d4, 2, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d4, 3, 0x2d, {37, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d8, 0, 0x5, {2, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d8, 1, 0x6, {35, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d8, 2, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x39d0, 0x39d8, 3, 0x2d, {37, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 0, 0x6, {12, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 1, 0x4, {31, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 2, 0x21, {2, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 3, 0x28, {34, 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 4, 0x28, {39, 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 5, 0x28, {44, 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 6, 0x28, {49, 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3914, 0x3918, 7, 0x28, {54, 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}},

        {0x38c8, 0x38cc, 0, 0x4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38c8, 0x38cc, 1, 0x21, {4, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38c8, 0x38cc, 2, 0x2d, {19, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38e0, 0x38e4, 0, 0x4, {1, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38e0, 0x38e4, 1, 0x21, {2, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38e0, 0x38e4, 2, 0x2d, {7, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},

        {0x37a0, 0x37a4, 0, 0x4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37a0, 0x37a4, 1, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37a0, 0x37a4, 4, 0x21, {1, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37a0, 0x37a8, 0, 0x4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37a0, 0x37a8, 1, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37a0, 0x37a8, 4, 0x21, {1, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37d0, 0x37d4, 0, 0x4, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37d0, 0x37d4, 1, 0x2d, {21, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37d0, 0x37d4, 2, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37d0, 0x37d4, 3, 0xaa, {45, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e0, 0, 0x4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 1, 0x4, {31, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 2, 0x6, {53, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 7, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 8, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 9, 0x21, {32, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 10, 0x2d, {39, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 11, 0x21, {52, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 13, 0x2a, {64, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 14, 0x2d, {64, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 15, 0x21, {74, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e0, 16, 0xaa, {90, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x37dc, 0x37e4, 0, 0x4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 1, 0x4, {31, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 2, 0x6, {53, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 7, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 8, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 9, 0x21, {32, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 10, 0x2d, {39, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 11, 0x21, {52, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 13, 0x2a, {64, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 14, 0x2d, {64, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 15, 0x21, {74, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x37dc, 0x37e4, 16, 0xaa, {90, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {0x38f0, 0x38f4, 0, 0x6, {9, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 2, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 4, 0x2a, {20, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 0, 0x6, {9, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 2, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 4, 0x2a, {20, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 0, 0x4, {13, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 2, 0x2d, {31, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 3, 0x2d, {36, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 4, 0x2d, {40, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 5, 0x2d, {44, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 6, 0x2d, {48, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3900, 7, 0x2d, {53, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 0, 0x4, {13, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 2, 0x2d, {31, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 3, 0x2d, {36, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 4, 0x2d, {40, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 5, 0x2d, {44, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 6, 0x2d, {48, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38fc, 0x3904, 7, 0x2d, {53, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3920, 0, 0x5, {5, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3920, 1, 0x6, {30, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3920, 4, 0x21, {6, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3920, 5, 0x2d, {31, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3920, 6, 0x2d, {9, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3924, 0, 0x5, {5, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x391c, 0x3924, 1, 0x6, {30, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3770, 0x3774, 0, 0x1a, {1, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3770, 0x3774, 1, 0x21, {1, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 0, 0x21, {1, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 1, 0x21, {16, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 2, 0x21, {38, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 3, 0x21, {47, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 4, 0x1a, {1, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x372c, 0x3730, 5, 0x1a, {38, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3768, 0x376c, 1, 0x21, {4, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3768, 0x376c, 2, 0x1a, {4, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 0, 0x6, {9, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 2, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f4, 4, 0x2a, {20, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 0, 0x6, {9, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 1, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 2, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38f0, 0x38f8, 4, 0x2a, {20, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 0, 0x5, {2, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 1, 0x6, {26, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 2, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 3, 0x2d, {28, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 4, 0x2a, {28, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3810, 6, 0x21, {38, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 0, 0x5, {2, 0, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 1, 0x6, {26, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 2, 0x21, {3, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 3, 0x2d, {28, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 4, 0x2a, {28, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x380c, 0x3814, 6, 0x21, {38, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 0, 0x6, {10, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 6, 0x21, {2, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 7, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 8, 0x2d, {24, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 9, 0x2d, {28, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 10, 0x2d, {32, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 11, 0x2d, {36, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x390c, 12, 0x21, {43, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 0, 0x6, {10, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 6, 0x21, {2, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 7, 0x2d, {20, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 8, 0x2d, {24, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 9, 0x2d, {28, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 10, 0x2d, {32, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 11, 0x2d, {36, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3908, 0x3910, 12, 0x21, {43, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3978, 0x397c, 0, 0x21, {2, 0, 0x21, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3990, 0x3994, 0, 0x21, {1, 0, 0x21, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 0, 0x0, {5, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 1, 0x2, {30, 0, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 2, 0x7, {76, 0, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 4, 0x21, {90, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 5, 0x1f, {126, 0, 31, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 6, 0x1e, {158, 0, 30, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 7, 0x21, {10, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 8, 0x21, {36, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x38b0, 0x38b4, 9, 0x21, {76, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3778, 0x377c, 0, 0x21, {1, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {0x3778, 0x377c, 1, 0x1a, {1, 0, 26, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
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
      if ((authored[i].motion == 0x3734) != approach)
        continue;
      if (r704_melee_voice_row(authored[i].motion) != (h(p + 0x2f4) == 0x1500))
        continue;
      if((authored[i].motion==0x39d0)!=(h(p+0x2f4)==0x4b00))continue;
      const int paired_row=authored[i].motion==0x380c||authored[i].motion==0x3908;
      if(paired_row!=(h(p+0x2f4)==0x1700)||
         (paired_row&&authored[i].motion!=((w(p+0x16d4)&0x20000000u)?0x3908u:0x380cu)))continue;
      const int split_row = authored[i].motion == 0x38b0 || authored[i].motion == 0x3778;
      if (split_row != (h(p + 0x2f4) == 0x9a00) ||
          (split_row && authored[i].motion != (p[0x2f6] < 2 ? 0x38b0 : 0x3778)))
        continue;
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
  } else if (!v->registered_finite_voice&&!v->registered_r704_periodic&&!v->registered_r704_throw31&&!v->registered_r704_fall&&!v->registered_r704_recovery)
    return 0;
  static const struct {
    uint16_t program;
    uint32_t descriptor[12], sample[4];
  } programs[] = {
      {0x28,{0x280001u,0x225001eu,0x264u,0x200000u,0x5f005fu,0x5a0040u,0x64ff9cu,0u,5u,0x400u,0xffffu,0u},
       {0x26410u,0x5622u,0x5fcb80ffu,0u}},
      {10,
       {0xa0001u, 0x22b000au, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x594e0u, 0x3e80u, 0x5fcb80ffu, 0u}},
      {11,
       {0xb0001u, 0x22b000bu, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x5d610u, 0x3e80u, 0x5fcb80ffu, 0u}},
      {14,
       {0xe0001u, 0x22b000du, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x5fa80u, 0x3e80u, 0x5fcb80ffu, 0u}},
      {15,
       {0xf0001u, 0x22b000eu, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x621e0u, 0x3e80u, 0x5fcb80ffu, 0u}},
      {17,
       {0x110001u, 0x224000fu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x1000100u, 0x0u, 0x5u, 0x300u,
        0xffffu, 0x0u},
       {0x2ccb0u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x7,
       {0x70001u, 0x22a0007u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x85u, 0x400u,
        0xffffu, 0x0u},
       {0x48d10u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x1e,
       {0x1e0001u, 0x21e0018u, 0x264u, 0x200000u, 0x410041u, 0x5a0040u, 0x64ff9cu, 0x0u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0x6a60u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x1f,
       {0x1f0001u, 0x21e0019u, 0x264u, 0x200000u, 0x410041u, 0x5a0040u, 0x64ff9cu, 0x0u, 0x5u, 0x400u,
        0xffffu, 0x0u},
       {0xd1f0u, 0x5622u, 0x5fcb80ffu, 0x0u}},
      {0x8,
       {0x80001u, 0x12e0008u, 0x25fu, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0, 0x145u, 0x400u,
        0xffffu, 0},
       {0x51f30u, 0x3e80u, 0x5fcb80ffu, 0}},
      {0x9,
       {0x90001u, 0x12e0009u, 0x25fu, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff38u, 0, 0x45u, 0x400u, 0xffffu,
        0},
       {0x51f30u, 0x3e80u, 0x5fcb80ffu, 0}},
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
