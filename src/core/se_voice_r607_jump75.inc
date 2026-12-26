/* Original240548 jump75: live dependency selects104/110C/15BC,
 * and the real EM42 SEQ publishes its frame18 local6 or local4. */
static int r607_jump75_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x607 || model != &e->initialize.model.model ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) || e->request.object_kind != 0x242 ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || !e->resource.file_extent_known || e->resource.file_extent != 4803968u ||
      e->resource.file_extent > e->resource.size || v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  unsigned txe = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  if (w(p + 0x564) != dep || h(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number || p[0x1650] != e->request.appearance ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned kind = (dep == 0x201 || dep == 0x228) ? 0
                        : dep == 0x21a                 ? 1
                        : dep == 0x22c                 ? 2
                        : dep == 0x242                 ? 3
                        : dep == 0x24d                 ? 4
                        : dep == 0x243                 ? 5
                        : dep == 0x206                 ? 6
                                                       : 99;
  if (kind == 99)
    return 0;
  /* 234D30's same EM42/43 36C4 C1 authors local6 at2 and local4 at23.
   * Their native SES operation is shared with jump75, including 4/5. */
  const int em42 = kind == 3 || kind == 5;
  const unsigned base = em42        ? (unsigned)v->requested_program
                        : kind == 0 ? 6u
                                    : 4u,
                 variants = em42 && base == 6 ? 0 : 1, program = (unsigned)v->info.program;
  if (base != 4 && base != 6)
    return 0;
  if (v->requested_program != (int16_t)base || v->variants != variants || program < base ||
      program > base + variants)
    return 0;
  if (!v->registered_finite_voice) {
    const int paired_hold=em42&&w(p+0x2f4)==0x00015b00u;
    const gh_actor_motion *m = model->motion_owner;
    if (!o || !m || v->request_key != &m->pending_sound ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, paired_hold?0:1, 0) || m->flags || p[0x17c3] || h(p + 0x424) ||
        o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->source_program != base ||
        o->source_flags || o->variations)
      return 0;
    const uint32_t state = w(p + 0x2f4);
    unsigned row = 0, frame = 0;
    const size_t index = o->record_index;
    if (state == 0x17500u && m->blend_frames == 3 && (!em42 || base == 6)) {
      row = base == 6 ? 0x104 : kind == 6 ? 0x15bc : 0x110c;
      if (index)
        return 0;
      frame = 18;
      if (m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4))
        return 0;
    } else if (paired_hold && !m->blend_frames) {
      row = 0x36d0;
      frame = base == 4 ? 47u : 8u;
      if (index != (base == 4 ? 7u : 0u) || m->motion.offset != w(r + row) ||
          m->sequence_offset != w(r + row + 4))
        return 0;
    } else if (em42 && state == 0x14b00u && m->blend_frames == 10) {
      row = 0x36c4;
      frame = base == 4 ? 23u : 2u;
      if (index != (base == 4 ? 5u : 0u) || m->motion.offset != w(r + row) ||
          m->sequence_offset != w(r + row + 4))
        return 0;
    } else if (em42 && state == 0x11500u && m->blend_frames == 10) {
      static const unsigned rows[] = {0x3604, 0x365c, 0x3678};
      unsigned which = 99;
      for (unsigned i = 0; i < (dep == 0x243 ? 3u : 2u); i++)
        for (unsigned hot = 0; hot < 2; hot++)
          if (m->motion.offset == w(r + rows[i]) && m->sequence_offset == w(r + rows[i] + 4 + 4 * hot)) {
            row = rows[i];
            which = i;
          }
      if (which == 0) {
        static const unsigned frames[] = {11, 22, 40};
        if (base == 4 && index >= 4 && index <= 6)
          frame = frames[index - 4];
        else if (base == 6 && index == 7)
          frame = 50;
      } else if (which == 1) {
        static const unsigned frames[] = {16, 29, 41, 57};
        if (base == 4 && index < 4)
          frame = frames[index];
        else if (base == 6 && index == 4)
          frame = 76;
      } else if (which == 2 && base == 6 && index == 2)
        frame = 16;
      if (!frame)
        return 0;
    } else
      return 0;
    const uint8_t *record = m->pending_sound.sequence_record;
    if (h(record) != frame || h(record + 2) != base || w(record + 4) || w(record + 8) != 1)
      return 0;
  }
  static const uint8_t volume[7][2] = {{125, 115}, {127, 127}, {120, 120}, {127, 0},
                                       {125, 127}, {125, 0},   {127, 127}};
  static const uint32_t offsets[7][2] = {{0x9db0, 0xaba0}, {0x2240, 0x2a10}, {0x2150, 0x2800}, {0x3710, 0},
                                         {0x2510, 0x30d0}, {0x3630, 0},      {0x4250, 0x49e0}};
  const unsigned alt = program - base, level = em42&&base==4?127u:volume[kind][alt];
  const uint32_t offset=em42&&base==4?(kind==3?(alt?0x3010u:0x2090u):(alt?0x25c0u:0x1e30u)):offsets[kind][alt];
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != (0x022a0000u | ((program - 1u) & 0xffffu)) || w(d + 8) != 0x250 ||
      w(d + 12) != 0x200000 || w(d + 16) != (level | (level << 16)) || w(d + 20) != 0x5a0040 ||
      w(d + 24) != 0xc8ff38 || w(d + 28) != 0x60000 ||
      w(d + 32) != (variants && !alt ? 0x10185u : 0x10085u) || w(d + 36) != 0x400 || w(d + 40) != 0xffff ||
      w(d + 44))
    return 0;
  return !sample || (w(sample) == offset && w(sample + 4) == 11025 &&
                     w(sample + 8) == 0x5fcb80ff && !w(sample + 12));
}

/* Original240548 deck jump, physicalEM1C with exchanged201..24C.
 * Both genuine fall SEQs issue local6/4 at18 and CORE8E at22.
 * Landing AE is a separate original mapping; no missing cue is fabricated. */
static int r501_deck_jump75_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x501 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->request.object_kind != 0x21c || e->request.appearance != 24 ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x501) || !e->resource.file_extent_known ||
      e->resource.file_extent != 4924096u || e->resource.file_extent > e->resource.size ||
      model->root.bytes != e->object.view.bytes || v->direct_request || !v->source_owner ||
      v->part_index != -1)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  const unsigned dep = w(p + 0x564);
  unsigned kind;
  switch (dep) {
  case 0x201:
  case 0x228:
    kind = 0;
    break;
  case 0x202:
  case 0x229:
    kind = 1;
    break;
  case 0x203:
    kind = 2;
    break;
  case 0x216:
  case 0x24b:
    kind = 3;
    break;
  case 0x22a:
    kind = 4;
    break;
  case 0x22b:
    kind = 5;
    break;
  case 0x248:
  case 0x24c:
    kind = 6;
    break;
  default:
    return 0;
  }
  const int core = v->requested_bank == 0 && v->info.bank == 0 && v->requested_program == 0x8e &&
                   v->info.program == 0x8e;
  const unsigned base = kind == 6 ? 4u : 6u, program = (unsigned)v->info.program;
  static const uint8_t variants[7] = {1, 0, 1, 0, 1, 1, 1};
  if (core ? v->variants != 0
           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
              v->requested_program != (int16_t)base || v->variants != variants[kind] || program < base ||
              program > base + variants[kind]))
    return 0;
  if (!v->registered_finite_voice) {
    const gh_actor_motion *m = model->motion_owner;
    if (!o || !m || m->b.model != model || !gh_r501_deck_jump_row(&m->b) || w(p + 0x2f4) != 0x17500u ||
        p[0x17c3] > 1 || h(p + 0x424) || m->blend_frames != 3 || m->start_frame_bits ||
        m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
        v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        o->source_flags || o->variations || o->source_bank != (core ? 0 : 1) ||
        o->source_program != (core ? 0x8e : base) || o->bank != (core ? 0 : 1) ||
        o->program != (int16_t)(core ? 0x8e : base) || o->record_index != (core ? 1u : 0u))
      return 0;
    const unsigned row = gh_r501_deck_jump_row(&m->b);
    const uint8_t *record = m->pending_sound.sequence_record;
    if (m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4) ||
        h(record) != (core ? 22u : 18u) || h(record + 2) != (core ? 0x8e : base) || w(record + 4) ||
        w(record + 8) != (core ? 0u : 1u))
      return 0;
  }
  static const uint64_t hashes[7][2] = {{UINT64_C(0xf6fca9e769c12182), UINT64_C(0xb69185de3b3a12f2)},
                                        {UINT64_C(0x1d21f731cfd191a1), UINT64_C(0xfc5ca9fd8fc7e6db)},
                                        {UINT64_C(0xf6fca9e769c12182), UINT64_C(0xb58edb14dabc3f02)},
                                        {UINT64_C(0xf9843ef0a0b814d1), UINT64_C(0x5051a652b45dde92)},
                                        {UINT64_C(0xddd0df905c1362b2), UINT64_C(0x5051a652b45dde92)},
                                        {UINT64_C(0xddd0df905c1362b2), UINT64_C(0x5051a652b45dde92)},
                                        {UINT64_C(0xed401101fc7fd458), UINT64_C(0x6e80306633116438)}};
  static const uint32_t samples[7][2][4] = {
      {{0x9db0u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0xaba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x5220u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0x5b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x7700u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0x23c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x3040u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0x3890u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x45c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0xa8a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0xb770u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {{0x2560u, 0x2b11u, 0x5fcb80ffu, 0x0u}, {0x3070u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  const unsigned alt = core ? 0u : program - base;
  if (hash != (core ? UINT64_C(0x7cec6230372c7280) : hashes[kind][alt]))
    return 0;
  static const uint32_t core_sample[4] = {0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u};
  return !sample || !memcmp(sample, core ? core_sample : samples[kind][alt], 16);
}

/* Original EM1C deck combo local4/6 uses each runtime dependency's
 * canonical SES (including its original adjacent variation4/5 or6/7). */
static int r501_deck_combo_local_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                       const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x501 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->request.object_kind != 0x21c || e->request.appearance != 24 ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x501) || e->resource.file_extent != 4924096u ||
      model->root.bytes != e->object.view.bytes || v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  const unsigned dep = w(p + 0x564);
  unsigned kind;
  switch (dep) {
  case 0x202:
  case 0x229:
    kind = 0;
    break;
  case 0x203:
    kind = 1;
    break;
  case 0x216:
  case 0x24b:
    kind = 2;
    break;
  case 0x22a:
    kind = 3;
    break;
  default:
    return 0;
  }
  const unsigned base = (unsigned)v->requested_program, program = (unsigned)v->info.program;
  static const uint8_t variants[4][4] = {{1, 0, 0, 0}, {1, 0, 1, 0}, {1, 0, 0, 0}, {1, 0, 1, 0}};
  if ((base != 4 && base != 6) || v->variants != variants[kind][base - 4] || program < base ||
      program > base + variants[kind][base - 4])
    return 0;
  if (!v->registered_finite_voice) {
    const gh_actor_motion *m = model->motion_owner;
    if (!o || !m || m->b.model != model || !gh_r501_deck_native_binding(&m->b) ||
        w(p + 0x2f4) != 0x11600u || p[0x17c3] || h(p + 0x424) || m->blend_frames != 10 ||
        m->start_frame_bits || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
        v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        o->source_flags || o->variations || o->source_bank != 1 || o->source_program != base ||
        o->bank != 1 || o->program != (int16_t)base)
      return 0;
    static const struct {
      uint16_t row, seq, index, frame, program;
    } commands[] = {{0x6c4, 0x6c8, 14, 11, 4}, {0x6c4, 0x6c8, 15, 23, 4}, {0x6c4, 0x6c8, 16, 35, 4},
                    {0x6c4, 0x6c8, 17, 49, 6}, {0x6c4, 0x6cc, 14, 11, 4}, {0x6c4, 0x6cc, 15, 23, 4},
                    {0x6c4, 0x6cc, 16, 35, 4}, {0x6c4, 0x6cc, 17, 49, 6}, {0x700, 0x704, 0, 17, 4},
                    {0x700, 0x704, 1, 46, 4},  {0x700, 0x704, 2, 75, 6},  {0x700, 0x6cc, 14, 11, 4},
                    {0x700, 0x6cc, 15, 23, 4}, {0x700, 0x6cc, 16, 35, 4}, {0x700, 0x6cc, 17, 49, 6},
                    {0x724, 0x728, 0, 18, 4},  {0x724, 0x728, 1, 35, 4},  {0x724, 0x728, 2, 55, 4},
                    {0x724, 0x728, 3, 84, 6},  {0x724, 0x72c, 0, 18, 4},  {0x724, 0x72c, 1, 35, 4},
                    {0x724, 0x72c, 2, 55, 4},  {0x724, 0x72c, 3, 84, 6}};
    unsigned matched = 0;
    for (unsigned i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
      const unsigned row = commands[i].row;
      if ((row == 0x700 && dep != 0x22a) || (row == 0x724 && dep != 0x24b) ||
          (row == 0x6c4 && dep == 0x24b))
        continue;
      if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + commands[i].seq) &&
          o->record_index == commands[i].index && commands[i].program == base &&
          h(m->pending_sound.sequence_record) == commands[i].frame &&
          h(m->pending_sound.sequence_record + 2) == base && !w(m->pending_sound.sequence_record + 4) &&
          w(m->pending_sound.sequence_record + 8) == 1)
        matched = 1;
    }
    if (!matched)
      return 0;
  }
  static const uint64_t hashes[4][4] = {{UINT64_C(0xae8c280f83a7f7b0), UINT64_C(0xc09ad9d2543ad848),
                                         UINT64_C(0x1d21f731cfd191a1), UINT64_C(0xfc5ca9fd8fc7e6db)},
                                        {UINT64_C(0x6721afa6ac569588), UINT64_C(0xc09ad9d2543ad848),
                                         UINT64_C(0xf6fca9e769c12182), UINT64_C(0xb58edb14dabc3f02)},
                                        {UINT64_C(0xed401101fc7fd458), UINT64_C(0x6e80306633116438),
                                         UINT64_C(0xf9843ef0a0b814d1), UINT64_C(0x5051a652b45dde92)},
                                        {UINT64_C(0xed401101fc7fd458), UINT64_C(0x6e80306633116438),
                                         UINT64_C(0xddd0df905c1362b2), UINT64_C(0x5051a652b45dde92)}};
  static const uint32_t samples[4][4][4] = {{{0x2c00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x32a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x5220u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                                            {{0x4a20u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x5280u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x5b60u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x7700u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                                            {{0x15e0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x1bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x23c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x3040u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                                            {{0x25b0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x3000u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x3890u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x45c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  if (program < 4 || program > 7 || w(d) != ((program << 16) | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  return hash == hashes[kind][program - 4] && (!sample || !memcmp(sample, samples[kind][program - 4], 16));
}
